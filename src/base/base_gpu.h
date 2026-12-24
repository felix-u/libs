#if !defined(BASE_GPU_H)
#define BASE_GPU_H

typedef struct {
    calc_V4 rectangle;
    calc_V4 rounded_rectangle;
    f32 rounded_radius;
    u32 rounded_square_corners;
} Rectangle_Clip;

typedef u8 Text_Flags;
enum {
    Text_Flag_TABULAR_FIGURES = 1 << 0,
    Text_Flag_UNDERLINE       = 1 << 1,
    Text_Flag_STRIKETHROUGH   = 1 << 2,
    Text_Flag_MEASURE_TRAILING_SPACES = 1 << 3,
};
#define TEXT_FLAGS_AFFECTING_SHAPING (Text_Flag_TABULAR_FIGURES)

typedef enum {
    Text_Weight_Boost_NONE = 0,
    Text_Weight_Boost_STEM_DARKENING,
    Text_Weight_Boost_SQUARE_ROOT,

    Text_Weight_Boost_COUNT,
} Text_Weight_Boost;
_Static_assert(Text_Weight_Boost_STEM_DARKENING == 1 && Text_Weight_Boost_SQUARE_ROOT == 2, "the Slug fragment shader reads these values");

static Text_Measurement base_gpu_draw_or_measure_text(Platform *platform, String font_file, String text, calc_V2 position, f32 font_size, f32 font_weight, f32 optical_size, Text_Flags flags, f32 wrap_width, u32 color, Rectangle_Clip clip);

typedef u32 Icon_Id;
static void    base_gpu_draw_icon(Platform *platform, Icon_Id icon, f32 turns, calc_V4 rectangle, u32 current_color, Rectangle_Clip clip, f32 outline_width);
static Icon_Id base_icon_from_embedded_file(Platform *platform, String name);

typedef enum {
    Corner_TOP_LEFT,
    Corner_TOP_RIGHT,
    Corner_BOTTOM_LEFT,
    Corner_BOTTOM_RIGHT,

    Corner_COUNT,
} Corner;

typedef struct {
    calc_V4 rectangle;
    Rectangle_Clip clip;
    u32 background_colors[Corner_COUNT];
    u32 border_color;
    f32 border_width;
    f32 corner_radii[Corner_COUNT];
    f32 shadow_standard_deviation;
    GPU_Texture_Id texture;
    calc_V4 texture_rectangle;
    GPU_Texture_Filter texture_filter;
    calc_M4 transform;
} Rectangle_Draw;

static void base_gpu_draw_rectangle(Platform *platform, const Rectangle_Draw *rectangle);


#endif // BASE_GPU_H


#if defined(BASE_GPU_IMPLEMENTATION)

#if COMPILER_CLANG
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wlanguage-extension-token"
    #pragma clang diagnostic ignored "-Wsign-conversion"
    #pragma clang diagnostic ignored "-Wswitch-default"
    #pragma clang diagnostic ignored "-Wunused-parameter"
    #pragma clang diagnostic ignored "-Wfloat-equal"
#elif COMPILER_MSVC
    #pragma warning(push)
    #pragma warning(disable: 4100 4366)

    unsigned char _BitScanForward(unsigned long *index, unsigned long mask);
    unsigned char _BitScanReverse(unsigned long *index, unsigned long mask);
    unsigned int  __popcnt(unsigned int value);
    #pragma intrinsic(_BitScanForward, _BitScanReverse, __popcnt)

    static inline u16 base__kbts_byte_swap_16(u16 x) { return (u16)((x >> 8) | (x << 8)); }
    static inline u32 base__kbts_byte_swap_32(u32 x) { return (x >> 24) | ((x & 0xff0000) >> 8) | ((x & 0xff00) << 8) | ((x & 0xff) << 24); }
    static inline u32 base__kbts_lsb_position_or_bit_width_32(u32 x) { unsigned long index = 32; if (!_BitScanForward(&index, x)) index = 32; return (u32)index; }
    static inline u32 base__kbts_msb_position_or_zero_32(u32 x) { unsigned long index = 0; if (!_BitScanReverse(&index, x)) index = 0; return (u32)index; }
    #define kbts__ByteSwap16 base__kbts_byte_swap_16
    #define kbts__ByteSwap32 base__kbts_byte_swap_32
    #define kbts__PopCount32(x) (kbts_un)__popcnt(x)
    #define kbts__LsbPositionOrBitWidth32 base__kbts_lsb_position_or_bit_width_32
    #define kbts__MsbPositionOrZero32 base__kbts_msb_position_or_zero_32
#endif
// NOTE(felix): Patched kb_text_shape.h line 27035 to widen the font pointer to 64 bits before `>> 32`, which overflowed with 4-byte pointers on wasm32.
#define KB_TEXT_SHAPE_IMPLEMENTATION
#define KB_TEXT_SHAPE_STATIC
#define KB_TEXT_SHAPE_NO_CRT
#define KB_TEXT_SHAPE_POINTER_SIZE (BASE_ARCH_BITS / 8)
#define KBTS_MEMSET memset
#define KBTS_MEMCPY memcpy
#include "base/third_party/kb/kb_text_shape.h"
#if COMPILER_CLANG
    #pragma clang diagnostic pop
#elif COMPILER_MSVC
    #pragma warning(pop)
#endif

#define TTF_IMPLEMENTATION
#define TTF_FUNCTION static
#include "base/ttf.h"

#define SVG_IMPLEMENTATION
#define SVG_ASSERT assert
#define SVG_SINF sinf
#define SVG_COSF cosf
#define SVG_SQRTF sqrtf
#define SVG_ATAN2F atan2f
#include "base/svg.h"

#define BASE_GLSL_ERF7 STRINGIFY( \
    /* https://raphlinus.github.io/graphics/2020/04/21/blurred-rounded-rects.html */ \
    float erf7(float x) { \
        float y = clamp(x * 1.1283791671, -100.0, 100.0); \
        float yy = y * y; \
        float z = y + (0.24295 + (0.03395 + 0.0104 * yy) * yy) * (y * yy); \
        return z / sqrt(1.0 + z * z); \
    } \
)

#define BASE_GLSL_INTERLEAVED_GRADIENT_NOISE STRINGIFY( \
    float interleaved_gradient_noise() { \
        return fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715)))); \
    } \
)

#define BASE_GLSL_OKLAB STRINGIFY( \
    vec3 srgb_from_oklab(vec3 oklab) { \
        vec3 lms_cube_root = vec3( \
            oklab.x + 0.3963377774 * oklab.y + 0.2158037573 * oklab.z, \
            oklab.x - 0.1055613458 * oklab.y - 0.0638541728 * oklab.z, \
            oklab.x - 0.0894841775 * oklab.y - 1.2914855480 * oklab.z \
        ); \
        vec3 lms = lms_cube_root * lms_cube_root * lms_cube_root; \
        vec3 linear = vec3( \
             4.0767416621 * lms.x - 3.3077115913 * lms.y + 0.2309699292 * lms.z, \
            -1.2684380046 * lms.x + 2.6097574011 * lms.y - 0.3413193965 * lms.z, \
            -0.0041960863 * lms.x - 0.7034186147 * lms.y + 1.7076147010 * lms.z \
        ); \
        linear = clamp(linear, 0.0, 1.0); \
        vec3 encoded_low = 12.92 * linear; \
        vec3 encoded_high = 1.055 * pow(linear, vec3(1.0 / 2.4)) - 0.055; \
        return mix(encoded_low, encoded_high, step(vec3(0.0031308), linear)); \
    } \
    vec3 oklab_from_srgb(vec3 srgb) { \
        vec3 linear = mix(srgb / 12.92, pow((max(srgb, 0.0) + 0.055) / 1.055, vec3(2.4)), step(vec3(0.04045), srgb)); \
        vec3 lms = vec3( \
            0.4122214708 * linear.r + 0.5363325363 * linear.g + 0.0514459929 * linear.b, \
            0.2119034982 * linear.r + 0.6806995451 * linear.g + 0.1073969566 * linear.b, \
            0.0883024619 * linear.r + 0.2817188376 * linear.g + 0.6299787005 * linear.b \
        ); \
        vec3 lms_cube_root = pow(max(lms, 0.0), vec3(1.0 / 3.0)); \
        return vec3( \
            0.2104542553 * lms_cube_root.x + 0.7936177850 * lms_cube_root.y - 0.0040720468 * lms_cube_root.z, \
            1.9779984951 * lms_cube_root.x - 2.4285922050 * lms_cube_root.y + 0.4505937099 * lms_cube_root.z, \
            0.0259040371 * lms_cube_root.x + 0.7827717662 * lms_cube_root.y - 0.8086757660 * lms_cube_root.z \
        ); \
    } \
)

#define BASE_GLSL_ROUNDED_RECTANGLE STRINGIFY( \
    /* NOTE(felix): The exponent sets how long the join is. Any exponent above 2 gives zero curvature where the corner meets the straight edge: */ \
    /*                  n = 3 is close to a circle; */ \
    /*                  n = 4 is the classic squircle; */ \
    /*                  n = 5 roughly matches Apple's continuous corners; and */ \
    /*                  n = 6 is squarer with very long join. */ \
    /*              With a larger n, small boxes fall back towards circles sooner. */ \
    const float superellipse_exponent = 5.0; \
    const float circle_exponent = 2.0; \
    float rounded_rectangle_distance(vec2 position, vec2 half_size, float radius, float exponent) { \
        vec2 corner_offset = abs(position) - half_size + radius; \
        vec2 outside = max(corner_offset, 0.0); \
        float distance = min(max(corner_offset.x, corner_offset.y), 0.0) + length(outside) - radius; \
        bool is_in_superellipse_corner = exponent != circle_exponent && outside.x > 0.0 && outside.y > 0.0; \
        if (is_in_superellipse_corner) { \
            float p_norm = pow(pow(outside.x, exponent) + pow(outside.y, exponent), 1.0 / exponent); \
            vec2 p_norm_gradient = pow(outside / p_norm, vec2(exponent - 1.0)); \
            distance = (p_norm - radius) / length(p_norm_gradient); \
        } \
        return distance; \
    } \
    vec2 superellipse_radius_and_exponent_matching_circle(float circle_radius, vec2 half_size) { \
        float diagonal_depth = circle_radius * (1.0 - inversesqrt(2.0)); \
        float unclamped_radius = diagonal_depth / (1.0 - pow(2.0, -1.0 / superellipse_exponent)); \
        float radius = min(unclamped_radius, min(half_size.x, half_size.y)); \
        float exponent = radius > 0.0001 ? log(2.0) / -log(1.0 - diagonal_depth / radius) : superellipse_exponent; \
        return vec2(radius, exponent); \
    } \
    float rounded_clip_coverage(vec2 pixel, vec4 rounded_clip, float rounded_clip_radius, float rounded_clip_square_corners) { \
        vec2 clip_half_size = 0.5 * (rounded_clip.zw - rounded_clip.xy); \
        vec2 clip_position = pixel - 0.5 * (rounded_clip.xy + rounded_clip.zw); \
        int nearest_corner = (clip_position.y > 0.0 ? 2 : 0) + (clip_position.x > 0.0 ? 1 : 0); \
        bool is_square = ((int(rounded_clip_square_corners + 0.5) >> nearest_corner) & 1) != 0; \
        float radius = is_square ? 0.0 : rounded_clip_radius; \
        vec2 clip_superellipse = superellipse_radius_and_exponent_matching_circle(min(radius, min(clip_half_size.x, clip_half_size.y)), clip_half_size); \
        return clamp(0.5 - rounded_rectangle_distance(clip_position, clip_half_size, clip_superellipse.x, clip_superellipse.y), 0.0, 1.0); \
    } \
)

#include "base/slug/slug.c"

enum { SLUG_TEXTURE_WIDTH = 4096, SLUG_LOG_TEXTURE_WIDTH = 12, SLUG_TEXTURE_ROWS = 64, SLUG_MAX_BANDS = 16, SLUG_MAX_GRADIENT_STOPS = 4 };
_Static_assert(SLUG_TEXTURE_WIDTH == 1 << SLUG_LOG_TEXTURE_WIDTH, "the Slug shaders wrap band data at 4096 texels");

typedef struct {
    f32 x1, y1, x2, y2, x3, y3;
} Slug_Curve;

typedef struct {
    calc_V4 em_bounds;
    calc_V4 band_location;
    calc_V4 band_transform;
    bool has_outline;
} Slug_Glyph;

typedef struct {
    calc_V4 em_bounds;
    calc_V4 placement;
    calc_V4 band_location;
    calc_V4 band_transform;
} Slug_Instance;

