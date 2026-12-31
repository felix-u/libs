// https://github.com/felix-u 2026-12-27
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(COLOUR_H)
#define COLOUR_H


#if !defined(COLOUR_FUNCTION)
    #define COLOUR_FUNCTION
#endif

COLOUR_FUNCTION unsigned colour_abgr_from_rgba(unsigned rgba);
COLOUR_FUNCTION unsigned colour_argb_from_rgba(unsigned rgba);
COLOUR_FUNCTION float    colour_contrast_apca(unsigned text, unsigned background);
COLOUR_FUNCTION float    colour_contrast_ratio(unsigned a, unsigned b);
COLOUR_FUNCTION unsigned colour_darkened(unsigned rgba, float amount);
COLOUR_FUNCTION void     colour_float_from_packed(unsigned rgba, float out_rgba[4]);
COLOUR_FUNCTION unsigned colour_luma(unsigned rgba);
COLOUR_FUNCTION unsigned colour_mixed(unsigned from, unsigned to, float amount);
COLOUR_FUNCTION void     colour_oklch_from_packed(unsigned rgba, float out_oklch[4]);
COLOUR_FUNCTION unsigned colour_packed_from_oklch(const float oklch[4]);


#endif // COLOUR_H


#if defined(COLOUR_IMPLEMENTATION)


#if !defined(COLOUR_SINF)
    #include <math.h>
    #define COLOUR_SINF sinf
    #define COLOUR_COSF cosf
    #define COLOUR_SQRTF sqrtf
    #define COLOUR_ATAN2F atan2f
    #define COLOUR_EXPF expf
    #define COLOUR_LOGF logf
#endif

#define COLOUR__PI 3.14159265358979f

static float colour__linear_from_srgb(float channel) {
    float linear = channel <= 0.04045f ? channel / 12.92f : COLOUR_EXPF(2.4f * COLOUR_LOGF((channel + 0.055f) / 1.055f));
    return linear;
}

static void colour__oklch_from_oklab(const float oklab[4], float out_oklch[4]) {
    float hue = COLOUR_ATAN2F(oklab[2], oklab[1]) * 180.f / COLOUR__PI;
    if (hue < 0) hue += 360.f;
    out_oklch[0] = oklab[0];
    out_oklch[1] = COLOUR_SQRTF(oklab[1] * oklab[1] + oklab[2] * oklab[2]);
    out_oklch[2] = hue;
    out_oklch[3] = oklab[3];
}

COLOUR_FUNCTION unsigned colour_abgr_from_rgba(unsigned rgba) {
    unsigned red = rgba >> 24;
    unsigned green = (rgba >> 16) & 0xff;
    unsigned blue = (rgba >> 8) & 0xff;
    unsigned alpha = rgba & 0xff;
    unsigned abgr = (alpha << 24) | (blue << 16) | (green << 8) | red;
    return abgr;
}

COLOUR_FUNCTION unsigned colour_argb_from_rgba(unsigned rgba) {
    unsigned argb = (rgba >> 8) | (rgba << 24);
    return argb;
}

COLOUR_FUNCTION float colour_contrast_apca(unsigned text, unsigned background) {
    enum { TEXT, BACKGROUND, COUNT };

    unsigned colors[COUNT] = { text, background };
    float luminances[COUNT] = {0};
    for (int color_index = 0; color_index < COUNT; color_index += 1) {
        float srgb[4] = {0};
        colour_float_from_packed(colors[color_index], srgb);
        float linear[3] = {0};
        for (int channel = 0; channel < 3; channel += 1) linear[channel] = srgb[channel] > 0 ? COLOUR_EXPF(2.4f * COLOUR_LOGF(srgb[channel])) : 0;
        float luminance = 0.2126729f * linear[0] + 0.7151522f * linear[1] + 0.0721750f * linear[2];
        static const float black_threshold = 0.022f;
        if (luminance < black_threshold) {
            static const float black_clamp_exponent = 1.414f;
            luminance += COLOUR_EXPF(black_clamp_exponent * COLOUR_LOGF(black_threshold - luminance));
        }
        luminances[color_index] = luminance;
    }

    float text_luminance = luminances[TEXT];
    float background_luminance = luminances[BACKGROUND];
    _Bool text_is_darker = background_luminance > text_luminance;
    float background_exponent = text_is_darker ? 0.56f : 0.65f;
    float text_exponent = text_is_darker ? 0.57f : 0.62f;
    static const float scale = 1.14f;
    float difference = scale * (COLOUR_EXPF(background_exponent * COLOUR_LOGF(background_luminance)) - COLOUR_EXPF(text_exponent * COLOUR_LOGF(text_luminance)));
    float magnitude = difference < 0 ? -difference : difference;
    
    static const float low_clip = 0.1f;
    static const float offset = 0.027f;
    float lightness_contrast = magnitude < low_clip ? 0 : 100.f * (magnitude - offset);
    return lightness_contrast;
}

COLOUR_FUNCTION float colour_contrast_ratio(unsigned a, unsigned b) {
    unsigned colors[2] = { a, b };
    float luminances[2] = {0};
    for (int color_index = 0; color_index < 2; color_index += 1) {
        float srgb[4] = {0};
        colour_float_from_packed(colors[color_index], srgb);
        luminances[color_index] = 0.2126f * colour__linear_from_srgb(srgb[0]) + 0.7152f * colour__linear_from_srgb(srgb[1]) + 0.0722f * colour__linear_from_srgb(srgb[2]);
    }
    float lighter = luminances[0] > luminances[1] ? luminances[0] : luminances[1];
    float darker = luminances[0] > luminances[1] ? luminances[1] : luminances[0];
    float ratio = (lighter + 0.05f) / (darker + 0.05f);
    return ratio;
}

