// https://github.com/felix-u 2026-12-27
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(SIMD_H)
#define SIMD_H


#if !defined(SIMD_FUNCTION)
    #define SIMD_FUNCTION
#endif

#if defined(SIMD_FORCE_SCALAR)
    #define SIMD_BACKEND_CLANG_VECTOR 0
    #define SIMD_BACKEND_SSE2 0
    #define SIMD_BACKEND_SCALAR 1
#elif defined(__clang__) && (defined(__SSE2__) || defined(__ARM_NEON) || defined(__wasm_simd128__))
    #define SIMD_BACKEND_CLANG_VECTOR 1
    #define SIMD_BACKEND_SSE2 0
    #define SIMD_BACKEND_SCALAR 0
#elif defined(_MSC_VER) && !defined(__clang__) && defined(_M_X64)
    #define SIMD_BACKEND_CLANG_VECTOR 0
    #define SIMD_BACKEND_SSE2 1
    #define SIMD_BACKEND_SCALAR 0
#else
    #define SIMD_BACKEND_CLANG_VECTOR 0
    #define SIMD_BACKEND_SSE2 0
    #define SIMD_BACKEND_SCALAR 1
#endif


#if defined(SIMD_FORCE_SCALAR)
    #define SIMD_WIDE_COUNT 1
#elif defined(__AVX2__)
    #define SIMD_WIDE_COUNT 8
#elif SIMD_BACKEND_SCALAR
    #define SIMD_WIDE_COUNT 1
#else
    #define SIMD_WIDE_COUNT 4
#endif

#define SIMD_ALIGNMENT 32

#if defined(_MSC_VER) && !defined(__clang__) && defined(_M_X64)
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
    #if !defined(_INCLUDED_EMM) && !defined(INTRINSIC_M128I_DECLARED)
        #define INTRINSIC_M128I_DECLARED
        typedef union __declspec(intrin_type) __declspec(align(16)) __m128i {
            __int8 m128i_i8[16];
            __int16 m128i_i16[8];
            __int32 m128i_i32[4];
            __int64 m128i_i64[2];
            unsigned __int8 m128i_u8[16];
            unsigned __int16 m128i_u16[8];
            unsigned __int32 m128i_u32[4];
            unsigned __int64 m128i_u64[2];
        } __m128i;
    #endif
    extern __m128  _mm_add_ps(__m128 a, __m128 b);
    extern __m128i _mm_add_epi16(__m128i a, __m128i b);
    extern __m128i _mm_add_epi32(__m128i a, __m128i b);
    extern __m128i _mm_and_si128(__m128i a, __m128i b);
    extern __m128i _mm_andnot_si128(__m128i a, __m128i b);
    extern __m128i _mm_castps_si128(__m128 a);
    extern __m128  _mm_castsi128_ps(__m128i a);
    extern __m128  _mm_cmpeq_ps(__m128 a, __m128 b);
    extern __m128i _mm_cmpeq_epi32(__m128i a, __m128i b);
    extern __m128  _mm_cmpge_ps(__m128 a, __m128 b);
    extern __m128  _mm_cmpgt_ps(__m128 a, __m128 b);
    extern __m128i _mm_cmpgt_epi32(__m128i a, __m128i b);
    extern __m128  _mm_cmple_ps(__m128 a, __m128 b);
    extern __m128  _mm_cmplt_ps(__m128 a, __m128 b);
    extern __m128i _mm_cmplt_epi32(__m128i a, __m128i b);
    extern __m128  _mm_cmpneq_ps(__m128 a, __m128 b);
    extern __m128  _mm_cvtepi32_ps(__m128i a);
    extern __m128i _mm_cvtsi32_si128(int a);
    extern __m128i _mm_cvttps_epi32(__m128 a);
    extern __m128  _mm_div_ps(__m128 a, __m128 b);
    extern __m128  _mm_loadu_ps(const float *source);
    extern __m128i _mm_loadu_si128(const __m128i *source);
    extern __m128  _mm_max_ps(__m128 a, __m128 b);
    extern __m128  _mm_min_ps(__m128 a, __m128 b);
    extern int     _mm_movemask_ps(__m128 a);
    extern __m128  _mm_mul_ps(__m128 a, __m128 b);
    extern __m128i _mm_mulhi_epi16(__m128i a, __m128i b);
    extern __m128i _mm_or_si128(__m128i a, __m128i b);
    extern __m128i _mm_packus_epi16(__m128i a, __m128i b);
    extern __m128  _mm_set_ps1(float a);
    extern __m128i _mm_set1_epi8(char a);
    extern __m128i _mm_set1_epi16(short a);
    extern __m128i _mm_set1_epi32(int a);
    extern __m128  _mm_setr_ps(float a, float b, float c, float d);
    extern __m128i _mm_setzero_si128(void);
    extern __m128i _mm_sll_epi16(__m128i a, __m128i count);
    extern __m128i _mm_sll_epi32(__m128i a, __m128i count);
    extern __m128  _mm_sqrt_ps(__m128 a);
    extern __m128i _mm_sra_epi16(__m128i a, __m128i count);
    extern __m128i _mm_srl_epi16(__m128i a, __m128i count);
    extern __m128i _mm_srl_epi32(__m128i a, __m128i count);
    extern void    _mm_storeu_ps(float *destination, __m128 value);
    extern void    _mm_storeu_si128(__m128i *destination, __m128i value);
    extern __m128i _mm_sub_epi16(__m128i a, __m128i b);
    extern __m128  _mm_sub_ps(__m128 a, __m128 b);
    extern __m128i _mm_sub_epi32(__m128i a, __m128i b);
    extern __m128  _mm_unpackhi_ps(__m128 a, __m128 b);
    extern __m128i _mm_unpackhi_epi8(__m128i a, __m128i b);
    extern __m128i _mm_unpackhi_epi16(__m128i a, __m128i b);
    extern __m128  _mm_unpacklo_ps(__m128 a, __m128 b);
    extern __m128i _mm_unpacklo_epi8(__m128i a, __m128i b);
    extern __m128i _mm_unpacklo_epi16(__m128i a, __m128i b);
    extern __m128i _mm_xor_si128(__m128i a, __m128i b);
#endif

#if SIMD_BACKEND_CLANG_VECTOR
    typedef float          simd_f32x4 __attribute__((vector_size(16)));
    typedef unsigned       simd_u32x4 __attribute__((vector_size(16)));
    typedef int            simd_i32x4 __attribute__((vector_size(16)));
    typedef short          simd_i16x8 __attribute__((vector_size(16)));
    typedef unsigned short simd_u16x8 __attribute__((vector_size(16)));
    typedef unsigned char  simd_u8x16 __attribute__((vector_size(16)));
    typedef float          simd_f32x8 __attribute__((vector_size(32)));
    typedef unsigned       simd_u32x8 __attribute__((vector_size(32)));
    typedef int            simd_i32x8 __attribute__((vector_size(32)));
#else
    #if SIMD_BACKEND_SSE2
        typedef struct { __m128 v; } simd_f32x4;
        typedef struct { __m128i v; } simd_u32x4;
        typedef struct { __m128i v; } simd_i32x4;
        typedef struct { __m128i v; } simd_i16x8;
        typedef struct { __m128i v; } simd_u16x8;
        typedef struct { __m128i v; } simd_u8x16;
    #else
        typedef struct { float lane[4]; } simd_f32x4;
        typedef struct { unsigned lane[4]; } simd_u32x4;
        typedef struct { int lane[4]; } simd_i32x4;
        typedef struct { short lane[8]; } simd_i16x8;
        typedef struct { unsigned short lane[8]; } simd_u16x8;
        typedef struct { unsigned char lane[16]; } simd_u8x16;
    #endif
    typedef struct { simd_f32x4 low, high; } simd_f32x8;
    typedef struct { simd_u32x4 low, high; } simd_u32x8;
    typedef struct { simd_i32x4 low, high; } simd_i32x8;
#endif

#define simd_f32x1 float
#define simd_u32x1 unsigned
#define simd_i32x1 int

#if SIMD_WIDE_COUNT == 8
    typedef simd_f32x8 simd_wide_f32;
    typedef simd_u32x8 simd_wide_u32;
    typedef simd_i32x8 simd_wide_i32;
#elif SIMD_WIDE_COUNT == 4
    typedef simd_f32x4 simd_wide_f32;
    typedef simd_u32x4 simd_wide_u32;
    typedef simd_i32x4 simd_wide_i32;
#else
    #define simd_wide_f32 simd_f32x1
    #define simd_wide_u32 simd_u32x1
    #define simd_wide_i32 simd_i32x1
#endif

