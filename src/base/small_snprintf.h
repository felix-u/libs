// https://github.com/felix-u 2026-12-28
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

#if !defined(SMALL_SNPRINTF_NO_STD_INCLUDE)
    #include <float.h> // LDBL_MANT_DIG
#endif

#if defined(__LDBL_MANT_DIG__)
    #define SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS __LDBL_MANT_DIG__
#elif defined(LDBL_MANT_DIG)
    #define SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS LDBL_MANT_DIG
#else
    #define SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS 53
#endif

#if SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS == 64 || SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS == 113
    #define SMALL_SNPRINTF__LONG_DOUBLE_IS_WIDE 1
#else
    #define SMALL_SNPRINTF__LONG_DOUBLE_IS_WIDE 0
#endif

#if defined(__DEC64_MANT_DIG__) && defined(__DECIMAL_BID_FORMAT__)
    #define SMALL_SNPRINTF__HAS_DECIMAL_FLOATS 1
    __extension__ typedef _Decimal32 small_snprintf__Decimal32;
    __extension__ typedef _Decimal64 small_snprintf__Decimal64;
    __extension__ typedef _Decimal128 small_snprintf__Decimal128;
#else
    #define SMALL_SNPRINTF__HAS_DECIMAL_FLOATS 0
#endif

#define SMALL_SNPRINTF__U64_DIGIT_CAPACITY 64
#define SMALL_SNPRINTF__LIMB_DIGIT_COUNT 9

typedef struct small_snprintf__Output {
    char *buffer;
    size_t buffer_size;
    size_t written;
} small_snprintf__Output;

typedef struct small_snprintf__Field {
    int width;
    int precision;
    char conversion;
    _Bool is_left_aligned;
    _Bool is_sign_shown;
    _Bool is_space_shown;
    _Bool is_alternate_form;
    _Bool is_zero_filled;
} small_snprintf__Field;

typedef struct small_snprintf__Decimal {
    char *digits;
    int digit_count;
    int point;
} small_snprintf__Decimal;

SMALL_SNPRINTF_FUNCTION int small_snprintf(char *buffer, size_t buffer_size, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    int result = small_vsnprintf(buffer, buffer_size, format, arguments);
    va_end(arguments);
    return result;
}

static small_snprintf__Decimal small_snprintf__decimal_from_binary(char *digits, unsigned *limbs, int integer_limb_capacity, unsigned long long significand_high, unsigned long long significand_low, int binary_exponent) {
    enum { LIMB_BASE = 1000000000, SHIFT_LEFT_MAX = 32, SHIFT_RIGHT_MAX = 9 };

    int significand_bits_left = 128;
    if (significand_high == 0) {
        significand_high = significand_low;
        significand_low = 0;
        significand_bits_left = 64;
    }
    int point = integer_limb_capacity;
    int begin = point;
    int end = point;
    int exponent_shift_count = binary_exponent > 0 ? (binary_exponent + SHIFT_LEFT_MAX - 1) / SHIFT_LEFT_MAX : 0;
    int shift_left_count = (significand_bits_left + SHIFT_LEFT_MAX - 1) / SHIFT_LEFT_MAX + exponent_shift_count;
    for (int shift_index = 0; shift_index < shift_left_count; shift_index += 1) {
        int shift = SHIFT_LEFT_MAX;
        unsigned long long carry = 0;
        if (significand_bits_left > 0) {
            carry = significand_high >> SHIFT_LEFT_MAX;
            significand_high = (significand_high << SHIFT_LEFT_MAX) | (significand_low >> SHIFT_LEFT_MAX);
            significand_low <<= SHIFT_LEFT_MAX;
            significand_bits_left -= SHIFT_LEFT_MAX;
        } else {
            if (binary_exponent < shift) shift = binary_exponent;
            binary_exponent -= shift;
        }

        for (int limb_index = end - 1; limb_index >= begin; limb_index -= 1) {
            unsigned long long product = ((unsigned long long)limbs[limb_index] << shift) + carry;
            limbs[limb_index] = (unsigned)(product % LIMB_BASE);
            carry = product / LIMB_BASE;
        }
        while (carry != 0) {
            begin -= 1;
            limbs[begin] = (unsigned)(carry % LIMB_BASE);
            carry /= LIMB_BASE;
        }
    }

    int shift_right_count = binary_exponent < 0 ? (-binary_exponent + SHIFT_RIGHT_MAX - 1) / SHIFT_RIGHT_MAX : 0;
    for (int shift_index = 0; shift_index < shift_right_count; shift_index += 1) {
        int shift = -binary_exponent < SHIFT_RIGHT_MAX ? -binary_exponent : SHIFT_RIGHT_MAX;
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
        while (begin < end && limbs[begin] == 0) begin += 1;
        binary_exponent += shift;
    }

    int digit_count = 0;
    for (int limb_index = begin; limb_index < end; limb_index += 1) {
        unsigned limb = limbs[limb_index];
        for (int digit_index = SMALL_SNPRINTF__LIMB_DIGIT_COUNT - 1; digit_index >= 0; digit_index -= 1) {
            digits[digit_count + digit_index] = (char)('0' + limb % 10);
            limb /= 10;
        }
        digit_count += SMALL_SNPRINTF__LIMB_DIGIT_COUNT;
    }

    int leading_zero_count = 0;
    while (leading_zero_count < digit_count && digits[leading_zero_count] == '0') leading_zero_count += 1;
    small_snprintf__Decimal decimal = {
        .digits = &digits[leading_zero_count],
        .digit_count = digit_count - leading_zero_count,
        .point = (point - begin) * SMALL_SNPRINTF__LIMB_DIGIT_COUNT - leading_zero_count,
    };
    while (decimal.digit_count > 0 && decimal.digits[decimal.digit_count - 1] == '0') decimal.digit_count -= 1;
    if (decimal.digit_count == 0) decimal.point = 0;
    return decimal;
}