typedef struct {
    calc_V4 color;
    calc_V4 options;
    calc_V4 gradient;
    calc_V4 gradient_stop_offsets;
    calc_V4 gradient_stop_colors[SLUG_MAX_GRADIENT_STOPS];
    calc_V4 rounded_clip;
    calc_V4 clip_options;
} Slug_Arguments;

static struct {
    u16 *curve_texels;
    u32 curve_texel_count;
    u16 *band_texels;
    u32 band_texel_count;
    u32 generation;
} slug_atlas;

static u32 slug_curves_in_fullest_band(const Slug_Curve *curves, u32 curve_count, u32 band_count, f32 start, f32 band_size, bool bands_are_horizontal) {
    f32 overlap = 1.f / 1024.f;
    u32 fullest = 0;
    for (u32 band = 0; band < band_count; band += 1) {
        f32 low = start + band_size * (f32)band - overlap;
        f32 high = start + band_size * (f32)(band + 1) + overlap;
        u32 count = 0;
        for (u32 c = 0; c < curve_count; c += 1) {
            const Slug_Curve *curve = &curves[c];
            f32 a = bands_are_horizontal ? curve->y1 : curve->x1;
            f32 b = bands_are_horizontal ? curve->y2 : curve->x2;
            f32 d = bands_are_horizontal ? curve->y3 : curve->x3;
            bool is_line_along_band = !(a < b || a > b) && !(b < d || b > d);
            f32 curve_low = MIN(a, MIN(b, d));
            f32 curve_high = MAX(a, MAX(b, d));
            bool crosses_band = !is_line_along_band && curve_high >= low && curve_low <= high;
            count += crosses_band;
        }
        fullest = MAX(fullest, count);
    }
    return fullest;
}

static u32 slug_band_count(const Slug_Curve *curves, u32 curve_count, f32 start, f32 length, bool bands_are_horizontal) {
    u32 best_band_count = 1;
    u32 best_fullest = slug_curves_in_fullest_band(curves, curve_count, 1, start, length, bands_are_horizontal);
    for (u32 band_count = 2; band_count <= SLUG_MAX_BANDS; band_count += 1) {
        u32 fullest = slug_curves_in_fullest_band(curves, curve_count, band_count, start, length / (f32)band_count, bands_are_horizontal);
        if (fullest < best_fullest) {
            best_fullest = fullest;
            best_band_count = band_count;
        }
    }
    return best_band_count;
}

static void slug_draw(Platform *platform, const Slug_Instance *instances, u32 instance_count, const Slug_Arguments *arguments, Rectangle_Clip clip, calc_M4 transform) {
    enum { CURVE_TEXTURE_KEY_PART = 1, BAND_TEXTURE_KEY_PART = 2 };
    enum { SLUG_TEXTURE_KEY_TAG = 0x51u };
    u64 generation_key = ((u64)SLUG_TEXTURE_KEY_TAG << 56) | ((u64)slug_atlas.generation << 2);
    u32 curve_rows = slug_atlas.curve_texel_count / SLUG_TEXTURE_WIDTH + 1;
    u32 band_rows = slug_atlas.band_texel_count / SLUG_TEXTURE_WIDTH + 1;
    GPU_Texture curve_description = {
        .key = generation_key | CURVE_TEXTURE_KEY_PART,
        .width = SLUG_TEXTURE_WIDTH,
        .height = curve_rows,
        .format = GPU_Texture_Format_RGBA16F,
        .filter = GPU_Texture_Filter_NEAREST,
        .pixels = { .data = slug_atlas.curve_texels, .size = (u64)SLUG_TEXTURE_WIDTH * curve_rows * 8 },
    };
    GPU_Texture band_description = {
        .key = generation_key | BAND_TEXTURE_KEY_PART,
        .width = SLUG_TEXTURE_WIDTH,
        .height = band_rows,
        .format = GPU_Texture_Format_RG16UI,
        .filter = GPU_Texture_Filter_NEAREST,
        .pixels = { .data = slug_atlas.band_texels, .size = (u64)SLUG_TEXTURE_WIDTH * band_rows * 4 },
    };
    GPU_Texture_Id curve_texture = gpu_texture_id(platform, &curve_description);
    GPU_Texture_Id band_texture = gpu_texture_id(platform, &band_description);

    GPU_Shader shader_source = {
        .vertex_source = { .data = slug_vertex_shader_source, .count = sizeof slug_vertex_shader_source - 1 },
        .fragment_source = { .data = slug_fragment_shader_source, .count = sizeof slug_fragment_shader_source - 1 },
        .unsigned_integer_texture_slots = 1 << 1,
    };
    _Static_assert(GPU_MAX_VERTEX_ATTRIBUTES == 4, "the Slug vertex shader reads instance attributes from locations 4 to 7");
    static struct { GPU_Shader_Id id; u64 frame_id; } shader_cache;
    assert(platform->frame.id != 0);
    if (shader_cache.frame_id != platform->frame.id) {
        bool shader_ok = false;
        shader_cache.id = gpu_shader_id(platform, &shader_source, &shader_ok);
        ensure(shader_ok);
        shader_cache.frame_id = platform->frame.id;
    }
    GPU_Shader_Id shader = shader_cache.id;

    bool transform_is_zero = memcmp(&transform, &(calc_M4){0}, sizeof transform) == 0;
    calc_V4 bounds = {0};
    if (instance_count > 0) {
        f32 dilation_margin = 2.f;
        calc_V4 local_bounds = { .x = CALC_FLT_MAX, .y = CALC_FLT_MAX, .z = -CALC_FLT_MAX, .w = -CALC_FLT_MAX };
        for (u32 i = 0; i < instance_count; i += 1) {
            const Slug_Instance *instance = &instances[i];
            f32 pixels_per_em = instance->placement.z;
            local_bounds.x = MIN(local_bounds.x, instance->placement.x + instance->em_bounds.x * pixels_per_em);
            local_bounds.z = MAX(local_bounds.z, instance->placement.x + instance->em_bounds.z * pixels_per_em);
            local_bounds.y = MIN(local_bounds.y, instance->placement.y - instance->em_bounds.w * pixels_per_em);
            local_bounds.w = MAX(local_bounds.w, instance->placement.y - instance->em_bounds.y * pixels_per_em);
        }
        bounds = local_bounds;
        bool corners_are_in_front = true;
        if (!transform_is_zero) {
            calc_V2 local_corners[4] = {
                { .x = local_bounds.x, .y = local_bounds.y },
                { .x = local_bounds.z, .y = local_bounds.y },
                { .x = local_bounds.z, .y = local_bounds.w },
                { .x = local_bounds.x, .y = local_bounds.w },
            };
            bounds = (calc_V4){ .x = CALC_FLT_MAX, .y = CALC_FLT_MAX, .z = -CALC_FLT_MAX, .w = -CALC_FLT_MAX };
            for (int i = 0; i < 4; i += 1) {
                calc_V4 point = calc_m4_mul_v4_column_major(transform, (calc_V4){ .x = local_corners[i].x, .y = local_corners[i].y, .w = 1.f });
                corners_are_in_front = corners_are_in_front && point.w > 0;
                f32 inverse_w = point.w > 0 ? 1.f / point.w : 0;
                bounds = (calc_V4){ .x = MIN(bounds.x, point.x * inverse_w), .y = MIN(bounds.y, point.y * inverse_w), .z = MAX(bounds.z, point.x * inverse_w), .w = MAX(bounds.w, point.y * inverse_w) };
            }
        }
        bounds = (calc_V4){ .x = bounds.x - dilation_margin, .y = bounds.y - dilation_margin, .z = bounds.z + dilation_margin, .w = bounds.w + dilation_margin };
        if (!corners_are_in_front) bounds = (calc_V4){0};
    }

    Slug_Arguments clipped_arguments = *arguments;
    clipped_arguments.options.w = clip.rounded_radius;
    clipped_arguments.rounded_clip = clip.rounded_rectangle;
    clipped_arguments.clip_options.x = (f32)clip.rounded_square_corners;
    GPU_Draw draw = {
        .clip = clip.rectangle,
        .transform = transform,
        .shader = shader,
        .bounds = bounds,
        .textures = { curve_texture, band_texture },
        .arguments = gpu_arguments(clipped_arguments),
        .instances = { .data = instances, .size = instance_count * sizeof *instances },
        .instance_attributes = { GPU_Vertex_Format_F32X4, GPU_Vertex_Format_F32X4, GPU_Vertex_Format_F32X4, GPU_Vertex_Format_F32X4 },
        .instance_count = instance_count,
        .blend_mode = GPU_Blend_Mode_ALPHA,
        .target = platform->gpu_draw_target,
    };
    gpu_draw(platform, &draw);
}

