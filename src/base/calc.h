// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(CALC_H)
#define CALC_H


typedef struct { float x, y; } calc_V2;
typedef struct { float x, y, z; } calc_V3;
typedef struct { float x, y, z, w; } calc_V4;
typedef calc_V4 calc_Quat;

typedef union {
    float c[3][3];
    calc_V3 columns[3];
} calc_M3;

typedef union {
    float c[4][4];
    calc_V4 columns[4];
} calc_M4;

#define calc_v4_left(v) ((v).x)
#define calc_v4_top(v) ((v).y)
#define calc_v4_right(v) ((v).z)
#define calc_v4_bottom(v) ((v).w)

#define CALC_PI_F32 3.14159265358979f

#define CALC_FLT_MIN     1.17549435e-38f
#define CALC_FLT_MAX     3.40282347e+38f
#define CALC_FLT_EPSILON 1.19209290e-07f

#define CALC_DBL_MIN     2.2250738585072014e-308
#define CALC_DBL_MAX     1.7976931348623157e+308
#define CALC_DBL_EPSILON 2.2204460492503131e-16

#if !defined(CALC_FUNCTION)
    #define CALC_FUNCTION
#endif

CALC_FUNCTION double         calc_acos(double x);
CALC_FUNCTION float          calc_atan2f(float y, float x);
CALC_FUNCTION float          calc_atanf(float x);
CALC_FUNCTION double         calc_ceil(double x);
CALC_FUNCTION float          calc_ceilf(float x);
CALC_FUNCTION double         calc_cos(double x);
CALC_FUNCTION float          calc_cosf(float x);
CALC_FUNCTION float          calc_expf(float x);
CALC_FUNCTION unsigned short calc_f16_bits_from_f32(float value);
CALC_FUNCTION _Bool          calc_f32_difference_within_margin(float a, float b, float margin);
CALC_FUNCTION float          calc_f32_from_f16_bits(unsigned short half);
CALC_FUNCTION float          calc_f32_lerp(float a, float b, float amount);
CALC_FUNCTION float          calc_f32_stable_lerp(float a, float b, float k, float delta_time_seconds);
CALC_FUNCTION double         calc_floor(double x);
CALC_FUNCTION float          calc_floorf(float x);
CALC_FUNCTION double         calc_fmod(double x, double y);
CALC_FUNCTION float          calc_fmodf(float x, float y);
CALC_FUNCTION float          calc_frexpf(float x, int *exponent);
CALC_FUNCTION _Bool          calc_intersect_point_in_rectangle(calc_V2 point, calc_V4 rectangle);
CALC_FUNCTION _Bool          calc_is_power_of_2(unsigned long long x);
CALC_FUNCTION float          calc_logf(float x);
CALC_FUNCTION calc_M3        calc_m3_fill_diagonal(float value);
CALC_FUNCTION calc_M3        calc_m3_from_rotation_column_major(float radians, calc_V2 pivot);
CALC_FUNCTION calc_M3        calc_m3_inverse(calc_M3 m);
CALC_FUNCTION calc_M3        calc_m3_model_column_major(calc_V2 scale, float radians, calc_V2 pivot, calc_V2 post_translation);
CALC_FUNCTION calc_V3        calc_m3_mul_v3_column_major(calc_M3 m, calc_V3 v);
CALC_FUNCTION calc_M3        calc_m3_transpose(calc_M3 m);
CALC_FUNCTION calc_M4        calc_m4_fill_diagonal(float value);
CALC_FUNCTION calc_M4        calc_m4_from_m3_affine_column_major(calc_M3 m);
CALC_FUNCTION calc_M4        calc_m4_from_rectangle_to_quad_column_major(calc_V4 rectangle, const calc_V2 quad[4]);
CALC_FUNCTION calc_M4        calc_m4_from_rotation_column_major(calc_V3 axis, float angle);
CALC_FUNCTION calc_M4        calc_m4_from_top_left_m3(calc_M3 m);
CALC_FUNCTION calc_M4        calc_m4_from_translation_column_major(calc_V3 translation);
CALC_FUNCTION calc_M4        calc_m4_inverse(calc_M4 m);
CALC_FUNCTION calc_M4        calc_m4_look_at_column_major(calc_V3 eye, calc_V3 centre, calc_V3 up_direction);
CALC_FUNCTION calc_M4        calc_m4_mul_m4_column_major(calc_M4 a, calc_M4 b);
CALC_FUNCTION calc_V4        calc_m4_mul_v4_column_major(calc_M4 m, calc_V4 v);
CALC_FUNCTION calc_M4        calc_m4_perspective_projection_column_major(float fov_vertical_radians, float width_over_height, float range_near, float range_far);
CALC_FUNCTION calc_M4        calc_m4_transpose(calc_M4 m);
CALC_FUNCTION double         calc_pow(double x, double e);
CALC_FUNCTION calc_Quat      calc_quat_from_rotation(calc_V3 axis, float angle);
CALC_FUNCTION calc_Quat      calc_quat_mul_quat(calc_Quat a, calc_Quat b);
CALC_FUNCTION calc_V3        calc_quat_rotate_v3(calc_Quat q, calc_V3 v);
CALC_FUNCTION float          calc_radians_from_degrees(float degrees);
CALC_FUNCTION double         calc_round(double x);
CALC_FUNCTION float          calc_roundf(float x);
CALC_FUNCTION double         calc_sin(double x);
CALC_FUNCTION float          calc_sinf(float x);
CALC_FUNCTION double         calc_sqrt(double x);
CALC_FUNCTION float          calc_sqrtf(float x);
CALC_FUNCTION float          calc_tanf(float x);
CALC_FUNCTION float          calc_tanhf(float x);
CALC_FUNCTION calc_V2        calc_v2(float value);
CALC_FUNCTION calc_V2        calc_v2_add(calc_V2 a, calc_V2 b);
CALC_FUNCTION float          calc_v2_cross(calc_V2 a, calc_V2 b);
CALC_FUNCTION _Bool          calc_v2_difference_within_margin(calc_V2 a, calc_V2 b, float margin);
CALC_FUNCTION calc_V2        calc_v2_div(calc_V2 a, calc_V2 b);
CALC_FUNCTION float          calc_v2_dot(calc_V2 a, calc_V2 b);
CALC_FUNCTION float          calc_v2_len(calc_V2 v);
CALC_FUNCTION float          calc_v2_len_squared(calc_V2 v);
CALC_FUNCTION calc_V2        calc_v2_lerp(calc_V2 a, calc_V2 b, float amount);
CALC_FUNCTION calc_V2        calc_v2_max(calc_V2 a, calc_V2 b);
CALC_FUNCTION calc_V2        calc_v2_min(calc_V2 a, calc_V2 b);
CALC_FUNCTION calc_V2        calc_v2_mul(calc_V2 a, calc_V2 b);
CALC_FUNCTION calc_V2        calc_v2_norm(calc_V2 v);
CALC_FUNCTION calc_V2        calc_v2_reciprocal(calc_V2 v);
CALC_FUNCTION calc_V2        calc_v2_rotate(calc_V2 v, float angle_radians);
CALC_FUNCTION calc_V2        calc_v2_round(calc_V2 v);
CALC_FUNCTION calc_V2        calc_v2_round_down(calc_V2 v);
CALC_FUNCTION calc_V2        calc_v2_scale(calc_V2 v, float s);
CALC_FUNCTION calc_V2        calc_v2_stable_lerp(calc_V2 a, calc_V2 b, float k, float delta_time_seconds);
CALC_FUNCTION calc_V2        calc_v2_sub(calc_V2 a, calc_V2 b);
CALC_FUNCTION calc_V3        calc_v3_add(calc_V3 a, calc_V3 b);
CALC_FUNCTION calc_V3        calc_v3_cross(calc_V3 a, calc_V3 b);
CALC_FUNCTION _Bool          calc_v3_difference_within_margin(calc_V3 a, calc_V3 b, float margin);
CALC_FUNCTION float          calc_v3_dot(calc_V3 a, calc_V3 b);
CALC_FUNCTION calc_V3        calc_v3_forward_from_view_column_major(calc_M4 view);
CALC_FUNCTION float          calc_v3_len(calc_V3 v);
CALC_FUNCTION float          calc_v3_len_squared(calc_V3 v);
CALC_FUNCTION calc_V3        calc_v3_lerp(calc_V3 a, calc_V3 b, float amount);
CALC_FUNCTION calc_V3        calc_v3_neg(calc_V3 v);
CALC_FUNCTION calc_V3        calc_v3_norm(calc_V3 v);
CALC_FUNCTION calc_V3        calc_v3_right_from_view_column_major(calc_M4 view);
CALC_FUNCTION calc_V3        calc_v3_scale(calc_V3 v, float s);
CALC_FUNCTION calc_V3        calc_v3_sub(calc_V3 a, calc_V3 b);
CALC_FUNCTION calc_V3        calc_v3_unproject_column_major(calc_V3 pos, calc_M4 view_projection);
CALC_FUNCTION calc_V3        calc_v3_up_from_view_column_major(calc_M4 view);
CALC_FUNCTION calc_V4        calc_v4_add(calc_V4 a, calc_V4 b);
CALC_FUNCTION _Bool          calc_v4_difference_within_margin(calc_V4 a, calc_V4 b, float margin);
CALC_FUNCTION float          calc_v4_dot(calc_V4 a, calc_V4 b);
CALC_FUNCTION calc_V4        calc_v4_lerp(calc_V4 a, calc_V4 b, float amount);
CALC_FUNCTION calc_V4        calc_v4_round(calc_V4 v);
CALC_FUNCTION calc_V4        calc_v4_scale(calc_V4 v, float s);
CALC_FUNCTION calc_V4        calc_v4_stable_lerp(calc_V4 a, calc_V4 b, float k, float delta_time_seconds);
CALC_FUNCTION calc_V4        calc_v4_sub(calc_V4 a, calc_V4 b);
CALC_FUNCTION calc_V3        calc_v4_xyz(calc_V4 v);
CALC_FUNCTION calc_V4        calc_v4v(calc_V3 xyz, float w);


