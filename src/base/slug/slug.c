// GLSL ES 3.0 port of Eric Lengyel's Slug reference shaders (https://github.com/EricLengyel/Slug). MIT License, see LICENSE in this directory.

static const char slug_vertex_shader_source[] = STRINGIFY(
    layout(location = 4) in vec4 glyph_em_bounds;
    layout(location = 5) in vec4 glyph_placement;
    layout(location = 6) in vec4 glyph_band_location;
    layout(location = 7) in vec4 glyph_band_transform;

    out vec2 slug_render_coordinate;
    flat out vec4 slug_band_transform;
    flat out ivec4 slug_glyph;

    void main() {
        vec2 corner = vec2(gl_VertexID & 1, gl_VertexID >> 1);
        vec2 em_position = mix(glyph_em_bounds.xy, glyph_em_bounds.zw, corner);
        vec2 normal = corner * 2.0 - 1.0;

        float pixels_per_em = glyph_placement.z;
        mat4 pixels_from_em = mat4(
            pixels_per_em, 0.0, 0.0, 0.0,
            0.0, -pixels_per_em, 0.0, 0.0,
            0.0, 0.0, 1.0, 0.0,
            glyph_placement.x, glyph_placement.y, 0.0, 1.0
        );
        mat4 clip_from_em = gpu_transform * pixels_from_em;
        vec4 row_0 = vec4(clip_from_em[0][0], clip_from_em[1][0], clip_from_em[2][0], clip_from_em[3][0]);
        vec4 row_1 = vec4(clip_from_em[0][1], clip_from_em[1][1], clip_from_em[2][1], clip_from_em[3][1]);
        vec4 row_3 = vec4(clip_from_em[0][3], clip_from_em[1][3], clip_from_em[2][3], clip_from_em[3][3]);

        vec2 n = normalize(normal);
        float s = dot(row_3.xy, em_position) + row_3.w;
        float t = dot(row_3.xy, n);
        float u = (s * dot(row_0.xy, n) - t * (dot(row_0.xy, em_position) + row_0.w)) * gpu_target_size.x;
        float v = (s * dot(row_1.xy, n) - t * (dot(row_1.xy, em_position) + row_1.w)) * gpu_target_size.y;
        float s2 = s * s;
        float st = s * t;
        float uv = u * u + v * v;
        vec2 dilation = normal * (s2 * (st + sqrt(uv)) / (uv - st * st));
        vec2 dilated = em_position + dilation;

        slug_render_coordinate = dilated;
        slug_band_transform = glyph_band_transform;
        slug_glyph = ivec4(glyph_band_location);
        gl_Position = clip_from_em * vec4(dilated, 0.0, 1.0);
    }
);