static Slug_Glyph slug_glyph_build(Platform *platform, ttf_Outline outline, f32 em_per_unit) {
    if (slug_atlas.curve_texels == 0) {
        slug_atlas.curve_texels = arena_make(platform->persistent_arena, SLUG_TEXTURE_WIDTH * SLUG_TEXTURE_ROWS * 4, u16);
        slug_atlas.band_texels = arena_make(platform->persistent_arena, SLUG_TEXTURE_WIDTH * SLUG_TEXTURE_ROWS * 2, u16);
    }
    Slug_Glyph glyph = {0};
    Scratch scratch = scratch_begin(platform->frame_arena);
    const ttf_Vertex *vertices = outline.vertices;
    int vertex_count = outline.vertex_count;
    u32 curve_capacity = (u32)MAX(vertex_count, 1);
    Slug_Curve *curves = arena_make(scratch.arena, curve_capacity, Slug_Curve);
    u32 *curve_locations = arena_make(scratch.arena, curve_capacity, u32);
    u32 curve_count = 0;

    int contour_start = 0;
    while (contour_start < vertex_count) {
        int contour_end = contour_start + 1;
        while (contour_end < vertex_count && vertices[contour_end].kind != ttf_Vertex_Kind_MOVE) contour_end += 1;
        u32 contour_texel_count = (u32)(contour_end - contour_start);
        u32 room_in_row = SLUG_TEXTURE_WIDTH - slug_atlas.curve_texel_count % SLUG_TEXTURE_WIDTH;
        if (contour_texel_count > room_in_row) slug_atlas.curve_texel_count += room_in_row;
        assert(slug_atlas.curve_texel_count + contour_texel_count <= SLUG_TEXTURE_WIDTH * SLUG_TEXTURE_ROWS);

        f32 x = calc_f32_from_f16_bits(calc_f16_bits_from_f32(vertices[contour_start].x * em_per_unit));
        f32 y = calc_f32_from_f16_bits(calc_f16_bits_from_f32(vertices[contour_start].y * em_per_unit));
        for (int v = contour_start + 1; v < contour_end; v += 1) {
            const ttf_Vertex *vertex = &vertices[v];
            u16 end_x = calc_f16_bits_from_f32(vertex->x * em_per_unit);
            u16 end_y = calc_f16_bits_from_f32(vertex->y * em_per_unit);
            bool is_curve = vertex->kind == ttf_Vertex_Kind_QUADRATIC;
            u16 control_x = is_curve ? calc_f16_bits_from_f32(vertex->control_x * em_per_unit) : end_x;
            u16 control_y = is_curve ? calc_f16_bits_from_f32(vertex->control_y * em_per_unit) : end_y;
            u16 *texel = &slug_atlas.curve_texels[slug_atlas.curve_texel_count * 4];
            texel[0] = calc_f16_bits_from_f32(x);
            texel[1] = calc_f16_bits_from_f32(y);
            texel[2] = control_x;
            texel[3] = control_y;
            curves[curve_count] = (Slug_Curve){
                .x1 = x, .y1 = y,
                .x2 = calc_f32_from_f16_bits(control_x), .y2 = calc_f32_from_f16_bits(control_y),
                .x3 = calc_f32_from_f16_bits(end_x), .y3 = calc_f32_from_f16_bits(end_y),
            };
            curve_locations[curve_count] = slug_atlas.curve_texel_count;
            curve_count += 1;
            slug_atlas.curve_texel_count += 1;
            x = calc_f32_from_f16_bits(end_x);
            y = calc_f32_from_f16_bits(end_y);
        }
        u16 *last_texel = &slug_atlas.curve_texels[slug_atlas.curve_texel_count * 4];
        last_texel[0] = calc_f16_bits_from_f32(x);
        last_texel[1] = calc_f16_bits_from_f32(y);
        slug_atlas.curve_texel_count += 1;
        contour_start = contour_end;
    }

    glyph.has_outline = curve_count > 0;
    if (glyph.has_outline) {
        f32 min_x = curves[0].x1, min_y = curves[0].y1, max_x = curves[0].x1, max_y = curves[0].y1;
        for (u32 c = 0; c < curve_count; c += 1) {
            const Slug_Curve *curve = &curves[c];
            min_x = MIN(min_x, MIN(curve->x1, MIN(curve->x2, curve->x3)));
            max_x = MAX(max_x, MAX(curve->x1, MAX(curve->x2, curve->x3)));
            min_y = MIN(min_y, MIN(curve->y1, MIN(curve->y2, curve->y3)));
            max_y = MAX(max_y, MAX(curve->y1, MAX(curve->y2, curve->y3)));
        }
        f32 width = MAX(max_x - min_x, 1.f / 65536.f);
        f32 height = MAX(max_y - min_y, 1.f / 65536.f);
        u32 horizontal_band_count = slug_band_count(curves, curve_count, min_y, height, true);
        u32 vertical_band_count = slug_band_count(curves, curve_count, min_x, width, false);

        u32 header_count = horizontal_band_count + vertical_band_count;
        u32 room_in_row = SLUG_TEXTURE_WIDTH - slug_atlas.band_texel_count % SLUG_TEXTURE_WIDTH;
        if (header_count > room_in_row) slug_atlas.band_texel_count += room_in_row;
        u32 glyph_texel = slug_atlas.band_texel_count;
        u32 write = glyph_texel + header_count;

        typedef struct { u32 location; f32 sort_key; } Band_Entry;
        Band_Entry *entries = arena_make(scratch.arena, curve_count, Band_Entry);
        f32 overlap = 1.f / 1024.f;
        for (u32 direction = 0; direction < 2; direction += 1) {
            bool bands_are_horizontal = direction == 0;
            u32 band_count = bands_are_horizontal ? horizontal_band_count : vertical_band_count;
            f32 start = bands_are_horizontal ? min_y : min_x;
            f32 band_size = (bands_are_horizontal ? height : width) / (f32)band_count;
            for (u32 band = 0; band < band_count; band += 1) {
                f32 low = start + band_size * (f32)band - overlap;
                f32 high = start + band_size * (f32)(band + 1) + overlap;
                u32 entry_count = 0;
                for (u32 c = 0; c < curve_count; c += 1) {
                    const Slug_Curve *curve = &curves[c];
                    f32 a = bands_are_horizontal ? curve->y1 : curve->x1;
                    f32 b = bands_are_horizontal ? curve->y2 : curve->x2;
                    f32 d = bands_are_horizontal ? curve->y3 : curve->x3;
                    bool is_line_along_band = !(a < b || a > b) && !(b < d || b > d);
                    f32 curve_low = MIN(a, MIN(b, d));
                    f32 curve_high = MAX(a, MAX(b, d));
                    bool crosses_band = !is_line_along_band && curve_high >= low && curve_low <= high;
                    if (crosses_band) {
                        f32 sort_key = bands_are_horizontal ? MAX(curve->x1, MAX(curve->x2, curve->x3)) : MAX(curve->y1, MAX(curve->y2, curve->y3));
                        u32 insert_at = entry_count;
                        while (insert_at > 0 && entries[insert_at - 1].sort_key < sort_key) {
                            entries[insert_at] = entries[insert_at - 1];
                            insert_at -= 1;
                        }
                        entries[insert_at] = (Band_Entry){ .location = curve_locations[c], .sort_key = sort_key };
                        entry_count += 1;
                    }
                }
                assert(entry_count <= SLUG_TEXTURE_WIDTH);
                u32 room_in_row_for_list = SLUG_TEXTURE_WIDTH - write % SLUG_TEXTURE_WIDTH;
                if (entry_count > room_in_row_for_list) write += room_in_row_for_list;
                u32 header = glyph_texel + (bands_are_horizontal ? band : horizontal_band_count + band);
                assert(write - glyph_texel <= 0xffff);
                slug_atlas.band_texels[header * 2 + 0] = (u16)entry_count;
                slug_atlas.band_texels[header * 2 + 1] = (u16)(write - glyph_texel);
                assert(write + entry_count <= SLUG_TEXTURE_WIDTH * SLUG_TEXTURE_ROWS);
                for (u32 e = 0; e < entry_count; e += 1) {
                    slug_atlas.band_texels[write * 2 + 0] = (u16)(entries[e].location % SLUG_TEXTURE_WIDTH);
                    slug_atlas.band_texels[write * 2 + 1] = (u16)(entries[e].location / SLUG_TEXTURE_WIDTH);
                    write += 1;
                }
            }
        }
        slug_atlas.band_texel_count = write;

        f32 horizontal_band_scale = (f32)horizontal_band_count / height;
        f32 vertical_band_scale = (f32)vertical_band_count / width;
        glyph.em_bounds = (calc_V4){ .x = min_x, .y = min_y, .z = max_x, .w = max_y };
        glyph.band_location = (calc_V4){
            .x = (f32)(glyph_texel % SLUG_TEXTURE_WIDTH),
            .y = (f32)(glyph_texel / SLUG_TEXTURE_WIDTH),
            .z = (f32)(vertical_band_count - 1),
            .w = (f32)(horizontal_band_count - 1),
        };
        glyph.band_transform = (calc_V4){ .x = vertical_band_scale, .y = horizontal_band_scale, .z = -min_x * vertical_band_scale, .w = -min_y * horizontal_band_scale };
        slug_atlas.generation += 1;
    }
    scratch_end(scratch);
    return glyph;
}

enum {
    BASE_MAX_ICONS = 64,
    BASE_ICON_MAX_OUTLINE_GLYPHS = 16,
    BASE_ICON_MAX_QUADRATICS_PER_CUBIC = 64,
    BASE_ICON_OUTLINE_CIRCLE_SEGMENTS = 8,
    BASE_ICON_OUTLINE_SEGMENTS_PER_QUADRATIC = 8,
};
static struct {
    String names[BASE_MAX_ICONS];
    svg_Image images[BASE_MAX_ICONS];
    Slug_Glyph *shape_glyphs[BASE_MAX_ICONS];
    u32 count;
    struct { Icon_Id icon; u32 width_key; Slug_Glyph glyph; } outline_glyphs[BASE_ICON_MAX_OUTLINE_GLYPHS];
    u32 outline_glyph_count;
} base_icons;

static ttf_Outline base_icon_shape_outline(Arena *arena, const svg_Image *image, const svg_Shape *shape, f32 em_per_unit) {
    f32 tolerance = 1.f / 4096.f;
    f32 cubic_error_per_third_difference = 0.0481125224f;
    u32 capacity = 0;
    for (u32 c = 0; c < shape->contour_count; c += 1) capacity += 2 + image->contours[shape->first_contour + c].point_count / 3 * BASE_ICON_MAX_QUADRATICS_PER_CUBIC;
    ttf_Outline outline = { .vertices = arena_make(arena, MAX(capacity, 1), ttf_Vertex) };
    for (u32 c = 0; c < shape->contour_count; c += 1) {
        const svg_Contour *contour = &image->contours[shape->first_contour + c];
        const svg_Point *points = image->points + contour->first_point;
        calc_V2 start = { .x = points[0].x * em_per_unit, .y = -points[0].y * em_per_unit };
        outline.vertices[outline.vertex_count] = (ttf_Vertex){ .kind = ttf_Vertex_Kind_MOVE, .x = start.x, .y = start.y };
        outline.vertex_count += 1;
        calc_V2 end = start;
        for (u32 k = 1; k + 2 < contour->point_count; k += 3) {
            calc_V2 p0 = end;
            calc_V2 p1 = { .x = points[k].x * em_per_unit, .y = -points[k].y * em_per_unit };
            calc_V2 p2 = { .x = points[k + 1].x * em_per_unit, .y = -points[k + 1].y * em_per_unit };
            calc_V2 p3 = { .x = points[k + 2].x * em_per_unit, .y = -points[k + 2].y * em_per_unit };
            calc_V2 third_difference = calc_v2_add(calc_v2_sub(p3, p0), calc_v2_scale(calc_v2_sub(p1, p2), 3.f));
            f32 error_for_one_piece = cubic_error_per_third_difference * calc_v2_len(third_difference) / tolerance;
            u32 piece_count = 1;
            while (piece_count < BASE_ICON_MAX_QUADRATICS_PER_CUBIC && (f32)(piece_count * piece_count * piece_count) < error_for_one_piece) piece_count += 1;
            for (u32 piece = 0; piece < piece_count; piece += 1) {
                f32 t0 = (f32)piece / (f32)piece_count;
                f32 t1 = (f32)(piece + 1) / (f32)piece_count;
                f32 h = t1 - t0;
                f32 s1 = 1.f - t1;
                bool is_last_piece = piece + 1 == piece_count;
                calc_V2 q0 = end;
                calc_V2 q3 = p3;
                if (!is_last_piece) {
                    q3 = calc_v2_add(calc_v2_add(calc_v2_scale(p0, s1 * s1 * s1), calc_v2_scale(p1, 3.f * s1 * s1 * t1)), calc_v2_add(calc_v2_scale(p2, 3.f * s1 * t1 * t1), calc_v2_scale(p3, t1 * t1 * t1)));
                }
                f32 s0 = 1.f - t0;
                calc_V2 derivative_0 = calc_v2_add(calc_v2_add(calc_v2_scale(calc_v2_sub(p1, p0), 3.f * s0 * s0), calc_v2_scale(calc_v2_sub(p2, p1), 6.f * s0 * t0)), calc_v2_scale(calc_v2_sub(p3, p2), 3.f * t0 * t0));
                calc_V2 derivative_1 = calc_v2_add(calc_v2_add(calc_v2_scale(calc_v2_sub(p1, p0), 3.f * s1 * s1), calc_v2_scale(calc_v2_sub(p2, p1), 6.f * s1 * t1)), calc_v2_scale(calc_v2_sub(p3, p2), 3.f * t1 * t1));
                calc_V2 q1 = calc_v2_add(q0, calc_v2_scale(derivative_0, h / 3.f));
                calc_V2 q2 = calc_v2_sub(q3, calc_v2_scale(derivative_1, h / 3.f));
                calc_V2 control = calc_v2_scale(calc_v2_sub(calc_v2_scale(calc_v2_add(q1, q2), 3.f), calc_v2_add(q0, q3)), 0.25f);
                outline.vertices[outline.vertex_count] = (ttf_Vertex){ .kind = ttf_Vertex_Kind_QUADRATIC, .x = q3.x, .y = q3.y, .control_x = control.x, .control_y = control.y };
                outline.vertex_count += 1;
                end = q3;
            }
        }
        bool is_open = calc_v2_len(calc_v2_sub(end, start)) > 1e-6f;
        if (is_open) {
            outline.vertices[outline.vertex_count] = (ttf_Vertex){
                .kind = ttf_Vertex_Kind_LINE,
                .x = start.x,
                .y = start.y,
                .control_x = start.x,
                .control_y = start.y,
            };
            outline.vertex_count += 1;
        }
    }
    return outline;
}