#if SIMD_BACKEND_CLANG_VECTOR
    typedef simd_f32x4 simd_f32x4_unaligned __attribute__((aligned(1), may_alias));
    typedef simd_i32x4 simd_i32x4_unaligned __attribute__((aligned(1), may_alias));
    typedef simd_u32x4 simd_u32x4_unaligned __attribute__((aligned(1), may_alias));
    typedef simd_u8x16 simd_u8x16_unaligned __attribute__((aligned(1), may_alias));

    SIMD_FUNCTION simd_u32x4 simd_f32x4_eq(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_max(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_min(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_f32x4_ne(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION unsigned   simd_u32x4_bits(simd_u32x4 mask);

    #define simd_f32x4_add(a, b)                                    ((a) + (b))
    #define simd_f32x4_div(a, b)                                    ((a) / (b))
    #define simd_f32x4_from_i32x4(value)                            __builtin_convertvector(value, simd_f32x4)
    #define simd_f32x4_from_u32x4_bits(value)                       ((simd_f32x4)(value))
    #define simd_f32x4_ge(a, b)                                     ((simd_u32x4)((a) >= (b)))
    #define simd_f32x4_get(value, lane)                             ((value)[lane])
    #define simd_f32x4_gt(a, b)                                     ((simd_u32x4)((a) > (b)))
    #define simd_f32x4_interleave_high(a, b)                        __builtin_shufflevector(a, b, 2, 6, 3, 7)
    #define simd_f32x4_interleave_low(a, b)                         __builtin_shufflevector(a, b, 0, 4, 1, 5)
    #define simd_f32x4_le(a, b)                                     ((simd_u32x4)((a) <= (b)))
    #define simd_f32x4_load(source)                                 (*(const simd_f32x4_unaligned *)(source))
    #define simd_f32x4_lt(a, b)                                     ((simd_u32x4)((a) < (b)))
    #define simd_f32x4_mul(a, b)                                    ((a) * (b))
    #define simd_f32x4_set(a, b, c, d)                              ((simd_f32x4){ a, b, c, d })
    #define simd_f32x4_splat(value)                                 ((simd_f32x4){0} + (float)(value))
    #define simd_f32x4_sqrt(a)                                      __builtin_elementwise_sqrt(a)
    #define simd_f32x4_store(destination, value)                    ((void)(*(simd_f32x4_unaligned *)(destination) = (value)))
    #define simd_f32x4_sub(a, b)                                    ((a) - (b))
    #define simd_i16x8_add(a, b)                                    ((a) + (b))
    #define simd_i16x8_from_u16x8_bits(value)                       ((simd_i16x8)(value))
    #define simd_i16x8_interleave_high(a, b)                        __builtin_shufflevector(a, b, 4, 12, 5, 13, 6, 14, 7, 15)
    #define simd_i16x8_interleave_low(a, b)                         __builtin_shufflevector(a, b, 0, 8, 1, 9, 2, 10, 3, 11)
    #if defined(__SSE2__)
        #define simd_i16x8_multiply_high(a, b)                      __builtin_ia32_pmulhw128(a, b)
    #else
        #define simd_i16x8_multiply_high(a, b)                      __builtin_convertvector((__builtin_convertvector(a, simd_i32x8) * __builtin_convertvector(b, simd_i32x8)) >> 16, simd_i16x8)
    #endif
    #define simd_i16x8_shift_right(a, count)                        ((a) >> (short)(count))
    #define simd_i16x8_splat(value)                                 ((simd_i16x8){0} + (short)(value))
    #define simd_i16x8_sub(a, b)                                    ((a) - (b))
    #define simd_i32x4_add(a, b)                                    ((a) + (b))
    #define simd_i32x4_eq(a, b)                                     ((simd_u32x4)((a) == (b)))
    #define simd_i32x4_from_f32x4_truncate(value)                   __builtin_convertvector(value, simd_i32x4)
    #define simd_i32x4_from_u32x4_bits(value)                       ((simd_i32x4)(value))
    #define simd_i32x4_get(value, lane)                             ((value)[lane])
    #define simd_i32x4_gt(a, b)                                     ((simd_u32x4)((a) > (b)))
    #define simd_i32x4_load(source)                                 (*(const simd_i32x4_unaligned *)(source))
    #define simd_i32x4_lt(a, b)                                     ((simd_u32x4)((a) < (b)))
    #define simd_i32x4_splat(value)                                 ((simd_i32x4){0} + (int)(value))
    #define simd_i32x4_store(destination, value)                    ((void)(*(simd_i32x4_unaligned *)(destination) = (value)))
    #define simd_i32x4_sub(a, b)                                    ((a) - (b))
    #define simd_u16x8_add(a, b)                                    ((a) + (b))
    #define simd_u16x8_from_u8x16_bits(value)                       ((simd_u16x8)(value))
    #define simd_u16x8_from_u8x16_high(value)                       __builtin_convertvector(__builtin_shufflevector(value, (simd_u8x16){0}, 8, 9, 10, 11, 12, 13, 14, 15), simd_u16x8)
    #define simd_u16x8_from_u8x16_low(value)                        __builtin_convertvector(__builtin_shufflevector(value, (simd_u8x16){0}, 0, 1, 2, 3, 4, 5, 6, 7), simd_u16x8)
    #define simd_u16x8_shift_left(a, count)                         ((a) << (unsigned short)(count))
    #define simd_u16x8_shift_right(a, count)                        ((a) >> (unsigned short)(count))
    #define simd_u32x4_add(a, b)                                    ((a) + (b))
    #define simd_u32x4_and(a, b)                                    ((a) & (b))
    #define simd_u32x4_and_not(a, b)                                ((a) & ~(b))
    #define simd_u32x4_eq(a, b)                                     ((simd_u32x4)((a) == (b)))
    #define simd_u32x4_from_f32x4_bits(value)                       ((simd_u32x4)(value))
    #define simd_u32x4_from_i32x4_bits(value)                       ((simd_u32x4)(value))
    #define simd_u32x4_from_u16x8_high(value)                       __builtin_convertvector(__builtin_shufflevector(value, (simd_u16x8){0}, 4, 5, 6, 7), simd_u32x4)
    #define simd_u32x4_from_u16x8_low(value)                        __builtin_convertvector(__builtin_shufflevector(value, (simd_u16x8){0}, 0, 1, 2, 3), simd_u32x4)
    #define simd_u32x4_get(value, lane)                             ((value)[lane])
    #define simd_u32x4_load(source)                                 (*(const simd_u32x4_unaligned *)(source))
    #define simd_u32x4_or(a, b)                                     ((a) | (b))
    #define simd_u32x4_shift_left(a, count)                         ((a) << (count))
    #define simd_u32x4_shift_right(a, count)                        ((a) >> (count))
    #define simd_u32x4_splat(value)                                 ((simd_u32x4){0} + (unsigned)(value))
    #define simd_u32x4_store(destination, value)                    ((void)(*(simd_u32x4_unaligned *)(destination) = (value)))
    #define simd_u32x4_sub(a, b)                                    ((a) - (b))
    #define simd_u32x4_xor(a, b)                                    ((a) ^ (b))
    #define simd_u8x16_from_i16x8_pair_saturating(low, high)        __builtin_convertvector(__builtin_shufflevector(__builtin_elementwise_min(__builtin_elementwise_max(low, (simd_i16x8){0}), simd_i16x8_splat(255)), __builtin_elementwise_min(__builtin_elementwise_max(high, (simd_i16x8){0}), simd_i16x8_splat(255)), 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15), simd_u8x16)
    #define simd_u8x16_interleave_high(a, b)                        __builtin_shufflevector(a, b, 8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31)
    #define simd_u8x16_interleave_low(a, b)                         __builtin_shufflevector(a, b, 0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23)
    #define simd_u8x16_load(source)                                 (*(const simd_u8x16_unaligned *)(source))
    #define simd_u8x16_splat(value)                                 ((simd_u8x16){0} + (unsigned char)(value))
    #define simd_u8x16_store(destination, value)                    ((void)(*(simd_u8x16_unaligned *)(destination) = (value)))
#elif SIMD_BACKEND_SSE2
    SIMD_FUNCTION simd_u8x16 simd_u8x16_splat(unsigned char value);

    #define simd_f32x4_add(a, b)                                    ((simd_f32x4){ _mm_add_ps((a).v, (b).v) })
    #define simd_f32x4_div(a, b)                                    ((simd_f32x4){ _mm_div_ps((a).v, (b).v) })
    #define simd_f32x4_eq(a, b)                                     ((simd_u32x4){ _mm_castps_si128(_mm_cmpeq_ps((a).v, (b).v)) })
    #define simd_f32x4_from_i32x4(value)                            ((simd_f32x4){ _mm_cvtepi32_ps((value).v) })
    #define simd_f32x4_from_u32x4_bits(value)                       ((simd_f32x4){ _mm_castsi128_ps((value).v) })
    #define simd_f32x4_ge(a, b)                                     ((simd_u32x4){ _mm_castps_si128(_mm_cmpge_ps((a).v, (b).v)) })
    #define simd_f32x4_get(value, lane)                             ((value).v.m128_f32[lane])
    #define simd_f32x4_gt(a, b)                                     ((simd_u32x4){ _mm_castps_si128(_mm_cmpgt_ps((a).v, (b).v)) })
    #define simd_f32x4_interleave_high(a, b)                        ((simd_f32x4){ _mm_unpackhi_ps((a).v, (b).v) })
    #define simd_f32x4_interleave_low(a, b)                         ((simd_f32x4){ _mm_unpacklo_ps((a).v, (b).v) })
    #define simd_f32x4_le(a, b)                                     ((simd_u32x4){ _mm_castps_si128(_mm_cmple_ps((a).v, (b).v)) })
    #define simd_f32x4_load(source)                                 ((simd_f32x4){ _mm_loadu_ps(source) })
    #define simd_f32x4_lt(a, b)                                     ((simd_u32x4){ _mm_castps_si128(_mm_cmplt_ps((a).v, (b).v)) })
    #define simd_f32x4_max(a, b)                                    ((simd_f32x4){ _mm_max_ps((a).v, (b).v) })
    #define simd_f32x4_min(a, b)                                    ((simd_f32x4){ _mm_min_ps((a).v, (b).v) })
    #define simd_f32x4_mul(a, b)                                    ((simd_f32x4){ _mm_mul_ps((a).v, (b).v) })
    #define simd_f32x4_ne(a, b)                                     ((simd_u32x4){ _mm_castps_si128(_mm_cmpneq_ps((a).v, (b).v)) })
    #define simd_f32x4_set(a, b, c, d)                              ((simd_f32x4){ _mm_setr_ps(a, b, c, d) })
    #define simd_f32x4_splat(value)                                 ((simd_f32x4){ _mm_set_ps1(value) })
    #define simd_f32x4_sqrt(a)                                      ((simd_f32x4){ _mm_sqrt_ps((a).v) })
    #define simd_f32x4_store(destination, value)                    _mm_storeu_ps(destination, (value).v)
    #define simd_f32x4_sub(a, b)                                    ((simd_f32x4){ _mm_sub_ps((a).v, (b).v) })
    #define simd_i16x8_add(a, b)                                    ((simd_i16x8){ _mm_add_epi16((a).v, (b).v) })
    #define simd_i16x8_from_u16x8_bits(value)                       ((simd_i16x8){ (value).v })
    #define simd_i16x8_interleave_high(a, b)                        ((simd_i16x8){ _mm_unpackhi_epi16((a).v, (b).v) })
    #define simd_i16x8_interleave_low(a, b)                         ((simd_i16x8){ _mm_unpacklo_epi16((a).v, (b).v) })
    #define simd_i16x8_multiply_high(a, b)                          ((simd_i16x8){ _mm_mulhi_epi16((a).v, (b).v) })
    #define simd_i16x8_shift_right(a, count)                        ((simd_i16x8){ _mm_sra_epi16((a).v, _mm_cvtsi32_si128((int)(count))) })
    #define simd_i16x8_splat(value)                                 ((simd_i16x8){ _mm_set1_epi16(value) })
    #define simd_i16x8_sub(a, b)                                    ((simd_i16x8){ _mm_sub_epi16((a).v, (b).v) })
    #define simd_i32x4_add(a, b)                                    ((simd_i32x4){ _mm_add_epi32((a).v, (b).v) })
    #define simd_i32x4_eq(a, b)                                     ((simd_u32x4){ _mm_cmpeq_epi32((a).v, (b).v) })
    #define simd_i32x4_from_f32x4_truncate(value)                   ((simd_i32x4){ _mm_cvttps_epi32((value).v) })
    #define simd_i32x4_from_u32x4_bits(value)                       ((simd_i32x4){ (value).v })
    #define simd_i32x4_get(value, lane)                             ((value).v.m128i_i32[lane])
    #define simd_i32x4_gt(a, b)                                     ((simd_u32x4){ _mm_cmpgt_epi32((a).v, (b).v) })
    #define simd_i32x4_load(source)                                 ((simd_i32x4){ _mm_loadu_si128((const __m128i *)(source)) })
    #define simd_i32x4_lt(a, b)                                     ((simd_u32x4){ _mm_cmplt_epi32((a).v, (b).v) })
    #define simd_i32x4_splat(value)                                 ((simd_i32x4){ _mm_set1_epi32((int)(value)) })
    #define simd_i32x4_store(destination, value)                    _mm_storeu_si128((__m128i *)(destination), (value).v)
    #define simd_i32x4_sub(a, b)                                    ((simd_i32x4){ _mm_sub_epi32((a).v, (b).v) })
    #define simd_u16x8_add(a, b)                                    ((simd_u16x8){ _mm_add_epi16((a).v, (b).v) })
    #define simd_u16x8_from_u8x16_bits(value)                       ((simd_u16x8){ (value).v })
    #define simd_u16x8_from_u8x16_high(value)                       ((simd_u16x8){ _mm_unpackhi_epi8((value).v, _mm_setzero_si128()) })
    #define simd_u16x8_from_u8x16_low(value)                        ((simd_u16x8){ _mm_unpacklo_epi8((value).v, _mm_setzero_si128()) })
    #define simd_u16x8_shift_left(a, count)                         ((simd_u16x8){ _mm_sll_epi16((a).v, _mm_cvtsi32_si128((int)(count))) })
    #define simd_u16x8_shift_right(a, count)                        ((simd_u16x8){ _mm_srl_epi16((a).v, _mm_cvtsi32_si128((int)(count))) })
    #define simd_u32x4_add(a, b)                                    ((simd_u32x4){ _mm_add_epi32((a).v, (b).v) })
    #define simd_u32x4_and(a, b)                                    ((simd_u32x4){ _mm_and_si128((a).v, (b).v) })
    #define simd_u32x4_and_not(a, b)                                ((simd_u32x4){ _mm_andnot_si128((b).v, (a).v) })
    #define simd_u32x4_bits(mask)                                   ((unsigned)_mm_movemask_ps(_mm_castsi128_ps((mask).v)))
    #define simd_u32x4_eq(a, b)                                     ((simd_u32x4){ _mm_cmpeq_epi32((a).v, (b).v) })
    #define simd_u32x4_from_f32x4_bits(value)                       ((simd_u32x4){ _mm_castps_si128((value).v) })
    #define simd_u32x4_from_i32x4_bits(value)                       ((simd_u32x4){ (value).v })
    #define simd_u32x4_from_u16x8_high(value)                       ((simd_u32x4){ _mm_unpackhi_epi16((value).v, _mm_setzero_si128()) })
    #define simd_u32x4_from_u16x8_low(value)                        ((simd_u32x4){ _mm_unpacklo_epi16((value).v, _mm_setzero_si128()) })
    #define simd_u32x4_get(value, lane)                             ((value).v.m128i_u32[lane])
    #define simd_u32x4_load(source)                                 ((simd_u32x4){ _mm_loadu_si128((const __m128i *)(source)) })
    #define simd_u32x4_or(a, b)                                     ((simd_u32x4){ _mm_or_si128((a).v, (b).v) })
    #define simd_u32x4_shift_left(a, count)                         ((simd_u32x4){ _mm_sll_epi32((a).v, _mm_cvtsi32_si128((int)(count))) })
    #define simd_u32x4_shift_right(a, count)                        ((simd_u32x4){ _mm_srl_epi32((a).v, _mm_cvtsi32_si128((int)(count))) })
    #define simd_u32x4_splat(value)                                 ((simd_u32x4){ _mm_set1_epi32((int)(value)) })
    #define simd_u32x4_store(destination, value)                    _mm_storeu_si128((__m128i *)(destination), (value).v)
    #define simd_u32x4_sub(a, b)                                    ((simd_u32x4){ _mm_sub_epi32((a).v, (b).v) })
    #define simd_u32x4_xor(a, b)                                    ((simd_u32x4){ _mm_xor_si128((a).v, (b).v) })
    #define simd_u8x16_from_i16x8_pair_saturating(low, high)        ((simd_u8x16){ _mm_packus_epi16((low).v, (high).v) })
    #define simd_u8x16_interleave_high(a, b)                        ((simd_u8x16){ _mm_unpackhi_epi8((a).v, (b).v) })
    #define simd_u8x16_interleave_low(a, b)                         ((simd_u8x16){ _mm_unpacklo_epi8((a).v, (b).v) })
    #define simd_u8x16_load(source)                                 ((simd_u8x16){ _mm_loadu_si128((const __m128i *)(source)) })
    #define simd_u8x16_store(destination, value)                    _mm_storeu_si128((__m128i *)(destination), (value).v)
#else
    SIMD_FUNCTION simd_f32x4 simd_f32x4_add(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_div(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_f32x4_eq(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_from_i32x4(simd_i32x4 value);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_from_u32x4_bits(simd_u32x4 value);
    SIMD_FUNCTION simd_u32x4 simd_f32x4_ge(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION float      simd_f32x4_get(simd_f32x4 value, unsigned lane);
    SIMD_FUNCTION simd_u32x4 simd_f32x4_gt(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_interleave_high(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_interleave_low(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_f32x4_le(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_load(const float *source);
    SIMD_FUNCTION simd_u32x4 simd_f32x4_lt(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_max(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_min(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_mul(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_f32x4_ne(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_set(float a, float b, float c, float d);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_splat(float value);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_sqrt(simd_f32x4 a);
    SIMD_FUNCTION void       simd_f32x4_store(float *destination, simd_f32x4 value);
    SIMD_FUNCTION simd_f32x4 simd_f32x4_sub(simd_f32x4 a, simd_f32x4 b);
    SIMD_FUNCTION simd_i16x8 simd_i16x8_add(simd_i16x8 a, simd_i16x8 b);
    SIMD_FUNCTION simd_i16x8 simd_i16x8_from_u16x8_bits(simd_u16x8 value);
    SIMD_FUNCTION simd_i16x8 simd_i16x8_interleave_high(simd_i16x8 a, simd_i16x8 b);
    SIMD_FUNCTION simd_i16x8 simd_i16x8_interleave_low(simd_i16x8 a, simd_i16x8 b);
    SIMD_FUNCTION simd_i16x8 simd_i16x8_multiply_high(simd_i16x8 a, simd_i16x8 b);
    SIMD_FUNCTION simd_i16x8 simd_i16x8_shift_right(simd_i16x8 a, unsigned count);
    SIMD_FUNCTION simd_i16x8 simd_i16x8_splat(short value);
    SIMD_FUNCTION simd_i16x8 simd_i16x8_sub(simd_i16x8 a, simd_i16x8 b);
    SIMD_FUNCTION simd_i32x4 simd_i32x4_add(simd_i32x4 a, simd_i32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_i32x4_eq(simd_i32x4 a, simd_i32x4 b);
    SIMD_FUNCTION simd_i32x4 simd_i32x4_from_f32x4_truncate(simd_f32x4 value);
    SIMD_FUNCTION simd_i32x4 simd_i32x4_from_u32x4_bits(simd_u32x4 value);
    SIMD_FUNCTION int        simd_i32x4_get(simd_i32x4 value, unsigned lane);
    SIMD_FUNCTION simd_u32x4 simd_i32x4_gt(simd_i32x4 a, simd_i32x4 b);
    SIMD_FUNCTION simd_i32x4 simd_i32x4_load(const int *source);
    SIMD_FUNCTION simd_u32x4 simd_i32x4_lt(simd_i32x4 a, simd_i32x4 b);
    SIMD_FUNCTION simd_i32x4 simd_i32x4_splat(int value);
    SIMD_FUNCTION void       simd_i32x4_store(int *destination, simd_i32x4 value);
    SIMD_FUNCTION simd_i32x4 simd_i32x4_sub(simd_i32x4 a, simd_i32x4 b);
    SIMD_FUNCTION simd_u16x8 simd_u16x8_add(simd_u16x8 a, simd_u16x8 b);
    SIMD_FUNCTION simd_u16x8 simd_u16x8_from_u8x16_bits(simd_u8x16 value);
    SIMD_FUNCTION simd_u16x8 simd_u16x8_from_u8x16_high(simd_u8x16 value);
    SIMD_FUNCTION simd_u16x8 simd_u16x8_from_u8x16_low(simd_u8x16 value);
    SIMD_FUNCTION simd_u16x8 simd_u16x8_shift_left(simd_u16x8 a, unsigned count);
    SIMD_FUNCTION simd_u16x8 simd_u16x8_shift_right(simd_u16x8 a, unsigned count);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_add(simd_u32x4 a, simd_u32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_and(simd_u32x4 a, simd_u32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_and_not(simd_u32x4 a, simd_u32x4 b);
    SIMD_FUNCTION unsigned   simd_u32x4_bits(simd_u32x4 mask);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_eq(simd_u32x4 a, simd_u32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_from_f32x4_bits(simd_f32x4 value);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_from_i32x4_bits(simd_i32x4 value);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_from_u16x8_high(simd_u16x8 value);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_from_u16x8_low(simd_u16x8 value);
    SIMD_FUNCTION unsigned   simd_u32x4_get(simd_u32x4 value, unsigned lane);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_load(const unsigned *source);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_or(simd_u32x4 a, simd_u32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_shift_left(simd_u32x4 a, unsigned count);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_shift_right(simd_u32x4 a, unsigned count);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_splat(unsigned value);
    SIMD_FUNCTION void       simd_u32x4_store(unsigned *destination, simd_u32x4 value);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_sub(simd_u32x4 a, simd_u32x4 b);
    SIMD_FUNCTION simd_u32x4 simd_u32x4_xor(simd_u32x4 a, simd_u32x4 b);
    SIMD_FUNCTION simd_u8x16 simd_u8x16_from_i16x8_pair_saturating(simd_i16x8 low, simd_i16x8 high);
    SIMD_FUNCTION simd_u8x16 simd_u8x16_interleave_high(simd_u8x16 a, simd_u8x16 b);
    SIMD_FUNCTION simd_u8x16 simd_u8x16_interleave_low(simd_u8x16 a, simd_u8x16 b);
    SIMD_FUNCTION simd_u8x16 simd_u8x16_load(const unsigned char *source);
    SIMD_FUNCTION simd_u8x16 simd_u8x16_splat(unsigned char value);
    SIMD_FUNCTION void       simd_u8x16_store(unsigned char *destination, simd_u8x16 value);
#endif

#define simd_f32x4_abs(a)                                           simd_f32x4_from_u32x4_bits(simd_u32x4_and(simd_u32x4_from_f32x4_bits(a), simd_u32x4_splat(0x7fffffffu)))
#define simd_f32x4_broadcast_lane(a, lane)                          simd_f32x4_splat(simd_f32x4_get(a, lane))
#define simd_f32x4_mul_add(a, b, c)                                 simd_f32x4_add(simd_f32x4_mul(a, b), c)
#define simd_f32x4_neg(a)                                           simd_f32x4_from_u32x4_bits(simd_u32x4_xor(simd_u32x4_from_f32x4_bits(a), simd_u32x4_splat(0x80000000u)))
#define simd_i32x4_from_f32x4_round(value)                          simd_i32x4_from_f32x4_truncate(simd_f32x4_round(value))
#define simd_u32x4_all(mask)                                        (simd_u32x4_bits(mask) == 0xfu)
#define simd_u32x4_any(mask)                                        (simd_u32x4_bits(mask) != 0)

SIMD_FUNCTION unsigned   simd_count_padded(unsigned count);
SIMD_FUNCTION float      simd_f32x1_abs(float a);
SIMD_FUNCTION float      simd_f32x1_add(float a, float b);
SIMD_FUNCTION float      simd_f32x1_broadcast_lane(float a, unsigned lane);
SIMD_FUNCTION float      simd_f32x1_ceil(float a);
SIMD_FUNCTION float      simd_f32x1_div(float a, float b);
SIMD_FUNCTION unsigned   simd_f32x1_eq(float a, float b);
SIMD_FUNCTION float      simd_f32x1_floor(float a);
SIMD_FUNCTION float      simd_f32x1_from_i32x1(int value);
SIMD_FUNCTION float      simd_f32x1_from_u32x1_bits(unsigned value);
SIMD_FUNCTION unsigned   simd_f32x1_ge(float a, float b);
SIMD_FUNCTION float      simd_f32x1_get(float value, unsigned lane);
SIMD_FUNCTION unsigned   simd_f32x1_gt(float a, float b);
SIMD_FUNCTION unsigned   simd_f32x1_le(float a, float b);
SIMD_FUNCTION float      simd_f32x1_load(const float *source);
SIMD_FUNCTION unsigned   simd_f32x1_lt(float a, float b);
SIMD_FUNCTION float      simd_f32x1_max(float a, float b);
SIMD_FUNCTION float      simd_f32x1_min(float a, float b);
SIMD_FUNCTION float      simd_f32x1_mul(float a, float b);
SIMD_FUNCTION float      simd_f32x1_mul_add(float a, float b, float c);
SIMD_FUNCTION unsigned   simd_f32x1_ne(float a, float b);
SIMD_FUNCTION float      simd_f32x1_neg(float a);
SIMD_FUNCTION float      simd_f32x1_reduce_add_pairs(float a);
SIMD_FUNCTION float      simd_f32x1_reduce_max(float a);
SIMD_FUNCTION float      simd_f32x1_reduce_min(float a);
SIMD_FUNCTION float      simd_f32x1_round(float a);
SIMD_FUNCTION float      simd_f32x1_select(unsigned mask, float if_true, float if_false);
SIMD_FUNCTION float      simd_f32x1_splat(float value);
SIMD_FUNCTION float      simd_f32x1_sqrt(float a);
SIMD_FUNCTION void       simd_f32x1_store(float *destination, float value);
SIMD_FUNCTION float      simd_f32x1_sub(float a, float b);
SIMD_FUNCTION float      simd_f32x1_truncate(float a);
SIMD_FUNCTION simd_f32x4 simd_f32x4_ceil(simd_f32x4 a);
SIMD_FUNCTION simd_f32x4 simd_f32x4_floor(simd_f32x4 a);
SIMD_FUNCTION float      simd_f32x4_reduce_add_pairs(simd_f32x4 a);
SIMD_FUNCTION float      simd_f32x4_reduce_max(simd_f32x4 a);
SIMD_FUNCTION float      simd_f32x4_reduce_min(simd_f32x4 a);
SIMD_FUNCTION simd_f32x4 simd_f32x4_round(simd_f32x4 a);
SIMD_FUNCTION simd_f32x4 simd_f32x4_select(simd_u32x4 mask, simd_f32x4 if_true, simd_f32x4 if_false);
SIMD_FUNCTION simd_f32x4 simd_f32x4_truncate(simd_f32x4 a);
SIMD_FUNCTION simd_f32x8 simd_f32x8_abs(simd_f32x8 a);
SIMD_FUNCTION simd_f32x8 simd_f32x8_add(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_broadcast_lane(simd_f32x8 a, unsigned lane);
SIMD_FUNCTION simd_f32x8 simd_f32x8_ceil(simd_f32x8 a);
SIMD_FUNCTION simd_f32x8 simd_f32x8_div(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_u32x8 simd_f32x8_eq(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_floor(simd_f32x8 a);
SIMD_FUNCTION simd_f32x8 simd_f32x8_from_i32x8(simd_i32x8 value);
SIMD_FUNCTION simd_f32x8 simd_f32x8_from_u32x8_bits(simd_u32x8 value);
SIMD_FUNCTION simd_u32x8 simd_f32x8_ge(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION float      simd_f32x8_get(simd_f32x8 value, unsigned lane);
SIMD_FUNCTION simd_u32x8 simd_f32x8_gt(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_u32x8 simd_f32x8_le(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_load(const float *source);
SIMD_FUNCTION simd_u32x8 simd_f32x8_lt(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_max(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_min(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_mul(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_mul_add(simd_f32x8 a, simd_f32x8 b, simd_f32x8 c);
SIMD_FUNCTION simd_u32x8 simd_f32x8_ne(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_neg(simd_f32x8 a);
SIMD_FUNCTION float      simd_f32x8_reduce_add_pairs(simd_f32x8 a);
SIMD_FUNCTION float      simd_f32x8_reduce_max(simd_f32x8 a);
SIMD_FUNCTION float      simd_f32x8_reduce_min(simd_f32x8 a);
SIMD_FUNCTION simd_f32x8 simd_f32x8_round(simd_f32x8 a);
SIMD_FUNCTION simd_f32x8 simd_f32x8_select(simd_u32x8 mask, simd_f32x8 if_true, simd_f32x8 if_false);
SIMD_FUNCTION simd_f32x8 simd_f32x8_splat(float value);
SIMD_FUNCTION simd_f32x8 simd_f32x8_sqrt(simd_f32x8 a);
SIMD_FUNCTION void       simd_f32x8_store(float *destination, simd_f32x8 value);
SIMD_FUNCTION simd_f32x8 simd_f32x8_sub(simd_f32x8 a, simd_f32x8 b);
SIMD_FUNCTION simd_f32x8 simd_f32x8_truncate(simd_f32x8 a);
SIMD_FUNCTION int        simd_i32x1_add(int a, int b);
SIMD_FUNCTION unsigned   simd_i32x1_eq(int a, int b);
SIMD_FUNCTION int        simd_i32x1_from_f32x1_round(float value);
SIMD_FUNCTION int        simd_i32x1_from_f32x1_truncate(float value);
SIMD_FUNCTION int        simd_i32x1_from_u32x1_bits(unsigned value);
SIMD_FUNCTION int        simd_i32x1_get(int value, unsigned lane);
SIMD_FUNCTION unsigned   simd_i32x1_gt(int a, int b);
SIMD_FUNCTION int        simd_i32x1_iota(void);
SIMD_FUNCTION int        simd_i32x1_load(const int *source);
SIMD_FUNCTION unsigned   simd_i32x1_lt(int a, int b);
SIMD_FUNCTION int        simd_i32x1_splat(int value);
SIMD_FUNCTION void       simd_i32x1_store(int *destination, int value);
SIMD_FUNCTION int        simd_i32x1_sub(int a, int b);
SIMD_FUNCTION simd_i32x4 simd_i32x4_iota(void);
SIMD_FUNCTION simd_i32x8 simd_i32x8_add(simd_i32x8 a, simd_i32x8 b);
SIMD_FUNCTION simd_u32x8 simd_i32x8_eq(simd_i32x8 a, simd_i32x8 b);
SIMD_FUNCTION simd_i32x8 simd_i32x8_from_f32x8_round(simd_f32x8 value);
SIMD_FUNCTION simd_i32x8 simd_i32x8_from_f32x8_truncate(simd_f32x8 value);
SIMD_FUNCTION simd_i32x8 simd_i32x8_from_u32x8_bits(simd_u32x8 value);
SIMD_FUNCTION int        simd_i32x8_get(simd_i32x8 value, unsigned lane);
SIMD_FUNCTION simd_u32x8 simd_i32x8_gt(simd_i32x8 a, simd_i32x8 b);
SIMD_FUNCTION simd_i32x8 simd_i32x8_iota(void);
SIMD_FUNCTION simd_i32x8 simd_i32x8_load(const int *source);
SIMD_FUNCTION simd_u32x8 simd_i32x8_lt(simd_i32x8 a, simd_i32x8 b);
SIMD_FUNCTION simd_i32x8 simd_i32x8_splat(int value);
SIMD_FUNCTION void       simd_i32x8_store(int *destination, simd_i32x8 value);
SIMD_FUNCTION simd_i32x8 simd_i32x8_sub(simd_i32x8 a, simd_i32x8 b);
SIMD_FUNCTION unsigned   simd_u32x1_add(unsigned a, unsigned b);
SIMD_FUNCTION _Bool      simd_u32x1_all(unsigned mask);
SIMD_FUNCTION unsigned   simd_u32x1_and(unsigned a, unsigned b);
SIMD_FUNCTION unsigned   simd_u32x1_and_not(unsigned a, unsigned b);
SIMD_FUNCTION _Bool      simd_u32x1_any(unsigned mask);
SIMD_FUNCTION unsigned   simd_u32x1_bits(unsigned mask);
SIMD_FUNCTION unsigned   simd_u32x1_eq(unsigned a, unsigned b);
SIMD_FUNCTION unsigned   simd_u32x1_from_f32x1_bits(float value);
SIMD_FUNCTION unsigned   simd_u32x1_from_i32x1_bits(int value);
SIMD_FUNCTION unsigned   simd_u32x1_get(unsigned value, unsigned lane);
SIMD_FUNCTION unsigned   simd_u32x1_load(const unsigned *source);
SIMD_FUNCTION unsigned   simd_u32x1_mask_first(unsigned valid_lane_count);
SIMD_FUNCTION unsigned   simd_u32x1_or(unsigned a, unsigned b);
SIMD_FUNCTION unsigned   simd_u32x1_shift_left(unsigned a, unsigned count);
SIMD_FUNCTION unsigned   simd_u32x1_shift_right(unsigned a, unsigned count);
SIMD_FUNCTION unsigned   simd_u32x1_splat(unsigned value);
SIMD_FUNCTION void       simd_u32x1_store(unsigned *destination, unsigned value);
SIMD_FUNCTION unsigned   simd_u32x1_sub(unsigned a, unsigned b);
SIMD_FUNCTION unsigned   simd_u32x1_xor(unsigned a, unsigned b);
SIMD_FUNCTION simd_u32x4 simd_u32x4_mask_first(unsigned valid_lane_count);
SIMD_FUNCTION simd_u32x8 simd_u32x8_add(simd_u32x8 a, simd_u32x8 b);
SIMD_FUNCTION _Bool      simd_u32x8_all(simd_u32x8 mask);
SIMD_FUNCTION simd_u32x8 simd_u32x8_and(simd_u32x8 a, simd_u32x8 b);
SIMD_FUNCTION simd_u32x8 simd_u32x8_and_not(simd_u32x8 a, simd_u32x8 b);
SIMD_FUNCTION _Bool      simd_u32x8_any(simd_u32x8 mask);
SIMD_FUNCTION unsigned   simd_u32x8_bits(simd_u32x8 mask);
SIMD_FUNCTION simd_u32x8 simd_u32x8_eq(simd_u32x8 a, simd_u32x8 b);
SIMD_FUNCTION simd_u32x8 simd_u32x8_from_f32x8_bits(simd_f32x8 value);
SIMD_FUNCTION simd_u32x8 simd_u32x8_from_i32x8_bits(simd_i32x8 value);
SIMD_FUNCTION unsigned   simd_u32x8_get(simd_u32x8 value, unsigned lane);
SIMD_FUNCTION simd_u32x8 simd_u32x8_load(const unsigned *source);
SIMD_FUNCTION simd_u32x8 simd_u32x8_mask_first(unsigned valid_lane_count);
SIMD_FUNCTION simd_u32x8 simd_u32x8_or(simd_u32x8 a, simd_u32x8 b);
SIMD_FUNCTION simd_u32x8 simd_u32x8_shift_left(simd_u32x8 a, unsigned count);
SIMD_FUNCTION simd_u32x8 simd_u32x8_shift_right(simd_u32x8 a, unsigned count);
SIMD_FUNCTION simd_u32x8 simd_u32x8_splat(unsigned value);
SIMD_FUNCTION void       simd_u32x8_store(unsigned *destination, simd_u32x8 value);
SIMD_FUNCTION simd_u32x8 simd_u32x8_sub(simd_u32x8 a, simd_u32x8 b);
SIMD_FUNCTION simd_u32x8 simd_u32x8_xor(simd_u32x8 a, simd_u32x8 b);

#if SIMD_WIDE_COUNT == 8
    #define simd_wide_f32_abs               simd_f32x8_abs
    #define simd_wide_f32_add               simd_f32x8_add
    #define simd_wide_f32_broadcast_lane    simd_f32x8_broadcast_lane
    #define simd_wide_f32_ceil              simd_f32x8_ceil
    #define simd_wide_f32_div               simd_f32x8_div
    #define simd_wide_f32_eq                simd_f32x8_eq
    #define simd_wide_f32_floor             simd_f32x8_floor
    #define simd_wide_f32_from_i32          simd_f32x8_from_i32x8
    #define simd_wide_f32_from_u32_bits     simd_f32x8_from_u32x8_bits
    #define simd_wide_f32_ge                simd_f32x8_ge
    #define simd_wide_f32_get               simd_f32x8_get
    #define simd_wide_f32_gt                simd_f32x8_gt
    #define simd_wide_f32_le                simd_f32x8_le
    #define simd_wide_f32_load              simd_f32x8_load
    #define simd_wide_f32_lt                simd_f32x8_lt
    #define simd_wide_f32_max               simd_f32x8_max
    #define simd_wide_f32_min               simd_f32x8_min
    #define simd_wide_f32_mul               simd_f32x8_mul
    #define simd_wide_f32_mul_add           simd_f32x8_mul_add
    #define simd_wide_f32_ne                simd_f32x8_ne
    #define simd_wide_f32_neg               simd_f32x8_neg
    #define simd_wide_f32_reduce_add_pairs  simd_f32x8_reduce_add_pairs
    #define simd_wide_f32_reduce_max        simd_f32x8_reduce_max
    #define simd_wide_f32_reduce_min        simd_f32x8_reduce_min
    #define simd_wide_f32_round             simd_f32x8_round
    #define simd_wide_f32_select            simd_f32x8_select
    #define simd_wide_f32_splat             simd_f32x8_splat
    #define simd_wide_f32_sqrt              simd_f32x8_sqrt
    #define simd_wide_f32_store             simd_f32x8_store
    #define simd_wide_f32_sub               simd_f32x8_sub
    #define simd_wide_f32_truncate          simd_f32x8_truncate
    #define simd_wide_i32_add               simd_i32x8_add
    #define simd_wide_i32_eq                simd_i32x8_eq
    #define simd_wide_i32_from_f32_round    simd_i32x8_from_f32x8_round
    #define simd_wide_i32_from_f32_truncate simd_i32x8_from_f32x8_truncate
    #define simd_wide_i32_from_u32_bits     simd_i32x8_from_u32x8_bits
    #define simd_wide_i32_get               simd_i32x8_get
    #define simd_wide_i32_gt                simd_i32x8_gt
    #define simd_wide_i32_iota              simd_i32x8_iota
    #define simd_wide_i32_load              simd_i32x8_load
    #define simd_wide_i32_lt                simd_i32x8_lt
    #define simd_wide_i32_splat             simd_i32x8_splat
    #define simd_wide_i32_store             simd_i32x8_store
    #define simd_wide_i32_sub               simd_i32x8_sub
    #define simd_wide_u32_add               simd_u32x8_add
    #define simd_wide_u32_all               simd_u32x8_all
    #define simd_wide_u32_and               simd_u32x8_and
    #define simd_wide_u32_and_not           simd_u32x8_and_not
    #define simd_wide_u32_any               simd_u32x8_any
    #define simd_wide_u32_bits              simd_u32x8_bits
    #define simd_wide_u32_eq                simd_u32x8_eq
    #define simd_wide_u32_from_f32_bits     simd_u32x8_from_f32x8_bits
    #define simd_wide_u32_from_i32_bits     simd_u32x8_from_i32x8_bits
    #define simd_wide_u32_get               simd_u32x8_get
    #define simd_wide_u32_load              simd_u32x8_load
    #define simd_wide_u32_mask_first        simd_u32x8_mask_first
    #define simd_wide_u32_or                simd_u32x8_or
    #define simd_wide_u32_shift_left        simd_u32x8_shift_left
    #define simd_wide_u32_shift_right       simd_u32x8_shift_right
    #define simd_wide_u32_splat             simd_u32x8_splat
    #define simd_wide_u32_store             simd_u32x8_store
    #define simd_wide_u32_sub               simd_u32x8_sub
    #define simd_wide_u32_xor               simd_u32x8_xor
#elif SIMD_WIDE_COUNT == 4
    #define simd_wide_f32_abs               simd_f32x4_abs
    #define simd_wide_f32_add               simd_f32x4_add
    #define simd_wide_f32_broadcast_lane    simd_f32x4_broadcast_lane
    #define simd_wide_f32_ceil              simd_f32x4_ceil
    #define simd_wide_f32_div               simd_f32x4_div
    #define simd_wide_f32_eq                simd_f32x4_eq
    #define simd_wide_f32_floor             simd_f32x4_floor
    #define simd_wide_f32_from_i32          simd_f32x4_from_i32x4
    #define simd_wide_f32_from_u32_bits     simd_f32x4_from_u32x4_bits
    #define simd_wide_f32_ge                simd_f32x4_ge
    #define simd_wide_f32_get               simd_f32x4_get
    #define simd_wide_f32_gt                simd_f32x4_gt
    #define simd_wide_f32_le                simd_f32x4_le
    #define simd_wide_f32_load              simd_f32x4_load
    #define simd_wide_f32_lt                simd_f32x4_lt
    #define simd_wide_f32_max               simd_f32x4_max
    #define simd_wide_f32_min               simd_f32x4_min
    #define simd_wide_f32_mul               simd_f32x4_mul
    #define simd_wide_f32_mul_add           simd_f32x4_mul_add
    #define simd_wide_f32_ne                simd_f32x4_ne
    #define simd_wide_f32_neg               simd_f32x4_neg
    #define simd_wide_f32_reduce_add_pairs  simd_f32x4_reduce_add_pairs
    #define simd_wide_f32_reduce_max        simd_f32x4_reduce_max
    #define simd_wide_f32_reduce_min        simd_f32x4_reduce_min
    #define simd_wide_f32_round             simd_f32x4_round
    #define simd_wide_f32_select            simd_f32x4_select
    #define simd_wide_f32_splat             simd_f32x4_splat
    #define simd_wide_f32_sqrt              simd_f32x4_sqrt
    #define simd_wide_f32_store             simd_f32x4_store
    #define simd_wide_f32_sub               simd_f32x4_sub
    #define simd_wide_f32_truncate          simd_f32x4_truncate
    #define simd_wide_i32_add               simd_i32x4_add
    #define simd_wide_i32_eq                simd_i32x4_eq
    #define simd_wide_i32_from_f32_round    simd_i32x4_from_f32x4_round
    #define simd_wide_i32_from_f32_truncate simd_i32x4_from_f32x4_truncate
    #define simd_wide_i32_from_u32_bits     simd_i32x4_from_u32x4_bits
    #define simd_wide_i32_get               simd_i32x4_get
    #define simd_wide_i32_gt                simd_i32x4_gt
    #define simd_wide_i32_iota              simd_i32x4_iota
    #define simd_wide_i32_load              simd_i32x4_load
    #define simd_wide_i32_lt                simd_i32x4_lt
    #define simd_wide_i32_splat             simd_i32x4_splat
    #define simd_wide_i32_store             simd_i32x4_store
    #define simd_wide_i32_sub               simd_i32x4_sub
    #define simd_wide_u32_add               simd_u32x4_add
    #define simd_wide_u32_all               simd_u32x4_all
    #define simd_wide_u32_and               simd_u32x4_and
    #define simd_wide_u32_and_not           simd_u32x4_and_not
    #define simd_wide_u32_any               simd_u32x4_any
    #define simd_wide_u32_bits              simd_u32x4_bits
    #define simd_wide_u32_eq                simd_u32x4_eq
    #define simd_wide_u32_from_f32_bits     simd_u32x4_from_f32x4_bits
    #define simd_wide_u32_from_i32_bits     simd_u32x4_from_i32x4_bits
    #define simd_wide_u32_get               simd_u32x4_get
    #define simd_wide_u32_load              simd_u32x4_load
    #define simd_wide_u32_mask_first        simd_u32x4_mask_first
    #define simd_wide_u32_or                simd_u32x4_or
    #define simd_wide_u32_shift_left        simd_u32x4_shift_left
    #define simd_wide_u32_shift_right       simd_u32x4_shift_right
    #define simd_wide_u32_splat             simd_u32x4_splat
    #define simd_wide_u32_store             simd_u32x4_store
    #define simd_wide_u32_sub               simd_u32x4_sub
    #define simd_wide_u32_xor               simd_u32x4_xor
#else
    #define simd_wide_f32_abs               simd_f32x1_abs
    #define simd_wide_f32_add               simd_f32x1_add
    #define simd_wide_f32_broadcast_lane    simd_f32x1_broadcast_lane
    #define simd_wide_f32_ceil              simd_f32x1_ceil
    #define simd_wide_f32_div               simd_f32x1_div
    #define simd_wide_f32_eq                simd_f32x1_eq
    #define simd_wide_f32_floor             simd_f32x1_floor
    #define simd_wide_f32_from_i32          simd_f32x1_from_i32x1
    #define simd_wide_f32_from_u32_bits     simd_f32x1_from_u32x1_bits
    #define simd_wide_f32_ge                simd_f32x1_ge
    #define simd_wide_f32_get               simd_f32x1_get
    #define simd_wide_f32_gt                simd_f32x1_gt
    #define simd_wide_f32_le                simd_f32x1_le
    #define simd_wide_f32_load              simd_f32x1_load
    #define simd_wide_f32_lt                simd_f32x1_lt
    #define simd_wide_f32_max               simd_f32x1_max
    #define simd_wide_f32_min               simd_f32x1_min
    #define simd_wide_f32_mul               simd_f32x1_mul
    #define simd_wide_f32_mul_add           simd_f32x1_mul_add
    #define simd_wide_f32_ne                simd_f32x1_ne
    #define simd_wide_f32_neg               simd_f32x1_neg
    #define simd_wide_f32_reduce_add_pairs  simd_f32x1_reduce_add_pairs
    #define simd_wide_f32_reduce_max        simd_f32x1_reduce_max
    #define simd_wide_f32_reduce_min        simd_f32x1_reduce_min
    #define simd_wide_f32_round             simd_f32x1_round
    #define simd_wide_f32_select            simd_f32x1_select
    #define simd_wide_f32_splat             simd_f32x1_splat
    #define simd_wide_f32_sqrt              simd_f32x1_sqrt
    #define simd_wide_f32_store             simd_f32x1_store
    #define simd_wide_f32_sub               simd_f32x1_sub
    #define simd_wide_f32_truncate          simd_f32x1_truncate
    #define simd_wide_i32_add               simd_i32x1_add
    #define simd_wide_i32_eq                simd_i32x1_eq
    #define simd_wide_i32_from_f32_round    simd_i32x1_from_f32x1_round
    #define simd_wide_i32_from_f32_truncate simd_i32x1_from_f32x1_truncate
    #define simd_wide_i32_from_u32_bits     simd_i32x1_from_u32x1_bits
    #define simd_wide_i32_get               simd_i32x1_get
    #define simd_wide_i32_gt                simd_i32x1_gt
    #define simd_wide_i32_iota              simd_i32x1_iota
    #define simd_wide_i32_load              simd_i32x1_load
    #define simd_wide_i32_lt                simd_i32x1_lt
    #define simd_wide_i32_splat             simd_i32x1_splat
    #define simd_wide_i32_store             simd_i32x1_store
    #define simd_wide_i32_sub               simd_i32x1_sub
    #define simd_wide_u32_add               simd_u32x1_add
    #define simd_wide_u32_all               simd_u32x1_all
    #define simd_wide_u32_and               simd_u32x1_and
    #define simd_wide_u32_and_not           simd_u32x1_and_not
    #define simd_wide_u32_any               simd_u32x1_any
    #define simd_wide_u32_bits              simd_u32x1_bits
    #define simd_wide_u32_eq                simd_u32x1_eq
    #define simd_wide_u32_from_f32_bits     simd_u32x1_from_f32x1_bits
    #define simd_wide_u32_from_i32_bits     simd_u32x1_from_i32x1_bits
    #define simd_wide_u32_get               simd_u32x1_get
    #define simd_wide_u32_load              simd_u32x1_load
    #define simd_wide_u32_mask_first        simd_u32x1_mask_first
    #define simd_wide_u32_or                simd_u32x1_or
    #define simd_wide_u32_shift_left        simd_u32x1_shift_left
    #define simd_wide_u32_shift_right       simd_u32x1_shift_right
    #define simd_wide_u32_splat             simd_u32x1_splat
    #define simd_wide_u32_store             simd_u32x1_store
    #define simd_wide_u32_sub               simd_u32x1_sub
    #define simd_wide_u32_xor               simd_u32x1_xor
#endif


#endif // SIMD_H


#if defined(SIMD_IMPLEMENTATION)


#if !defined(SIMD_SQRTF)
    #include <math.h>
    #define SIMD_SQRTF sqrtf
#endif

#if defined(__clang__)
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wfloat-equal"
#endif

#if SIMD_BACKEND_CLANG_VECTOR

SIMD_FUNCTION simd_u32x4 simd_f32x4_eq(simd_f32x4 a, simd_f32x4 b) {
    simd_u32x4 result = (simd_u32x4)(a == b);
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_max(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = simd_f32x4_select(simd_f32x4_gt(a, b), a, b);
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_min(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = simd_f32x4_select(simd_f32x4_lt(a, b), a, b);
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_f32x4_ne(simd_f32x4 a, simd_f32x4 b) {
    simd_u32x4 result = (simd_u32x4)(a != b);
    return result;
}

SIMD_FUNCTION unsigned simd_u32x4_bits(simd_u32x4 mask) {
    unsigned result = 0;
    for (unsigned i = 0; i < 4; i += 1) result |= (mask[i] >> 31) << i;
    return result;
}

#elif SIMD_BACKEND_SSE2

SIMD_FUNCTION simd_u8x16 simd_u8x16_splat(unsigned char value) {
    simd_u8x16 result = {0};
    result.v = _mm_set1_epi8((char)value);
    return result;
}

#elif SIMD_BACKEND_SCALAR

SIMD_FUNCTION simd_f32x4 simd_f32x4_add(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] + b.lane[i];
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_div(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] / b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_f32x4_eq(simd_f32x4 a, simd_f32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] == b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_from_i32x4(simd_i32x4 value) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = (float)value.lane[i];
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_from_u32x4_bits(simd_u32x4 value) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = simd_f32x1_from_u32x1_bits(value.lane[i]);
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_f32x4_ge(simd_f32x4 a, simd_f32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] >= b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION float simd_f32x4_get(simd_f32x4 value, unsigned lane) {
    float result = value.lane[lane];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_f32x4_gt(simd_f32x4 a, simd_f32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] > b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_interleave_high(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = {0};
    result.lane[0] = a.lane[2];
    result.lane[1] = b.lane[2];
    result.lane[2] = a.lane[3];
    result.lane[3] = b.lane[3];
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_interleave_low(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = {0};
    result.lane[0] = a.lane[0];
    result.lane[1] = b.lane[0];
    result.lane[2] = a.lane[1];
    result.lane[3] = b.lane[1];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_f32x4_le(simd_f32x4 a, simd_f32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] <= b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_load(const float *source) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = source[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_f32x4_lt(simd_f32x4 a, simd_f32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] < b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_max(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] > b.lane[i] ? a.lane[i] : b.lane[i];
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_min(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] < b.lane[i] ? a.lane[i] : b.lane[i];
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_mul(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] * b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_f32x4_ne(simd_f32x4 a, simd_f32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] != b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_set(float a, float b, float c, float d) {
    simd_f32x4 result = {0};
    result.lane[0] = a;
    result.lane[1] = b;
    result.lane[2] = c;
    result.lane[3] = d;
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_splat(float value) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = value;
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_sqrt(simd_f32x4 a) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = simd_f32x1_sqrt(a.lane[i]);
    return result;
}

SIMD_FUNCTION void simd_f32x4_store(float *destination, simd_f32x4 value) {
    for (unsigned i = 0; i < 4; i += 1) destination[i] = value.lane[i];
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_sub(simd_f32x4 a, simd_f32x4 b) {
    simd_f32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] - b.lane[i];
    return result;
}

SIMD_FUNCTION simd_i16x8 simd_i16x8_add(simd_i16x8 a, simd_i16x8 b) {
    simd_i16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (short)(a.lane[i] + b.lane[i]);
    return result;
}

SIMD_FUNCTION simd_i16x8 simd_i16x8_from_u16x8_bits(simd_u16x8 value) {
    simd_i16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (short)value.lane[i];
    return result;
}

SIMD_FUNCTION simd_i16x8 simd_i16x8_interleave_high(simd_i16x8 a, simd_i16x8 b) {
    simd_i16x8 result = {0};
    for (unsigned i = 0; i < 4; i += 1) {
        result.lane[i * 2] = a.lane[i + 4];
        result.lane[i * 2 + 1] = b.lane[i + 4];
    }
    return result;
}

SIMD_FUNCTION simd_i16x8 simd_i16x8_interleave_low(simd_i16x8 a, simd_i16x8 b) {
    simd_i16x8 result = {0};
    for (unsigned i = 0; i < 4; i += 1) {
        result.lane[i * 2] = a.lane[i];
        result.lane[i * 2 + 1] = b.lane[i];
    }
    return result;
}

SIMD_FUNCTION simd_i16x8 simd_i16x8_multiply_high(simd_i16x8 a, simd_i16x8 b) {
    simd_i16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (short)((a.lane[i] * b.lane[i]) >> 16);
    return result;
}

SIMD_FUNCTION simd_i16x8 simd_i16x8_shift_right(simd_i16x8 a, unsigned count) {
    simd_i16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (short)(a.lane[i] >> count);
    return result;
}

SIMD_FUNCTION simd_i16x8 simd_i16x8_splat(short value) {
    simd_i16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = value;
    return result;
}

SIMD_FUNCTION simd_i16x8 simd_i16x8_sub(simd_i16x8 a, simd_i16x8 b) {
    simd_i16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (short)(a.lane[i] - b.lane[i]);
    return result;
}

SIMD_FUNCTION simd_i32x4 simd_i32x4_add(simd_i32x4 a, simd_i32x4 b) {
    simd_i32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] + b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_i32x4_eq(simd_i32x4 a, simd_i32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] == b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_i32x4 simd_i32x4_from_f32x4_truncate(simd_f32x4 value) {
    simd_i32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = (int)value.lane[i];
    return result;
}

SIMD_FUNCTION simd_i32x4 simd_i32x4_from_u32x4_bits(simd_u32x4 value) {
    simd_i32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = (int)value.lane[i];
    return result;
}

SIMD_FUNCTION int simd_i32x4_get(simd_i32x4 value, unsigned lane) {
    int result = value.lane[lane];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_i32x4_gt(simd_i32x4 a, simd_i32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] > b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_i32x4 simd_i32x4_load(const int *source) {
    simd_i32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = source[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_i32x4_lt(simd_i32x4 a, simd_i32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] < b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_i32x4 simd_i32x4_splat(int value) {
    simd_i32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = value;
    return result;
}

SIMD_FUNCTION void simd_i32x4_store(int *destination, simd_i32x4 value) {
    for (unsigned i = 0; i < 4; i += 1) destination[i] = value.lane[i];
}

SIMD_FUNCTION simd_i32x4 simd_i32x4_sub(simd_i32x4 a, simd_i32x4 b) {
    simd_i32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] - b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u16x8 simd_u16x8_add(simd_u16x8 a, simd_u16x8 b) {
    simd_u16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (unsigned short)(a.lane[i] + b.lane[i]);
    return result;
}

SIMD_FUNCTION simd_u16x8 simd_u16x8_from_u8x16_bits(simd_u8x16 value) {
    simd_u16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (unsigned short)(value.lane[i * 2] | (value.lane[i * 2 + 1] << 8));
    return result;
}

SIMD_FUNCTION simd_u16x8 simd_u16x8_from_u8x16_high(simd_u8x16 value) {
    simd_u16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = value.lane[i + 8];
    return result;
}

SIMD_FUNCTION simd_u16x8 simd_u16x8_from_u8x16_low(simd_u8x16 value) {
    simd_u16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = value.lane[i + 0];
    return result;
}

SIMD_FUNCTION simd_u16x8 simd_u16x8_shift_left(simd_u16x8 a, unsigned count) {
    simd_u16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (unsigned short)(a.lane[i] << count);
    return result;
}

SIMD_FUNCTION simd_u16x8 simd_u16x8_shift_right(simd_u16x8 a, unsigned count) {
    simd_u16x8 result = {0};
    for (unsigned i = 0; i < 8; i += 1) result.lane[i] = (unsigned short)(a.lane[i] >> count);
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_add(simd_u32x4 a, simd_u32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] + b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_and(simd_u32x4 a, simd_u32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] & b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_and_not(simd_u32x4 a, simd_u32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] & ~b.lane[i];
    return result;
}

SIMD_FUNCTION unsigned simd_u32x4_bits(simd_u32x4 mask) {
    unsigned result = 0;
    for (unsigned i = 0; i < 4; i += 1) result |= (mask.lane[i] >> 31) << i;
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_eq(simd_u32x4 a, simd_u32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] == b.lane[i] ? 0xffffffffu : 0;
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_from_f32x4_bits(simd_f32x4 value) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = simd_u32x1_from_f32x1_bits(value.lane[i]);
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_from_i32x4_bits(simd_i32x4 value) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = (unsigned)value.lane[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_from_u16x8_high(simd_u16x8 value) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = value.lane[i + 4];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_from_u16x8_low(simd_u16x8 value) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = value.lane[i + 0];
    return result;
}

SIMD_FUNCTION unsigned simd_u32x4_get(simd_u32x4 value, unsigned lane) {
    unsigned result = value.lane[lane];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_load(const unsigned *source) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = source[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_or(simd_u32x4 a, simd_u32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] | b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_shift_left(simd_u32x4 a, unsigned count) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] << count;
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_shift_right(simd_u32x4 a, unsigned count) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] >> count;
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_splat(unsigned value) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = value;
    return result;
}

SIMD_FUNCTION void simd_u32x4_store(unsigned *destination, simd_u32x4 value) {
    for (unsigned i = 0; i < 4; i += 1) destination[i] = value.lane[i];
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_sub(simd_u32x4 a, simd_u32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] - b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_xor(simd_u32x4 a, simd_u32x4 b) {
    simd_u32x4 result = {0};
    for (unsigned i = 0; i < 4; i += 1) result.lane[i] = a.lane[i] ^ b.lane[i];
    return result;
}

SIMD_FUNCTION simd_u8x16 simd_u8x16_from_i16x8_pair_saturating(simd_i16x8 low, simd_i16x8 high) {
    simd_u8x16 result = {0};
    for (unsigned i = 0; i < 16; i += 1) {
        short value = i < 8 ? low.lane[i] : high.lane[i - 8];
        if (value < 0) value = 0;
        if (value > 255) value = 255;
        result.lane[i] = (unsigned char)value;
    }
    return result;
}

SIMD_FUNCTION simd_u8x16 simd_u8x16_interleave_high(simd_u8x16 a, simd_u8x16 b) {
    simd_u8x16 result = {0};
    for (unsigned i = 0; i < 8; i += 1) {
        result.lane[i * 2] = a.lane[i + 8];
        result.lane[i * 2 + 1] = b.lane[i + 8];
    }
    return result;
}

SIMD_FUNCTION simd_u8x16 simd_u8x16_interleave_low(simd_u8x16 a, simd_u8x16 b) {
    simd_u8x16 result = {0};
    for (unsigned i = 0; i < 8; i += 1) {
        result.lane[i * 2] = a.lane[i];
        result.lane[i * 2 + 1] = b.lane[i];
    }
    return result;
}

SIMD_FUNCTION simd_u8x16 simd_u8x16_load(const unsigned char *source) {
    simd_u8x16 result = {0};
    for (unsigned i = 0; i < 16; i += 1) result.lane[i] = source[i];
    return result;
}

SIMD_FUNCTION simd_u8x16 simd_u8x16_splat(unsigned char value) {
    simd_u8x16 result = {0};
    for (unsigned i = 0; i < 16; i += 1) result.lane[i] = value;
    return result;
}

SIMD_FUNCTION void simd_u8x16_store(unsigned char *destination, simd_u8x16 value) {
    for (unsigned i = 0; i < 16; i += 1) destination[i] = value.lane[i];
}

#endif

SIMD_FUNCTION unsigned simd_count_padded(unsigned count) {
    return (count + SIMD_WIDE_COUNT - 1) / SIMD_WIDE_COUNT * SIMD_WIDE_COUNT;
}

SIMD_FUNCTION float simd_f32x1_abs(float a) {
    return simd_f32x1_from_u32x1_bits(simd_u32x1_from_f32x1_bits(a) & 0x7fffffffu);
}

SIMD_FUNCTION float simd_f32x1_add(float a, float b) {
    return a + b;
}

SIMD_FUNCTION float simd_f32x1_broadcast_lane(float a, unsigned lane) {
    (void)lane;
    return a;
}

SIMD_FUNCTION float simd_f32x1_ceil(float a) {
    float truncated = simd_f32x1_truncate(a);
    return truncated < a ? truncated + 1.f : truncated;
}

SIMD_FUNCTION float simd_f32x1_div(float a, float b) {
    return a / b;
}

SIMD_FUNCTION unsigned simd_f32x1_eq(float a, float b) {
    return a == b ? 0xffffffffu : 0;
}

SIMD_FUNCTION float simd_f32x1_floor(float a) {
    float truncated = simd_f32x1_truncate(a);
    return truncated > a ? truncated - 1.f : truncated;
}

SIMD_FUNCTION float simd_f32x1_from_i32x1(int value) {
    return (float)value;
}

SIMD_FUNCTION float simd_f32x1_from_u32x1_bits(unsigned value) {
    union { unsigned from; float to; } bits = { value };
    return bits.to;
}

SIMD_FUNCTION unsigned simd_f32x1_ge(float a, float b) {
    return a >= b ? 0xffffffffu : 0;
}

SIMD_FUNCTION float simd_f32x1_get(float value, unsigned lane) {
    (void)lane;
    return value;
}

SIMD_FUNCTION unsigned simd_f32x1_gt(float a, float b) {
    return a > b ? 0xffffffffu : 0;
}

SIMD_FUNCTION unsigned simd_f32x1_le(float a, float b) {
    return a <= b ? 0xffffffffu : 0;
}

SIMD_FUNCTION float simd_f32x1_load(const float *source) {
    return *source;
}

SIMD_FUNCTION unsigned simd_f32x1_lt(float a, float b) {
    return a < b ? 0xffffffffu : 0;
}

SIMD_FUNCTION float simd_f32x1_max(float a, float b) {
    return a > b ? a : b;
}

SIMD_FUNCTION float simd_f32x1_min(float a, float b) {
    return a < b ? a : b;
}

SIMD_FUNCTION float simd_f32x1_mul(float a, float b) {
    return a * b;
}

SIMD_FUNCTION float simd_f32x1_mul_add(float a, float b, float c) {
    float product = a * b;
    return product + c;
}

SIMD_FUNCTION unsigned simd_f32x1_ne(float a, float b) {
    return a != b ? 0xffffffffu : 0;
}

SIMD_FUNCTION float simd_f32x1_neg(float a) {
    return -a;
}

SIMD_FUNCTION float simd_f32x1_reduce_add_pairs(float a) {
    return a;
}

SIMD_FUNCTION float simd_f32x1_reduce_max(float a) {
    return a;
}

SIMD_FUNCTION float simd_f32x1_reduce_min(float a) {
    return a;
}

SIMD_FUNCTION float simd_f32x1_round(float a) {
    float truncated = simd_f32x1_truncate(a);
    float fraction = a - truncated;
    _Bool rounds_away = fraction >= 0.5f || fraction <= -0.5f;
    float away = a < 0 ? -1.f : 1.f;
    return rounds_away ? truncated + away : truncated;
}

SIMD_FUNCTION float simd_f32x1_select(unsigned mask, float if_true, float if_false) {
    return mask != 0 ? if_true : if_false;
}

SIMD_FUNCTION float simd_f32x1_splat(float value) {
    return value;
}

SIMD_FUNCTION float simd_f32x1_sqrt(float a) {
    float result = SIMD_SQRTF(a);
    return result;
}

SIMD_FUNCTION void simd_f32x1_store(float *destination, float value) {
    *destination = value;
}

SIMD_FUNCTION float simd_f32x1_sub(float a, float b) {
    return a - b;
}

SIMD_FUNCTION float simd_f32x1_truncate(float a) {
    _Bool is_fractional = a < 8388608.f && a > -8388608.f;
    return is_fractional ? (float)(int)a : a;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_ceil(simd_f32x4 a) {
    simd_f32x4 truncated = simd_f32x4_truncate(a);
    simd_f32x4 result = simd_f32x4_add(truncated, simd_f32x4_select(simd_f32x4_lt(truncated, a), simd_f32x4_splat(1.f), simd_f32x4_splat(0)));
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_floor(simd_f32x4 a) {
    simd_f32x4 truncated = simd_f32x4_truncate(a);
    simd_f32x4 result = simd_f32x4_sub(truncated, simd_f32x4_select(simd_f32x4_gt(truncated, a), simd_f32x4_splat(1.f), simd_f32x4_splat(0)));
    return result;
}

SIMD_FUNCTION float simd_f32x4_reduce_add_pairs(simd_f32x4 a) {
    float result = (simd_f32x4_get(a, 0) + simd_f32x4_get(a, 1)) + (simd_f32x4_get(a, 2) + simd_f32x4_get(a, 3));
    return result;
}

SIMD_FUNCTION float simd_f32x4_reduce_max(simd_f32x4 a) {
    float result = simd_f32x4_get(a, 0);
    for (unsigned i = 1; i < 4; i += 1) result = simd_f32x1_max(simd_f32x4_get(a, i), result);
    return result;
}

SIMD_FUNCTION float simd_f32x4_reduce_min(simd_f32x4 a) {
    float result = simd_f32x4_get(a, 0);
    for (unsigned i = 1; i < 4; i += 1) result = simd_f32x1_min(simd_f32x4_get(a, i), result);
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_round(simd_f32x4 a) {
    simd_f32x4 truncated = simd_f32x4_truncate(a);
    simd_u32x4 rounds_away = simd_f32x4_ge(simd_f32x4_abs(simd_f32x4_sub(a, truncated)), simd_f32x4_splat(0.5f));
    simd_f32x4 away = simd_f32x4_select(simd_f32x4_lt(a, simd_f32x4_splat(0)), simd_f32x4_splat(-1.f), simd_f32x4_splat(1.f));
    simd_f32x4 result = simd_f32x4_add(truncated, simd_f32x4_select(rounds_away, away, simd_f32x4_splat(0)));
    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_select(simd_u32x4 mask, simd_f32x4 if_true, simd_f32x4 if_false) {
    simd_f32x4 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_f32x4)((mask & (simd_u32x4)if_true) | (~mask & (simd_u32x4)if_false));
    }
    #elif SIMD_BACKEND_SSE2
    {
        __m128i chosen = _mm_or_si128(_mm_and_si128(mask.v, _mm_castps_si128(if_true.v)), _mm_andnot_si128(mask.v, _mm_castps_si128(if_false.v)));
        result.v = _mm_castsi128_ps(chosen);
    }
    #else
    {
        for (unsigned i = 0; i < 4; i += 1) result.lane[i] = simd_f32x1_select(mask.lane[i], if_true.lane[i], if_false.lane[i]);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x4 simd_f32x4_truncate(simd_f32x4 a) {
    simd_u32x4 is_fractional = simd_f32x4_lt(simd_f32x4_abs(a), simd_f32x4_splat(8388608.f));
    simd_f32x4 convertible = simd_f32x4_select(is_fractional, a, simd_f32x4_splat(0));
    simd_f32x4 result = simd_f32x4_select(is_fractional, simd_f32x4_from_i32x4(simd_i32x4_from_f32x4_truncate(convertible)), a);
    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_abs(simd_f32x8 a) {
    simd_f32x8 result = simd_f32x8_from_u32x8_bits(simd_u32x8_and(simd_u32x8_from_f32x8_bits(a), simd_u32x8_splat(0x7fffffffu)));
    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_add(simd_f32x8 a, simd_f32x8 b) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a + b;
    }
    #else
    {
        result.low = simd_f32x4_add(a.low, b.low);
        result.high = simd_f32x4_add(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_broadcast_lane(simd_f32x8 a, unsigned lane) {
    simd_f32x8 result = simd_f32x8_splat(simd_f32x8_get(a, lane));
    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_ceil(simd_f32x8 a) {
    simd_f32x8 truncated = simd_f32x8_truncate(a);
    simd_f32x8 result = simd_f32x8_add(truncated, simd_f32x8_select(simd_f32x8_lt(truncated, a), simd_f32x8_splat(1.f), simd_f32x8_splat(0)));
    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_div(simd_f32x8 a, simd_f32x8 b) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a / b;
    }
    #else
    {
        result.low = simd_f32x4_div(a.low, b.low);
        result.high = simd_f32x4_div(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_f32x8_eq(simd_f32x8 a, simd_f32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a == b);
    }
    #else
    {
        result.low = simd_f32x4_eq(a.low, b.low);
        result.high = simd_f32x4_eq(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_floor(simd_f32x8 a) {
    simd_f32x8 truncated = simd_f32x8_truncate(a);
    simd_f32x8 result = simd_f32x8_sub(truncated, simd_f32x8_select(simd_f32x8_gt(truncated, a), simd_f32x8_splat(1.f), simd_f32x8_splat(0)));
    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_from_i32x8(simd_i32x8 value) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = __builtin_convertvector(value, simd_f32x8);
    }
    #else
    {
        result.low = simd_f32x4_from_i32x4(value.low);
        result.high = simd_f32x4_from_i32x4(value.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_from_u32x8_bits(simd_u32x8 value) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_f32x8)value;
    }
    #else
    {
        result.low = simd_f32x4_from_u32x4_bits(value.low);
        result.high = simd_f32x4_from_u32x4_bits(value.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_f32x8_ge(simd_f32x8 a, simd_f32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a >= b);
    }
    #else
    {
        result.low = simd_f32x4_ge(a.low, b.low);
        result.high = simd_f32x4_ge(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION float simd_f32x8_get(simd_f32x8 value, unsigned lane) {
    float result = 0;

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = value[lane];
    }
    #else
    {
        result = lane < 4 ? simd_f32x4_get(value.low, lane) : simd_f32x4_get(value.high, lane - 4);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_f32x8_gt(simd_f32x8 a, simd_f32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a > b);
    }
    #else
    {
        result.low = simd_f32x4_gt(a.low, b.low);
        result.high = simd_f32x4_gt(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_f32x8_le(simd_f32x8 a, simd_f32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a <= b);
    }
    #else
    {
        result.low = simd_f32x4_le(a.low, b.low);
        result.high = simd_f32x4_le(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_load(const float *source) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        __builtin_memcpy(&result, source, sizeof result);
    }
    #else
    {
        result.low = simd_f32x4_load(source);
        result.high = simd_f32x4_load(source + 4);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_f32x8_lt(simd_f32x8 a, simd_f32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a < b);
    }
    #else
    {
        result.low = simd_f32x4_lt(a.low, b.low);
        result.high = simd_f32x4_lt(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_max(simd_f32x8 a, simd_f32x8 b) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = simd_f32x8_select(simd_f32x8_gt(a, b), a, b);
    }
    #else
    {
        result.low = simd_f32x4_max(a.low, b.low);
        result.high = simd_f32x4_max(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_min(simd_f32x8 a, simd_f32x8 b) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = simd_f32x8_select(simd_f32x8_lt(a, b), a, b);
    }
    #else
    {
        result.low = simd_f32x4_min(a.low, b.low);
        result.high = simd_f32x4_min(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_mul(simd_f32x8 a, simd_f32x8 b) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a * b;
    }
    #else
    {
        result.low = simd_f32x4_mul(a.low, b.low);
        result.high = simd_f32x4_mul(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_mul_add(simd_f32x8 a, simd_f32x8 b, simd_f32x8 c) {
    simd_f32x8 result = simd_f32x8_add(simd_f32x8_mul(a, b), c);
    return result;
}

SIMD_FUNCTION simd_u32x8 simd_f32x8_ne(simd_f32x8 a, simd_f32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a != b);
    }
    #else
    {
        result.low = simd_f32x4_ne(a.low, b.low);
        result.high = simd_f32x4_ne(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_neg(simd_f32x8 a) {
    simd_f32x8 result = simd_f32x8_from_u32x8_bits(simd_u32x8_xor(simd_u32x8_from_f32x8_bits(a), simd_u32x8_splat(0x80000000u)));
    return result;
}

SIMD_FUNCTION float simd_f32x8_reduce_add_pairs(simd_f32x8 a) {
    float low = (simd_f32x8_get(a, 0) + simd_f32x8_get(a, 1)) + (simd_f32x8_get(a, 2) + simd_f32x8_get(a, 3));
    float high = (simd_f32x8_get(a, 4) + simd_f32x8_get(a, 5)) + (simd_f32x8_get(a, 6) + simd_f32x8_get(a, 7));
    return low + high;
}

SIMD_FUNCTION float simd_f32x8_reduce_max(simd_f32x8 a) {
    float result = simd_f32x8_get(a, 0);
    for (unsigned i = 1; i < 8; i += 1) result = simd_f32x1_max(simd_f32x8_get(a, i), result);
    return result;
}

SIMD_FUNCTION float simd_f32x8_reduce_min(simd_f32x8 a) {
    float result = simd_f32x8_get(a, 0);
    for (unsigned i = 1; i < 8; i += 1) result = simd_f32x1_min(simd_f32x8_get(a, i), result);
    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_round(simd_f32x8 a) {
    simd_f32x8 truncated = simd_f32x8_truncate(a);
    simd_u32x8 rounds_away = simd_f32x8_ge(simd_f32x8_abs(simd_f32x8_sub(a, truncated)), simd_f32x8_splat(0.5f));
    simd_f32x8 away = simd_f32x8_select(simd_f32x8_lt(a, simd_f32x8_splat(0)), simd_f32x8_splat(-1.f), simd_f32x8_splat(1.f));
    simd_f32x8 result = simd_f32x8_add(truncated, simd_f32x8_select(rounds_away, away, simd_f32x8_splat(0)));
    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_select(simd_u32x8 mask, simd_f32x8 if_true, simd_f32x8 if_false) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_f32x8)((mask & (simd_u32x8)if_true) | (~mask & (simd_u32x8)if_false));
    }
    #else
    {
        result.low = simd_f32x4_select(mask.low, if_true.low, if_false.low);
        result.high = simd_f32x4_select(mask.high, if_true.high, if_false.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_splat(float value) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result += value;
    }
    #else
    {
        result.low = simd_f32x4_splat(value);
        result.high = simd_f32x4_splat(value);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_sqrt(simd_f32x8 a) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = __builtin_elementwise_sqrt(a);
    }
    #else
    {
        result.low = simd_f32x4_sqrt(a.low);
        result.high = simd_f32x4_sqrt(a.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION void simd_f32x8_store(float *destination, simd_f32x8 value) {
    #if SIMD_BACKEND_CLANG_VECTOR
    {
        __builtin_memcpy(destination, &value, sizeof value);
    }
    #else
    {
        simd_f32x4_store(destination, value.low);
        simd_f32x4_store(destination + 4, value.high);
    }
    #endif
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_sub(simd_f32x8 a, simd_f32x8 b) {
    simd_f32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a - b;
    }
    #else
    {
        result.low = simd_f32x4_sub(a.low, b.low);
        result.high = simd_f32x4_sub(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_f32x8 simd_f32x8_truncate(simd_f32x8 a) {
    simd_u32x8 is_fractional = simd_f32x8_lt(simd_f32x8_abs(a), simd_f32x8_splat(8388608.f));
    simd_f32x8 convertible = simd_f32x8_select(is_fractional, a, simd_f32x8_splat(0));
    simd_f32x8 result = simd_f32x8_select(is_fractional, simd_f32x8_from_i32x8(simd_i32x8_from_f32x8_truncate(convertible)), a);
    return result;
}

SIMD_FUNCTION int simd_i32x1_add(int a, int b) {
    return a + b;
}

SIMD_FUNCTION unsigned simd_i32x1_eq(int a, int b) {
    return a == b ? 0xffffffffu : 0;
}

SIMD_FUNCTION int simd_i32x1_from_f32x1_round(float value) {
    return (int)simd_f32x1_round(value);
}

SIMD_FUNCTION int simd_i32x1_from_f32x1_truncate(float value) {
    return (int)value;
}

SIMD_FUNCTION int simd_i32x1_from_u32x1_bits(unsigned value) {
    return (int)value;
}

SIMD_FUNCTION int simd_i32x1_get(int value, unsigned lane) {
    (void)lane;
    return value;
}

SIMD_FUNCTION unsigned simd_i32x1_gt(int a, int b) {
    return a > b ? 0xffffffffu : 0;
}

SIMD_FUNCTION int simd_i32x1_iota(void) {
    return 0;
}

SIMD_FUNCTION int simd_i32x1_load(const int *source) {
    return *source;
}

SIMD_FUNCTION unsigned simd_i32x1_lt(int a, int b) {
    return a < b ? 0xffffffffu : 0;
}

SIMD_FUNCTION int simd_i32x1_splat(int value) {
    return value;
}

SIMD_FUNCTION void simd_i32x1_store(int *destination, int value) {
    *destination = value;
}

SIMD_FUNCTION int simd_i32x1_sub(int a, int b) {
    return a - b;
}

SIMD_FUNCTION simd_i32x4 simd_i32x4_iota(void) {
    int lanes[4] = { 0, 1, 2, 3 };
    simd_i32x4 result = simd_i32x4_load(lanes);
    return result;
}

SIMD_FUNCTION simd_i32x8 simd_i32x8_add(simd_i32x8 a, simd_i32x8 b) {
    simd_i32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a + b;
    }
    #else
    {
        result.low = simd_i32x4_add(a.low, b.low);
        result.high = simd_i32x4_add(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_i32x8_eq(simd_i32x8 a, simd_i32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a == b);
    }
    #else
    {
        result.low = simd_i32x4_eq(a.low, b.low);
        result.high = simd_i32x4_eq(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_i32x8 simd_i32x8_from_f32x8_round(simd_f32x8 value) {
    simd_i32x8 result = simd_i32x8_from_f32x8_truncate(simd_f32x8_round(value));
    return result;
}

SIMD_FUNCTION simd_i32x8 simd_i32x8_from_f32x8_truncate(simd_f32x8 value) {
    simd_i32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = __builtin_convertvector(value, simd_i32x8);
    }
    #else
    {
        result.low = simd_i32x4_from_f32x4_truncate(value.low);
        result.high = simd_i32x4_from_f32x4_truncate(value.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_i32x8 simd_i32x8_from_u32x8_bits(simd_u32x8 value) {
    simd_i32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_i32x8)value;
    }
    #else
    {
        result.low = simd_i32x4_from_u32x4_bits(value.low);
        result.high = simd_i32x4_from_u32x4_bits(value.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION int simd_i32x8_get(simd_i32x8 value, unsigned lane) {
    int result = 0;

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = value[lane];
    }
    #else
    {
        result = lane < 4 ? simd_i32x4_get(value.low, lane) : simd_i32x4_get(value.high, lane - 4);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_i32x8_gt(simd_i32x8 a, simd_i32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a > b);
    }
    #else
    {
        result.low = simd_i32x4_gt(a.low, b.low);
        result.high = simd_i32x4_gt(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_i32x8 simd_i32x8_iota(void) {
    int lanes[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    simd_i32x8 result = simd_i32x8_load(lanes);
    return result;
}

SIMD_FUNCTION simd_i32x8 simd_i32x8_load(const int *source) {
    simd_i32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        __builtin_memcpy(&result, source, sizeof result);
    }
    #else
    {
        result.low = simd_i32x4_load(source);
        result.high = simd_i32x4_load(source + 4);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_i32x8_lt(simd_i32x8 a, simd_i32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a < b);
    }
    #else
    {
        result.low = simd_i32x4_lt(a.low, b.low);
        result.high = simd_i32x4_lt(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_i32x8 simd_i32x8_splat(int value) {
    simd_i32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result += value;
    }
    #else
    {
        result.low = simd_i32x4_splat(value);
        result.high = simd_i32x4_splat(value);
    }
    #endif

    return result;
}

SIMD_FUNCTION void simd_i32x8_store(int *destination, simd_i32x8 value) {
    #if SIMD_BACKEND_CLANG_VECTOR
    {
        __builtin_memcpy(destination, &value, sizeof value);
    }
    #else
    {
        simd_i32x4_store(destination, value.low);
        simd_i32x4_store(destination + 4, value.high);
    }
    #endif
}

SIMD_FUNCTION simd_i32x8 simd_i32x8_sub(simd_i32x8 a, simd_i32x8 b) {
    simd_i32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a - b;
    }
    #else
    {
        result.low = simd_i32x4_sub(a.low, b.low);
        result.high = simd_i32x4_sub(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION unsigned simd_u32x1_add(unsigned a, unsigned b) {
    return a + b;
}

SIMD_FUNCTION _Bool simd_u32x1_all(unsigned mask) {
    return mask >> 31;
}

SIMD_FUNCTION unsigned simd_u32x1_and(unsigned a, unsigned b) {
    return a & b;
}

SIMD_FUNCTION unsigned simd_u32x1_and_not(unsigned a, unsigned b) {
    return a & ~b;
}

SIMD_FUNCTION _Bool simd_u32x1_any(unsigned mask) {
    return mask >> 31;
}

SIMD_FUNCTION unsigned simd_u32x1_bits(unsigned mask) {
    return mask >> 31;
}

SIMD_FUNCTION unsigned simd_u32x1_eq(unsigned a, unsigned b) {
    return a == b ? 0xffffffffu : 0;
}

SIMD_FUNCTION unsigned simd_u32x1_from_f32x1_bits(float value) {
    union { float from; unsigned to; } bits = { value };
    return bits.to;
}

SIMD_FUNCTION unsigned simd_u32x1_from_i32x1_bits(int value) {
    return (unsigned)value;
}

SIMD_FUNCTION unsigned simd_u32x1_get(unsigned value, unsigned lane) {
    (void)lane;
    return value;
}

SIMD_FUNCTION unsigned simd_u32x1_load(const unsigned *source) {
    return *source;
}

SIMD_FUNCTION unsigned simd_u32x1_mask_first(unsigned valid_lane_count) {
    return valid_lane_count > 0 ? 0xffffffffu : 0;
}

SIMD_FUNCTION unsigned simd_u32x1_or(unsigned a, unsigned b) {
    return a | b;
}

SIMD_FUNCTION unsigned simd_u32x1_shift_left(unsigned a, unsigned count) {
    return a << count;
}

SIMD_FUNCTION unsigned simd_u32x1_shift_right(unsigned a, unsigned count) {
    return a >> count;
}

SIMD_FUNCTION unsigned simd_u32x1_splat(unsigned value) {
    return value;
}

SIMD_FUNCTION void simd_u32x1_store(unsigned *destination, unsigned value) {
    *destination = value;
}

SIMD_FUNCTION unsigned simd_u32x1_sub(unsigned a, unsigned b) {
    return a - b;
}

SIMD_FUNCTION unsigned simd_u32x1_xor(unsigned a, unsigned b) {
    return a ^ b;
}

SIMD_FUNCTION simd_u32x4 simd_u32x4_mask_first(unsigned valid_lane_count) {
    unsigned lanes[4] = {0};
    for (unsigned i = 0; i < 4; i += 1) lanes[i] = i < valid_lane_count ? 0xffffffffu : 0;
    simd_u32x4 result = simd_u32x4_load(lanes);
    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_add(simd_u32x8 a, simd_u32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a + b;
    }
    #else
    {
        result.low = simd_u32x4_add(a.low, b.low);
        result.high = simd_u32x4_add(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION _Bool simd_u32x8_all(simd_u32x8 mask) {
    _Bool result = simd_u32x8_bits(mask) == 0xffu;
    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_and(simd_u32x8 a, simd_u32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a & b;
    }
    #else
    {
        result.low = simd_u32x4_and(a.low, b.low);
        result.high = simd_u32x4_and(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_and_not(simd_u32x8 a, simd_u32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a & ~b;
    }
    #else
    {
        result.low = simd_u32x4_and_not(a.low, b.low);
        result.high = simd_u32x4_and_not(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION _Bool simd_u32x8_any(simd_u32x8 mask) {
    _Bool result = simd_u32x8_bits(mask) != 0;
    return result;
}

SIMD_FUNCTION unsigned simd_u32x8_bits(simd_u32x8 mask) {
    unsigned result = 0;

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        for (unsigned i = 0; i < 8; i += 1) result |= (mask[i] >> 31) << i;
    }
    #else
    {
        result = simd_u32x4_bits(mask.low) | (simd_u32x4_bits(mask.high) << 4);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_eq(simd_u32x8 a, simd_u32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)(a == b);
    }
    #else
    {
        result.low = simd_u32x4_eq(a.low, b.low);
        result.high = simd_u32x4_eq(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_from_f32x8_bits(simd_f32x8 value) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)value;
    }
    #else
    {
        result.low = simd_u32x4_from_f32x4_bits(value.low);
        result.high = simd_u32x4_from_f32x4_bits(value.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_from_i32x8_bits(simd_i32x8 value) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = (simd_u32x8)value;
    }
    #else
    {
        result.low = simd_u32x4_from_i32x4_bits(value.low);
        result.high = simd_u32x4_from_i32x4_bits(value.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION unsigned simd_u32x8_get(simd_u32x8 value, unsigned lane) {
    unsigned result = 0;

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = value[lane];
    }
    #else
    {
        result = lane < 4 ? simd_u32x4_get(value.low, lane) : simd_u32x4_get(value.high, lane - 4);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_load(const unsigned *source) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        __builtin_memcpy(&result, source, sizeof result);
    }
    #else
    {
        result.low = simd_u32x4_load(source);
        result.high = simd_u32x4_load(source + 4);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_mask_first(unsigned valid_lane_count) {
    unsigned lanes[8] = {0};
    for (unsigned i = 0; i < 8; i += 1) lanes[i] = i < valid_lane_count ? 0xffffffffu : 0;
    simd_u32x8 result = simd_u32x8_load(lanes);
    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_or(simd_u32x8 a, simd_u32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a | b;
    }
    #else
    {
        result.low = simd_u32x4_or(a.low, b.low);
        result.high = simd_u32x4_or(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_shift_left(simd_u32x8 a, unsigned count) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a << count;
    }
    #else
    {
        result.low = simd_u32x4_shift_left(a.low, count);
        result.high = simd_u32x4_shift_left(a.high, count);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_shift_right(simd_u32x8 a, unsigned count) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a >> count;
    }
    #else
    {
        result.low = simd_u32x4_shift_right(a.low, count);
        result.high = simd_u32x4_shift_right(a.high, count);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_splat(unsigned value) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result += value;
    }
    #else
    {
        result.low = simd_u32x4_splat(value);
        result.high = simd_u32x4_splat(value);
    }
    #endif

    return result;
}

SIMD_FUNCTION void simd_u32x8_store(unsigned *destination, simd_u32x8 value) {
    #if SIMD_BACKEND_CLANG_VECTOR
    {
        __builtin_memcpy(destination, &value, sizeof value);
    }
    #else
    {
        simd_u32x4_store(destination, value.low);
        simd_u32x4_store(destination + 4, value.high);
    }
    #endif
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_sub(simd_u32x8 a, simd_u32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a - b;
    }
    #else
    {
        result.low = simd_u32x4_sub(a.low, b.low);
        result.high = simd_u32x4_sub(a.high, b.high);
    }
    #endif

    return result;
}

SIMD_FUNCTION simd_u32x8 simd_u32x8_xor(simd_u32x8 a, simd_u32x8 b) {
    simd_u32x8 result = {0};

    #if SIMD_BACKEND_CLANG_VECTOR
    {
        result = a ^ b;
    }
    #else
    {
        result.low = simd_u32x4_xor(a.low, b.low);
        result.high = simd_u32x4_xor(a.high, b.high);
    }
    #endif

    return result;
}

#if defined(__clang__)
    #pragma clang diagnostic pop
#endif


#endif // SIMD_IMPLEMENTATION