#endif // CALC_H


#if defined(CALC_IMPLEMENTATION)


#if defined(_MSC_VER) && !defined(__clang__) && defined(_M_X64)
    #define CALC__SQRT_USES_MSVC_SSE2_INTRINSICS 1
#else
    #define CALC__SQRT_USES_MSVC_SSE2_INTRINSICS 0
#endif

#if defined(__clang__) && (defined(__SSE2__) || (defined(__ARM_FP) && (__ARM_FP & 8)) || defined(__wasm__))
    #define CALC__SQRT_USES_CLANG_BUILTIN 1
#else
    #define CALC__SQRT_USES_CLANG_BUILTIN 0
#endif

#if defined(__clang__) && (defined(__SSE__) || (defined(__ARM_FP) && (__ARM_FP & 4)) || defined(__wasm__))
    #define CALC__SQRTF_USES_CLANG_BUILTIN 1
#else
    #define CALC__SQRTF_USES_CLANG_BUILTIN 0
#endif

#if CALC__SQRT_USES_MSVC_SSE2_INTRINSICS
    #if !defined(_INCLUDED_MM2) && !defined(INTRINSIC_M128_DECLARED)
        #define INTRINSIC_M128_DECLARED
        typedef union __declspec(intrin_type) __declspec(align(16)) __m128 {
            float m128_f32[4];
            unsigned __int64 m128_u64[2];
            __int8 m128_i8[16];
            __int16 m128_i16[8];
            __int32 m128_i32[4];
            __int64 m128_i64[2];
            unsigned __int8 m128_u8[16];
            unsigned __int16 m128_u16[8];
            unsigned __int32 m128_u32[4];
        } __m128;
    #endif
    #if !defined(_INCLUDED_EMM) && !defined(INTRINSIC_M128D_DECLARED)
        #define INTRINSIC_M128D_DECLARED
        typedef struct __declspec(intrin_type) __declspec(align(16)) __m128d {
            double m128d_f64[2];
        } __m128d;
    #endif
    extern float   _mm_cvtss_f32(__m128 a);
    extern double  _mm_cvtsd_f64(__m128d a);
    extern __m128  _mm_set_ss(float a);
    extern __m128d _mm_set_sd(double a);
    extern __m128  _mm_sqrt_ss(__m128 a);
    extern __m128d _mm_sqrt_sd(__m128d a, __m128d b);
#endif


#if !defined(CALC_ASSERT)
    #include <assert.h>
    #define CALC_ASSERT assert
#endif

#if !defined(CALC_COSF)
    #define CALC_COSF calc_cosf
#endif

#if !defined(CALC_EXPF)
    #define CALC_EXPF calc_expf
#endif

#if !defined(CALC_FABSF)
    #define CALC_FABSF calc__fabsf
    static inline float calc__fabsf(float x) { return x < 0 ? -x : x; }
#endif

#if !defined(CALC_ROUNDF)
    #define CALC_ROUNDF calc_roundf
#endif

#if !defined(CALC_SINF)
    #define CALC_SINF calc_sinf
#endif

#if !defined(CALC_SQRTF)
    #define CALC_SQRTF calc_sqrtf
#endif

#if !defined(CALC_TANF)
    #define CALC_TANF calc_tanf
#endif

#define CALC__I64_MAX 9223372036854775807LL
#define CALC__I64_MIN (-CALC__I64_MAX - 1)
#define CALC__PI_F64 3.14159265358979323846

CALC_FUNCTION double calc_acos(double x) {
    // Caller must clamp.
    CALC_ASSERT(-1.0 <= x);
    CALC_ASSERT(x <= 1.0);

    double negate = x < 0 ? 1.0 : 0;
    x = x < 0 ? -x : x;
    double r = -0.0187293;
    r = r * x + 0.0742610;
    r = r * x - 0.2121144;
    r = r * x + 1.5707288;
    r *= calc_sqrt(1.0 - x);

    return negate * 3.14159265358979 + (1.0 - 2.0 * negate) * r;
}

