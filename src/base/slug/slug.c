// GLSL ES 3.0 port of Eric Lengyel's Slug reference shaders (https://github.com/EricLengyel/Slug). MIT License, see LICENSE in this directory.

META(shader_code
    typedef struct {
        V4 position;
        V2 em_position;
        META(flat)
        V4 band_transform;
        V4_i32 band_location;
        META(flat)
        V4 color;
        META(flat)
        f32 stem_darkening;
        u32 weight_boost;
        u32 is_contrast_aware;
    } Slug_Varyings;

    Slug_Varyings slug_vertex(GPU_Shader_Input gpu, Slug_Instance instance) {
        V2 em_position = mix(instance.em_bounds.xy, instance.em_bounds.zw, gpu.uv);
        M4 pixels_from_em = (M4){
            instance.pixels_from_em_x_axis, 0.0, 0.0,
            instance.pixels_from_em_y_axis, 0.0, 0.0,
            0.0, 0.0, 1.0, 0.0,
            instance.pixels_from_em_origin, 0.0, 1.0
        };
        M4 clip_from_em = gpu.transform * pixels_from_em;
        M4 clip_from_em_rows = transpose(clip_from_em);
        V4 row_3 = clip_from_em_rows[3];
        f32 s = dot(row_3.xy, em_position) + row_3.w;
        f32 s2 = s * s;
        V2 normal = gpu.uv * 2.0 - 1.0;
        V2 n = normalize(normal);
        f32 t = dot(row_3.xy, n);
        f32 st = s * t;
        V4 row_0 = clip_from_em_rows[0];
        f32 u = (s * dot(row_0.xy, n) - t * (dot(row_0.xy, em_position) + row_0.w)) * gpu.target_size.x;
        V4 row_1 = clip_from_em_rows[1];
        f32 v = (s * dot(row_1.xy, n) - t * (dot(row_1.xy, em_position) + row_1.w)) * gpu.target_size.y;
        f32 uv = u * u + v * v;
        V2 dilation = normal * (s2 * (st + sqrt(uv)) / (uv - st * st));
        V2 dilated = em_position + dilation;

        return (Slug_Varyings){
            .position = clip_from_em * (V4){ dilated, 0.0, 1.0 },
            .em_position = dilated,
            .band_transform = instance.band_transform,
            .band_location = instance.band_location,
            .color = color_from_packed(instance.color),
            .stem_darkening = instance.stem_darkening,
            .weight_boost = instance.weight_boost,
            .is_contrast_aware = instance.is_contrast_aware,
        };
    }

    u32 slug_root_code(f32 y1, f32 y2, f32 y3) {
        u32 i3 = floatBitsToUint(y3) >> 29u;
        u32 i1 = floatBitsToUint(y1) >> 31u;
        u32 i2 = floatBitsToUint(y2) >> 30u;
        u32 shift = (i2 & 2u) | (i1 & ~2u);
        shift = (i3 & 4u) | (shift & ~4u);
        return (0x2E74u >> shift) & 0x0101u;
    }

    V2_i32 slug_band_location(V2_i32 glyph_location, u32 offset) {
        V2_i32 location = (V2_i32){ glyph_location.x + (i32)offset, glyph_location.y };
        location.y += location.x >> SLUG_LOG_TEXTURE_WIDTH;
        location.x &= SLUG_TEXTURE_WIDTH - 1;
        return location;
    }

    f32 slug_srgb_encoded_from_linear(f32 value) {
        return value <= 0.0031308 ? 12.92 * value : 1.055 * pow(value, 1.0 / 2.4) - 0.055;
    }

    f32 slug_linear_from_srgb_encoded(f32 value) {
        return value <= 0.04045 ? value / 12.92 : pow((value + 0.055) / 1.055, 2.4);
    }

    V4 slug_fragment(Slug_Varyings varyings, Slug_Arguments arguments) {
        V2_i32 band_max = varyings.band_location.zw;
        band_max.y &= 0x00FF;
        f32 darkening = varyings.weight_boost == (u32)Text_Weight_Boost_STEM_DARKENING ? varyings.stem_darkening : 0.0;
        f32 reach = -0.5 - abs(darkening);

        f32 xcov = 0.0;
        f32 xwgt = 0.0;
        V2_i32 band_index = clamp((V2_i32)(varyings.em_position * varyings.band_transform.xy + varyings.band_transform.zw), (V2_i32)0, band_max);
        V2_i32 glyph_location = varyings.band_location.xy;
        V2_u32 horizontal_band = texelFetch(arguments.bands, (V2_i32){ glyph_location.x + band_index.y, glyph_location.y }, 0).xy;
        V2_i32 horizontal_location = slug_band_location(glyph_location, horizontal_band.y);
        V2 ems_per_pixel = fwidth(varyings.em_position);
        V2 pixels_per_em = 1.0 / ems_per_pixel;
        for (i32 curve_index = 0; curve_index < (i32)horizontal_band.x; curve_index += 1) {
            V2_i32 curve_location = (V2_i32)(texelFetch(arguments.bands, (V2_i32){ horizontal_location.x + curve_index, horizontal_location.y }, 0).xy);
            V4 p12 = texelFetch(arguments.curves, curve_location, 0) - (V4){ varyings.em_position, varyings.em_position };
            V2 p3 = texelFetch(arguments.curves, (V2_i32){ curve_location.x + 1, curve_location.y }, 0).xy - varyings.em_position;
            if (max(max(p12.x, p12.z), p3.x) * pixels_per_em.x < reach) break;
            u32 code = slug_root_code(p12.y, p12.w, p3.y);
            if (code != 0u) {
                V2 a = p12.xy - p12.zw * 2.0 + p3;
                f32 ra = 1.0 / a.y;
                V2 b = p12.xy - p12.zw;
                f32 d = sqrt(max(b.y * b.y - a.y * p12.y, 0.0));
                f32 t1 = (b.y - d) * ra;
                f32 t2 = (b.y + d) * ra;
                if (abs(a.y) < 1.0 / 65536.0) {
                    f32 rb = 0.5 / b.y;
                    t1 = p12.y * rb;
                    t2 = t1;
                }
                V2 r = (V2){ (a.x * t1 - b.x * 2.0) * t1 + p12.x, (a.x * t2 - b.x * 2.0) * t2 + p12.x } * pixels_per_em.x;
                    if ((code & 1u) != 0u) {
                    xcov += clamp(r.x + 0.5 + darkening, 0.0, 1.0);
                    xwgt = max(xwgt, clamp(1.0 - abs(r.x) * 2.0, 0.0, 1.0));
                }
                if (code > 1u) {
                    xcov -= clamp(r.y + 0.5 - darkening, 0.0, 1.0);
                    xwgt = max(xwgt, clamp(1.0 - abs(r.y) * 2.0, 0.0, 1.0));
                }
            }
        }

        f32 ycov = 0.0;
        f32 ywgt = 0.0;
        V2_u32 vertical_band = texelFetch(arguments.bands, (V2_i32){ glyph_location.x + band_max.y + 1 + band_index.x, glyph_location.y }, 0).xy;
        V2_i32 vertical_location = slug_band_location(glyph_location, vertical_band.y);
        for (i32 curve_index = 0; curve_index < (i32)vertical_band.x; curve_index += 1) {
            V2_i32 curve_location = (V2_i32)(texelFetch(arguments.bands, (V2_i32){ vertical_location.x + curve_index, vertical_location.y }, 0).xy);
            V4 p12 = texelFetch(arguments.curves, curve_location, 0) - (V4){ varyings.em_position, varyings.em_position };
            V2 p3 = texelFetch(arguments.curves, (V2_i32){ curve_location.x + 1, curve_location.y }, 0).xy - varyings.em_position;
            if (max(max(p12.y, p12.w), p3.y) * pixels_per_em.y < reach) break;
            u32 code = slug_root_code(p12.x, p12.z, p3.x);
            if (code != 0u) {
                V2 a = p12.xy - p12.zw * 2.0 + p3;
                f32 ra = 1.0 / a.x;
                V2 b = p12.xy - p12.zw;
                f32 d = sqrt(max(b.x * b.x - a.x * p12.x, 0.0));
                f32 t1 = (b.x - d) * ra;
                f32 t2 = (b.x + d) * ra;
                if (abs(a.x) < 1.0 / 65536.0) {
                    f32 rb = 0.5 / b.x;
                    t1 = p12.x * rb;
                    t2 = t1;
                }
                V2 r = (V2){ (a.y * t1 - b.y * 2.0) * t1 + p12.y, (a.y * t2 - b.y * 2.0) * t2 + p12.y } * pixels_per_em.y;
                    if ((code & 1u) != 0u) {
                    ycov -= clamp(r.x + 0.5 - darkening, 0.0, 1.0);
                    ywgt = max(ywgt, clamp(1.0 - abs(r.x) * 2.0, 0.0, 1.0));
                }
                if (code > 1u) {
                    ycov += clamp(r.y + 0.5 + darkening, 0.0, 1.0);
                    ywgt = max(ywgt, clamp(1.0 - abs(r.y) * 2.0, 0.0, 1.0));
                }
            }
        }

        V4 color = varyings.color;
        if (arguments.gradient_stop_count > 0) {
            color = arguments.gradient_stop_colors[0];
            f32 t = clamp(dot(arguments.gradient_direction, varyings.em_position) + arguments.gradient_start, 0.0, 1.0);
            for (u32 stop = 1u; stop < arguments.gradient_stop_count; stop += 1) {
                f32 start = arguments.gradient_stop_offsets[stop - 1];
                f32 end = arguments.gradient_stop_offsets[stop];
                f32 fraction = end > start ? clamp((t - start) / (end - start), 0.0, 1.0) : step(end, t);
                color = mix(color, arguments.gradient_stop_colors[stop], fraction);
            }
        }

        f32 coverage = clamp(max(abs(xcov * xwgt + ycov * ywgt) / max(xwgt + ywgt, 1.0 / 65536.0), min(abs(xcov), abs(ycov))), 0.0, 1.0);
        if (varyings.weight_boost == (u32)Text_Weight_Boost_SQUARE_ROOT) coverage = sqrt(coverage);
        if (varyings.is_contrast_aware != 0) {
            V3 linear_color = (V3){ slug_linear_from_srgb_encoded(color.r), slug_linear_from_srgb_encoded(color.g), slug_linear_from_srgb_encoded(color.b) };
            f32 text_luminance = dot(linear_color, (V3){ 0.2126, 0.7152, 0.0722 });
            f32 correction_strength = clamp(1.0 - 2.0 * text_luminance, 0.0, 1.0);
            if (correction_strength > 0.0) {
                f32 encoded_text = slug_srgb_encoded_from_linear(text_luminance);
                f32 encoded_wanted = slug_srgb_encoded_from_linear(mix(1.0, text_luminance, coverage));
                f32 corrected = (encoded_wanted - 1.0) / (encoded_text - 1.0);
                coverage = mix(coverage, corrected, correction_strength);
            }
        }
        if (arguments.rounded_clip_radius > 0.0) {
            coverage *= rounded_clip_coverage(varyings.position.xy, arguments.rounded_clip, arguments.rounded_clip_radius, arguments.rounded_clip_square_corners);
        }
        return (V4){ color.rgb, color.a * clamp(coverage, 0.0, 1.0) };
    }
)
META(vertex_shader = slug_vertex, fragment_shader = slug_fragment)
extern const GPU_Shader shader_slug;
