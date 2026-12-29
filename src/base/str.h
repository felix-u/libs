// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(STR_H)
#define STR_H


typedef struct {
    const char *data;
    unsigned long long count;
} String;

typedef struct {
    unsigned long long index;
    _Bool ok;
} String_Has;

typedef struct {
    String head, tail;
    _Bool ok;
} String_Cut;

#define STRING_LITERAL_CONSTANT(s) { .data = (s), .count = sizeof(s) - 1 }
#define STRING_LITERAL(s) (String)STRING_LITERAL_CONSTANT(s)

#if !defined(STR_FUNCTION)
    #define STR_FUNCTION
#endif

STR_FUNCTION _Bool              cstring_equals(const char *a, const char *b);
STR_FUNCTION _Bool              cstring_equals_case_insensitive(const char *a, const char *b);
STR_FUNCTION unsigned long long cstring_length(const char *cstring);
STR_FUNCTION String_Cut         string_cut_last(String s, char c);
STR_FUNCTION _Bool              string_equals(String a, String b);
STR_FUNCTION String             string_from_cstring(const char *s);
STR_FUNCTION String             string_from_pointers(const char *start, const char *end);
STR_FUNCTION String_Has         string_has(String s, String substring);
STR_FUNCTION String             string_range(String s, unsigned long long start, unsigned long long end);
STR_FUNCTION _Bool              string_starts_with(String s, String start);


#endif // STR_H


#if defined(STR_IMPLEMENTATION)


#if !defined(STR_ASSERT)
    #include <assert.h>
    #define STR_ASSERT assert
#endif

#define STR__CSTRING_LENGTH_MAX 0x7fffffff

STR_FUNCTION _Bool cstring_equals(const char *a, const char *b) {
    if (*a == 0 || *b == 0) return 0;
    unsigned long long same_count = 0;
    while (same_count < STR__CSTRING_LENGTH_MAX && a[same_count] != 0 && a[same_count] == b[same_count]) same_count += 1;
    return a[same_count] == b[same_count];
}

STR_FUNCTION _Bool cstring_equals_case_insensitive(const char *a, const char *b) {
    if (*a == 0 || *b == 0) return 0;
    char lower_a = 0;
    char lower_b = 0;
    _Bool is_same = 1;
    for (unsigned long long i = 0; is_same && i < STR__CSTRING_LENGTH_MAX; i += 1) {
        lower_a = (char)(a[i] | ((('A' <= a[i]) & (a[i] <= 'Z')) << 5));
        lower_b = (char)(b[i] | ((('A' <= b[i]) & (b[i] <= 'Z')) << 5));
        is_same = lower_a != 0 && lower_a == lower_b;
    }
    return lower_a == lower_b;
}

STR_FUNCTION unsigned long long cstring_length(const char *cstring) {
    unsigned long long result = 0;
    if (cstring != 0) while (result < STR__CSTRING_LENGTH_MAX && cstring[result] != 0) result += 1;
    return result;
}

STR_FUNCTION String_Has string_has(String s, String substring) {
    String_Has result = {0};

    for (unsigned long long i = 0; !result.ok && i + substring.count <= s.count; i += 1) {
        const char *maybe_substring = &s.data[i];

        _Bool found = 1;
        for (unsigned long long j = 0; found && j < substring.count; j += 1) found = maybe_substring[j] == substring.data[j];

        if (found) {
            result.index = i;
            result.ok = 1;
        }
    }

    return result;
}

STR_FUNCTION String_Cut string_cut_last(String s, char c) {
    String_Cut cut = { .head = s, .tail = s };

    for (unsigned long long i = 0; !cut.ok && i < s.count; i += 1) {
        unsigned long long index = s.count - 1 - i;
        if (s.data[index] == c) {
            cut.head = string_range(s, 0, index);
            cut.tail = string_range(s, index + 1, s.count);
            cut.ok = 1;
        }
    }

    return cut;
}

static _Bool string_equals(String a, String b) {
    _Bool result = a.count == b.count;
    for (unsigned long long i = 0; result && i < a.count; i += 1) result = a.data[i] == b.data[i];
    return result;
}

static String string_from_cstring(const char *s) {
    String result = { .data = s };
    if (s != 0) while (result.count < STR__CSTRING_LENGTH_MAX && s[result.count] != 0) result.count += 1;
    return result;
}

STR_FUNCTION String string_from_pointers(const char *start, const char *end) {
    STR_ASSERT(end >= start);
    String s = { .data = start, .count = (unsigned long long)(end - start) };
    return s;
}

static String string_range(String s, unsigned long long start, unsigned long long end) {
    STR_ASSERT(end <= s.count);
    STR_ASSERT(start <= end);
    String result = { .data = s.data + start, .count = end - start };
    return result;
}

static _Bool string_starts_with(String s, String start) {
    _Bool result = s.count >= start.count;
    for (unsigned long long i = 0; result && i < start.count; i += 1) result = s.data[i] == start.data[i];
    return result;
}


#endif // STR_IMPLEMENTATION