CALC_FUNCTION float calc_atan2f(float y, float x) {
    if (x == 0.f) return y >= 0 ? 1.57079632f : -1.57079632f;
    float r = calc_atanf(y/x);
    if (x < 0) r += y >= 0 ? 3.14159265f : -3.14159265f;
    return r;
}

CALC_FUNCTION float calc_atanf(float x) {
    _Bool negative = x < 0;
    if (negative) x = -x;

    _Bool inverse = x > 1.f;
    if (inverse) x = 1.f / x;

    float x2 = x*x;
    float r = x * (0.9998660f + x2 * (-0.3302995f + x2 * (0.1801410f + x2 * (-0.0851330f + x2 * 0.0208351f))));
    if (inverse) r = 1.57079632f - r;
    if (negative) r = -r;
    return r;
}

CALC_FUNCTION double calc_ceil(double x) {
    CALC_ASSERT((double)CALC__I64_MIN <= x && x <= (double)CALC__I64_MAX);
    long long as_i64 = (long long)x;
    double result = (double)as_i64 + (double)(x > (double)as_i64);
    return result;
}

CALC_FUNCTION float calc_ceilf(float x) {
    CALC_ASSERT((float)CALC__I64_MIN <= x && x <= (float)CALC__I64_MAX);
    long long as_i64 = (long long)x;
    float result = (float)as_i64 + (float)(x > (float)as_i64);
    return result;
}

CALC_FUNCTION double calc_cos(double x) {
    static const double TAU = 6.2831853071795862;
    x -= TAU * calc_round(x * (1.0 / TAU));

    if (x < 0) x = -x;

    double sign = 1.0;
    if (x > CALC__PI_F64 * 0.5) {
        x = CALC__PI_F64 - x;
        sign = -1.0;
    }

    double x2 = x * x;
    double r = -1.0 / 3628800.0;
    r = r * x2 + 1.0 / 40320.0;
    r = r * x2 - 1.0 / 720.0;
    r = r * x2 + 1.0 / 24.0;
    r = r * x2 - 0.5;
    r = r * x2 + 1.0;
    return sign * r;
}

CALC_FUNCTION float calc_cosf(float x) {
    return calc_sinf(x + 1.57079632f);
}

CALC_FUNCTION float calc_expf(float x) {
    if (x >  88.f) return 3.40282347e+38f;
    if (x < -88.f) return 0;

    // e^x = 2^n * 2^f, where t = x*log2(e)
    float t = x * 1.44269504f;
    int n = (int)t;
    float f = t - (float)n;

    // 2^f on [0,1] via Taylor of e^(f*ln2)
    float p = 1.f + f * (0.69314718f + f * (0.24022651f + f * (0.05550411f + f * (0.00961812f + f * 0.00133336f))));

    // multiply by 2^n by stuffing n into the f32 exponent
    union { int bits; float floating; } scale = { .bits = (n + 127) << 23 };

    return p * scale.floating;
}

CALC_FUNCTION unsigned short calc_f16_bits_from_f32(float value) {
    union { float floating; unsigned bits; } value_bits = { .floating = value };
    unsigned bits = value_bits.bits;
    int exponent = (int)((bits >> 23) & 0xff) - 127 + 15;
    unsigned sign = (bits >> 16) & 0x8000;
    unsigned short half = (unsigned short)sign;
    if (exponent > 0) {
        CALC_ASSERT(exponent < 31);
        unsigned mantissa = bits & 0x7fffff;
        unsigned half_mantissa = mantissa >> 13;
        unsigned remainder = mantissa & 0x1fff;
        _Bool is_tie_above_odd = remainder == 0x1000 && (half_mantissa & 1);
        _Bool rounds_up = remainder > 0x1000 || is_tie_above_odd;
        unsigned rounded = (((unsigned)exponent << 10) | half_mantissa) + rounds_up;
        CALC_ASSERT(rounded < 0x7c00);
        half = (unsigned short)(sign | rounded);
    }
    return half;
}

CALC_FUNCTION _Bool calc_f32_difference_within_margin(float a, float b, float margin) {
    _Bool result = CALC_FABSF(a - b) <= margin;
    return result;
}

CALC_FUNCTION float calc_f32_from_f16_bits(unsigned short half) {
    unsigned exponent = ((unsigned)half >> 10) & 0x1f;
    unsigned sign = (unsigned)(half & 0x8000) << 16;
    union { unsigned bits; float floating; } value = { .bits = sign };
    if (exponent != 0) {
        unsigned mantissa = (unsigned)half & 0x3ff;
        value.bits = sign | ((exponent - 15 + 127) << 23) | (mantissa << 13);
    }
    return value.floating;
}

CALC_FUNCTION float calc_f32_lerp(float a, float b, float amount) { return a + amount * (b - a); }

CALC_FUNCTION float calc_f32_stable_lerp(float a, float b, float k, float delta_time_seconds) {
	// Courtesy of GingerBill's BSC talk, this is framerate-independent lerping:
	// a += (b - a) * (1.0 - exp(-k * dt))
    float lerp_amount = 1.f - CALC_EXPF(-k * delta_time_seconds);
    float result = a + (b - a) * lerp_amount;
    return result;
}

CALC_FUNCTION double calc_floor(double x) {
    CALC_ASSERT((double)CALC__I64_MIN <= x && x <= (double)CALC__I64_MAX);
    long long as_i64 = (long long)x;
    double result = (double)as_i64 - (double)(x < (double)as_i64);
    return result;
}

CALC_FUNCTION float calc_floorf(float x) {
    CALC_ASSERT((float)CALC__I64_MIN <= x && x <= (float)CALC__I64_MAX);
    long long as_i64 = (long long)x;
    float result = (float)as_i64 - (float)(x < (float)as_i64);
    return result;
}

CALC_FUNCTION double calc_fmod(double x, double y) {
    double dividend = x / y;
    CALC_ASSERT((double)CALC__I64_MIN <= dividend && dividend <= (double)CALC__I64_MAX);
    return x - (double)(long long)dividend * y;
}

CALC_FUNCTION float calc_fmodf(float x, float y) {
    float dividend = x / y;
    CALC_ASSERT((float)CALC__I64_MIN <= dividend && dividend <= (float)CALC__I64_MAX);
    return x - (float)(long long)dividend * y;
}

CALC_FUNCTION float calc_frexpf(float x, int *exponent) {
    union { float floating; unsigned bits; } value = { .floating = x };

    int biased_exponent = (value.bits >> 23) & 0xff;

    *exponent = biased_exponent - 126;
    value.bits = (value.bits & 0x807fffff) | (126 << 23);

    return value.floating;
}

CALC_FUNCTION _Bool calc_intersect_point_in_rectangle(calc_V2 point, calc_V4 rectangle) {
    _Bool result = 1;
    result = result && calc_v4_left(rectangle) < point.x && point.x < calc_v4_right(rectangle);
    result = result && calc_v4_top(rectangle) < point.y && point.y < calc_v4_bottom(rectangle);
    return result;
}

