// https://github.com/felix-u 2026-11-26
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(SMALL_SNPRINTF_H)
#define SMALL_SNPRINTF_H


#if !defined(SMALL_SNPRINTF_NO_STD_INCLUDE)
    #include <stddef.h> // size_t
    #include <stdarg.h>
#endif

#if !defined(SMALL_SNPRINTF_FUNCTION)
    #define SMALL_SNPRINTF_FUNCTION
#endif

SMALL_SNPRINTF_FUNCTION int small_snprintf(char *buffer, size_t buffer_size, const char *format, ...);
SMALL_SNPRINTF_FUNCTION int small_vsnprintf(char *buffer, size_t buffer_size, const char *format, va_list arguments);


#endif // SMALL_SNPRINTF_H


#if defined(SMALL_SNPRINTF_IMPLEMENTATION)


#if !defined(SMALL_SNPRINTF_UNKNOWN_FORMAT_HANDLER)
    #define SMALL_SNPRINTF_UNKNOWN_FORMAT_HANDLER(buffer, buffer_size, format, index, arguments) ((void)(buffer), (void)(buffer_size), -1)
#endif

#if !defined(SMALL_SNPRINTF_ASSERT)
    #if defined(SMALL_SNPRINTF_NO_STD_INCLUDE)
        #error "Provide a custom definition for SMALL_SNPRINTF_ASSERT, since you defined SMALL_SNPRINTF_NO_STD_INCLUDE."
    #else
        #include <assert.h>
        #define SMALL_SNPRINTF_ASSERT assert
    #endif
#endif

#if defined(__LDBL_MANT_DIG__)
    #define SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS __LDBL_MANT_DIG__
#else
    #define SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS 53
#endif

#define SMALL_SNPRINTF__U64_DIGIT_CAPACITY 64

typedef struct small_snprintf__Output {
    char *buffer;
    size_t buffer_size;
    size_t written;
} small_snprintf__Output;

SMALL_SNPRINTF_FUNCTION int small_snprintf(char *buffer, size_t buffer_size, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    int result = small_vsnprintf(buffer, buffer_size, format, arguments);
    va_end(arguments);
    return result;
}

static int small_snprintf__digits_from_u64(char digits[SMALL_SNPRINTF__U64_DIGIT_CAPACITY], unsigned long long value, unsigned long long base, _Bool uppercase) {
    const char *character_from_digit = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    int first_digit_index = SMALL_SNPRINTF__U64_DIGIT_CAPACITY;
    do {
        first_digit_index -= 1;
        digits[first_digit_index] = character_from_digit[value % base];
        value /= base;
    } while (value > 0);
    return first_digit_index;
}

static int small_snprintf__utf8_from_code_point(char utf8[4], unsigned code_point) {
    _Bool is_surrogate = 0xd800 <= code_point && code_point <= 0xdfff;
    if (is_surrogate || code_point > 0x10ffff) code_point = 0xfffd;

    int length = 0;
    if (code_point < 0x80) {
        utf8[0] = (char)code_point;
        length = 1;
    } else if (code_point < 0x800) {
        utf8[0] = (char)(0xc0 | (code_point >> 6));
        utf8[1] = (char)(0x80 | (code_point & 0x3f));
        length = 2;
    } else if (code_point < 0x10000) {
        utf8[0] = (char)(0xe0 | (code_point >> 12));
        utf8[1] = (char)(0x80 | ((code_point >> 6) & 0x3f));
        utf8[2] = (char)(0x80 | (code_point & 0x3f));
        length = 3;
    } else {
        utf8[0] = (char)(0xf0 | (code_point >> 18));
        utf8[1] = (char)(0x80 | ((code_point >> 12) & 0x3f));
        utf8[2] = (char)(0x80 | ((code_point >> 6) & 0x3f));
        utf8[3] = (char)(0x80 | (code_point & 0x3f));
        length = 4;
    }
    
    return length;
}

static void small_snprintf__write(small_snprintf__Output *output, const char *data, size_t count) {
    size_t room = output->written + 1 < output->buffer_size ? output->buffer_size - output->written - 1 : 0;
    size_t copy_count = count < room ? count : room;
    for (size_t i = 0; i < copy_count; i += 1) output->buffer[output->written + i] = data[i];
    output->written += count;
}