static void base_gpu_draw_icon(Platform *platform, Icon_Id icon, f32 turns, calc_V4 rectangle, u32 current_color, Rectangle_Clip clip, f32 outline_width) {
    assert(0 < icon && icon <= base_icons.count);
    u32 icon_index = icon - 1;
    const svg_Image *image = &base_icons.images[icon_index];
    f32 box_width = rectangle.z - rectangle.x;
    f32 box_height = rectangle.w - rectangle.y;
    f32 em_per_unit = 1.f / MAX(image->width, image->height);

    if (box_width > 0 && box_height > 0) {
        if (base_icons.shape_glyphs[icon_index] == 0) {
            Slug_Glyph *glyphs = arena_make(platform->persistent_arena, MAX(image->shape_count, 1), Slug_Glyph);
            for (u32 shape_index = 0; shape_index < image->shape_count; shape_index += 1) {
                const svg_Shape *shape = &image->shapes[shape_index];
                if (shape->fill.kind != svg_Paint_Kind_NONE) {
                    Scratch scratch = scratch_begin(platform->frame_arena);
                    ttf_Outline outline = base_icon_shape_outline(scratch.arena, image, shape, em_per_unit);
                    glyphs[shape_index] = slug_glyph_build(platform, outline, 1.f);
                    scratch_end(scratch);
                }
            }
            base_icons.shape_glyphs[icon_index] = glyphs;
        }

        f32 radians = turns * 2.f * CALC_PI_F32;
        bool is_quarter_turned = fabsf(sinf(radians)) > 0.5f;
        f32 unrotated_width = is_quarter_turned ? box_height : box_width;
        f32 unrotated_height = is_quarter_turned ? box_width : box_height;
        calc_V2 scale = { .x = unrotated_width / (image->width * em_per_unit), .y = unrotated_height / (image->height * em_per_unit) };
        calc_V2 center = { .x = 0.5f * (rectangle.x + rectangle.z), .y = 0.5f * (rectangle.y + rectangle.w) };
        calc_V2 em_center = { .x = 0.5f * image->width * em_per_unit, .y = 0.5f * image->height * em_per_unit };
        calc_M4 transform = calc_m4_from_m3_affine_column_major(calc_m3_model_column_major(scale, radians, em_center, calc_v2_sub(center, em_center)));

        if (outline_width > 0) {
            f32 image_units_per_pixel = 0.5f * (image->width / box_width + image->height / box_height);
            f32 width = outline_width * image_units_per_pixel * em_per_unit;
            u32 width_key = (u32)roundf(width * 65536.f);
            u32 found = BASE_ICON_MAX_OUTLINE_GLYPHS;
            for (u32 i = 0; i < base_icons.outline_glyph_count; i += 1) {
                bool matches = base_icons.outline_glyphs[i].icon == icon && base_icons.outline_glyphs[i].width_key == width_key;
                if (matches) found = i;
            }
            if (found == BASE_ICON_MAX_OUTLINE_GLYPHS) {
                ensure(base_icons.outline_glyph_count < BASE_ICON_MAX_OUTLINE_GLYPHS);
                Scratch scratch = scratch_begin(platform->frame_arena);
                u32 shape_outline_count = image->shape_count;
                ttf_Outline *shape_outlines = arena_make(scratch.arena, MAX(shape_outline_count, 1), ttf_Outline);
                u32 polygon_capacity = 0;
                u32 vertex_capacity = 0;
                for (u32 shape_index = 0; shape_index < image->shape_count; shape_index += 1) {
                    const svg_Shape *shape = &image->shapes[shape_index];
                    if (shape->fill.kind != svg_Paint_Kind_NONE) shape_outlines[shape_index] = base_icon_shape_outline(scratch.arena, image, shape, em_per_unit);
                    polygon_capacity += (u32)shape_outlines[shape_index].vertex_count * BASE_ICON_OUTLINE_SEGMENTS_PER_QUADRATIC;
                    vertex_capacity += (u32)shape_outlines[shape_index].vertex_count;
                }
                calc_V2 *polygon = arena_make(scratch.arena, MAX(polygon_capacity, 1), calc_V2);
                vertex_capacity += polygon_capacity * (5 + 1 + BASE_ICON_OUTLINE_CIRCLE_SEGMENTS);
                ttf_Outline grown = { .vertices = arena_make(scratch.arena, MAX(vertex_capacity, 1), ttf_Vertex) };

                f32 largest_area = 0;
                f32 outer_sign = 1.f;
                for (u32 pass = 0; pass < 2; pass += 1) {
                    bool is_growing_pass = pass == 1;
                    for (u32 shape_index = 0; shape_index < image->shape_count; shape_index += 1) {
                        ttf_Outline shape_outline = shape_outlines[shape_index];
                        int contour_start = 0;
                        while (contour_start < shape_outline.vertex_count) {
                            int contour_end = contour_start + 1;
                            while (contour_end < shape_outline.vertex_count && shape_outline.vertices[contour_end].kind != ttf_Vertex_Kind_MOVE) contour_end += 1;

                            u32 polygon_count = 0;
                            calc_V2 previous = { .x = shape_outline.vertices[contour_start].x, .y = shape_outline.vertices[contour_start].y };
                            for (int v = contour_start + 1; v < contour_end; v += 1) {
                                const ttf_Vertex *vertex = &shape_outline.vertices[v];
                                bool is_quadratic = vertex->kind == ttf_Vertex_Kind_QUADRATIC;
                                u32 segment_count = is_quadratic ? BASE_ICON_OUTLINE_SEGMENTS_PER_QUADRATIC : 1;
                                for (u32 segment = 1; segment <= segment_count; segment += 1) {
                                    f32 t = (f32)segment / (f32)segment_count;
                                    f32 u = 1.f - t;
                                    polygon[polygon_count] = (calc_V2){
                                        .x = u * u * previous.x + 2.f * u * t * vertex->control_x + t * t * vertex->x,
                                        .y = u * u * previous.y + 2.f * u * t * vertex->control_y + t * t * vertex->y,
                                    };
                                    polygon_count += 1;
                                }
                                previous = (calc_V2){ .x = vertex->x, .y = vertex->y };
                            }

                            f32 area = 0;
                            for (u32 i = 0; i < polygon_count; i += 1) {
                                calc_V2 a = polygon[i];
                                calc_V2 b = polygon[(i + 1) % polygon_count];
                                area += a.x * b.y - b.x * a.y;
                            }
                            if (!is_growing_pass && fabsf(area) > largest_area) {
                                largest_area = fabsf(area);
                                outer_sign = area < 0 ? -1.f : 1.f;
                            }

                            bool is_outer = area * outer_sign > 0;
                            if (is_growing_pass && is_outer) {
                                for (int v = contour_start; v < contour_end; v += 1) {
                                    grown.vertices[grown.vertex_count] = shape_outline.vertices[v];
                                    grown.vertex_count += 1;
                                }
                                for (u32 i = 0; i < polygon_count; i += 1) {
                                    calc_V2 a = polygon[i];
                                    calc_V2 b = polygon[(i + 1) % polygon_count];
                                    f32 length = calc_v2_len(calc_v2_sub(b, a));
                                    if (length > 1e-6f) {
                                        calc_V2 normal = { .x = -(b.y - a.y) * width / length, .y = (b.x - a.x) * width / length };
                                        calc_V2 corners[4] = { calc_v2_sub(a, normal), calc_v2_sub(b, normal), calc_v2_add(b, normal), calc_v2_add(a, normal) };
                                        f32 corner_area = 0;
                                        for (u32 k = 0; k < 4; k += 1) corner_area += corners[k].x * corners[(k + 1) % 4].y - corners[(k + 1) % 4].x * corners[k].y;
                                        bool should_reverse = corner_area * outer_sign < 0;
                                        for (u32 k = 0; k <= 4; k += 1) {
                                            calc_V2 corner = corners[should_reverse ? (4 - k) % 4 : k % 4];
                                            ttf_Vertex_Kind kind = k == 0 ? ttf_Vertex_Kind_MOVE : ttf_Vertex_Kind_LINE;
                                            grown.vertices[grown.vertex_count] = (ttf_Vertex){ .kind = kind, .x = corner.x, .y = corner.y, .control_x = corner.x, .control_y = corner.y };
                                            grown.vertex_count += 1;
                                        }
                                    }

                                    f32 segment_angle = outer_sign * 2.f * CALC_PI_F32 / (f32)BASE_ICON_OUTLINE_CIRCLE_SEGMENTS;
                                    f32 control_distance = width / cosf(0.5f * segment_angle);
                                    grown.vertices[grown.vertex_count] = (ttf_Vertex){ .kind = ttf_Vertex_Kind_MOVE, .x = a.x + width, .y = a.y };
                                    grown.vertex_count += 1;
                                    for (u32 k = 1; k <= BASE_ICON_OUTLINE_CIRCLE_SEGMENTS; k += 1) {
                                        f32 angle = segment_angle * (f32)k;
                                        f32 middle_angle = angle - 0.5f * segment_angle;
                                        bool is_closing = k == BASE_ICON_OUTLINE_CIRCLE_SEGMENTS;
                                        grown.vertices[grown.vertex_count] = (ttf_Vertex){
                                            .kind = ttf_Vertex_Kind_QUADRATIC,
                                            .x = is_closing ? a.x + width : a.x + width * cosf(angle),
                                            .y = is_closing ? a.y : a.y + width * sinf(angle),
                                            .control_x = a.x + control_distance * cosf(middle_angle),
                                            .control_y = a.y + control_distance * sinf(middle_angle),
                                        };
                                        grown.vertex_count += 1;
                                    }
                                }
                            }
                            contour_start = contour_end;
                        }
                    }
                }
                assert((u32)grown.vertex_count <= vertex_capacity);

                base_icons.outline_glyphs[base_icons.outline_glyph_count].icon = icon;
                base_icons.outline_glyphs[base_icons.outline_glyph_count].width_key = width_key;
                base_icons.outline_glyphs[base_icons.outline_glyph_count].glyph = slug_glyph_build(platform, grown, 1.f);
                found = base_icons.outline_glyph_count;
                base_icons.outline_glyph_count += 1;
                scratch_end(scratch);
            }

            const Slug_Glyph *glyph = &base_icons.outline_glyphs[found].glyph;
            if (glyph->has_outline) {
                Slug_Instance instance = { .em_bounds = glyph->em_bounds, .placement = { .z = 1.f }, .band_location = glyph->band_location, .band_transform = glyph->band_transform };
                Slug_Arguments arguments = {0};
                colour_float_from_packed(current_color, &arguments.color.x);
                slug_draw(platform, &instance, 1, &arguments, clip, transform);
            }
        } else {
            for (u32 shape_index = 0; shape_index < image->shape_count; shape_index += 1) {
                const svg_Shape *shape = &image->shapes[shape_index];
                const Slug_Glyph *glyph = &base_icons.shape_glyphs[icon_index][shape_index];
                bool is_visible = shape->fill.kind != svg_Paint_Kind_NONE && glyph->has_outline;
                if (is_visible) {
                    Slug_Arguments arguments = {0};
                    calc_V4 color = {0};
                    colour_float_from_packed(shape->fill.kind == svg_Paint_Kind_CURRENT_COLOR ? current_color : shape->fill.color, &color.x);
                    if (shape->fill.kind == svg_Paint_Kind_GRADIENT) {
                        const svg_Gradient *gradient = &image->gradients[shape->fill.gradient];
                        ensure(gradient->stop_count <= SLUG_MAX_GRADIENT_STOPS);
                        const f32 *m = gradient->gradient_from_image;
                        arguments.gradient = (calc_V4){ .x = m[0] / em_per_unit, .y = -m[2] / em_per_unit, .z = m[4], .w = (f32)gradient->stop_count };
                        for (u32 stop = 0; stop < gradient->stop_count; stop += 1) {
                            const svg_Gradient_Stop *gradient_stop = &image->stops[gradient->first_stop + stop];
                            (&arguments.gradient_stop_offsets.x)[stop] = gradient_stop->offset;
                            calc_V4 stop_color = {0};
                            colour_float_from_packed(gradient_stop->color, &stop_color.x);
                            stop_color.w *= shape->fill_opacity;
                            arguments.gradient_stop_colors[stop] = stop_color;
                        }
                    }
                    color.w *= shape->fill_opacity;
                    arguments.color = color;
                    Slug_Instance instance = { .em_bounds = glyph->em_bounds, .placement = { .z = 1.f }, .band_location = glyph->band_location, .band_transform = glyph->band_transform };
                    slug_draw(platform, &instance, 1, &arguments, clip, transform);
                }
            }
        }
    }
}

// TODO(felix): Once the metaprogram supports comptime execution, parse and embed the icons at compile-time.
static Icon_Id base_icon_from_embedded_file(Platform *platform, String name) {
    Icon_Id icon = 0;
    for (u32 i = 0; i < base_icons.count; i += 1) {
        if (string_equals(base_icons.names[i], name)) icon = i + 1;
    }

    if (icon == 0) {
        String file = base_embedded_files_get(name);
        ensure(file.count > 0);
        ensure(base_icons.count < BASE_MAX_ICONS);

        enum { SHAPE_CAPACITY = 1024, CONTOUR_CAPACITY = 4096, POINT_CAPACITY = 1 << 16, GRADIENT_CAPACITY = 256, STOP_CAPACITY = 1024 };
        Scratch scratch = scratch_begin(platform->frame_arena);
        svg_Memory memory = {
            .shapes = arena_make(scratch.arena, SHAPE_CAPACITY, svg_Shape),
            .shape_capacity = SHAPE_CAPACITY,
            .contours = arena_make(scratch.arena, CONTOUR_CAPACITY, svg_Contour),
            .contour_capacity = CONTOUR_CAPACITY,
            .points = arena_make(scratch.arena, POINT_CAPACITY, svg_Point),
            .point_capacity = POINT_CAPACITY,
            .gradients = arena_make(scratch.arena, GRADIENT_CAPACITY, svg_Gradient),
            .gradient_capacity = GRADIENT_CAPACITY,
            .stops = arena_make(scratch.arena, STOP_CAPACITY, svg_Gradient_Stop),
            .stop_capacity = STOP_CAPACITY,
        };
        svg_Image parsed = svg_parse(file.data, file.count, memory);
        ensure(parsed.error == svg_Error_OK);

        Arena *arena = platform->persistent_arena;
        svg_Image image = parsed;
        image.shapes = arena_make(arena, MAX(parsed.shape_count, 1), svg_Shape);
        image.contours = arena_make(arena, MAX(parsed.contour_count, 1), svg_Contour);
        image.points = arena_make(arena, MAX(parsed.point_count, 1), svg_Point);
        image.gradients = arena_make(arena, MAX(parsed.gradient_count, 1), svg_Gradient);
        image.stops = arena_make(arena, MAX(parsed.stop_count, 1), svg_Gradient_Stop);
        memcpy(image.shapes, parsed.shapes, parsed.shape_count * sizeof *parsed.shapes);
        memcpy(image.contours, parsed.contours, parsed.contour_count * sizeof *parsed.contours);
        memcpy(image.points, parsed.points, parsed.point_count * sizeof *parsed.points);
        memcpy(image.gradients, parsed.gradients, parsed.gradient_count * sizeof *parsed.gradients);
        memcpy(image.stops, parsed.stops, parsed.stop_count * sizeof *parsed.stops);
        scratch_end(scratch);

        base_icons.names[base_icons.count] = name;
        base_icons.images[base_icons.count] = image;
        base_icons.count += 1;
        icon = base_icons.count;
    }
    return icon;
}