CALC_FUNCTION _Bool calc_is_power_of_2(unsigned long long x) {
    return (x & (x - 1)) == 0;
}

CALC_FUNCTION float calc_logf(float x) {
    int exponent = 0;
    float mantissa = calc_frexpf(x, &exponent);
    if (mantissa < 0.5f) {
        mantissa *= 2.f;
        exponent -= 1;
    }

    float ratio = (mantissa - 1.f) / (mantissa + 1.f);
    float ratio2 = ratio * ratio;
    float log_mantissa = ratio * (2.f + ratio2 * (0.6667f + ratio2 * 0.4f));

    float ln2 = 0.6931472f;
    return log_mantissa + (float)exponent * ln2;
}

CALC_FUNCTION calc_M3 calc_m3_fill_diagonal(float value) {
    calc_M3 result = { .c = { [0][0] = value, [1][1] = value, [2][2] = value } };
    return result;
}

CALC_FUNCTION calc_M3 calc_m3_from_rotation_column_major(float radians, calc_V2 pivot) {
    return calc_m3_model_column_major((calc_V2){ .x = 1.f, .y = 1.f }, radians, pivot, (calc_V2){0});
}

CALC_FUNCTION calc_M3 calc_m3_inverse(calc_M3 m) {
    calc_M3 cross = { .columns = {
        [0] = calc_v3_cross(m.columns[1], m.columns[2]),
        [1] = calc_v3_cross(m.columns[2], m.columns[0]),
        [2] = calc_v3_cross(m.columns[0], m.columns[1]),
    } };

    float inverse_determinant = 1.f / calc_v3_dot(cross.columns[2], m.columns[2]);

    calc_M3 result = { .columns = {
        [0] = calc_v3_scale(cross.columns[0], inverse_determinant),
        [1] = calc_v3_scale(cross.columns[1], inverse_determinant),
        [2] = calc_v3_scale(cross.columns[2], inverse_determinant),
    } };

    result = calc_m3_transpose(result);
    return result;
}

CALC_FUNCTION calc_M3 calc_m3_model_column_major(calc_V2 scale, float radians, calc_V2 pivot, calc_V2 post_translation) {
    float cos_value = CALC_COSF(radians);
    float a = cos_value * scale.x;
    float sin_value = CALC_SINF(radians);
    float b = sin_value * scale.x;
    float c = -sin_value * scale.y;
    float d = cos_value * scale.y;

    calc_V2 a_pivot = { .x = a * pivot.x + c * pivot.y, .y = b * pivot.x + d * pivot.y };
    calc_V2 translation = calc_v2_sub(pivot, a_pivot);
    translation = calc_v2_add(translation, post_translation);

    calc_M3 result = { .c = {
        [0][0] = a,
        [0][1] = b,

        [1][0] = c,
        [1][1] = d,

        [2][0] = translation.x,
        [2][1] = translation.y,
        [2][2] = 1.f,
    } };

    return result;
}

CALC_FUNCTION calc_V3 calc_m3_mul_v3_column_major(calc_M3 m, calc_V3 v) {
    return (calc_V3){
        .x = calc_v3_dot(v, (calc_V3){ .x = m.c[0][0], .y = m.c[1][0], .z = m.c[2][0] }),
        .y = calc_v3_dot(v, (calc_V3){ .x = m.c[0][1], .y = m.c[1][1], .z = m.c[2][1] }),
        .z = calc_v3_dot(v, (calc_V3){ .x = m.c[0][2], .y = m.c[1][2], .z = m.c[2][2] }),
    };
}

CALC_FUNCTION calc_M3 calc_m3_transpose(calc_M3 m) {
    calc_M3 result = m;
    result.c[0][1] = m.c[1][0];
    result.c[0][2] = m.c[2][0];
    result.c[1][0] = m.c[0][1];
    result.c[1][2] = m.c[2][1];
    result.c[2][1] = m.c[1][2];
    result.c[2][0] = m.c[0][2];
    return result;
}

CALC_FUNCTION calc_M4 calc_m4_fill_diagonal(float value) {
    return (calc_M4){ .c = { [0][0] = value, [1][1] = value, [2][2] = value, [3][3] = value } };
}

CALC_FUNCTION calc_M4 calc_m4_from_m3_affine_column_major(calc_M3 m) {
    calc_M4 result = { .c = {
        [0][0] = m.c[0][0],
        [0][1] = m.c[0][1],

        [1][0] = m.c[1][0],
        [1][1] = m.c[1][1],

        [2][2] = 1.f,

        [3][0] = m.c[2][0],
        [3][1] = m.c[2][1],
        [3][3] = 1.f,
    } };
    return result;
}

CALC_FUNCTION calc_M4 calc_m4_from_rectangle_to_quad_column_major(calc_V4 rectangle, const calc_V2 quad[4]) {
    float sum_x = quad[0].x - quad[1].x + quad[2].x - quad[3].x;
    float sum_y = quad[0].y - quad[1].y + quad[2].y - quad[3].y;
    float delta_x_1 = quad[1].x - quad[2].x;
    float delta_x_2 = quad[3].x - quad[2].x;
    float delta_y_1 = quad[1].y - quad[2].y;
    float delta_y_2 = quad[3].y - quad[2].y;
    float denominator = delta_x_1 * delta_y_2 - delta_y_1 * delta_x_2;
    _Bool is_degenerate = -1e-12f < denominator && denominator < 1e-12f;
    float g = is_degenerate ? 0 : (sum_x * delta_y_2 - sum_y * delta_x_2) / denominator;
    float h = is_degenerate ? 0 : (delta_x_1 * sum_y - delta_y_1 * sum_x) / denominator;

    calc_M4 quad_from_unit_square = { .c = {
        [0][0] = quad[1].x - quad[0].x + g * quad[1].x,
        [0][1] = quad[1].y - quad[0].y + g * quad[1].y,
        [0][3] = g,
        [1][0] = quad[3].x - quad[0].x + h * quad[3].x,
        [1][1] = quad[3].y - quad[0].y + h * quad[3].y,
        [1][3] = h,
        [3][0] = quad[0].x,
        [3][1] = quad[0].y,
        [3][3] = 1.f,
    } };

    float width = rectangle.z - rectangle.x;
    float height = rectangle.w - rectangle.y;
    calc_M4 unit_square_from_rectangle = { .c = {
        [0][0] = 1.f / width,
        [1][1] = 1.f / height,
        [2][2] = 1.f,
        [3][0] = -rectangle.x / width,
        [3][1] = -rectangle.y / height,
        [3][3] = 1.f,
    } };

    calc_M4 result = calc_m4_mul_m4_column_major(quad_from_unit_square, unit_square_from_rectangle);
    return result;
}