static small_snprintf__Decimal small_snprintf__decimal_round(small_snprintf__Decimal decimal, int kept_digit_count) {
    if (kept_digit_count < decimal.digit_count) {
        _Bool is_rounded_up = 0;
        if (kept_digit_count >= 0) {
            char next_digit = decimal.digits[kept_digit_count];
            _Bool is_tie = next_digit == '5' && kept_digit_count + 1 == decimal.digit_count;
            _Bool is_above_half = next_digit == '5' && !is_tie;
            _Bool is_last_kept_digit_odd = kept_digit_count > 0 && ((decimal.digits[kept_digit_count - 1] - '0') & 1);
            _Bool is_tie_after_odd = is_tie && is_last_kept_digit_odd;
            is_rounded_up = next_digit > '5' || is_above_half || is_tie_after_odd;
        }

        decimal.digit_count = kept_digit_count > 0 ? kept_digit_count : 0;
        if (is_rounded_up) {
            while (decimal.digit_count > 0 && decimal.digits[decimal.digit_count - 1] == '9') decimal.digit_count -= 1;
            if (decimal.digit_count == 0) {
                decimal.digits[0] = '1';
                decimal.digit_count = 1;
                decimal.point += 1;
            } else decimal.digits[decimal.digit_count - 1] = (char)(decimal.digits[decimal.digit_count - 1] + 1);
        }
        while (decimal.digit_count > 0 && decimal.digits[decimal.digit_count - 1] == '0') decimal.digit_count -= 1;
        if (decimal.digit_count == 0) decimal.point = 0;
    }
    return decimal;
}