static void small_snprintf__write_repeated(small_snprintf__Output *output, char character, int count) {
    size_t positive_count = count > 0 ? (size_t)count : 0;
    size_t room = output->written + 1 < output->buffer_size ? output->buffer_size - output->written - 1 : 0;
    size_t copy_count = positive_count < room ? positive_count : room;
    for (size_t i = 0; i < copy_count; i += 1) output->buffer[output->written + i] = character;
    output->written += positive_count;
}

static void small_snprintf__write_field_start(small_snprintf__Output *output, const char *prefix, int prefix_length, int content_length, int width, _Bool is_left_aligned, _Bool is_zero_filled) {
    int padding = width - prefix_length - content_length;
    if (!is_left_aligned && !is_zero_filled) small_snprintf__write_repeated(output, ' ', padding);
    small_snprintf__write(output, prefix, (size_t)prefix_length);
    if (!is_left_aligned && is_zero_filled) small_snprintf__write_repeated(output, '0', padding);
}

SMALL_SNPRINTF_FUNCTION int small_vsnprintf(char *buffer, size_t buffer_size, const char *format, va_list arguments_parameter) {
    small_snprintf__Output output = { .buffer = buffer, .buffer_size = buffer_size };

    va_list arguments;
    va_copy(arguments, arguments_parameter);

    size_t i = 0;
    while (format[i] != 0) {
        size_t literal_start = i;
        while (format[i] != 0 && format[i] != '%') i += 1;
        small_snprintf__write(&output, &format[literal_start], i - literal_start);

        _Bool is_conversion = format[i] == '%';
        if (is_conversion) {
            size_t percent_index = i;
            i += 1;

            _Bool is_left_aligned = 0;
            _Bool is_sign_shown = 0;
            _Bool is_space_shown = 0;
            _Bool is_alternate_form = 0;
            _Bool is_zero_filled = 0;
            _Bool is_parsing_flags = 1;
            while (is_parsing_flags) {
                switch (format[i]) {
                    case '-': is_left_aligned = 1; break;
                    case '+': is_sign_shown = 1; break;
                    case ' ': is_space_shown = 1; break;
                    case '#': is_alternate_form = 1; break;
                    case '0': is_zero_filled = 1; break;
                    default: is_parsing_flags = 0; break;
                }
                i += (size_t)is_parsing_flags;
            }

            enum { FIELD_NUMBER_MAX = 99999999 };

            int width = 0;
            if (format[i] == '*') {
                width = va_arg(arguments, int);
                if (width < 0) {
                    is_left_aligned = 1;
                    width = width < -FIELD_NUMBER_MAX ? FIELD_NUMBER_MAX : -width;
                }
                i += 1;
            } else while ('0' <= format[i] && format[i] <= '9') {
                width = width > FIELD_NUMBER_MAX ? width : width * 10 + (format[i] - '0');
                i += 1;
            }

            int precision = -1;
            if (format[i] == '.') {
                i += 1;
                precision = 0;
                if (format[i] == '*') {
                    precision = va_arg(arguments, int);
                    if (precision < 0) precision = -1;
                    i += 1;
                } else while ('0' <= format[i] && format[i] <= '9') {
                    precision = precision > FIELD_NUMBER_MAX ? precision : precision * 10 + (format[i] - '0');
                    i += 1;
                }
            }

            int argument_size = (int)sizeof(int);
            _Bool is_wide_character = 0;
            _Bool is_long_double = 0;
            switch (format[i]) {
                case 'h': {
                    _Bool is_char = format[i + 1] == 'h';
                    argument_size = is_char ? 1 : 2;
                    i += 1 + (size_t)is_char;
                } break;
                case 'l': {
                    _Bool is_long_long = format[i + 1] == 'l';
                    argument_size = is_long_long ? (int)sizeof(long long) : (int)sizeof(long);
                    is_wide_character = !is_long_long;
                    i += 1 + (size_t)is_long_long;
                } break;
                case 'j': argument_size = (int)sizeof(long long); i += 1; break;
                case 'z': case 't': argument_size = (int)sizeof(size_t); i += 1; break;
                case 'L': is_long_double = 1; i += 1; break;
                case 'w': {
                    int bit_count = 0;
                    size_t bit_count_end = i + 1;
                    while ('0' <= format[bit_count_end] && format[bit_count_end] <= '9' && bit_count < 100) {
                        bit_count = bit_count * 10 + (format[bit_count_end] - '0');
                        bit_count_end += 1;
                    }
                    _Bool is_bit_count_valid = bit_count == 8 || bit_count == 16 || bit_count == 32 || bit_count == 64;
                    if (is_bit_count_valid) {
                        argument_size = bit_count / 8;
                        i = bit_count_end;
                    }
                } break;
                default: break;
            }

            char conversion = format[i];
            size_t field_start = output.written;
            _Bool is_width_applied = 1;

            switch (conversion) {
                case 'd': case 'i': case 'u': case 'o': case 'x': case 'X': case 'b': case 'B': case 'p': {
                    unsigned long long value = 0;
                    _Bool is_negative = 0;
                    _Bool is_signed = conversion == 'd' || conversion == 'i';
                    if (conversion == 'p') {
                        value = (unsigned long long)(size_t)va_arg(arguments, void *);
                    } else if (is_signed) {
                        long long signed_value = 0;
                        switch (argument_size) {
                            case 1: signed_value = (signed char)va_arg(arguments, int); break;
                            case 2: signed_value = (short)va_arg(arguments, int); break;
                            case 8: signed_value = va_arg(arguments, long long); break;
                            default: signed_value = va_arg(arguments, int); break;
                        }
                        is_negative = signed_value < 0;
                        value = is_negative ? 0ull - (unsigned long long)signed_value : (unsigned long long)signed_value;
                    } else {
                        switch (argument_size) {
                            case 1: value = (unsigned char)va_arg(arguments, unsigned); break;
                            case 2: value = (unsigned short)va_arg(arguments, unsigned); break;
                            case 8: value = va_arg(arguments, unsigned long long); break;
                            default: value = va_arg(arguments, unsigned); break;
                        }
                    }

                    unsigned long long base = 10;
                    switch (conversion) {
                        case 'o': base = 8; break;
                        case 'x': case 'X': case 'p': base = 16; break;
                        case 'b': case 'B': base = 2; break;
                        default: break;
                    }

                    char prefix[2] = {0};
                    int prefix_length = 0;
                    if (is_signed) {
                        char sign = is_negative ? '-' : is_sign_shown ? '+' : is_space_shown ? ' ' : 0;
                        prefix[0] = sign;
                        prefix_length = sign != 0;
                    }
                    _Bool is_base_prefixed = conversion == 'p' || (is_alternate_form && value != 0 && conversion != 'o' && base != 10);
                    if (is_base_prefixed) {
                        prefix[0] = '0';
                        prefix[1] = conversion == 'p' ? 'x' : conversion;
                        prefix_length = 2;
                    }

                    char digits[SMALL_SNPRINTF__U64_DIGIT_CAPACITY] = {0};
                    int first_digit_index = SMALL_SNPRINTF__U64_DIGIT_CAPACITY;
                    _Bool has_digits = value != 0 || precision != 0;
                    if (has_digits) first_digit_index = small_snprintf__digits_from_u64(digits, value, base, conversion == 'X');
                    int digit_count = SMALL_SNPRINTF__U64_DIGIT_CAPACITY - first_digit_index;

                    int zero_count = precision > digit_count ? precision - digit_count : 0;
                    _Bool is_octal_zero_missing = conversion == 'o' && is_alternate_form && zero_count == 0 && (digit_count == 0 || digits[first_digit_index] != '0');
                    if (is_octal_zero_missing) zero_count = 1;

                    _Bool is_width_zero_filled = is_zero_filled && precision < 0;
                    small_snprintf__write_field_start(&output, prefix, prefix_length, zero_count + digit_count, width, is_left_aligned, is_width_zero_filled);
                    small_snprintf__write_repeated(&output, '0', zero_count);
                    small_snprintf__write(&output, &digits[first_digit_index], (size_t)digit_count);
                } break;
                case 'c': {
                    char utf8[4] = {0};
                    int length = 1;
                    if (is_wide_character) {
                        unsigned code_point = va_arg(arguments, unsigned);
                        if (sizeof L'\0' == 2) code_point &= 0xffff;
                        length = code_point == 0 ? 0 : small_snprintf__utf8_from_code_point(utf8, code_point);
                    } else utf8[0] = (char)va_arg(arguments, int);
                    small_snprintf__write_field_start(&output, "", 0, length, width, is_left_aligned, 0);
                    small_snprintf__write(&output, utf8, (size_t)length);
                } break;
                case 's': {
                    const void *string = va_arg(arguments, const void *);
                    _Bool is_wide_string = is_wide_character && string != 0;
                    if (string == 0) string = "(null)";

                    if (is_wide_string) {
                        int byte_count = 0;
                        for (int pass = 0; pass < 2; pass += 1) {
                            _Bool is_writing = pass == 1;
                            if (is_writing) small_snprintf__write_field_start(&output, "", 0, byte_count, width, is_left_aligned, 0);

                            int bytes_so_far = 0;
                            size_t unit_index = 0;
                            _Bool is_done = 0;
                            while (!is_done) {
                                unsigned code_point = 0;
                                size_t unit_count = 1;
                                if (sizeof L'\0' == 2) {
                                    const unsigned short *units = (const unsigned short *)string;
                                    code_point = units[unit_index];
                                    _Bool is_high_surrogate = 0xd800 <= code_point && code_point <= 0xdbff;
                                    _Bool is_pair = is_high_surrogate && 0xdc00 <= units[unit_index + 1] && units[unit_index + 1] <= 0xdfff;
                                    if (is_pair) {
                                        code_point = 0x10000 + ((code_point - 0xd800) << 10) + (units[unit_index + 1] - 0xdc00u);
                                        unit_count = 2;
                                    }
                                } else code_point = ((const unsigned *)string)[unit_index];

                                char utf8[4] = {0};
                                int length = small_snprintf__utf8_from_code_point(utf8, code_point);
                                is_done = code_point == 0 || (precision >= 0 && bytes_so_far + length > precision);
                                if (!is_done) {
                                    if (is_writing) small_snprintf__write(&output, utf8, (size_t)length);
                                    bytes_so_far += length;
                                    unit_index += unit_count;
                                }
                            }
                            byte_count = bytes_so_far;
                        }
                    } else {
                        const char *cstring = (const char *)string;
                        size_t length = 0;
                        while ((precision < 0 || length < (size_t)precision) && cstring[length] != 0) length += 1;
                        small_snprintf__write_field_start(&output, "", 0, (int)length, width, is_left_aligned, 0);
                        small_snprintf__write(&output, cstring, length);
                    }
                } break;
                case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': case 'a': case 'A': {
                    union { double floating; unsigned long long bits; } representation = {0};
#if SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS == 64 || SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS == 113
                    if (is_long_double) {
                        union { long double floating; unsigned long long words[2]; } wide = {0};
                        wide.floating = va_arg(arguments, long double);

                        unsigned long long top_bits = 0;
                        unsigned sign_and_exponent = 0;
                        _Bool is_fraction_nonzero = 0;
                        if (SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS == 64) {
                            top_bits = wide.words[0];
                            sign_and_exponent = (unsigned)(wide.words[1] & 0xffff);
                            is_fraction_nonzero = (top_bits << 1) != 0;
                        } else {
                            unsigned long long high_fraction = wide.words[1] & 0xffffffffffffull;
                            top_bits = (1ull << 63) | (high_fraction << 15) | (wide.words[0] >> 49);
                            sign_and_exponent = (unsigned)(wide.words[1] >> 48);
                            is_fraction_nonzero = high_fraction != 0 || wide.words[0] != 0;
                        }

                        unsigned long long sign_bit = (unsigned long long)(sign_and_exponent >> 15) << 63;
                        int biased_exponent = (int)(sign_and_exponent & 0x7fff);
                        int exponent = biased_exponent - 16383;
                        unsigned long long bits = sign_bit;
                        if (biased_exponent == 0x7fff) {
                            bits |= 0x7ffull << 52;
                            if (is_fraction_nonzero) bits |= 1ull << 51;
                        } else if (biased_exponent == 0 || exponent < -1074) {
                        } else if (exponent > 1023) {
                            bits |= 0x7ffull << 52;
                        } else if (exponent < -1022) {
                            bits |= top_bits >> (11 + (-1022 - exponent));
                        } else {
                            bits |= (unsigned long long)(exponent + 1023) << 52;
                            bits |= (top_bits >> 11) & ((1ull << 52) - 1);
                        }
                        representation.bits = bits;
                    } else representation.floating = va_arg(arguments, double);
#else
                    if (is_long_double) representation.floating = (double)va_arg(arguments, long double);
                    else representation.floating = va_arg(arguments, double);
#endif
                    unsigned long long bits = representation.bits;

                    int biased_exponent = (int)((bits >> 52) & 0x7ff);
                    unsigned long long mantissa = bits & ((1ull << 52) - 1);
                    _Bool is_negative = !!(bits >> 63);

                    _Bool is_uppercase = conversion == 'F' || conversion == 'E' || conversion == 'G' || conversion == 'A';
                    _Bool is_hexadecimal = conversion == 'a' || conversion == 'A';

                    char prefix[3] = {0};
                    int prefix_length = 0;
                    char sign = is_negative ? '-' : is_sign_shown ? '+' : is_space_shown ? ' ' : 0;
                    if (sign != 0) {
                        prefix[0] = sign;
                        prefix_length = 1;
                    }

                    if (biased_exponent == 0x7ff) {
                        const char *infinity = is_uppercase ? "INF" : "inf";
                        const char *not_a_number = is_uppercase ? "NAN" : "nan";
                        small_snprintf__write_field_start(&output, prefix, prefix_length, 3, width, is_left_aligned, 0);
                        small_snprintf__write(&output, mantissa == 0 ? infinity : not_a_number, 3);
                    } else if (is_hexadecimal) {
                        enum { FRACTION_HEX_DIGIT_COUNT = 13 };

                        unsigned long long significand = 0;
                        int exponent = 0;
                        if (biased_exponent == 0 && mantissa != 0) {
                            significand = mantissa;
                            exponent = -1022;
                            while (!(significand >> 52)) {
                                significand <<= 1;
                                exponent -= 1;
                            }
                        } else if (biased_exponent != 0) {
                            significand = mantissa | (1ull << 52);
                            exponent = biased_exponent - 1023;
                        }

                        int hex_digit_count = FRACTION_HEX_DIGIT_COUNT;
                        if (0 <= precision && precision < FRACTION_HEX_DIGIT_COUNT) {
                            int dropped_bit_count = (FRACTION_HEX_DIGIT_COUNT - precision) * 4;
                            unsigned long long dropped = significand & ((1ull << dropped_bit_count) - 1);
                            unsigned long long half = 1ull << (dropped_bit_count - 1);
                            significand >>= dropped_bit_count;
                            _Bool is_rounded_up = dropped > half || (dropped == half && (significand & 1));
                            significand += (unsigned long long)is_rounded_up;
                            if (significand >> (precision * 4 + 1)) {
                                significand >>= 1;
                                exponent += 1;
                            }
                            hex_digit_count = precision;
                        } else if (precision < 0) {
                            while (hex_digit_count > 0 && (significand & 0xf) == 0) {
                                significand >>= 4;
                                hex_digit_count -= 1;
                            }
                        }

                        int fraction_length = precision < 0 ? hex_digit_count : precision;
                        _Bool has_point = fraction_length > 0 || is_alternate_form;

                        char fraction_digits[FRACTION_HEX_DIGIT_COUNT] = {0};
                        const char *character_from_digit = is_uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
                        for (int digit_index = hex_digit_count - 1; digit_index >= 0; digit_index -= 1) {
                            fraction_digits[digit_index] = character_from_digit[significand & 0xf];
                            significand >>= 4;
                        }
                        char leading_digit = character_from_digit[significand];

                        char exponent_digits[SMALL_SNPRINTF__U64_DIGIT_CAPACITY] = {0};
                        unsigned long long exponent_magnitude = exponent < 0 ? (unsigned long long)-exponent : (unsigned long long)exponent;
                        int first_exponent_digit_index = small_snprintf__digits_from_u64(exponent_digits, exponent_magnitude, 10, 0);
                        int exponent_digit_count = SMALL_SNPRINTF__U64_DIGIT_CAPACITY - first_exponent_digit_index;

                        prefix[prefix_length] = '0';
                        prefix[prefix_length + 1] = is_uppercase ? 'X' : 'x';
                        prefix_length += 2;

                        int content_length = 1 + (int)has_point + fraction_length + 2 + exponent_digit_count;
                        small_snprintf__write_field_start(&output, prefix, prefix_length, content_length, width, is_left_aligned, is_zero_filled);
                        small_snprintf__write(&output, &leading_digit, 1);
                        if (has_point) small_snprintf__write(&output, ".", 1);
                        small_snprintf__write(&output, fraction_digits, (size_t)hex_digit_count);
                        small_snprintf__write_repeated(&output, '0', fraction_length - hex_digit_count);
                        small_snprintf__write(&output, is_uppercase ? "P" : "p", 1);
                        small_snprintf__write(&output, exponent < 0 ? "-" : "+", 1);
                        small_snprintf__write(&output, &exponent_digits[first_exponent_digit_index], (size_t)exponent_digit_count);
                    } else {
                        enum {
                            LIMB_BASE = 1000000000,
                            LIMB_DIGIT_COUNT = 9,
                            INTEGER_LIMB_CAPACITY = 36,
                            FRACTION_LIMB_CAPACITY = 121,
                            LIMB_CAPACITY = INTEGER_LIMB_CAPACITY + FRACTION_LIMB_CAPACITY,
                            DIGIT_CAPACITY = LIMB_CAPACITY * LIMB_DIGIT_COUNT,
                        };

                        unsigned long long significand = biased_exponent == 0 ? mantissa : mantissa | (1ull << 52);
                        int binary_exponent = biased_exponent == 0 ? -1074 : biased_exponent - 1075;

                        unsigned limbs[LIMB_CAPACITY] = {0};
                        int point = INTEGER_LIMB_CAPACITY;
                        int begin = point - 2;
                        int end = point;
                        limbs[point - 2] = (unsigned)(significand / LIMB_BASE);
                        limbs[point - 1] = (unsigned)(significand % LIMB_BASE);

                        while (binary_exponent > 0) {
                            int shift = binary_exponent < 29 ? binary_exponent : 29;
                            unsigned long long carry = 0;
                            for (int limb_index = end - 1; limb_index >= begin; limb_index -= 1) {
                                unsigned long long product = ((unsigned long long)limbs[limb_index] << shift) + carry;
                                limbs[limb_index] = (unsigned)(product % LIMB_BASE);
                                carry = product / LIMB_BASE;
                            }
                            if (carry != 0) {
                                begin -= 1;
                                limbs[begin] = (unsigned)carry;
                            }
                            binary_exponent -= shift;
                        }

                        while (binary_exponent < 0) {
                            int shift = -binary_exponent < 9 ? -binary_exponent : 9;
                            unsigned mask = (1u << shift) - 1;
                            unsigned long long remainder = 0;
                            for (int limb_index = begin; limb_index < end; limb_index += 1) {
                                unsigned long long dividend = remainder * LIMB_BASE + limbs[limb_index];
                                limbs[limb_index] = (unsigned)(dividend >> shift);
                                remainder = dividend & mask;
                            }
                            if (remainder != 0) {
                                limbs[end] = (unsigned)remainder * (LIMB_BASE >> shift);
                                end += 1;
                            }
                            while (begin < point && limbs[begin] == 0) begin += 1;
                            binary_exponent += shift;
                        }

                        char digits[DIGIT_CAPACITY] = {0};
                        int digit_count = 0;
                        for (int limb_index = begin; limb_index < end; limb_index += 1) {
                            unsigned limb = limbs[limb_index];
                            for (int digit_index = LIMB_DIGIT_COUNT - 1; digit_index >= 0; digit_index -= 1) {
                                digits[digit_count + digit_index] = (char)('0' + limb % 10);
                                limb /= 10;
                            }
                            digit_count += LIMB_DIGIT_COUNT;
                        }
                        int decimal_point = (point - begin) * LIMB_DIGIT_COUNT;

                        int leading_zero_count = 0;
                        while (leading_zero_count < digit_count && digits[leading_zero_count] == '0') leading_zero_count += 1;
                        char *significant = &digits[leading_zero_count];
                        digit_count -= leading_zero_count;
                        decimal_point -= leading_zero_count;
                        while (digit_count > 0 && significant[digit_count - 1] == '0') digit_count -= 1;
                        if (digit_count == 0) decimal_point = 0;

                        _Bool is_general = conversion == 'g' || conversion == 'G';
                        _Bool is_exponent_style = conversion == 'e' || conversion == 'E';
                        int default_precision = precision < 0 ? 6 : precision;
                        int general_precision = default_precision == 0 ? 1 : default_precision;

                        int kept_digit_count = decimal_point + default_precision;
                        if (is_exponent_style) kept_digit_count = default_precision + 1;
                        if (is_general) kept_digit_count = general_precision;

                        if (kept_digit_count < digit_count) {
                            _Bool is_rounded_up = 0;
                            if (kept_digit_count >= 0) {
                                char next_digit = significant[kept_digit_count];
                                _Bool is_tie = next_digit == '5' && kept_digit_count + 1 == digit_count;
                                _Bool is_last_kept_digit_odd = kept_digit_count > 0 && ((significant[kept_digit_count - 1] - '0') & 1);
                                is_rounded_up = next_digit > '5' || (next_digit == '5' && !is_tie) || (is_tie && is_last_kept_digit_odd);
                            }
                            digit_count = kept_digit_count > 0 ? kept_digit_count : 0;
                            if (is_rounded_up) {
                                while (digit_count > 0 && significant[digit_count - 1] == '9') digit_count -= 1;
                                if (digit_count == 0) {
                                    significant[0] = '1';
                                    digit_count = 1;
                                    decimal_point += 1;
                                } else significant[digit_count - 1] = (char)(significant[digit_count - 1] + 1);
                            }
                            while (digit_count > 0 && significant[digit_count - 1] == '0') digit_count -= 1;
                            if (digit_count == 0) decimal_point = 0;
                        }

                        int fraction_length = default_precision;
                        int exponent = digit_count > 0 ? decimal_point - 1 : 0;
                        if (is_general) {
                            is_exponent_style = !(general_precision > exponent && exponent >= -4);
                            fraction_length = is_exponent_style ? general_precision - 1 : general_precision - (exponent + 1);
                            if (!is_alternate_form) {
                                int available_fraction_length = is_exponent_style ? digit_count - 1 : digit_count - decimal_point;
                                if (available_fraction_length < 0) available_fraction_length = 0;
                                if (fraction_length > available_fraction_length) fraction_length = available_fraction_length;
                            }
                        }
                        _Bool has_point = fraction_length > 0 || is_alternate_form;

                        if (is_exponent_style) {
                            char exponent_text[6] = {0};
                            int exponent_length = 0;
                            exponent_text[exponent_length++] = is_uppercase ? 'E' : 'e';
                            exponent_text[exponent_length++] = exponent < 0 ? '-' : '+';
                            int exponent_magnitude = exponent < 0 ? -exponent : exponent;
                            if (exponent_magnitude >= 100) exponent_text[exponent_length++] = (char)('0' + exponent_magnitude / 100);
                            exponent_text[exponent_length++] = (char)('0' + exponent_magnitude / 10 % 10);
                            exponent_text[exponent_length++] = (char)('0' + exponent_magnitude % 10);

                            char leading_digit = digit_count > 0 ? significant[0] : '0';
                            int fraction_digit_count = digit_count - 1;
                            if (fraction_digit_count < 0) fraction_digit_count = 0;
                            if (fraction_digit_count > fraction_length) fraction_digit_count = fraction_length;

                            int content_length = 1 + (int)has_point + fraction_length + exponent_length;
                            small_snprintf__write_field_start(&output, prefix, prefix_length, content_length, width, is_left_aligned, is_zero_filled);
                            small_snprintf__write(&output, &leading_digit, 1);
                            if (has_point) small_snprintf__write(&output, ".", 1);
                            small_snprintf__write(&output, &significant[1], (size_t)fraction_digit_count);
                            small_snprintf__write_repeated(&output, '0', fraction_length - fraction_digit_count);
                            small_snprintf__write(&output, exponent_text, (size_t)exponent_length);
                        } else {
                            int integer_digit_count = decimal_point > 0 ? decimal_point : 1;
                            int integer_digits_from_significant = decimal_point < digit_count ? decimal_point : digit_count;
                            if (integer_digits_from_significant < 0) integer_digits_from_significant = 0;

                            int fraction_zero_count = decimal_point < 0 ? -decimal_point : 0;
                            if (fraction_zero_count > fraction_length) fraction_zero_count = fraction_length;
                            int fraction_start = decimal_point > 0 ? decimal_point : 0;
                            int fraction_digit_count = digit_count - fraction_start;
                            if (fraction_digit_count < 0) fraction_digit_count = 0;
                            if (fraction_digit_count > fraction_length - fraction_zero_count) fraction_digit_count = fraction_length - fraction_zero_count;

                            int content_length = integer_digit_count + (int)has_point + fraction_length;
                            small_snprintf__write_field_start(&output, prefix, prefix_length, content_length, width, is_left_aligned, is_zero_filled);
                            if (decimal_point > 0) {
                                small_snprintf__write(&output, significant, (size_t)integer_digits_from_significant);
                                small_snprintf__write_repeated(&output, '0', decimal_point - integer_digits_from_significant);
                            } else small_snprintf__write(&output, "0", 1);
                            if (has_point) small_snprintf__write(&output, ".", 1);
                            small_snprintf__write_repeated(&output, '0', fraction_zero_count);
                            small_snprintf__write(&output, &significant[fraction_start], (size_t)fraction_digit_count);
                            small_snprintf__write_repeated(&output, '0', fraction_length - fraction_zero_count - fraction_digit_count);
                        }
                    }
                } break;
                case 'n': {
                    void *count_destination = va_arg(arguments, void *);
                    switch (argument_size) {
                        case 1: *(signed char *)count_destination = (signed char)output.written; break;
                        case 2: *(short *)count_destination = (short)output.written; break;
                        case 8: *(long long *)count_destination = (long long)output.written; break;
                        default: *(int *)count_destination = (int)output.written; break;
                    }
                    is_width_applied = 0;
                } break;
                case '%': {
                    small_snprintf__write(&output, "%", 1);
                    is_width_applied = 0;
                } break;
                default: {
                    _Bool buffer_has_room = output.written < buffer_size;
                    char *handler_buffer = buffer_has_room ? &buffer[output.written] : 0;
                    size_t handler_buffer_size = buffer_has_room ? buffer_size - output.written : 0;
                    int written_by_handler = SMALL_SNPRINTF_UNKNOWN_FORMAT_HANDLER(handler_buffer, handler_buffer_size, format, &i, &arguments);

                    if (written_by_handler < 0) {
                        size_t specification_length = i - percent_index + (size_t)(format[i] != 0);
                        small_snprintf__write(&output, &format[percent_index], specification_length);
                    } else output.written += (size_t)written_by_handler;
                    is_width_applied = 0;
                } break;
            }

            if (is_width_applied && is_left_aligned) small_snprintf__write_repeated(&output, ' ', width - (int)(output.written - field_start));
            if (format[i] != 0) i += 1;
        }
    }

    va_end(arguments);

    if (buffer_size > 0) buffer[output.written < buffer_size ? output.written : buffer_size - 1] = 0;

    size_t int_max = ~0u >> 1;
    int result = output.written > int_max ? -1 : (int)output.written;
    return result;
}


#endif // SMALL_SNPRINTF_IMPLEMENTATION