CALC_FUNCTION calc_M4 calc_m4_from_rotation_column_major(calc_V3 axis, float angle) {
    axis = calc_v3_norm(axis);

    float sin_theta = CALC_SINF(angle);
    float cos_theta = CALC_COSF(angle);
    float cos_value = 1.f - cos_theta;

    return (calc_M4){ .c = {
        [0][0] = (axis.x * axis.x * cos_value) + cos_theta,
        [0][1] = (axis.x * axis.y * cos_value) + (axis.z * sin_theta),
        [0][2] = (axis.x * axis.z * cos_value) - (axis.y * sin_theta),

        [1][0] = (axis.y * axis.x * cos_value) - (axis.z * sin_theta),
        [1][1] = (axis.y * axis.y * cos_value) + cos_theta,
        [1][2] = (axis.y * axis.z * cos_value) + (axis.x * sin_theta),

        [2][0] = (axis.z * axis.x * cos_value) + (axis.y * sin_theta),
        [2][1] = (axis.z * axis.y * cos_value) - (axis.x * sin_theta),
        [2][2] = (axis.z * axis.z * cos_value) + cos_theta,

        [3][3] = 1.f,
    } };
}

CALC_FUNCTION calc_M4 calc_m4_from_top_left_m3(calc_M3 m) {
    calc_M4 result = {0};
    for (int column = 0; column < 3; column += 1) for (int row = 0; row < 3; row += 1) {
        result.c[column][row] = m.c[column][row];
    }
    return result;
}

CALC_FUNCTION calc_M4 calc_m4_from_translation_column_major(calc_V3 translation) {
    calc_M4 result = calc_m4_fill_diagonal(1.f);
    result.c[3][0] = translation.x;
    result.c[3][1] = translation.y;
    result.c[3][2] = translation.z;
    return result;
}

CALC_FUNCTION calc_M4 calc_m4_inverse(calc_M4 m) {
    calc_V4 *cols = m.columns;

    calc_V3 cross_0_1 = calc_v3_cross(calc_v4_xyz(cols[0]), calc_v4_xyz(cols[1]));
    calc_V3 cross_2_3 = calc_v3_cross(calc_v4_xyz(cols[2]), calc_v4_xyz(cols[3]));
    calc_V3 sub_1_0 = calc_v3_sub(calc_v3_scale(calc_v4_xyz(cols[0]), cols[1].w), calc_v3_scale(calc_v4_xyz(cols[1]), cols[0].w));
    calc_V3 sub_3_2 = calc_v3_sub(calc_v3_scale(calc_v4_xyz(cols[2]), cols[3].w), calc_v3_scale(calc_v4_xyz(cols[3]), cols[2].w));

    float inv_det = 1.0f / (calc_v3_dot(cross_0_1, sub_3_2) + calc_v3_dot(cross_2_3, sub_1_0));
    cross_0_1 = calc_v3_scale(cross_0_1, inv_det);
    cross_2_3 = calc_v3_scale(cross_2_3, inv_det);
    sub_1_0 = calc_v3_scale(sub_1_0, inv_det);
    sub_3_2 = calc_v3_scale(sub_3_2, inv_det);

    return calc_m4_transpose((calc_M4){ .columns = {
        [0] = calc_v4v(calc_v3_add(calc_v3_cross(calc_v4_xyz(cols[1]), sub_3_2), calc_v3_scale(cross_2_3, cols[1].w)), -calc_v3_dot(calc_v4_xyz(cols[1]), cross_2_3)),
        [1] = calc_v4v(calc_v3_sub(calc_v3_cross(sub_3_2, calc_v4_xyz(cols[0])), calc_v3_scale(cross_2_3, cols[0].w)),  calc_v3_dot(calc_v4_xyz(cols[0]), cross_2_3)),
        [2] = calc_v4v(calc_v3_add(calc_v3_cross(calc_v4_xyz(cols[3]), sub_1_0), calc_v3_scale(cross_0_1, cols[3].w)), -calc_v3_dot(calc_v4_xyz(cols[3]), cross_0_1)),
        [3] = calc_v4v(calc_v3_sub(calc_v3_cross(sub_1_0, calc_v4_xyz(cols[2])), calc_v3_scale(cross_0_1, cols[2].w)),  calc_v3_dot(calc_v4_xyz(cols[2]), cross_0_1)),
    } });
}

CALC_FUNCTION calc_M4 calc_m4_look_at_column_major(calc_V3 eye, calc_V3 centre, calc_V3 up_direction) {
    calc_V3 forward = calc_v3_norm(calc_v3_sub(centre, eye));
    calc_V3 right   = calc_v3_norm(calc_v3_cross(forward, up_direction));
    calc_V3 up      = calc_v3_cross(right, forward);

    return (calc_M4){ .c = {
        [0][0] =    right.x,
        [0][1] =       up.x,
        [0][2] = -forward.x,

        [1][0] =    right.y,
        [1][1] =       up.y,
        [1][2] = -forward.y,

        [2][0] =    right.z,
        [2][1] =       up.z,
        [2][2] = -forward.z,

        [3][0] = -calc_v3_dot(right,   eye),
        [3][1] = -calc_v3_dot(up,      eye),
        [3][2] =  calc_v3_dot(forward, eye),
        [3][3] =  1.f,
    } };
}

CALC_FUNCTION calc_M4 calc_m4_mul_m4_column_major(calc_M4 a, calc_M4 b) {
    calc_M4 result = {0};
    for (int col = 0; col < 4; col += 1) for (int row = 0; row < 4; row += 1) {
        float sum = 0;
        for (int pos = 0; pos < 4; pos += 1) sum += a.c[pos][row] * b.c[col][pos];
        result.c[col][row] = sum;
    }
    return result;
}

CALC_FUNCTION calc_V4 calc_m4_mul_v4_column_major(calc_M4 m, calc_V4 v) {
    return (calc_V4){
        .x = calc_v4_dot(v, (calc_V4){ .x = m.c[0][0], .y = m.c[1][0], .z = m.c[2][0], .w = m.c[3][0] }),
        .y = calc_v4_dot(v, (calc_V4){ .x = m.c[0][1], .y = m.c[1][1], .z = m.c[2][1], .w = m.c[3][1] }),
        .z = calc_v4_dot(v, (calc_V4){ .x = m.c[0][2], .y = m.c[1][2], .z = m.c[2][2], .w = m.c[3][2] }),
        .w = calc_v4_dot(v, (calc_V4){ .x = m.c[0][3], .y = m.c[1][3], .z = m.c[2][3], .w = m.c[3][3] }),
    };
}

CALC_FUNCTION calc_M4 calc_m4_perspective_projection_column_major(float fov_vertical_radians, float width_over_height, float range_near, float range_far) {
    float cot = 1.f / CALC_TANF(fov_vertical_radians / 2.f);
    return (calc_M4){ .c = {
        [0][0] = cot / width_over_height,
        [1][1] = cot,
        [2][2] = (range_near + range_far) / (range_near - range_far),
        [2][3] = -1.f,
        [3][2] = (2.f * range_near * range_far) / (range_near - range_far),
    } };
}

CALC_FUNCTION calc_M4 calc_m4_transpose(calc_M4 m) {
    calc_M4 result = {0};
    for (int i = 0; i < 4; i += 1) for (int j = 0; j < 4; j += 1) {
        result.c[i][j] = m.c[j][i];
    }
    return result;
}