COLOUR_FUNCTION unsigned colour_darkened(unsigned rgba, float amount) {
    float oklch[4] = {0};
    colour_oklch_from_packed(rgba, oklch);
    oklch[0] *= 1.f - amount;
    oklch[1] *= 1.f - amount;
    unsigned darkened = colour_packed_from_oklch(oklch);
    return darkened;
}

COLOUR_FUNCTION void colour_float_from_packed(unsigned rgba, float out_rgba[4]) {
    float pack = 1.f / 255.f;
    out_rgba[0] = pack * (float)(rgba >> 24);
    out_rgba[1] = pack * (float)((rgba >> 16) & 0xff);
    out_rgba[2] = pack * (float)((rgba >> 8) & 0xff);
    out_rgba[3] = pack * (float)(rgba & 0xff);
}

COLOUR_FUNCTION unsigned colour_luma(unsigned rgba) {
    enum { RED = 54, GREEN = 183, BLUE = 19 };
    unsigned luma = (RED * (rgba >> 24) + GREEN * ((rgba >> 16) & 0xff) + BLUE * ((rgba >> 8) & 0xff)) >> 8;
    return luma;
}

COLOUR_FUNCTION unsigned colour_mixed(unsigned from, unsigned to, float amount) {
    float a[4] = {0};
    colour_oklch_from_packed(from, a);
    float b[4] = {0};
    colour_oklch_from_packed(to, b);
    float a_hue = a[2] * COLOUR__PI / 180.f;
    float b_hue = b[2] * COLOUR__PI / 180.f;
    float oklab[4] = {
        (1.f - amount) * a[0] + amount * b[0],
        (1.f - amount) * a[1] * COLOUR_COSF(a_hue) + amount * b[1] * COLOUR_COSF(b_hue),
        (1.f - amount) * a[1] * COLOUR_SINF(a_hue) + amount * b[1] * COLOUR_SINF(b_hue),
        (1.f - amount) * a[3] + amount * b[3],
    };
    float oklch[4] = {0};
    colour__oklch_from_oklab(oklab, oklch);
    unsigned mixed = colour_packed_from_oklch(oklch);
    return mixed;
}

COLOUR_FUNCTION void colour_oklch_from_packed(unsigned rgba, float out_oklch[4]) {
    float srgb[4] = {0};
    colour_float_from_packed(rgba, srgb);
    float linear[3] = { colour__linear_from_srgb(srgb[0]), colour__linear_from_srgb(srgb[1]), colour__linear_from_srgb(srgb[2]) };

    float lms[3] = {
        0.4122214708f * linear[0] + 0.5363325363f * linear[1] + 0.0514459929f * linear[2],
        0.2119034982f * linear[0] + 0.6806995451f * linear[1] + 0.1073969566f * linear[2],
        0.0883024619f * linear[0] + 0.2817188376f * linear[1] + 0.6299787005f * linear[2],
    };
    float lms_cube_root[3] = {0};
    for (int i = 0; i < 3; i += 1) lms_cube_root[i] = lms[i] > 0 ? COLOUR_EXPF(COLOUR_LOGF(lms[i]) / 3.f) : 0;

    float oklab[4] = {
        0.2104542553f * lms_cube_root[0] + 0.7936177850f * lms_cube_root[1] - 0.0040720468f * lms_cube_root[2],
        1.9779984951f * lms_cube_root[0] - 2.4285922050f * lms_cube_root[1] + 0.4505937099f * lms_cube_root[2],
        0.0259040371f * lms_cube_root[0] + 0.7827717662f * lms_cube_root[1] - 0.8086757660f * lms_cube_root[2],
        srgb[3],
    };
    colour__oklch_from_oklab(oklab, out_oklch);
}

COLOUR_FUNCTION unsigned colour_packed_from_oklch(const float oklch[4]) {
    float hue = oklch[2] * COLOUR__PI / 180.f;
    float oklab_a = oklch[1] * COLOUR_COSF(hue);
    float oklab_b = oklch[1] * COLOUR_SINF(hue);
    float lms_cube_root[3] = {
        oklch[0] + 0.3963377774f * oklab_a + 0.2158037573f * oklab_b,
        oklch[0] - 0.1055613458f * oklab_a - 0.0638541728f * oklab_b,
        oklch[0] - 0.0894841775f * oklab_a - 1.2914855480f * oklab_b,
    };
    float lms[3] = {0};
    for (int i = 0; i < 3; i += 1) lms[i] = lms_cube_root[i] * lms_cube_root[i] * lms_cube_root[i];

    float linear[3] = {
         4.0767416621f * lms[0] - 3.3077115913f * lms[1] + 0.2309699292f * lms[2],
        -1.2684380046f * lms[0] + 2.6097574011f * lms[1] - 0.3413193965f * lms[2],
        -0.0041960863f * lms[0] - 0.7034186147f * lms[1] + 1.7076147010f * lms[2],
    };
    float alpha = oklch[3] < 0 ? 0 : (oklch[3] > 1.f ? 1.f : oklch[3]);
    float srgb[4] = { 0, 0, 0, alpha };
    for (int i = 0; i < 3; i += 1) {
        float channel = linear[i] < 0 ? 0 : (linear[i] > 1.f ? 1.f : linear[i]);
        float encoded = channel <= 0.0031308f ? 12.92f * channel : 1.055f * COLOUR_EXPF(COLOUR_LOGF(channel) / 2.4f) - 0.055f;
        srgb[i] = encoded < 0 ? 0 : (encoded > 1.f ? 1.f : encoded);
    }

    unsigned packed = 0;
    for (int i = 0; i < 4; i += 1) packed = (packed << 8) | (unsigned)(srgb[i] * 255.f + 0.5f);
    return packed;
}


#endif // COLOUR_IMPLEMENTATION