static int small_snprintf__digits_from_u64(char digits[SMALL_SNPRINTF__U64_DIGIT_CAPACITY], unsigned long long value, unsigned long long base, _Bool uppercase) {
    const char *character_from_digit = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    int first_digit_index = SMALL_SNPRINTF__U64_DIGIT_CAPACITY;
    _Bool has_digit = 1;
    while (first_digit_index > 0 && has_digit) {
        first_digit_index -= 1;
        digits[first_digit_index] = character_from_digit[value % base];
        value /= base;
        has_digit = value > 0;
    }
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

static void small_snprintf__write_decimal(small_snprintf__Output *output, small_snprintf__Field field, const char *prefix, int prefix_length, small_snprintf__Decimal decimal, int exponent_of_zero, int exponent_digit_count_min) {
    int default_precision = field.precision < 0 ? 6 : field.precision;

    int kept_digit_count = decimal.point + default_precision;
    _Bool is_exponent_style = field.conversion == 'e' || field.conversion == 'E';
    if (is_exponent_style) kept_digit_count = default_precision + 1;
    _Bool is_general = field.conversion == 'g' || field.conversion == 'G';
    int general_precision = default_precision == 0 ? 1 : default_precision;
    if (is_general) kept_digit_count = general_precision;
    decimal = small_snprintf__decimal_round(decimal, kept_digit_count);

    int fraction_length = default_precision;
    int exponent = decimal.digit_count > 0 ? decimal.point - 1 : exponent_of_zero;
    if (is_general) {
        is_exponent_style = !(general_precision > exponent && exponent >= -4);
        fraction_length = is_exponent_style ? general_precision - 1 : general_precision - (exponent + 1);
        if (!field.is_alternate_form) {
            int available_fraction_length = is_exponent_style ? decimal.digit_count - 1 : decimal.digit_count - decimal.point;
            if (available_fraction_length < 0) available_fraction_length = 0;
            if (fraction_length > available_fraction_length) fraction_length = available_fraction_length;
        }
    }
    _Bool has_point = fraction_length > 0 || field.is_alternate_form;

    if (is_exponent_style) {
        char exponent_digits[SMALL_SNPRINTF__U64_DIGIT_CAPACITY] = {0};
        unsigned long long exponent_magnitude = exponent < 0 ? (unsigned long long)-exponent : (unsigned long long)exponent;
        int first_exponent_digit_index = small_snprintf__digits_from_u64(exponent_digits, exponent_magnitude, 10, 0);

        int fraction_digit_count = decimal.digit_count - 1;
        if (fraction_digit_count < 0) fraction_digit_count = 0;
        if (fraction_digit_count > fraction_length) fraction_digit_count = fraction_length;

        int exponent_digit_count = SMALL_SNPRINTF__U64_DIGIT_CAPACITY - first_exponent_digit_index;
        int exponent_zero_count = exponent_digit_count_min > exponent_digit_count ? exponent_digit_count_min - exponent_digit_count : 0;
        int content_length = 1 + (int)has_point + fraction_length + 2 + exponent_zero_count + exponent_digit_count;
        char leading_digit = decimal.digit_count > 0 ? decimal.digits[0] : '0';
        small_snprintf__write_field_start(output, prefix, prefix_length, content_length, field.width, field.is_left_aligned, field.is_zero_filled);
        small_snprintf__write(output, &leading_digit, 1);
        if (has_point) small_snprintf__write(output, ".", 1);
        small_snprintf__write(output, &decimal.digits[1], (size_t)fraction_digit_count);
        small_snprintf__write_repeated(output, '0', fraction_length - fraction_digit_count);
        _Bool is_uppercase = field.conversion == 'E' || field.conversion == 'F' || field.conversion == 'G';
        small_snprintf__write(output, is_uppercase ? "E" : "e", 1);
        small_snprintf__write(output, exponent < 0 ? "-" : "+", 1);
        small_snprintf__write_repeated(output, '0', exponent_zero_count);
        small_snprintf__write(output, &exponent_digits[first_exponent_digit_index], (size_t)exponent_digit_count);
    } else {
        int integer_digits_from_significant = decimal.point < decimal.digit_count ? decimal.point : decimal.digit_count;
        if (integer_digits_from_significant < 0) integer_digits_from_significant = 0;

        int fraction_zero_count = decimal.point < 0 ? -decimal.point : 0;
        if (fraction_zero_count > fraction_length) fraction_zero_count = fraction_length;
        int fraction_start = decimal.point > 0 ? decimal.point : 0;
        int fraction_digit_count = decimal.digit_count - fraction_start;
        if (fraction_digit_count < 0) fraction_digit_count = 0;
        if (fraction_digit_count > fraction_length - fraction_zero_count) fraction_digit_count = fraction_length - fraction_zero_count;

        int integer_digit_count = decimal.point > 0 ? decimal.point : 1;
        int content_length = integer_digit_count + (int)has_point + fraction_length;
        small_snprintf__write_field_start(output, prefix, prefix_length, content_length, field.width, field.is_left_aligned, field.is_zero_filled);
        if (decimal.point > 0) {
            small_snprintf__write(output, decimal.digits, (size_t)integer_digits_from_significant);
            small_snprintf__write_repeated(output, '0', decimal.point - integer_digits_from_significant);
        } else small_snprintf__write(output, "0", 1);
        if (has_point) small_snprintf__write(output, ".", 1);
        small_snprintf__write_repeated(output, '0', fraction_zero_count);
        small_snprintf__write(output, &decimal.digits[fraction_start], (size_t)fraction_digit_count);
        small_snprintf__write_repeated(output, '0', fraction_length - fraction_zero_count - fraction_digit_count);
    }
}

SMALL_SNPRINTF_FUNCTION int small_vsnprintf(char *buffer, size_t buffer_size, const char *format, va_list arguments_parameter) {
    va_list arguments;
    va_copy(arguments, arguments_parameter);

    enum { STRING_LENGTH_MAX = 0x7fffffff };
    _Bool is_too_long = 0;
    size_t i = 0;
    small_snprintf__Output output = { .buffer = buffer, .buffer_size = buffer_size };
    for (size_t part_number = 0; part_number < STRING_LENGTH_MAX && format[i] != 0; part_number += 1) {
        size_t literal_start = i;
        while (i < STRING_LENGTH_MAX && format[i] != 0 && format[i] != '%') i += 1;
        small_snprintf__write(&output, &format[literal_start], i - literal_start);

        _Bool is_conversion = format[i] == '%';
        if (is_conversion) {
            size_t percent_index = i;
            i += 1;

            small_snprintf__Field field = { .precision = -1 };
            _Bool is_parsing_flags = 1;
            for (size_t flag_number = 0; is_parsing_flags && flag_number < STRING_LENGTH_MAX; flag_number += 1) {
                switch (format[i]) {
                    case '-': field.is_left_aligned = 1; break;
                    case '+': field.is_sign_shown = 1; break;
                    case ' ': field.is_space_shown = 1; break;
                    case '#': field.is_alternate_form = 1; break;
                    case '0': field.is_zero_filled = 1; break;
                    default: is_parsing_flags = 0; break;
                }
                i += (size_t)is_parsing_flags;
            }

            enum { FIELD_NUMBER_MAX = 99999999 };

            if (format[i] == '*') {
                int width = va_arg(arguments, int);
                if (width < 0) field.is_left_aligned = 1;
                is_too_long = is_too_long || width > FIELD_NUMBER_MAX || width < -FIELD_NUMBER_MAX;
                if (!is_too_long) field.width = width < 0 ? -width : width;
                i += 1;
            } else while (i < STRING_LENGTH_MAX && '0' <= format[i] && format[i] <= '9') {
                int width = field.width * 10 + (format[i] - '0');
                is_too_long = is_too_long || width > FIELD_NUMBER_MAX;
                if (!is_too_long) field.width = width;
                i += 1;
            }

            if (format[i] == '.') {
                i += 1;
                field.precision = 0;
                if (format[i] == '*') {
                    int precision = va_arg(arguments, int);
                    is_too_long = is_too_long || precision > FIELD_NUMBER_MAX;
                    if (!is_too_long) field.precision = precision < 0 ? -1 : precision;
                    i += 1;
                } else while (i < STRING_LENGTH_MAX && '0' <= format[i] && format[i] <= '9') {
                    int precision = field.precision * 10 + (format[i] - '0');
                    is_too_long = is_too_long || precision > FIELD_NUMBER_MAX;
                    if (!is_too_long) field.precision = precision;
                    i += 1;
                }
            }

            int argument_size = (int)sizeof(int);
            _Bool is_wide_character = 0;
            _Bool is_long_double = 0;
            int decimal_float_size = 0;
            switch (format[i]) {
                case 'H': case 'D': {
                    if (SMALL_SNPRINTF__HAS_DECIMAL_FLOATS) {
                        _Bool is_double_d = format[i] == 'D' && format[i + 1] == 'D';
                        decimal_float_size = format[i] == 'H' ? 4 : is_double_d ? 16 : 8;
                        i += 1 + (size_t)is_double_d;
                    }
                } break;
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
                    while (bit_count_end < STRING_LENGTH_MAX && '0' <= format[bit_count_end] && format[bit_count_end] <= '9' && bit_count < 100) {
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
            field.conversion = conversion;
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
                        char sign = is_negative ? '-' : field.is_sign_shown ? '+' : field.is_space_shown ? ' ' : 0;
                        prefix[0] = sign;
                        prefix_length = sign != 0;
                    }
                    _Bool is_alternate_base = field.is_alternate_form && value != 0 && conversion != 'o' && base != 10;
                    _Bool is_base_prefixed = conversion == 'p' || is_alternate_base;
                    if (is_base_prefixed) {
                        prefix[0] = '0';
                        prefix[1] = conversion == 'p' ? 'x' : conversion;
                        prefix_length = 2;
                    }

                    char digits[SMALL_SNPRINTF__U64_DIGIT_CAPACITY] = {0};
                    int first_digit_index = SMALL_SNPRINTF__U64_DIGIT_CAPACITY;
                    _Bool has_digits = value != 0 || field.precision != 0;
                    if (has_digits) first_digit_index = small_snprintf__digits_from_u64(digits, value, base, conversion == 'X');
                    int digit_count = SMALL_SNPRINTF__U64_DIGIT_CAPACITY - first_digit_index;

                    int zero_count = field.precision > digit_count ? field.precision - digit_count : 0;
                    _Bool starts_with_zero = digit_count > 0 && digits[first_digit_index] == '0';
                    _Bool is_octal_zero_missing = conversion == 'o' && field.is_alternate_form && zero_count == 0 && !starts_with_zero;
                    if (is_octal_zero_missing) zero_count = 1;

                    _Bool is_width_zero_filled = field.is_zero_filled && field.precision < 0;
                    small_snprintf__write_field_start(&output, prefix, prefix_length, zero_count + digit_count, field.width, field.is_left_aligned, is_width_zero_filled);
                    small_snprintf__write_repeated(&output, '0', zero_count);
                    small_snprintf__write(&output, &digits[first_digit_index], (size_t)digit_count);
                } break;
                case 'c': {
                    char utf8[4] = {0};
                    int length = 1;
                    if (is_wide_character) {
                        unsigned code_point = va_arg(arguments, unsigned);
                        if (sizeof L'\0' == 2) code_point &= 0xffff;
                        length = small_snprintf__utf8_from_code_point(utf8, code_point);
                    } else utf8[0] = (char)va_arg(arguments, int);
                    small_snprintf__write_field_start(&output, "", 0, length, field.width, field.is_left_aligned, 0);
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
                            if (is_writing) small_snprintf__write_field_start(&output, "", 0, byte_count, field.width, field.is_left_aligned, 0);

                            int bytes_so_far = 0;
                            size_t unit_index = 0;
                            _Bool is_done = 0;
                            int byte_count_max = field.precision < 0 ? STRING_LENGTH_MAX : field.precision;
                            for (size_t character_number = 0; character_number < STRING_LENGTH_MAX && !is_done && bytes_so_far < byte_count_max; character_number += 1) {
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
                                is_done = code_point == 0 || bytes_so_far > byte_count_max - length;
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
                        size_t length_max = field.precision < 0 ? STRING_LENGTH_MAX : (size_t)field.precision;
                        while (length < length_max && cstring[length] != 0) length += 1;
                        small_snprintf__write_field_start(&output, "", 0, (int)length, field.width, field.is_left_aligned, 0);
                        small_snprintf__write(&output, cstring, length);
                    }
                } break;
                case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': case 'a': case 'A': {
                    unsigned long long significand_high = 0;
                    _Bool is_negative = 0;
                    _Bool is_infinite = 0;
                    _Bool is_nan = 0;
                    _Bool is_wide = SMALL_SNPRINTF__LONG_DOUBLE_IS_WIDE && is_long_double;
                    unsigned long long significand_low = 0;
                    int binary_exponent = 0;
                    if (is_wide) {
                        union { long double floating; unsigned long long words[2]; } wide = {0};
                        wide.floating = va_arg(arguments, long double);

                        enum { EXPONENT_MAX = 0x7fff, EXPONENT_BIAS = 16383 };
                        significand_low = wide.words[0];
                        _Bool is_whole_bit_stored = SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS == 64;
                        significand_high = is_whole_bit_stored ? 0 : wide.words[1] & ((1ull << 48) - 1);
                        _Bool is_fraction_zero = significand_high == 0 && (is_whole_bit_stored ? significand_low << 1 : significand_low) == 0;
                        unsigned sign_and_exponent = (unsigned)(is_whole_bit_stored ? wide.words[1] & 0xffff : wide.words[1] >> 48);
                        int biased_exponent = (int)(sign_and_exponent & EXPONENT_MAX);
                        if (!is_whole_bit_stored && biased_exponent != 0) significand_high |= 1ull << 48;

                        is_negative = !!(sign_and_exponent >> 15);
                        is_infinite = biased_exponent == EXPONENT_MAX && is_fraction_zero;
                        is_nan = biased_exponent == EXPONENT_MAX && !is_fraction_zero;
                        binary_exponent = (biased_exponent == 0 ? 1 : biased_exponent) - EXPONENT_BIAS - (SMALL_SNPRINTF__LONG_DOUBLE_MANTISSA_BITS - 1);
                    }

                    int decimal_exponent = 0;
                    int decimal_digit_count_max = 0;
                    _Bool is_decimal_float = decimal_float_size != 0;
                    #if SMALL_SNPRINTF__HAS_DECIMAL_FLOATS
                    {
                        if (is_decimal_float) {
                            unsigned long long top = 0;
                            int exponent_bit_count = 0;
                            int exponent_bias = 0;
                            switch (decimal_float_size) {
                                case 4: {
                                    union { small_snprintf__Decimal32 floating; unsigned bits; } value = { .bits = 0 };
                                    value.floating = va_arg(arguments, small_snprintf__Decimal32);
                                    top = (unsigned long long)value.bits << 32;
                                    exponent_bit_count = 8;
                                    exponent_bias = 101;
                                    decimal_digit_count_max = 7;
                                } break;
                                case 8: {
                                    union { small_snprintf__Decimal64 floating; unsigned long long bits; } value = { .bits = 0 };
                                    value.floating = va_arg(arguments, small_snprintf__Decimal64);
                                    top = value.bits;
                                    exponent_bit_count = 10;
                                    exponent_bias = 398;
                                    decimal_digit_count_max = 16;
                                } break;
                                default: {
                                    union { small_snprintf__Decimal128 floating; unsigned long long words[2]; } value = { .words = {0} };
                                    value.floating = va_arg(arguments, small_snprintf__Decimal128);
                                    top = value.words[1];
                                    significand_low = value.words[0];
                                    exponent_bit_count = 14;
                                    exponent_bias = 6176;
                                    decimal_digit_count_max = 34;
                                } break;
                            }

                            is_negative = !!(top >> 63);
                            _Bool is_not_finite = ((top >> 59) & 0xf) == 0xf;
                            is_nan = is_not_finite && ((top >> 58) & 1);
                            is_infinite = is_not_finite && !is_nan;

                            _Bool is_significand_large = ((top >> 61) & 3) == 3;
                            int significand_bit_count = (is_significand_large ? 61 : 63) - exponent_bit_count;
                            decimal_exponent = (int)((top >> significand_bit_count) & ((1ull << exponent_bit_count) - 1)) - exponent_bias;
                            unsigned long long significand = top & ((1ull << significand_bit_count) - 1);
                            if (is_significand_large) significand |= 1ull << (63 - exponent_bit_count);
                            if (decimal_float_size == 4) significand_low = significand >> 32;
                            if (decimal_float_size == 8) significand_low = significand;
                            if (decimal_float_size == 16) significand_high = significand;
                        }
                    }
                    #endif

                    if (!is_wide && !is_decimal_float) {
                        union { double floating; unsigned long long bits; } representation = {0};
                        if (is_long_double) representation.floating = (double)va_arg(arguments, long double);
                        else representation.floating = va_arg(arguments, double);

                        enum { EXPONENT_MAX = 0x7ff };
                        significand_low = representation.bits & ((1ull << 52) - 1);
                        is_negative = !!(representation.bits >> 63);
                        int biased_exponent = (int)((representation.bits >> 52) & EXPONENT_MAX);
                        is_infinite = biased_exponent == EXPONENT_MAX && significand_low == 0;
                        is_nan = biased_exponent == EXPONENT_MAX && significand_low != 0;
                        if (biased_exponent != 0) significand_low |= 1ull << 52;
                        binary_exponent = (biased_exponent == 0 ? 1 : biased_exponent) - 1075;
                    }

                    char prefix[3] = {0};
                    int prefix_length = 0;
                    char sign = is_negative ? '-' : field.is_sign_shown ? '+' : field.is_space_shown ? ' ' : 0;
                    if (sign != 0) {
                        prefix[0] = sign;
                        prefix_length = 1;
                    }

                    _Bool is_uppercase = conversion == 'F' || conversion == 'E' || conversion == 'G' || conversion == 'A';
                    _Bool is_a_conversion = conversion == 'a' || conversion == 'A';
                    _Bool is_hexadecimal = !is_decimal_float && is_a_conversion;
                    if (is_infinite || is_nan) {
                        small_snprintf__write_field_start(&output, prefix, prefix_length, 3, field.width, field.is_left_aligned, 0);
                        const char *infinity = is_uppercase ? "INF" : "inf";
                        const char *not_a_number = is_uppercase ? "NAN" : "nan";
                        small_snprintf__write(&output, is_infinite ? infinity : not_a_number, 3);
                    } else if (is_hexadecimal) {
                        enum { SIGNIFICAND_BIT_COUNT = 128 };
                        _Bool is_zero = significand_high == 0 && significand_low == 0;
                        for (int shift_index = 0; shift_index < SIGNIFICAND_BIT_COUNT && !is_zero && !(significand_high >> 63); shift_index += 1) {
                            significand_high = (significand_high << 1) | (significand_low >> 63);
                            significand_low <<= 1;
                            binary_exponent -= 1;
                        }

                        enum { FRACTION_DIGIT_CAPACITY = 32 };
                        unsigned char fraction_digits[FRACTION_DIGIT_CAPACITY] = {0};
                        int fraction_digit_count = 0;
                        unsigned long long fraction_high = (significand_high << 1) | (significand_low >> 63);
                        unsigned long long fraction_low = significand_low << 1;
                        while (fraction_digit_count < FRACTION_DIGIT_CAPACITY && (fraction_high | fraction_low) != 0) {
                            fraction_digits[fraction_digit_count] = (unsigned char)(fraction_high >> 60);
                            fraction_digit_count += 1;
                            fraction_high = (fraction_high << 4) | (fraction_low >> 60);
                            fraction_low <<= 4;
                        }

                        _Bool is_rounded = 0 <= field.precision && field.precision < fraction_digit_count;
                        int exponent = is_zero ? 0 : binary_exponent + 127;
                        unsigned leading_digit = !is_zero;
                        if (is_rounded) {
                            unsigned next_digit = fraction_digits[field.precision];

                            _Bool is_tie = next_digit == 8 && field.precision + 1 == fraction_digit_count;
                            fraction_digit_count = field.precision;
                            unsigned last_kept_digit = field.precision > 0 ? fraction_digits[field.precision - 1] : leading_digit;
                            _Bool is_rounded_up = is_tie ? !!(last_kept_digit & 1) : next_digit >= 8;
                            if (is_rounded_up) {
                                while (fraction_digit_count > 0 && fraction_digits[fraction_digit_count - 1] == 0xf) fraction_digit_count -= 1;
                                if (fraction_digit_count > 0) fraction_digits[fraction_digit_count - 1] += 1;
                                else exponent += 1;
                            }
                        }

                        char exponent_digits[SMALL_SNPRINTF__U64_DIGIT_CAPACITY] = {0};
                        unsigned long long exponent_magnitude = exponent < 0 ? (unsigned long long)-exponent : (unsigned long long)exponent;
                        int first_exponent_digit_index = small_snprintf__digits_from_u64(exponent_digits, exponent_magnitude, 10, 0);

                        prefix[prefix_length] = '0';
                        prefix[prefix_length + 1] = is_uppercase ? 'X' : 'x';
                        prefix_length += 2;

                        int fraction_length = field.precision < 0 ? fraction_digit_count : field.precision;
                        _Bool has_point = fraction_length > 0 || field.is_alternate_form;
                        int exponent_digit_count = SMALL_SNPRINTF__U64_DIGIT_CAPACITY - first_exponent_digit_index;
                        int content_length = 1 + (int)has_point + fraction_length + 2 + exponent_digit_count;
                        small_snprintf__write_field_start(&output, prefix, prefix_length, content_length, field.width, field.is_left_aligned, field.is_zero_filled);
                        const char *character_from_digit = is_uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
                        small_snprintf__write(&output, &character_from_digit[leading_digit], 1);
                        if (has_point) small_snprintf__write(&output, ".", 1);
                        for (int digit_index = 0; digit_index < fraction_digit_count; digit_index += 1) small_snprintf__write(&output, &character_from_digit[fraction_digits[digit_index]], 1);
                        small_snprintf__write_repeated(&output, '0', fraction_length - fraction_digit_count);
                        small_snprintf__write(&output, is_uppercase ? "P" : "p", 1);
                        small_snprintf__write(&output, exponent < 0 ? "-" : "+", 1);
                        small_snprintf__write(&output, &exponent_digits[first_exponent_digit_index], (size_t)exponent_digit_count);
                    } else if (!is_wide) {
                        enum { INTEGER_LIMB_CAPACITY = 36, FRACTION_LIMB_CAPACITY = 121, LIMB_CAPACITY = INTEGER_LIMB_CAPACITY + FRACTION_LIMB_CAPACITY };
                        unsigned limbs[LIMB_CAPACITY] = {0};
                        char digits[LIMB_CAPACITY * SMALL_SNPRINTF__LIMB_DIGIT_COUNT] = {0};
                        small_snprintf__Decimal decimal = small_snprintf__decimal_from_binary(digits, limbs, INTEGER_LIMB_CAPACITY, significand_high, significand_low, binary_exponent);
                        int exponent_digit_count_min = 2;

                        if (is_decimal_float) {
                            int digit_count = decimal.digit_count > 0 ? decimal.point : 1;
                            _Bool is_significand_valid = digit_count <= decimal_digit_count_max;
                            if (!is_significand_valid) {
                                decimal.digit_count = 0;
                                decimal.point = 0;
                                digit_count = 1;
                            }

                            int shown_exponent = decimal_exponent;
                            _Bool shows_all_digits = conversion == 'a' || conversion == 'A';
                            _Bool is_rounded = shows_all_digits && 0 < field.precision && field.precision < digit_count;
                            if (is_rounded) {
                                decimal = small_snprintf__decimal_round(decimal, field.precision);
                                shown_exponent += decimal.point - field.precision;
                                digit_count = field.precision;
                            }
                            if (decimal.digit_count > 0) decimal.point += decimal_exponent;

                            if (shows_all_digits) {
                                _Bool is_exponent_style = shown_exponent > 0 || shown_exponent < -(digit_count + 5);
                                field.conversion = is_exponent_style ? 'e' : 'f';
                                if (is_uppercase) field.conversion = is_exponent_style ? 'E' : 'F';
                                field.precision = is_exponent_style ? digit_count - 1 : -shown_exponent;
                                exponent_digit_count_min = 1;
                                decimal_exponent = shown_exponent;
                            } else decimal_exponent = 0;
                        }
                        small_snprintf__write_decimal(&output, field, prefix, prefix_length, decimal, decimal_exponent, exponent_digit_count_min);
                    }

                    _Bool is_wide_decimal = is_wide && !is_hexadecimal && !is_infinite && !is_nan;
                    if (is_wide_decimal) {
                        enum { INTEGER_LIMB_CAPACITY = 549, FRACTION_LIMB_CAPACITY = 1833, LIMB_CAPACITY = INTEGER_LIMB_CAPACITY + FRACTION_LIMB_CAPACITY };
                        unsigned limbs[LIMB_CAPACITY] = {0};
                        char digits[LIMB_CAPACITY * SMALL_SNPRINTF__LIMB_DIGIT_COUNT] = {0};
                        small_snprintf__Decimal decimal = small_snprintf__decimal_from_binary(digits, limbs, INTEGER_LIMB_CAPACITY, significand_high, significand_low, binary_exponent);
                        small_snprintf__write_decimal(&output, field, prefix, prefix_length, decimal, 0, 2);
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

            if (is_width_applied && field.is_left_aligned) small_snprintf__write_repeated(&output, ' ', field.width - (int)(output.written - field_start));
            if (format[i] != 0) i += 1;
        }
    }

    va_end(arguments);

    if (buffer_size > 0) buffer[output.written < buffer_size ? output.written : buffer_size - 1] = 0;

    size_t int_max = ~0u >> 1;
    int result = is_too_long || output.written > int_max ? -1 : (int)output.written;
    return result;
}


#endif // SMALL_SNPRINTF_IMPLEMENTATION