CALC_FUNCTION double calc_pow(double x, double e) {
    typedef union {
        unsigned long long bits;
        double floating;
    } Double_Bits;

    if (e == 0.0) return 1;
    Double_Bits infinity = { .bits = 0x7ff0000000000000 };
    if (x == 0.0) return e > 0 ? 0 : infinity.floating;
    double two_to_53 = 9007199254740992.0;
    double e_magnitude = e < 0 ? -e : e;
    _Bool e_is_exact_in_i64 = e_magnitude < two_to_53;
    _Bool e_is_integer = !e_is_exact_in_i64 || e - (double)(long long)e == 0.0;
    if (x < 0 && !e_is_integer) return (Double_Bits){ .bits = 0x7ff8000000000000 }.floating;

    double result = 0;
    _Bool result_is_known = 0;
    if (e_is_integer && e_magnitude <= 64) {
        double power = 1, base = x;
        for (unsigned long long remaining_bits = (unsigned long long)e_magnitude; remaining_bits != 0; remaining_bits >>= 1) {
            if (remaining_bits & 1) power *= base;
            base *= base;
        }
        if (e < 0) power = 1 / power;
        result = power;
        _Bool power_is_finite = power - power == 0.0;
        result_is_known = power_is_finite && power != 0.0;
    }

    if (!result_is_known) {
        union { double floating; unsigned long long bits; } mantissa = { .floating = x < 0 ? -x : x };
        long long exponent = (long long)((mantissa.bits >> 52) & 0x7ff);
        if (exponent == 0) {
            double two_to_54 = 18014398509481984.0;
            mantissa.floating *= two_to_54;
            exponent = (long long)((mantissa.bits >> 52) & 0x7ff) - 54;
        }
        exponent -= 1023;
        mantissa.bits = (mantissa.bits & 0x000fffffffffffff) | 0x3ff0000000000000;
        if (mantissa.floating > 1.4142135623730951) {
            mantissa.floating *= 0.5;
            exponent += 1;
        }

        double s = (mantissa.floating - 1) / (mantissa.floating + 1);
        double s2 = s * s;
        double atanh_series = 1.0/21;
        atanh_series = atanh_series * s2 + 1.0/19;
        atanh_series = atanh_series * s2 + 1.0/17;
        atanh_series = atanh_series * s2 + 1.0/15;
        atanh_series = atanh_series * s2 + 1.0/13;
        atanh_series = atanh_series * s2 + 1.0/11;
        atanh_series = atanh_series * s2 + 1.0/9;
        atanh_series = atanh_series * s2 + 1.0/7;
        atanh_series = atanh_series * s2 + 1.0/5;
        atanh_series = atanh_series * s2 + 1.0/3;
        atanh_series = atanh_series * s2 + 1;
        double ln2_high = 6.93147180369123816490e-01;
        double ln_x_high = (double)exponent * ln2_high;
        double y_high = e * ln_x_high;
        double ln2_low = 1.90821492927058770002e-10;
        double ln_x_low = 2 * s * atanh_series + (double)exponent * ln2_low;
        double y_low = e * ln_x_low;
        if (exponent != 0 && e_magnitude < 1e300) {
            double veltkamp_split = 134217729.0;
            double ln_x_scaled = ln_x_high * veltkamp_split;
            double ln_x_part_high = ln_x_scaled - (ln_x_scaled - ln_x_high);
            double ln_x_part_low = ln_x_high - ln_x_part_high;
            double e_scaled = e * veltkamp_split;
            double e_part_high = e_scaled - (e_scaled - e);
            double y_high_error = e_part_high * ln_x_part_high - y_high;
            y_high_error += e_part_high * ln_x_part_low;
            double e_part_low = e - e_part_high;
            y_high_error += e_part_low * ln_x_part_high;
            y_high_error += e_part_low * ln_x_part_low;
            y_low += y_high_error;
        }

        double y = y_high + y_low;
        if (y > 709.782712893384) result = infinity.floating;
        else if (y >= -745.1332191019412) {
            double log2_of_e = 1.4426950408889634;
            long long n = (long long)(y * log2_of_e + (y < 0 ? -0.5 : 0.5));
            double r = (y_high - (double)n * ln2_high) + (y_low - (double)n * ln2_low);

            double exp_r = 1.0/6227020800;
            exp_r = exp_r * r + 1.0/479001600;
            exp_r = exp_r * r + 1.0/39916800;
            exp_r = exp_r * r + 1.0/3628800;
            exp_r = exp_r * r + 1.0/362880;
            exp_r = exp_r * r + 1.0/40320;
            exp_r = exp_r * r + 1.0/5040;
            exp_r = exp_r * r + 1.0/720;
            exp_r = exp_r * r + 1.0/120;
            exp_r = exp_r * r + 1.0/24;
            exp_r = exp_r * r + 1.0/6;
            exp_r = exp_r * r + 1.0/2;
            exp_r = exp_r * r + 1;
            exp_r = exp_r * r + 1;

            long long n_first_half = n / 2;
            union { unsigned long long bits; double floating; } scale_first = { .bits = (unsigned long long)(n_first_half + 1023) << 52 };
            union { unsigned long long bits; double floating; } scale_second = { .bits = (unsigned long long)(n - n_first_half + 1023) << 52 };
            result = exp_r * scale_first.floating * scale_second.floating;
        }

        _Bool e_is_odd = e_is_exact_in_i64 && ((long long)e & 1);
        if (x < 0 && e_is_odd) result = -result;
    }
    return result;
}

CALC_FUNCTION calc_Quat calc_quat_from_rotation(calc_V3 axis, float angle) {
    float half_angle = angle / 2.f;
    float sin_half_angle = CALC_SINF(half_angle);
    return (calc_Quat){
        .x = axis.x * sin_half_angle,
        .y = axis.y * sin_half_angle,
        .z = axis.z * sin_half_angle,
        .w = CALC_COSF(half_angle),
    };
}

CALC_FUNCTION calc_Quat calc_quat_mul_quat(calc_Quat a, calc_Quat b) {
    return (calc_Quat){
        .x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        .y = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        .z = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
        .w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
    };
}

CALC_FUNCTION calc_V3 calc_quat_rotate_v3(calc_Quat q, calc_V3 v) {
    calc_Quat qv = { .x = v.x, .y = v.y, .z = v.z };
    calc_Quat q_conjugate = (calc_Quat){ .x = -q.x, .y = -q.y, .z = -q.z, .w = q.w };
    calc_Quat result_as_quat = calc_quat_mul_quat(calc_quat_mul_quat(q, qv), q_conjugate);
    return calc_v4_xyz(result_as_quat);
}

CALC_FUNCTION float calc_radians_from_degrees(float degrees) { return degrees * CALC_PI_F32 / 180.f; }

CALC_FUNCTION double calc_round(double x) {
    if (x >= 0) return calc_floor(x + 0.5);
    else return calc_ceil(x - 0.5);
}