static const char slug_fragment_shader_source[] = BASE_GLSL_ROUNDED_RECTANGLE STRINGIFY(
    layout(std140) uniform gpu_arguments {
        vec4 fill_color;
        vec4 fill_options;
        vec4 fill_gradient;
        vec4 fill_gradient_stop_offsets;
        vec4 fill_gradient_stop_colors[4];
        vec4 fill_rounded_clip;
        vec4 fill_clip_options;
    };

    in vec2 slug_render_coordinate;
    flat in vec4 slug_band_transform;
    flat in ivec4 slug_glyph;

    uint slug_root_code(float y1, float y2, float y3) {
        uint i1 = floatBitsToUint(y1) >> 31u;
        uint i2 = floatBitsToUint(y2) >> 30u;
        uint i3 = floatBitsToUint(y3) >> 29u;
        uint shift = (i2 & 2u) | (i1 & ~2u);
        shift = (i3 & 4u) | (shift & ~4u);
        return (0x2E74u >> shift) & 0x0101u;
    }

    vec2 slug_solve_horizontal(vec4 p12, vec2 p3) {
        vec2 a = p12.xy - p12.zw * 2.0 + p3;
        vec2 b = p12.xy - p12.zw;
        float ra = 1.0 / a.y;
        float rb = 0.5 / b.y;
        float d = sqrt(max(b.y * b.y - a.y * p12.y, 0.0));
        float t1 = (b.y - d) * ra;
        float t2 = (b.y + d) * ra;
        if (abs(a.y) < 1.0 / 65536.0) {
            t1 = p12.y * rb;
            t2 = t1;
        }
        return vec2((a.x * t1 - b.x * 2.0) * t1 + p12.x, (a.x * t2 - b.x * 2.0) * t2 + p12.x);
    }

    vec2 slug_solve_vertical(vec4 p12, vec2 p3) {
        vec2 a = p12.xy - p12.zw * 2.0 + p3;
        vec2 b = p12.xy - p12.zw;
        float ra = 1.0 / a.x;
        float rb = 0.5 / b.x;
        float d = sqrt(max(b.x * b.x - a.x * p12.x, 0.0));
        float t1 = (b.x - d) * ra;
        float t2 = (b.x + d) * ra;
        if (abs(a.x) < 1.0 / 65536.0) {
            t1 = p12.x * rb;
            t2 = t1;
        }
        return vec2((a.y * t1 - b.y * 2.0) * t1 + p12.y, (a.y * t2 - b.y * 2.0) * t2 + p12.y);
    }

    ivec2 slug_band_location(ivec2 glyph_location, uint offset) {
        ivec2 location = ivec2(glyph_location.x + int(offset), glyph_location.y);
        location.y += location.x >> 12;
        location.x &= (1 << 12) - 1;
        return location;
    }

    float slug_coverage(vec2 render_coordinate, vec4 band_transform, ivec4 glyph, float darkening) {
        vec2 ems_per_pixel = fwidth(render_coordinate);
        vec2 pixels_per_em = 1.0 / ems_per_pixel;
        ivec2 band_max = glyph.zw;
        band_max.y &= 0x00FF;
        ivec2 band_index = clamp(ivec2(render_coordinate * band_transform.xy + band_transform.zw), ivec2(0, 0), band_max);
        ivec2 glyph_location = glyph.xy;
        float reach = -0.5 - abs(darkening);

        float xcov = 0.0;
        float xwgt = 0.0;
        uvec2 horizontal_band = texelFetch(gpu_texture_1, ivec2(glyph_location.x + band_index.y, glyph_location.y), 0).xy;
        ivec2 horizontal_location = slug_band_location(glyph_location, horizontal_band.y);
        for (int curve_index = 0; curve_index < int(horizontal_band.x); curve_index += 1) {
            ivec2 curve_location = ivec2(texelFetch(gpu_texture_1, ivec2(horizontal_location.x + curve_index, horizontal_location.y), 0).xy);
            vec4 p12 = texelFetch(gpu_texture_0, curve_location, 0) - vec4(render_coordinate, render_coordinate);
            vec2 p3 = texelFetch(gpu_texture_0, ivec2(curve_location.x + 1, curve_location.y), 0).xy - render_coordinate;
            if (max(max(p12.x, p12.z), p3.x) * pixels_per_em.x < reach) break;
            uint code = slug_root_code(p12.y, p12.w, p3.y);
            if (code != 0u) {
                vec2 r = slug_solve_horizontal(p12, p3) * pixels_per_em.x;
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

        float ycov = 0.0;
        float ywgt = 0.0;
        uvec2 vertical_band = texelFetch(gpu_texture_1, ivec2(glyph_location.x + band_max.y + 1 + band_index.x, glyph_location.y), 0).xy;
        ivec2 vertical_location = slug_band_location(glyph_location, vertical_band.y);
        for (int curve_index = 0; curve_index < int(vertical_band.x); curve_index += 1) {
            ivec2 curve_location = ivec2(texelFetch(gpu_texture_1, ivec2(vertical_location.x + curve_index, vertical_location.y), 0).xy);
            vec4 p12 = texelFetch(gpu_texture_0, curve_location, 0) - vec4(render_coordinate, render_coordinate);
            vec2 p3 = texelFetch(gpu_texture_0, ivec2(curve_location.x + 1, curve_location.y), 0).xy - render_coordinate;
            if (max(max(p12.y, p12.w), p3.y) * pixels_per_em.y < reach) break;
            uint code = slug_root_code(p12.x, p12.z, p3.x);
            if (code != 0u) {
                vec2 r = slug_solve_vertical(p12, p3) * pixels_per_em.y;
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

        float coverage = max(abs(xcov * xwgt + ycov * ywgt) / max(xwgt + ywgt, 1.0 / 65536.0), min(abs(xcov), abs(ycov)));
        return clamp(coverage, 0.0, 1.0);
    }

    float slug_srgb_encoded_from_linear(float value) {
        return value <= 0.0031308 ? 12.92 * value : 1.055 * pow(value, 1.0 / 2.4) - 0.055;
    }

    float slug_linear_from_srgb_encoded(float value) {
        return value <= 0.04045 ? value / 12.92 : pow((value + 0.055) / 1.055, 2.4);
    }

    void main() {
        const int weight_boost_stem_darkening = 1;
        const int weight_boost_square_root = 2;
        int weight_boost = int(fill_options.x + 0.5);
        bool is_contrast_aware = fill_options.y > 0.5;
        float darkening = weight_boost == weight_boost_stem_darkening ? fill_options.z : 0.0;
        float rounded_clip_radius = fill_options.w;
        float coverage = slug_coverage(slug_render_coordinate, slug_band_transform, slug_glyph, darkening);

        vec4 color = fill_color;
        int stop_count = int(fill_gradient.w);
        if (stop_count > 0) {
            float t = clamp(dot(fill_gradient.xy, slug_render_coordinate) + fill_gradient.z, 0.0, 1.0);
            color = fill_gradient_stop_colors[0];
            for (int stop = 1; stop < 4; stop += 1) {
                if (stop < stop_count) {
                    float start = fill_gradient_stop_offsets[stop - 1];
                    float end = fill_gradient_stop_offsets[stop];
                    float fraction = end > start ? clamp((t - start) / (end - start), 0.0, 1.0) : step(end, t);
                    color = mix(color, fill_gradient_stop_colors[stop], fraction);
                }
            }
        }

        if (weight_boost == weight_boost_square_root) coverage = sqrt(coverage);
        if (is_contrast_aware) {
            vec3 linear_color = vec3(slug_linear_from_srgb_encoded(color.r), slug_linear_from_srgb_encoded(color.g), slug_linear_from_srgb_encoded(color.b));
            float text_luminance = dot(linear_color, vec3(0.2126, 0.7152, 0.0722));
            float correction_strength = clamp(1.0 - 2.0 * text_luminance, 0.0, 1.0);
            if (correction_strength > 0.0) {
                float encoded_text = slug_srgb_encoded_from_linear(text_luminance);
                float encoded_wanted = slug_srgb_encoded_from_linear(mix(1.0, text_luminance, coverage));
                float corrected = (encoded_wanted - 1.0) / (encoded_text - 1.0);
                coverage = mix(coverage, corrected, correction_strength);
            }
        }
        if (rounded_clip_radius > 0.0) {
            vec2 pixel = vec2(gl_FragCoord.x, gpu_target_y_direction < 0.0 ? gpu_target_size.y - gl_FragCoord.y : gl_FragCoord.y);
            coverage *= rounded_clip_coverage(pixel, fill_rounded_clip, rounded_clip_radius, fill_clip_options.x);
        }
        gpu_color_out = vec4(color.rgb, color.a * clamp(coverage, 0.0, 1.0));
    }
);