enum { TEXT_STEM_DARKENING_DIRECTION = 1 };
enum {
    TEXT_GLYPH_CAPACITY = 1 << 13,
    TEXT_LOG_GLYPH_CAPACITY = 13,
    TEXT_MAX_AXES = 3,
    TEXT_DEFAULT_WEIGHT = 400,
    TEXT_MAX_FONTS = 4,
};

static Text_Measurement base_gpu_draw_or_measure_text(Platform *platform, String font_file, String text, calc_V2 position, f32 font_size, f32 font_weight, f32 optical_size, Text_Flags flags, f32 wrap_width, u32 color, Rectangle_Clip clip) {
    bool should_draw = color != 0;
    assert(font_size > 0);

    typedef struct {
        u64 key;
        bool is_built;
        Slug_Glyph slug;
    } Text_Glyph;

    typedef struct {
        const char *file_data;
        int ascent;
        int descent;
        int line_gap;
        f32 units_per_em;
        f32 cap_height_in_units;
        kbts_shape_context *shape_context;
        kbts_font *shape_font;
        u32 shape_font_handle;
        ttf_Font outlines;
        int axis_count;
        int weight_axis;
        int optical_size_axis;
        f32 axis_defaults[TEXT_MAX_AXES];
        i16 shaped_coordinates[TEXT_MAX_AXES];
        Text_Glyph *glyphs;
        u32 glyph_count;
    } Font;
    static Font fonts[TEXT_MAX_FONTS];
    static u32 font_count;

    assert(font_file.count > 0);
    u32 font_index = 0;
    while (font_index < font_count && fonts[font_index].file_data != font_file.data) font_index += 1;
    bool is_new_font = font_index == font_count;
    if (is_new_font) {
        ensure(font_count < TEXT_MAX_FONTS);
        font_count += 1;
    }
    Font *font = &fonts[font_index];
    if (is_new_font) {
        font->file_data = font_file.data;
        const unsigned char *ttf_bytes = (const unsigned char *)font_file.data;

        enum { SHAPE_CONTEXT_MEMORY_SIZE = 8 << 20 };
        void *shape_context_memory = arena_make(platform->persistent_arena, SHAPE_CONTEXT_MEMORY_SIZE, u8);
        font->shape_context = kbts_PlaceShapeContextFixedMemory(shape_context_memory, SHAPE_CONTEXT_MEMORY_SIZE);
        // TODO(felix): Fall back to other fonts for CJK, symbols, colour emoji, etc. kbts already shapes with a stack of fallback fonts. We need to choose and embed (or find) the fonts, and render COLR glyphs.
        font->shape_font = kbts_ShapePushFontFromMemory2(font->shape_context, (void *)font_file.data, (int)font_file.count, 0, 0, 0, &font->shape_font_handle);
        ensure(font->shape_font != 0);

        kbts_font_info2_2 metrics = { .Base.Size = sizeof metrics };
        kbts_GetFontInfo2(font->shape_font, &metrics.Base);
        font->units_per_em = (f32)metrics.UnitsPerEm;
        font->cap_height_in_units = (f32)metrics.CapitalHeight;
        font->ascent = metrics.Ascent;
        font->descent = metrics.Descent;
        font->line_gap = metrics.LineGap;
        ensure(font->units_per_em > 0);

        bool outlines_ok = false;
        font->outlines = ttf_font(ttf_bytes, &outlines_ok);
        ensure(outlines_ok);

        int instance_count = 0;
        kbts_GetVariationInfo(font->shape_font, &font->axis_count, &instance_count);
        ensure(font->axis_count <= TEXT_MAX_AXES);
        ensure(font->outlines.axis_count == 0 || font->outlines.axis_count == font->axis_count);
        font->weight_axis = -1;
        font->optical_size_axis = -1;
        for (int axis = 0; axis < font->axis_count; axis += 1) {
            kbts_variation_axis_info axis_info = {0};
            kbts_GetVariationAxisInfo(font->shape_font, axis, &axis_info);
            font->axis_defaults[axis] = axis_info.DefaultValue;
            if (axis_info.Tag == KBTS_FOURCC('w', 'g', 'h', 't')) font->weight_axis = axis;
            if (axis_info.Tag == KBTS_FOURCC('o', 'p', 's', 'z')) font->optical_size_axis = axis;
        }

        font->glyphs = arena_make(platform->persistent_arena, TEXT_GLYPH_CAPACITY, Text_Glyph);
    }

    f32 requested_scale = font_size / font->units_per_em;
    bool can_snap_cap_height = font->cap_height_in_units > 0;
    f32 cap_height_in_pixels = can_snap_cap_height ? MAX(roundf(font->cap_height_in_units * requested_scale), 1.f) : 0;
    f32 scale = can_snap_cap_height ? cap_height_in_pixels / font->cap_height_in_units : requested_scale;
    f32 pixels_per_em = scale * font->units_per_em;
    f32 ascent = (f32)font->ascent * scale;
    f32 line_height = (f32)(font->ascent - font->descent) * scale;
    f32 line_advance = (f32)(font->ascent - font->descent + font->line_gap) * scale;
    bool should_wrap = wrap_width > 0;

    f32 axis_values[TEXT_MAX_AXES] = {0};
    memcpy(axis_values, font->axis_defaults, sizeof axis_values);
    if (font->weight_axis >= 0) axis_values[font->weight_axis] = font_weight > 0 ? font_weight : (f32)TEXT_DEFAULT_WEIGHT;
    if (font->optical_size_axis >= 0) axis_values[font->optical_size_axis] = optical_size;
    i16 coordinates[TEXT_MAX_AXES] = {0};
    if (font->axis_count > 0) kbts_NormalizeVariationVector(font->shape_font, axis_values, coordinates);
    u64 variation_key = 0;
    for (int axis = 0; axis < TEXT_MAX_AXES; axis += 1) variation_key |= (u64)(u16)coordinates[axis] << (16 * (axis + 1));

    typedef struct {
        u16 id;
        int codepoint;
        kbts_break_flags break_flags;
        i32 advance;
        i32 offset_x;
        i32 offset_y;
    } Shaped_Glyph;

    enum { SHAPE_CACHE_SET_COUNT = 4096, SHAPE_CACHE_WAY_COUNT = 2, SHAPE_CACHE_SIZE_CLASS_COUNT = 32, SHAPE_CACHE_SMALLEST_SIZE_CLASS = 6 };
    typedef struct {
        u64 hash;
        u64 variation_key;
        u32 font_index;
        Text_Flags shaping_flags;
        u32 text_size;
        u32 glyph_count;
        u32 buffer;
        u8 size_class;
    } Shape_Cache_Entry;
    static struct {
        Shape_Cache_Entry entries[SHAPE_CACHE_SET_COUNT][SHAPE_CACHE_WAY_COUNT];
        u8 most_recent_way[SHAPE_CACHE_SET_COUNT];
        u32 free_buffers[SHAPE_CACHE_SIZE_CLASS_COUNT];
    } shape_cache;

    u8 *buffer_base = platform->persistent_arena->memory;
    Text_Flags shaping_flags = (Text_Flags)(flags & TEXT_FLAGS_AFFECTING_SHAPING);
    u64 hash = ds_hash_fnv1a_64_update(DS_HASH_FNV1A_64_OFFSET_BASIS, &font_index, sizeof font_index);
    hash = ds_hash_fnv1a_64_update(hash, &variation_key, sizeof variation_key);
    hash = ds_hash_fnv1a_64_update(hash, &shaping_flags, sizeof shaping_flags);
    hash = ds_hash_fnv1a_64_update(hash, text.data, text.count);
    u32 set = (u32)(hash & (SHAPE_CACHE_SET_COUNT - 1));
    Shape_Cache_Entry *ways = shape_cache.entries[set];
    u32 hit_way = SHAPE_CACHE_WAY_COUNT;
    for (u32 way = 0; way < SHAPE_CACHE_WAY_COUNT; way += 1) {
        const Shape_Cache_Entry *candidate = &ways[way];
        bool matches = candidate->buffer != 0 && candidate->hash == hash && candidate->font_index == font_index;
        matches = matches && candidate->variation_key == variation_key && candidate->shaping_flags == shaping_flags && candidate->text_size == text.count;
        matches = matches && memcmp(buffer_base + candidate->buffer + candidate->glyph_count * sizeof(Shaped_Glyph), text.data, text.count) == 0;
        if (matches) hit_way = way;
    }
    bool is_hit = hit_way < SHAPE_CACHE_WAY_COUNT;
    u32 entry_way = is_hit ? hit_way : 1 - shape_cache.most_recent_way[set];
    shape_cache.most_recent_way[set] = (u8)entry_way;
    Shape_Cache_Entry *entry = &ways[entry_way];

    if (!is_hit) {
        bool coordinates_changed = memcmp(coordinates, font->shaped_coordinates, sizeof coordinates) != 0;
        if (coordinates_changed) {
            kbts_ShapeSetFontVariationVector(font->shape_context, font->shape_font_handle, axis_values);
            memcpy(font->shaped_coordinates, coordinates, sizeof coordinates);
        }

        enum { SHAPED_GLYPHS_PER_BYTE = 2, SHAPED_GLYPHS_EXTRA = 16 };
        u64 shaped_capacity = text.count * SHAPED_GLYPHS_PER_BYTE + SHAPED_GLYPHS_EXTRA;
        Shaped_Glyph *shaped = arena_make(platform->frame_arena, size_t_from_u64(shaped_capacity), Shaped_Glyph);
        u32 shaped_count = 0;
        kbts_shape_context *context = font->shape_context;
        bool has_tabular_figures = !!(shaping_flags & Text_Flag_TABULAR_FIGURES);
        kbts_ShapeBegin(context, KBTS_DIRECTION_DONT_KNOW, KBTS_LANGUAGE_DONT_KNOW);
        if (has_tabular_figures) kbts_ShapePushFeature(context, KBTS_FEATURE_TAG_tnum, 1);
        kbts_ShapeUtf8(context, text.data, (int)text.count, KBTS_USER_ID_GENERATION_MODE_SOURCE_INDEX);
        if (has_tabular_figures) kbts_ShapePopFeature(context, KBTS_FEATURE_TAG_tnum);
        kbts_ShapeEnd(context);
        ensure(kbts_ShapeError(context) == KBTS_SHAPE_ERROR_NONE);
        kbts_run run = {0};
        while (kbts_ShapeRun(context, &run)) {
            kbts_glyph *glyph = 0;
            while (kbts_GlyphIteratorNext(&run.Glyphs, &glyph)) {
                assert(shaped_count < shaped_capacity);
                kbts_shape_codepoint source = {0};
                kbts_ShapeGetShapeCodepoint(context, glyph->UserIdOrCodepointIndex, &source);
                shaped[shaped_count] = (Shaped_Glyph){
                    .id = glyph->Id,
                    .codepoint = source.Codepoint,
                    .break_flags = source.BreakFlags,
                    .advance = glyph->AdvanceX,
                    .offset_x = glyph->OffsetX,
                    .offset_y = glyph->OffsetY,
                };
                shaped_count += 1;
            }
        }

        u64 buffer_size = shaped_count * sizeof(Shaped_Glyph) + text.count;
        u8 size_class = SHAPE_CACHE_SMALLEST_SIZE_CLASS;
        while ((1ull << size_class) < buffer_size) size_class += 1;
        assert(size_class < SHAPE_CACHE_SIZE_CLASS_COUNT);
        bool can_reuse_buffer = entry->buffer != 0 && entry->size_class >= size_class;
        if (!can_reuse_buffer) {
            if (entry->buffer != 0) {
                memcpy(buffer_base + entry->buffer, &shape_cache.free_buffers[entry->size_class], sizeof(u32));
                shape_cache.free_buffers[entry->size_class] = entry->buffer;
            }
            u32 buffer = shape_cache.free_buffers[size_class];
            if (buffer != 0) {
                memcpy(&shape_cache.free_buffers[size_class], buffer_base + buffer, sizeof(u32));
            } else {
                u64 *memory = arena_make(platform->persistent_arena, size_t_from_u64((1ull << size_class) / sizeof(u64)), u64);
                u64 offset = (u64)((u8 *)memory - buffer_base);
                assert(0 < offset && offset <= 0xffffffffu);
                buffer = (u32)offset;
            }
            entry->buffer = buffer;
            entry->size_class = size_class;
        }
        assert(text.count <= 0xffffffffu);
        entry->hash = hash;
        entry->variation_key = variation_key;
        entry->font_index = font_index;
        entry->shaping_flags = shaping_flags;
        entry->text_size = (u32)text.count;
        entry->glyph_count = shaped_count;
        memcpy(buffer_base + entry->buffer, shaped, shaped_count * sizeof(Shaped_Glyph));
        memcpy(buffer_base + entry->buffer + shaped_count * sizeof(Shaped_Glyph), text.data, text.count);
    }

    const Shaped_Glyph *shaped_glyphs = (const Shaped_Glyph *)(buffer_base + entry->buffer);
    u64 shaped_glyph_count = entry->glyph_count;

    Slug_Instance *instances = should_draw ? arena_make(platform->frame_arena, size_t_from_u64(MAX(shaped_glyph_count, 1)), Slug_Instance) : 0;
    u32 instance_count = 0;
    bool has_decoration = should_draw && !!(flags & (Text_Flag_UNDERLINE | Text_Flag_STRIKETHROUGH));
    f32 *line_widths = has_decoration ? arena_make(platform->frame_arena, size_t_from_u64(shaped_glyph_count + 1), f32) : 0;

    // TODO(felix): Correctly handle right-to-left runs.

    f32 pen_x = 0;
    f32 line_width = 0;
    f32 widest_line_width = 0;
    u32 line_index = 0;
    f32 word_start_x = 0;
    f32 line_width_before_word = 0;
    u32 word_first_instance = 0;
    for (u64 i = 0; i < shaped_glyph_count; i += 1) {
        const Shaped_Glyph *glyph = &shaped_glyphs[i];
        bool is_newline = glyph->codepoint == '\n';
        bool is_space = glyph->codepoint == ' ';
        bool previous_is_newline = i > 0 && shaped_glyphs[i - 1].codepoint == '\n';
        bool may_start_line = i == 0 || previous_is_newline || !!(glyph->break_flags & KBTS_BREAK_FLAG_LINE_SOFT);
        bool starts_word = !is_newline && !is_space && may_start_line;
        if (starts_word) {
            word_start_x = pen_x;
            line_width_before_word = line_width;
            word_first_instance = instance_count;
        }

        if (is_newline) {
            widest_line_width = MAX(widest_line_width, line_width);
            if (has_decoration) line_widths[line_index] = line_width;
            pen_x = 0;
            line_width = 0;
            line_index += 1;
        } else {
            int codepoint = glyph->codepoint;
            bool is_control = codepoint < 0x20 || (0x7f <= codepoint && codepoint <= 0x9f);
            bool is_default_ignorable = codepoint == 0xad || codepoint == 0x34f || codepoint == 0x61c || codepoint == 0xfeff;
            is_default_ignorable = is_default_ignorable || (0x180b <= codepoint && codepoint <= 0x180f) || (0x200b <= codepoint && codepoint <= 0x200f);
            is_default_ignorable = is_default_ignorable || (0x202a <= codepoint && codepoint <= 0x202e) || (0x2060 <= codepoint && codepoint <= 0x206f);
            is_default_ignorable = is_default_ignorable || (0xfe00 <= codepoint && codepoint <= 0xfe0f) || (0xe0000 <= codepoint && codepoint <= 0xe0fff);
            bool is_hidden = glyph->id == 0 && (is_control || is_default_ignorable);
            f32 advance = is_hidden ? 0 : (f32)glyph->advance * scale;

            u64 glyph_key = (u64)glyph->id | variation_key;
            u32 slot = (u32)((glyph_key * 0x9e3779b97f4a7c15ull) >> (64 - TEXT_LOG_GLYPH_CAPACITY));
            while (font->glyphs[slot].is_built && font->glyphs[slot].key != glyph_key) slot = (slot + 1) & (TEXT_GLYPH_CAPACITY - 1);
            Text_Glyph *text_glyph = &font->glyphs[slot];
            bool needs_building = should_draw && !is_hidden && !text_glyph->is_built;
            if (needs_building) {
                assert(font->glyph_count < TEXT_GLYPH_CAPACITY / 4 * 3);
                font->glyph_count += 1;
                text_glyph->key = glyph_key;
                text_glyph->is_built = true;
                Scratch scratch = scratch_begin(platform->frame_arena);
                u64 outline_memory_size = font->outlines.outline_memory_size;
                void *outline_memory = arena_make(scratch.arena, size_t_from_u64(outline_memory_size), u8);
                bool outline_ok = false;
                ttf_Outline outline = ttf_glyph_outline(&font->outlines, glyph->id, font->axis_count > 0 ? coordinates : 0, outline_memory, outline_memory_size, &outline_ok);
                ensure(outline_ok);
                text_glyph->slug = slug_glyph_build(platform, outline, 1.f / font->units_per_em);
                scratch_end(scratch);
            }
            const Slug_Glyph *slug = &text_glyph->slug;

            if (should_draw && !is_hidden && slug->has_outline) {
                f32 baseline = roundf(position.y + ascent + (f32)line_index * line_advance);
                instances[instance_count] = (Slug_Instance){
                    .em_bounds = slug->em_bounds,
                    .placement = { .x = position.x + pen_x + (f32)glyph->offset_x * scale, .y = baseline - (f32)glyph->offset_y * scale, .z = pixels_per_em },
                    .band_location = slug->band_location,
                    .band_transform = slug->band_transform,
                };
                instance_count += 1;
            }

            pen_x += advance;
            bool counts_toward_width = !is_space || !!(flags & Text_Flag_MEASURE_TRAILING_SPACES);
            if (counts_toward_width) line_width = pen_x;

            bool is_last_glyph = i + 1 == shaped_glyph_count;
            const Shaped_Glyph *next = is_last_glyph ? 0 : &shaped_glyphs[i + 1];
            bool next_ends_word = is_last_glyph || next->codepoint == ' ' || next->codepoint == '\n' || !!(next->break_flags & KBTS_BREAK_FLAG_LINE_SOFT);
            bool ends_word = !is_space && next_ends_word;
            bool word_overflows_line = should_wrap && ends_word && word_start_x > 0 && line_width > wrap_width;
            if (word_overflows_line) {
                widest_line_width = MAX(widest_line_width, line_width_before_word);
                if (has_decoration) line_widths[line_index] = line_width_before_word;
                f32 baseline_shift = roundf(position.y + ascent + (f32)(line_index + 1) * line_advance) - roundf(position.y + ascent + (f32)line_index * line_advance);
                for (u32 instance = word_first_instance; instance < instance_count; instance += 1) {
                    instances[instance].placement.x -= word_start_x;
                    instances[instance].placement.y += baseline_shift;
                }
                pen_x -= word_start_x;
                line_width = pen_x;
                line_index += 1;
            }
        }
    }
    widest_line_width = MAX(widest_line_width, line_width);
    if (has_decoration) line_widths[line_index] = line_width;

    Text_Measurement measurement = {
        .size = { .x = widest_line_width, .y = (f32)line_index * line_advance + line_height },
        .ascent = ascent,
    };

    if (instance_count > 0) {
        f32 stem_darkening_largest_pixels = 0.25f;
        f32 stem_darkening_full_below_size = 12.f;
        f32 stem_darkening_none_above_size = 48.f;
        f32 stem_darkening_fraction = CLAMP((stem_darkening_none_above_size - font_size) / (stem_darkening_none_above_size - stem_darkening_full_below_size), 0, 1.f);
        Text_Weight_Boost weight_boost = Text_Weight_Boost_STEM_DARKENING;
        Slug_Arguments arguments = {
            .options = {
                .x = (f32)weight_boost,
                .y = 1.f,
                .z = (f32)TEXT_STEM_DARKENING_DIRECTION * stem_darkening_largest_pixels * stem_darkening_fraction,
            },
        };
        colour_float_from_packed(color, &arguments.color.x);
        slug_draw(platform, instances, instance_count, &arguments, clip, (calc_M4){0});
    }

    if (has_decoration) {
        f32 fallback_thickness = font->units_per_em / 14.f;
        f32 decoration_positions[2] = {
            font->outlines.underline_thickness > 0 ? (f32)font->outlines.underline_position : -font->units_per_em / 10.f,
            font->outlines.strikeout_thickness > 0 ? (f32)font->outlines.strikeout_position : font->cap_height_in_units * 0.5f + fallback_thickness * 0.5f,
        };
        f32 decoration_thicknesses[2] = {
            font->outlines.underline_thickness > 0 ? (f32)font->outlines.underline_thickness : fallback_thickness,
            font->outlines.strikeout_thickness > 0 ? (f32)font->outlines.strikeout_thickness : fallback_thickness,
        };
        Text_Flags decoration_flags[2] = { Text_Flag_UNDERLINE, Text_Flag_STRIKETHROUGH };
        for (u32 decoration = 0; decoration < 2; decoration += 1) {
            bool is_wanted = !!(flags & decoration_flags[decoration]);
            f32 thickness = MAX(roundf(decoration_thicknesses[decoration] * scale), 1.f);
            f32 offset_above_baseline = roundf(decoration_positions[decoration] * scale);
            for (u32 line = 0; is_wanted && line <= line_index; line += 1) {
                f32 baseline = roundf(position.y + ascent + (f32)line * line_advance);
                f32 top = baseline - offset_above_baseline;
                if (line_widths[line] > 0) {
                    Rectangle_Draw line_draw = {
                        .rectangle = { .x = position.x, .y = top, .z = position.x + line_widths[line], .w = top + thickness },
                        .clip = clip,
                        .background_colors = { color, color, color, color },
                    };
                    base_gpu_draw_rectangle(platform, &line_draw);
                }
            }
        }
    }

    return measurement;
}