CALC_FUNCTION float calc_roundf(float x) {
    if (x >= 0) return calc_floorf(x + 0.5f);
    else return calc_ceilf(x - 0.5f);
}

CALC_FUNCTION double calc_sin(double x) {
    return calc_cos(x - CALC__PI_F64 * 0.5);
}

CALC_FUNCTION float calc_sinf(float x) {
    float t = x * (1.f / 6.28318530f);
    t -= calc_floorf(t); // [0, 1) representing [0, 2pi)
    float sign = 1.f;

    if (t > 0.5f) {
        t -= 0.5f;
        sign = -1.f;
    }

    if (t > 0.25f) {
        // fold to [0, 0.25] = [0, pi/2]
        t = 0.5f - t;
    }

    x = t * 6.28318530f;
    float x2 = x * x;
    float result_unsigned = x * (1.f + x2 * (-0.16666667f + x2 * (0.00833333f + x2 * (-0.00019841f + x2 * 2.7526e-6f))));

    return sign * result_unsigned;
}

CALC_FUNCTION double calc_sqrt(double x) {
    double result = 0;

    #if CALC__SQRT_USES_MSVC_SSE2_INTRINSICS
    {
        __m128d value = _mm_set_sd(x);
        result = _mm_cvtsd_f64(_mm_sqrt_sd(value, value));
    }
    #elif CALC__SQRT_USES_CLANG_BUILTIN
    {
        result = __builtin_elementwise_sqrt(x);
    }
    #else
    {
        union { double floating; unsigned long long bits; } reciprocal = { .floating = x };
        reciprocal.bits = 0x5fe6eb50c7b537a9ull - (reciprocal.bits >> 1);
        double half = 0.5 * x;
        for (unsigned i = 0; i < 2; i += 1) reciprocal.floating *= 1.5 - half * reciprocal.floating * reciprocal.floating;
        result = x > 0 ? x * reciprocal.floating : 0;
    }
    #endif

    return result;
}

CALC_FUNCTION float calc_sqrtf(float x) {
    float result = 0;

    #if CALC__SQRT_USES_MSVC_SSE2_INTRINSICS
    {
        result = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
    }
    #elif CALC__SQRTF_USES_CLANG_BUILTIN
    {
        result = __builtin_elementwise_sqrt(x);
    }
    #else
    {
        union { float floating; unsigned bits; } reciprocal = { .floating = x };
        reciprocal.bits = 0x5f375a86u - (reciprocal.bits >> 1);
        float half = 0.5f * x;
        for (unsigned i = 0; i < 2; i += 1) reciprocal.floating *= 1.5f - half * reciprocal.floating * reciprocal.floating;
        result = x > 0 ? x * reciprocal.floating : 0;
    }
    #endif

    return result;
}

CALC_FUNCTION float calc_tanf(float x) {
    float intermediate = x * (2.f / (float)CALC__PI_F64) + (x >= 0 ? 0.5f : -0.5f);
    CALC_ASSERT((float)CALC__I64_MIN <= intermediate && intermediate <= (float)CALC__I64_MAX);
    long long n = (long long)intermediate;
    float reduced = x - (float)n * 1.5707964f;

    float r2 = reduced * reduced;
    float tan_reduced = reduced * (1.f + r2 * (0.33333f + r2 * (0.13333f + r2 * 0.05397f)));

    if (n & 1) return -1.f / tan_reduced;
    return tan_reduced;
}

CALC_FUNCTION float calc_tanhf(float x) {
    if (x >  5.f) return  1.f;
    if (x < -5.f) return -1.f;
    float x2 = x * x;
    float a = x  * (135135.f + x2 * (17325.f + x2 * (378.f + x2)));
    float b = 135135.f + x2 * (62370.f + x2 * (3150.f + x2 * 28.f));
    return a / b;
}

CALC_FUNCTION calc_V2 calc_v2(float value) { return (calc_V2){ .x = value, .y = value }; }

CALC_FUNCTION calc_V2 calc_v2_add(calc_V2 a, calc_V2 b) { return (calc_V2){ .x = a.x + b.x, .y = a.y + b.y }; }

CALC_FUNCTION float calc_v2_cross(calc_V2 a, calc_V2 b) { return a.x * b.y - a.y * b.x; }

CALC_FUNCTION _Bool calc_v2_difference_within_margin(calc_V2 a, calc_V2 b, float margin) {
    _Bool result = CALC_FABSF(a.x - b.x) <= margin;
    result = result && CALC_FABSF(a.y - b.y) <= margin;
    return result;
}

CALC_FUNCTION calc_V2 calc_v2_div(calc_V2 a, calc_V2 b) { return (calc_V2){ .x = a.x / b.x, .y = a.y / b.y }; }

CALC_FUNCTION float calc_v2_dot(calc_V2 a, calc_V2 b) { return a.x * b.x + a.y * b.y; }

CALC_FUNCTION float calc_v2_len(calc_V2 v) { return CALC_SQRTF(calc_v2_len_squared(v)); }

CALC_FUNCTION float calc_v2_len_squared(calc_V2 v) { return calc_v2_dot(v, v); }

CALC_FUNCTION calc_V2 calc_v2_lerp(calc_V2 a, calc_V2 b, float amount) {
    calc_V2 add = calc_v2_scale(calc_v2_sub(b, a), amount);
    return calc_v2_add(a, add);
}

CALC_FUNCTION calc_V2 calc_v2_max(calc_V2 a, calc_V2 b) { return (calc_V2){ .x = a.x > b.x ? a.x : b.x, .y = a.y > b.y ? a.y : b.y }; }

CALC_FUNCTION calc_V2 calc_v2_min(calc_V2 a, calc_V2 b) { return (calc_V2){ .x = a.x < b.x ? a.x : b.x, .y = a.y < b.y ? a.y : b.y }; }

CALC_FUNCTION calc_V2 calc_v2_mul(calc_V2 a, calc_V2 b) { return (calc_V2){ .x = a.x * b.x, .y = a.y * b.y }; }

CALC_FUNCTION calc_V2 calc_v2_norm(calc_V2 v) {
    float length = calc_v2_len(v);
    if (length == 0.f) return (calc_V2){0};
    return (calc_V2){ .x = v.x / length, .y = v.y / length };
}

CALC_FUNCTION calc_V2 calc_v2_reciprocal(calc_V2 v) { return (calc_V2){ .x = 1.f / v.x, .y = 1.f / v.y }; }

CALC_FUNCTION calc_V2 calc_v2_rotate(calc_V2 v, float angle_radians) {
    float sin_angle = CALC_SINF(angle_radians);
    float cos_angle = CALC_COSF(angle_radians);
    calc_V2 result = { .x = v.x * cos_angle - v.y * sin_angle, .y = v.x * sin_angle + v.y * cos_angle };
    return result;
}

CALC_FUNCTION calc_V2 calc_v2_round(calc_V2 v) { return (calc_V2){ .x = CALC_ROUNDF(v.x), .y = CALC_ROUNDF(v.y) }; }

CALC_FUNCTION calc_V2 calc_v2_round_down(calc_V2 v) { return calc_v2_round(calc_v2_sub(v, (calc_V2){ .x = 0.5f, .y = 0.5f })); }

CALC_FUNCTION calc_V2 calc_v2_scale(calc_V2 v, float s) { return (calc_V2){ .x = v.x * s, .y = v.y * s }; }

CALC_FUNCTION calc_V2 calc_v2_stable_lerp(calc_V2 a, calc_V2 b, float k, float delta_time_seconds) {
    for (int i = 0; i < 2; i += 1) {
        (&a.x)[i] = calc_f32_stable_lerp((&a.x)[i], (&b.x)[i], k, delta_time_seconds);
    }
    return a;
}

CALC_FUNCTION calc_V2 calc_v2_sub(calc_V2 a, calc_V2 b) { return (calc_V2){ .x = a.x - b.x, .y = a.y - b.y }; }

CALC_FUNCTION calc_V3 calc_v3_add(calc_V3 a, calc_V3 b) { return (calc_V3){ .x = a.x + b.x, .y = a.y + b.y, .z = a.z + b.z }; }

CALC_FUNCTION calc_V3 calc_v3_cross(calc_V3 a, calc_V3 b) {
    return (calc_V3) {
        .x = a.y * b.z - a.z * b.y,
        .y = a.z * b.x - a.x * b.z,
        .z = a.x * b.y - a.y * b.x,
    };
}

CALC_FUNCTION _Bool calc_v3_difference_within_margin(calc_V3 a, calc_V3 b, float margin) {
    _Bool result = CALC_FABSF(a.x - b.x) <= margin;
    result = result && CALC_FABSF(a.y - b.y) <= margin;
    result = result && CALC_FABSF(a.z - b.z) <= margin;
    return result;
}

CALC_FUNCTION float calc_v3_dot(calc_V3 a, calc_V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

CALC_FUNCTION calc_V3 calc_v3_forward_from_view_column_major(calc_M4 view) {
    return (calc_V3){ .x = -view.c[0][2], .y = -view.c[1][2], .z = -view.c[2][2] };
}

CALC_FUNCTION float calc_v3_len(calc_V3 v) { return CALC_SQRTF(calc_v3_len_squared(v)); }

CALC_FUNCTION float calc_v3_len_squared(calc_V3 v) { return calc_v3_dot(v, v); }

CALC_FUNCTION calc_V3 calc_v3_lerp(calc_V3 a, calc_V3 b, float amount) {
    calc_V3 add = calc_v3_scale(calc_v3_sub(b, a), amount);
    return calc_v3_add(a, add);
}

CALC_FUNCTION calc_V3 calc_v3_neg(calc_V3 v) { return (calc_V3){ .x = -v.x, .y = -v.y, .z = -v.z }; }

CALC_FUNCTION calc_V3 calc_v3_norm(calc_V3 v) {
    float length = calc_v3_len(v);
    if (length == 0.f) return (calc_V3){0};
    return (calc_V3){
        .x = v.x / length,
        .y = v.y / length,
        .z = v.z / length,
    };
}

CALC_FUNCTION calc_V3 calc_v3_right_from_view_column_major(calc_M4 view) {
    return (calc_V3){ .x = view.c[0][0], .y = view.c[1][0], .z = view.c[2][0] };
}

CALC_FUNCTION calc_V3 calc_v3_scale(calc_V3 v, float s) { return (calc_V3){ .x = v.x * s, .y = v.y * s, .z = v.z * s }; }

CALC_FUNCTION calc_V3 calc_v3_sub(calc_V3 a, calc_V3 b) { return (calc_V3){ .x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z }; }

CALC_FUNCTION calc_V3 calc_v3_unproject_column_major(calc_V3 pos, calc_M4 view_projection) {
    calc_M4 view_projection_inv = calc_m4_inverse(view_projection);
    calc_Quat q = calc_v4v(pos, 1.f);
    calc_Quat q_trans = calc_m4_mul_v4_column_major(view_projection_inv, q);
    return calc_v3_scale(calc_v4_xyz(q_trans), 1.f / q_trans.w);
}

CALC_FUNCTION calc_V3 calc_v3_up_from_view_column_major(calc_M4 view) {
    return (calc_V3){ .x = view.c[0][1], .y = view.c[1][1], .z = view.c[2][1] };
}

CALC_FUNCTION calc_V4 calc_v4_add(calc_V4 a, calc_V4 b) { return (calc_V4){ .x = a.x + b.x, .y = a.y + b.y, .z = a.z + b.z, .w = a.w + b.w }; }

CALC_FUNCTION _Bool calc_v4_difference_within_margin(calc_V4 a, calc_V4 b, float margin) {
    _Bool result = CALC_FABSF(a.x - b.x) <= margin;
    result = result && CALC_FABSF(a.y - b.y) <= margin;
    result = result && CALC_FABSF(a.z - b.z) <= margin;
    result = result && CALC_FABSF(a.w - b.w) <= margin;
    return result;
}

CALC_FUNCTION float calc_v4_dot(calc_V4 a, calc_V4 b) {
    float dot = 0;
    for (int i = 0; i < 4; i += 1) dot += (&a.x)[i] * (&b.x)[i];
    return dot;
}

CALC_FUNCTION calc_V4 calc_v4_lerp(calc_V4 a, calc_V4 b, float amount) {
    calc_V4 add = calc_v4_scale(calc_v4_sub(b, a), amount);
    return calc_v4_add(a, add);
}

CALC_FUNCTION calc_V4 calc_v4_round(calc_V4 v) {
    v.x = CALC_ROUNDF(v.x);
    v.y = CALC_ROUNDF(v.y);
    v.z = CALC_ROUNDF(v.z);
    v.w = CALC_ROUNDF(v.w);
    return v;
}

CALC_FUNCTION calc_V4 calc_v4_scale(calc_V4 v, float s) { return (calc_V4){ .x = v.x * s, .y = v.y * s, .z = v.z * s, .w = v.w * s }; }

CALC_FUNCTION calc_V4 calc_v4_stable_lerp(calc_V4 a, calc_V4 b, float k, float delta_time_seconds) {
    for (int i = 0; i < 4; i += 1) {
        (&a.x)[i] = calc_f32_stable_lerp((&a.x)[i], (&b.x)[i], k, delta_time_seconds);
    }
    return a;
}

CALC_FUNCTION calc_V4 calc_v4_sub(calc_V4 a, calc_V4 b) { return (calc_V4){ .x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z, .w = a.w - b.w }; }

CALC_FUNCTION calc_V3 calc_v4_xyz(calc_V4 v) {
    calc_V3 result = { .x = v.x, .y = v.y, .z = v.z };
    return result;
}

CALC_FUNCTION calc_V4 calc_v4v(calc_V3 xyz, float w) { return (calc_V4){ .x = xyz.x, .y = xyz.y, .z = xyz.z, .w = w }; }


#endif // CALC_IMPLEMENTATION