static void base_gpu_draw_rectangle(Platform *platform, const Rectangle_Draw *rectangle) {
    // NOTE(felix): border_radius is the radius of a circular corner. We fit superellipse corners to the same depth on the corner's diagonal, so both kinds match visually. A radius of half the shorter side gives a pill (or a circle for a square) in both modes.
    _Static_assert(GPU_MAX_VERTEX_ATTRIBUTES == 4, "the rectangle and solid vertex shaders read instance attributes from location 4 on");
    GPU_Shader rectangle_shader_source = {
        .vertex_source = S(BASE_GLSL_OKLAB BASE_GLSL_ERF7 STRINGIFY(
            layout(location = 4) in vec4 drawn_rectangle;
            layout(location = 5) in vec4 corner_radii;
            layout(location = 6) in vec4 rounded_clip;
            layout(location = 7) in vec4 texture_rectangle;
            layout(location = 8) in uvec4 background_colors;
            layout(location = 9) in uvec2 border_color_and_flags;
            layout(location = 10) in vec4 lengths;
            layout(location = 11) in vec3 screen_from_rectangle_row_0;
            layout(location = 12) in vec3 screen_from_rectangle_row_1;
            layout(location = 13) in vec3 screen_from_rectangle_row_2;
            out vec2 fraction_of_rectangle;
            flat out vec4 fragment_rectangle;
            flat out vec4 fragment_corner_radii;
            flat out vec4 fragment_rounded_clip;
            flat out vec4 fragment_texture_rectangle;
            flat out vec4 fragment_background[4];
            flat out vec4 fragment_border_color;
            flat out vec4 fragment_lengths;
            flat out vec4 fragment_shadow_shape;
            flat out vec4 fragment_shadow_falloff;
            flat out uint fragment_flags;
            const uint Rectangle_Arguments_Flag_GRADIENT = 1u << 8u;
            vec4 color_from_packed(uint packed_color) {
                return vec4(uvec4(packed_color >> 24u, packed_color >> 16u, packed_color >> 8u, packed_color) & 0xffu) / 255.0;
            }
            void main() {
                vec2 corner = vec2(gl_VertexID & 1, gl_VertexID >> 1);
                vec3 point = vec3(mix(drawn_rectangle.xy, drawn_rectangle.zw, corner), 1.0);
                gl_Position = gpu_transform * vec4(dot(screen_from_rectangle_row_0, point), dot(screen_from_rectangle_row_1, point), 0.0, dot(screen_from_rectangle_row_2, point));
                fraction_of_rectangle = corner;
                fragment_rectangle = drawn_rectangle;
                fragment_corner_radii = corner_radii;
                fragment_rounded_clip = rounded_clip;
                fragment_texture_rectangle = texture_rectangle;
                fragment_border_color = color_from_packed(border_color_and_flags.x);
                fragment_flags = border_color_and_flags.y;
                fragment_lengths = lengths;

                bool is_gradient = (fragment_flags & Rectangle_Arguments_Flag_GRADIENT) != 0u;
                for (int i = 0; i < 4; i += 1) fragment_background[i] = color_from_packed(background_colors[i]);
                if (is_gradient) {
                    const float achromatic_chroma = 0.001;
                    const float full_turn = 6.28318530718;
                    float reference_hue = 0.0;
                    float highest_chroma = 0.0;
                    for (int i = 0; i < 4; i += 1) {
                        vec3 oklab = oklab_from_srgb(fragment_background[i].rgb);
                        float chroma = length(oklab.yz);
                        float hue = chroma < achromatic_chroma ? 0.0 : atan(oklab.z, oklab.y);
                        fragment_background[i].xyz = vec3(oklab.x, chroma, hue);
                        if (chroma > highest_chroma) {
                            highest_chroma = chroma;
                            reference_hue = hue;
                        }
                    }
                    for (int i = 0; i < 4; i += 1) {
                        float hue = fragment_background[i].y < achromatic_chroma ? reference_hue : fragment_background[i].z;
                        fragment_background[i].z = hue - full_turn * round((hue - reference_hue) / full_turn);
                    }
                }

                fragment_shadow_shape = vec4(0.0);
                fragment_shadow_falloff = vec4(0.0);
                float standard_deviation = lengths.w;
                if (standard_deviation > 0.0) {
                    float levien_deviation = 1.41421356 * standard_deviation;
                    vec2 size = drawn_rectangle.zw - drawn_rectangle.xy - 2.0 * lengths.y;
                    float corner_radius = max(max(corner_radii.x, corner_radii.y), max(corner_radii.z, corner_radii.w));
                    float min_edge = min(size.x, size.y);
                    float max_corner_radius = 0.5 * min_edge;
                    float inner_corner_radius = min(length(vec2(corner_radius, 1.15 * levien_deviation)), max_corner_radius);
                    float outer_corner_radius = min(length(vec2(corner_radius, 2.0 * levien_deviation)), max_corner_radius);
                    float exponent = 2.0 * outer_corner_radius / inner_corner_radius;
                    float inverse_levien_deviation = 1.0 / levien_deviation;
                    vec2 half_size_in_deviations = 0.5 * inverse_levien_deviation * size;
                    vec2 edge_falloff = exp(-half_size_in_deviations * half_size_in_deviations);
                    float eccentricity_correction = 1.25 * levien_deviation * (edge_falloff.x - edge_falloff.y);
                    vec2 corrected_size = size + vec2(min(eccentricity_correction, 0.0), -max(eccentricity_correction, 0.0));
                    float scale = 0.5 * erf7(inverse_levien_deviation * 0.5 * (max(corrected_size.x, corrected_size.y) - 0.5 * corner_radius));
                    fragment_shadow_shape = vec4(corrected_size, outer_corner_radius, min_edge);
                    fragment_shadow_falloff = vec4(inverse_levien_deviation, exponent, 1.0 / exponent, scale);
                }
            }
        )),
        .fragment_source = S(BASE_GLSL_ROUNDED_RECTANGLE BASE_GLSL_INTERLEAVED_GRADIENT_NOISE BASE_GLSL_OKLAB BASE_GLSL_ERF7 STRINGIFY(
            in vec2 fraction_of_rectangle;
            flat in vec4 fragment_rectangle;
            flat in vec4 fragment_corner_radii;
            flat in vec4 fragment_rounded_clip;
            flat in vec4 fragment_texture_rectangle;
            flat in vec4 fragment_background[4];
            flat in vec4 fragment_border_color;
            flat in vec4 fragment_lengths;
            flat in vec4 fragment_shadow_shape;
            flat in vec4 fragment_shadow_falloff;
            flat in uint fragment_flags;
            vec4 gradient_color_at(vec2 blend) {
                vec4 top = mix(fragment_background[0], fragment_background[1], blend.x);
                vec4 bottom = mix(fragment_background[2], fragment_background[3], blend.x);
                vec4 oklch = mix(top, bottom, blend.y);
                vec3 oklab = vec3(oklch.x, oklch.y * cos(oklch.z), oklch.y * sin(oklch.z));
                // NOTE(felix): Gradients are dithered with interleaved gradient noise (Jimenez 2014) to fix banding in the 8-bit target.
                float dither = (interleaved_gradient_noise() - 0.5) / 255.0;
                return vec4(srgb_from_oklab(oklab) + dither, oklch.w);
            }
            // NOTE(felix): Must match Rectangle_Arguments_Flag_* and RECTANGLE_ARGUMENTS_SQUARE_CORNERS_* in base_gpu_draw_rectangle.
            const uint Rectangle_Arguments_Flag_CIRCULAR_CORNERS = 1u << 0u;
            const uint Rectangle_Arguments_Flag_TEXTURE          = 1u << 1u;
            const uint Rectangle_Arguments_Flag_TEXTURE_NEAREST  = 1u << 2u;
            const uint Rectangle_Arguments_Flag_TRANSFORMED      = 1u << 3u;
            const uint RECTANGLE_ARGUMENTS_SQUARE_CORNERS_SHIFT  = 4u;
            const uint RECTANGLE_ARGUMENTS_SQUARE_CORNERS_MASK   = 0xfu;
            const uint Rectangle_Arguments_Flag_GRADIENT         = 1u << 8u;
            void main() {
                uint flags = fragment_flags;
                float border_width = fragment_lengths.x;
                float antialiasing_margin = fragment_lengths.y;
                float rounded_clip_radius = fragment_lengths.z;
                vec4 corner_radii = fragment_corner_radii;
                vec4 border_color = fragment_border_color;
                float shadow_width = fragment_shadow_shape.x;
                float shadow_height = fragment_shadow_shape.y;
                float shadow_corner_radius = fragment_shadow_shape.z;
                float shadow_min_edge = fragment_shadow_shape.w;
                float shadow_inverse_levien_deviation = fragment_shadow_falloff.x;
                float shadow_exponent = fragment_shadow_falloff.y;
                float shadow_inverse_exponent = fragment_shadow_falloff.z;
                float shadow_scale = fragment_shadow_falloff.w;
                bool circular_corners = (flags & Rectangle_Arguments_Flag_CIRCULAR_CORNERS) != 0u;
                bool has_texture = (flags & Rectangle_Arguments_Flag_TEXTURE) != 0u;
                bool texture_is_nearest = (flags & Rectangle_Arguments_Flag_TEXTURE_NEAREST) != 0u;
                bool is_transformed = (flags & Rectangle_Arguments_Flag_TRANSFORMED) != 0u;
                bool is_gradient = (flags & Rectangle_Arguments_Flag_GRADIENT) != 0u;
                float rounded_clip_square_corners = float((flags >> RECTANGLE_ARGUMENTS_SQUARE_CORNERS_SHIFT) & RECTANGLE_ARGUMENTS_SQUARE_CORNERS_MASK);
                vec2 pixel = mix(fragment_rectangle.xy, fragment_rectangle.zw, fraction_of_rectangle);
                vec2 box_min = fragment_rectangle.xy + antialiasing_margin;
                vec2 box_max = fragment_rectangle.zw - antialiasing_margin;
                float drawn_border_width = border_width;
                if (circular_corners) {
                    box_min = round(box_min);
                    box_max = round(box_max);
                    drawn_border_width = border_width > 0.0 ? max(round(border_width), 1.0) : 0.0;
                }
                vec2 half_size = 0.5 * (box_max - box_min);
                vec2 position = pixel - 0.5 * (box_min + box_max);

                vec2 inner_half_size = max(half_size - drawn_border_width, 0.0);
                float corner_radius = position.y < 0.0 ? (position.x < 0.0 ? corner_radii.x : corner_radii.y) : (position.x < 0.0 ? corner_radii.z : corner_radii.w);
                float outer_radius = min(corner_radius, min(half_size.x, half_size.y));
                float inner_radius = max(outer_radius - drawn_border_width, 0.0);
                float outer_exponent = circle_exponent;
                float inner_exponent = circle_exponent;
                if (!circular_corners) {
                    vec2 outer_superellipse = superellipse_radius_and_exponent_matching_circle(outer_radius, half_size);
                    vec2 inner_superellipse = superellipse_radius_and_exponent_matching_circle(inner_radius, inner_half_size);
                    outer_radius = outer_superellipse.x;
                    outer_exponent = outer_superellipse.y;
                    inner_radius = inner_superellipse.x;
                    inner_exponent = inner_superellipse.y;
                }
                float outer_distance = rounded_rectangle_distance(position, half_size, outer_radius, outer_exponent);
                float inner_distance = rounded_rectangle_distance(position, inner_half_size, inner_radius, inner_exponent);
                vec2 screen_pixel = pixel;
                if (is_transformed) {
                    float units_per_pixel = max(length(vec2(dFdx(outer_distance), dFdy(outer_distance))), 0.000001);
                    outer_distance /= units_per_pixel;
                    inner_distance = outer_distance + drawn_border_width;
                    screen_pixel = vec2(gl_FragCoord.x, gpu_target_y_direction < 0.0 ? gpu_target_size.y - gl_FragCoord.y : gl_FragCoord.y);
                }

                float outer_coverage = clamp(0.5 - outer_distance, 0.0, 1.0);
                float inner_coverage = drawn_border_width > 0.0 ? clamp(0.5 - inner_distance, 0.0, 1.0) : 1.0;

                vec2 blend = clamp((pixel - box_min) / max(box_max - box_min, vec2(0.0001)), 0.0, 1.0);
                vec2 texture_position = mix(fragment_texture_rectangle.xy, fragment_texture_rectangle.zw, blend);
                if (texture_is_nearest) {
                    vec2 texture_size = vec2(textureSize(gpu_texture_0, 0));
                    texture_position = (floor(texture_position * texture_size) + 0.5) / texture_size;
                }
                vec4 background_color = fragment_background[0];
                if (has_texture) background_color = texture(gpu_texture_0, texture_position);
                else if (is_gradient) background_color = gradient_color_at(blend);
                vec4 premultiplied_background = vec4(background_color.rgb * background_color.a, background_color.a);
                vec4 premultiplied_border = vec4(border_color.rgb * border_color.a, border_color.a);
                float clip_coverage = rounded_clip_radius > 0.0 ? rounded_clip_coverage(screen_pixel, fragment_rounded_clip, rounded_clip_radius, rounded_clip_square_corners) : 1.0;
                if (shadow_inverse_levien_deviation > 0.0) {
                    float x0 = abs(position.x) - (0.5 * shadow_width - shadow_corner_radius);
                    float y0 = abs(position.y) - (0.5 * shadow_height - shadow_corner_radius);
                    float distance_outside = pow(pow(max(x0, 0.0), shadow_exponent) + pow(max(y0, 0.0), shadow_exponent), shadow_inverse_exponent);
                    float distance_inside = min(max(x0, y0), 0.0);
                    float distance = distance_outside + distance_inside - shadow_corner_radius;
                    float shadow_coverage = shadow_scale * (erf7(shadow_inverse_levien_deviation * (shadow_min_edge + distance)) - erf7(shadow_inverse_levien_deviation * distance));
                    float alpha = background_color.a * shadow_coverage * clip_coverage;
                    float dither = (interleaved_gradient_noise() - 0.5) / 255.0 * clamp(alpha * 255.0, 0.0, 1.0);
                    float dithered_alpha = max(alpha + dither, 0.0);
                    gpu_color_out = vec4(background_color.rgb * dithered_alpha, dithered_alpha);
                } else {
                    gpu_color_out = mix(premultiplied_border, premultiplied_background, inner_coverage) * outer_coverage * clip_coverage;
                }
            }
        )),
    };

    typedef struct {
        calc_V4 rectangle;
        calc_V4 corner_radii;
        calc_V4 rounded_clip;
        calc_V4 texture_rectangle;
        u32 background_colors[Corner_COUNT];
        u32 border_color;
        u32 flags;
        f32 border_width;
        f32 antialiasing_margin;
        f32 rounded_clip_radius;
        f32 shadow_standard_deviation;
        calc_V3 screen_from_rectangle[3];
    } Rectangle_Arguments;
    _Static_assert(sizeof(Rectangle_Arguments) == 140, "matches the instance attributes of the rectangle shader");

    enum { ANTIALIASING_MARGIN = 1 };
    // NOTE(felix): Must match the constants of the same names in the rectangle fragment shader above.
    enum {
        Rectangle_Arguments_Flag_CIRCULAR_CORNERS = 1 << 0,
        Rectangle_Arguments_Flag_TEXTURE          = 1 << 1,
        Rectangle_Arguments_Flag_TEXTURE_NEAREST  = 1 << 2,
        Rectangle_Arguments_Flag_TRANSFORMED      = 1 << 3,
        Rectangle_Arguments_Flag_GRADIENT         = 1 << 8,
    };
    enum { RECTANGLE_ARGUMENTS_SQUARE_CORNERS_SHIFT = 4, RECTANGLE_ARGUMENTS_SQUARE_CORNERS_MASK = 0xf };
    bool circular_corners = false; // Always use superellipses
    u32 flags = (u32)(rectangle->clip.rounded_square_corners & RECTANGLE_ARGUMENTS_SQUARE_CORNERS_MASK) << RECTANGLE_ARGUMENTS_SQUARE_CORNERS_SHIFT;
    if (circular_corners) flags |= Rectangle_Arguments_Flag_CIRCULAR_CORNERS;
    if (rectangle->texture != 0) flags |= Rectangle_Arguments_Flag_TEXTURE;
    if (rectangle->texture_filter == GPU_Texture_Filter_NEAREST) flags |= Rectangle_Arguments_Flag_TEXTURE_NEAREST;
    calc_M4 transform = rectangle->transform;
    bool is_transformed = memcmp(&transform, &(calc_M4){0}, sizeof transform) != 0;
    if (is_transformed) flags |= Rectangle_Arguments_Flag_TRANSFORMED;
    bool is_one_color = true;
    for (int corner = 0; corner < Corner_COUNT; corner += 1) is_one_color = is_one_color && rectangle->background_colors[corner] == rectangle->background_colors[0];
    if (!is_one_color) flags |= Rectangle_Arguments_Flag_GRADIENT;
    bool transform_is_affine = fabsf(transform.c[0][3]) + fabsf(transform.c[1][3]) < 0.000001f;
    assert(!is_transformed || transform_is_affine || rectangle->shadow_standard_deviation <= 0);
    bool texture_rectangle_is_unset = memcmp(&rectangle->texture_rectangle, &(calc_V4){0}, sizeof rectangle->texture_rectangle) == 0;
    calc_V4 whole_texture = { .x = 0, .y = 0, .z = 1.f, .w = 1.f };

    Rectangle_Arguments arguments = {
        .corner_radii = {
            .x = rectangle->corner_radii[Corner_TOP_LEFT],
            .y = rectangle->corner_radii[Corner_TOP_RIGHT],
            .z = rectangle->corner_radii[Corner_BOTTOM_LEFT],
            .w = rectangle->corner_radii[Corner_BOTTOM_RIGHT],
        },
        .rounded_clip = rectangle->clip.rounded_rectangle,
        .texture_rectangle = texture_rectangle_is_unset ? whole_texture : rectangle->texture_rectangle,
        .border_width = rectangle->border_width,
        .flags = flags,
        .antialiasing_margin = ANTIALIASING_MARGIN,
        .rounded_clip_radius = rectangle->clip.rounded_radius,
        .border_color = rectangle->border_color,
        .shadow_standard_deviation = MAX(rectangle->shadow_standard_deviation, 0),
        .screen_from_rectangle = { { .x = 1.f }, { .y = 1.f }, { .z = 1.f } },
    };
    memcpy(arguments.background_colors, rectangle->background_colors, sizeof arguments.background_colors);

    if (is_transformed) {
        for (int row = 0; row < 3; row += 1) {
            int matrix_row = row == 2 ? 3 : row;
            arguments.screen_from_rectangle[row] = (calc_V3){ .x = transform.c[0][matrix_row], .y = transform.c[1][matrix_row], .z = transform.c[3][matrix_row] };
        }

        calc_V2 rectangle_corners[4] = {
            { .x = rectangle->rectangle.x, .y = rectangle->rectangle.y },
            { .x = rectangle->rectangle.z, .y = rectangle->rectangle.y },
            { .x = rectangle->rectangle.z, .y = rectangle->rectangle.w },
            { .x = rectangle->rectangle.x, .y = rectangle->rectangle.w },
        };
        calc_V2 screen_corners[4] = {0};
        for (int i = 0; i < 4; i += 1) {
            calc_V4 point = calc_m4_mul_v4_column_major(transform, (calc_V4){ .x = rectangle_corners[i].x, .y = rectangle_corners[i].y, .w = 1.f });
            screen_corners[i] = (calc_V2){ .x = point.x / point.w, .y = point.y / point.w };
        }
        f32 fewest_pixels_per_unit = 1e30f;
        for (int i = 0; i < 4; i += 1) {
            int next = (i + 1) % 4;
            f32 rectangle_length = calc_v2_len(calc_v2_sub(rectangle_corners[next], rectangle_corners[i]));
            f32 screen_length = calc_v2_len(calc_v2_sub(screen_corners[next], screen_corners[i]));
            fewest_pixels_per_unit = MIN(fewest_pixels_per_unit, screen_length / MAX(rectangle_length, 0.000001f));
        }
        enum { TRANSFORMED_MARGIN_SAFETY = 2 };
        arguments.antialiasing_margin = (f32)(ANTIALIASING_MARGIN * TRANSFORMED_MARGIN_SAFETY) / MAX(fewest_pixels_per_unit, 0.000001f);
    }

    f32 standard_deviation = rectangle->shadow_standard_deviation;
    if (standard_deviation > 0) arguments.antialiasing_margin += ceilf(3.f * standard_deviation);
    f32 margin = arguments.antialiasing_margin;

    static struct { GPU_Shader_Id id; u64 frame_id; } rectangle_shader_cache;
    assert(platform->frame.id != 0);
    if (rectangle_shader_cache.frame_id != platform->frame.id) {
        bool shader_ok = false;
        rectangle_shader_cache.id = gpu_shader_id(platform, &rectangle_shader_source, &shader_ok);
        ensure(shader_ok);
        rectangle_shader_cache.frame_id = platform->frame.id;
    }
    GPU_Shader_Id rectangle_shader = rectangle_shader_cache.id;

    arguments.rectangle = (calc_V4){
        .x = rectangle->rectangle.x - margin,
        .y = rectangle->rectangle.y - margin,
        .z = rectangle->rectangle.z + margin,
        .w = rectangle->rectangle.w + margin,
    };
    calc_V4 bounds = arguments.rectangle;
    if (is_transformed) {
        calc_V2 drawn_corners[4] = {
            { .x = arguments.rectangle.x, .y = arguments.rectangle.y },
            { .x = arguments.rectangle.z, .y = arguments.rectangle.y },
            { .x = arguments.rectangle.z, .y = arguments.rectangle.w },
            { .x = arguments.rectangle.x, .y = arguments.rectangle.w },
        };
        bounds = (calc_V4){ .x = CALC_FLT_MAX, .y = CALC_FLT_MAX, .z = -CALC_FLT_MAX, .w = -CALC_FLT_MAX };
        bool corners_are_in_front = true;
        for (int i = 0; i < 4; i += 1) {
            calc_V3 point = { .x = drawn_corners[i].x, .y = drawn_corners[i].y, .z = 1.f };
            f32 screen_x = calc_v3_dot(arguments.screen_from_rectangle[0], point);
            f32 screen_y = calc_v3_dot(arguments.screen_from_rectangle[1], point);
            f32 screen_w = calc_v3_dot(arguments.screen_from_rectangle[2], point);
            corners_are_in_front = corners_are_in_front && screen_w > 0;
            f32 inverse_w = screen_w > 0 ? 1.f / screen_w : 0;
            bounds = (calc_V4){ .x = MIN(bounds.x, screen_x * inverse_w), .y = MIN(bounds.y, screen_y * inverse_w), .z = MAX(bounds.z, screen_x * inverse_w), .w = MAX(bounds.w, screen_y * inverse_w) };
        }
        if (!corners_are_in_front) bounds = (calc_V4){0};
    }
    GPU_Draw draw = {
        .clip = rectangle->clip.rectangle,
        .shader = rectangle_shader,
        .bounds = bounds,
        .textures = { rectangle->texture },
        .instances = { .data = &arguments, .size = sizeof arguments },
        .instance_attributes = {
            GPU_Vertex_Format_F32X4, GPU_Vertex_Format_F32X4, GPU_Vertex_Format_F32X4, GPU_Vertex_Format_F32X4,
            GPU_Vertex_Format_U32X4, GPU_Vertex_Format_U32X2, GPU_Vertex_Format_F32X4,
            GPU_Vertex_Format_F32X3, GPU_Vertex_Format_F32X3, GPU_Vertex_Format_F32X3,
        },
        .instance_count = 1,
        .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
        .target = platform->gpu_draw_target,
    };

    bool is_solid_quad = is_one_color && rectangle->texture == 0 && !is_transformed && rectangle->border_width <= 0 && standard_deviation <= 0 && rectangle->clip.rounded_radius <= 0;
    for (int corner = 0; corner < Corner_COUNT; corner += 1) is_solid_quad = is_solid_quad && rectangle->corner_radii[corner] <= 0;
    static const f32 pixel_edge_tolerance = 0.001f;
    const f32 *edges = &rectangle->rectangle.x;
    for (int edge = 0; edge < 4; edge += 1) {
        bool edge_is_on_pixel_boundary = fabsf(edges[edge] - roundf(edges[edge])) < pixel_edge_tolerance;
        is_solid_quad = is_solid_quad && edge_is_on_pixel_boundary;
    }

    struct { calc_V4 rectangle; calc_V4 premultiplied_color; } solid_arguments = { .rectangle = rectangle->rectangle };
    if (is_solid_quad) {
        GPU_Shader solid_shader_source = {
            .vertex_source = S(STRINGIFY(
                layout(location = 4) in vec4 rectangle;
                layout(location = 5) in vec4 color;
                flat out vec4 premultiplied_color;
                void main() {
                    vec2 corner = vec2(gl_VertexID & 1, gl_VertexID >> 1);
                    premultiplied_color = color;
                    gl_Position = gpu_transform * vec4(mix(rectangle.xy, rectangle.zw, corner), 0.0, 1.0);
                }
            )),
            .fragment_source = S(STRINGIFY(
                flat in vec4 premultiplied_color;
                void main() {
                    gpu_color_out = premultiplied_color;
                }
            )),
        };
        static struct { GPU_Shader_Id id; u64 frame_id; } solid_shader_cache;
        if (solid_shader_cache.frame_id != platform->frame.id) {
            bool shader_ok = false;
            solid_shader_cache.id = gpu_shader_id(platform, &solid_shader_source, &shader_ok);
            ensure(shader_ok);
            solid_shader_cache.frame_id = platform->frame.id;
        }

        calc_V4 *color = &solid_arguments.premultiplied_color;
        colour_float_from_packed(rectangle->background_colors[0], &color->x);
        color->x *= color->w;
        color->y *= color->w;
        color->z *= color->w;
        bool is_opaque = color->w >= 1.f;

        draw.shader = solid_shader_cache.id;
        draw.bounds = rectangle->rectangle;
        draw.instances = (GPU_Bytes){ .data = &solid_arguments, .size = sizeof solid_arguments };
        memset(draw.instance_attributes, 0, sizeof draw.instance_attributes);
        draw.instance_attributes[0] = GPU_Vertex_Format_F32X4;
        draw.instance_attributes[1] = GPU_Vertex_Format_F32X4;
        draw.blend_mode = is_opaque ? GPU_Blend_Mode_NONE : GPU_Blend_Mode_PREMULTIPLIED_ALPHA;
    }
    gpu_draw(platform, &draw);
}


#endif // BASE_GPU_IMPLEMENTATION
