// https://github.com/felix-u 2026-12-23
// Public domain. NO WARRANTY - use at your own risk

#if !defined(CLEX_H)
#define CLEX_H


typedef struct { const char *start, *end; } clex_String;

typedef struct {
    clex_String path;
    _Bool is_system;
} clex_Include;

typedef unsigned char clex_Token_Kind;
enum {
    clex_Token_ERROR = 0,

    // Preprocessor
    clex_Token_DEFINE,
    clex_Token_ELIF,
    clex_Token_ELSE,
    clex_Token_ENDIF,
    clex_Token_ERROR_DIRECTIVE,
    clex_Token_IF,
    clex_Token_IFDEF,
    clex_Token_IFNDEF,
    clex_Token_INCLUDE,
    clex_Token_PRAGMA,
    clex_Token_UNDEF,

    clex_Token_COMMENT,
    clex_Token_IDENTIFIER,
    clex_Token_UNKNOWN_VALUE,

    clex_Token_END_OK,

    clex_Token_NOT                  = '!',
    clex_Token_HASHTAG              = '#',
    clex_Token_MODULO               = '%',
    clex_Token_AMPERSAND            = '&',
    clex_Token_OPEN_PAREN           = '(',
    clex_Token_CLOSE_PAREN          = ')',
    clex_Token_ASTERISK             = '*',
    clex_Token_PLUS                 = '+',
    clex_Token_COMMA                = ',',
    clex_Token_MINUS                = '-',
    clex_Token_DOT                  = '.',
    clex_Token_DIVIDE               = '/',
    clex_Token_COLON                = ':',
    clex_Token_SEMICOLON            = ';',
    clex_Token_LESS_THAN            = '<',
    clex_Token_EQUALS               = '=',
    clex_Token_GREATER_THAN         = '>',
    clex_Token_QUESTION             = '?',
    clex_Token_OPEN_SQUARE_BRACKET  = '[',
    clex_Token_CLOSE_SQUARE_BRACKET = ']',
    clex_Token_CARET                = '^',
    clex_Token_OPEN_CURLY           = '{',
    clex_Token_PIPE                 = '|',
    clex_Token_CLOSE_CURLY          = '}',
    clex_Token_BIT_NOT              = '~',

    clex_Token__THEN_EQUALS = 35,
    clex_Token_NOT_EQUALS            = '!' + clex_Token__THEN_EQUALS,
    clex_Token_MODULO_ASSIGN         = '%' + clex_Token__THEN_EQUALS,
    clex_Token_BIT_AND_ASSIGN        = '&' + clex_Token__THEN_EQUALS,
    clex_Token_MULTIPLY_ASSIGN       = '*' + clex_Token__THEN_EQUALS,
    clex_Token_PLUS_ASSIGN           = '+' + clex_Token__THEN_EQUALS,
    clex_Token_MINUS_ASSIGN          = '-' + clex_Token__THEN_EQUALS,
    clex_Token_DIVIDE_ASSIGN         = '/' + clex_Token__THEN_EQUALS,
    clex_Token_LESS_THAN_OR_EQUAL    = '<' + clex_Token__THEN_EQUALS,
    clex_Token_GREATER_THAN_OR_EQUAL = '>' + clex_Token__THEN_EQUALS,
    clex_Token_XOR_ASSIGN            = '^' + clex_Token__THEN_EQUALS,
    clex_Token_BIT_OR_ASSIGN         = '|' + clex_Token__THEN_EQUALS,

    clex_Token__DOUBLED = 41,
    clex_Token_AND            = '&' + clex_Token__DOUBLED,
    clex_Token_PLUS_PLUS      = '+' + clex_Token__DOUBLED,
    clex_Token_MINUS_MINUS    = '-' + clex_Token__DOUBLED,
    clex_Token_LEFT_SHIFT     = '<' + clex_Token__DOUBLED,
    clex_Token_EQUALITY_CHECK = '=' + clex_Token__DOUBLED,
    clex_Token_RIGHT_SHIFT    = '>' + clex_Token__DOUBLED,
    clex_Token_OR             = '|' + clex_Token__DOUBLED,

    clex_Token_LEFT_SHIFT_ASSIGN  = '<' + clex_Token__DOUBLED + clex_Token__THEN_EQUALS,
    clex_Token_RIGHT_SHIFT_ASSIGN = '>' + clex_Token__DOUBLED + clex_Token__THEN_EQUALS,

    clex_Token__INVALID_DOT_DOT            = '.' + clex_Token__DOUBLED,
    clex_Token__INVALID_MINUS_MINUS_EQUALS = '-' + clex_Token__DOUBLED + clex_Token__THEN_EQUALS,
    clex_Token_ELLIPSIS = clex_Token__INVALID_DOT_DOT,
    clex_Token_ARROW    = clex_Token__INVALID_MINUS_MINUS_EQUALS,

    clex_Token_PREFIX_UTF8  = 1 << 0,
    clex_Token_PREFIX_UTF16 = 1 << 1,
    clex_Token_PREFIX_WIDE  = 1 << 2,
    clex_Token__INVALID_PREFIX_UTF8_UTF16      = clex_Token_PREFIX_UTF8 | clex_Token_PREFIX_UTF16,
    clex_Token__INVALID_PREFIX_UTF8_WIDE       = clex_Token_PREFIX_UTF8 | clex_Token_PREFIX_WIDE,
    clex_Token__INVALID_PREFIX_UTF16_WIDE      = clex_Token_PREFIX_UTF16 | clex_Token_PREFIX_WIDE,
    clex_Token__INVALID_PREFIX_UTF8_UTF16_WIDE = clex_Token_PREFIX_UTF8 | clex_Token_PREFIX_UTF16 | clex_Token_PREFIX_WIDE,
    clex_Token_PREFIX_UTF32 = clex_Token__INVALID_PREFIX_UTF8_UTF16,

    clex_Token_STRING    = 0xd0,
    clex_Token_CHARACTER = clex_Token_STRING | 1 << 3,

    clex_Token_FLOAT              = clex_Token_STRING | clex_Token__INVALID_PREFIX_UTF8_WIDE,
    clex_Token_FLOAT_SUFFIX_FLOAT = clex_Token_STRING | clex_Token__INVALID_PREFIX_UTF16_WIDE,
    clex_Token_FLOAT_SUFFIX_LONG  = clex_Token_STRING | clex_Token__INVALID_PREFIX_UTF8_UTF16_WIDE,

    clex_Token_BASE_10 = 0,
    clex_Token_BASE_2  = 1 << 0,
    clex_Token_BASE_8  = 1 << 1,
    clex_Token__INVALID_BASE_2_BASE_8 = clex_Token_BASE_2 | clex_Token_BASE_8,
    clex_Token_BASE_16   = clex_Token__INVALID_BASE_2_BASE_8,
    clex_Token_BASE_MASK = clex_Token_BASE_2 | clex_Token_BASE_8 | clex_Token_BASE_16,

    clex_Token_SUFFIX_UNSIGNED  = 1 << 2,
    clex_Token_SUFFIX_LONG      = 1 << 3,
    clex_Token_SUFFIX_LONG_LONG = 1 << 4,
    clex_Token__INVALID_SUFFIX_LONG_LONG_LONG = clex_Token_SUFFIX_LONG | clex_Token_SUFFIX_LONG_LONG,
    clex_Token_SUFFIX_BIT_PRECISE_INT = clex_Token__INVALID_SUFFIX_LONG_LONG_LONG,
    clex_Token_SUFFIX_SIZE_MASK       = clex_Token_SUFFIX_LONG | clex_Token_SUFFIX_LONG_LONG | clex_Token_SUFFIX_BIT_PRECISE_INT,

    clex_Token_INTEGER = 0xe0,
};

enum {
    CLEX_TOKEN_KIND_BITS = 8,
    CLEX_TOKEN_KIND_MASK = (1 << CLEX_TOKEN_KIND_BITS) - 1,
    CLEX_TOKEN_START_INDEX_MAX = (1 << (32 - CLEX_TOKEN_KIND_BITS)) - 1,
};

typedef struct {
    unsigned bits;
} clex_Token;

#define clex_token_kind(token) ((clex_Token_Kind)((token).bits & CLEX_TOKEN_KIND_MASK))
#define clex_token_start_index(token) ((token).bits >> CLEX_TOKEN_KIND_BITS)

typedef enum {
    clex_Flag_PARSE_COMMENTS = 1 << 0,
} clex_Flags;

#if !defined(CLEX_EXPANSION_STACK_DEPTH)
    // TODO(felix): Measure the typical nesting depth of real system headers.
    #define CLEX_EXPANSION_STACK_DEPTH 64
#endif

typedef struct {
    const char *path, *path_end;
    const char *start, *end;
    const char *c;
    clex_String macro_name;
} clex_Cursor;

typedef struct {
    clex_Cursor stack[CLEX_EXPANSION_STACK_DEPTH];
    int depth;
    clex_Flags flags;
    clex_Token token;
    unsigned token_end_index;
    const char *error_message;
} clex_Lexer;

typedef enum {
    clex_Node_LITERAL,
    clex_Node_NAME,
    clex_Node_PREFIX,
    clex_Node_INFIX,
    clex_Node_TERNARY,

    clex_Node_Kind_COUNT,
} clex_Node_Kind;

typedef struct {
    clex_Node_Kind kind;
    unsigned token_index;
    unsigned subtree_size;
} clex_Node;

typedef struct {
    const clex_Token *tokens;
    unsigned token_count;
    unsigned token_index;
    clex_Node *nodes;
    unsigned node_capacity;
    unsigned node_count;
    unsigned depth;
} clex_Parser;

#if !defined(CLEX_PARSE_DEPTH_MAX)
    #define CLEX_PARSE_DEPTH_MAX 256
#endif

typedef struct {
    long long value;
    _Bool is_known;
    unsigned error_token_index;
} clex_Evaluation;

typedef enum {
    clex_Condition_Value_FALSE,
    clex_Condition_Value_TRUE,
    clex_Condition_Value_UNKNOWN,
} clex_Condition_Value;

typedef enum {
    clex_Conditional_State_NOT_TAKEN,
    clex_Conditional_State_MAYBE_TAKEN,
    clex_Conditional_State_TAKEN,
} clex_Conditional_State;

typedef struct {
    clex_Conditional_State state;
    _Bool saw_else;
} clex_Conditional;

typedef enum {
    clex_Condition_Request_TOKEN_MEMORY,
    clex_Condition_Request_NAME,
    clex_Condition_Request_DEFINED,
    clex_Condition_Request_BUILTIN,

    clex_Condition_Request_COUNT,
} clex_Condition_Request;

typedef enum {
    clex_Condition_Error_NONE,
    clex_Condition_Error_EXPANSION_DEPTH,
    clex_Condition_Error_DEFINED_OPERAND,
    clex_Condition_Error_BUILTIN_OPERAND,
    clex_Condition_Error_FUNCTION_LIKE_MACRO,
    clex_Condition_Error_INVALID_TOKEN,
    clex_Condition_Error_INVALID_EXPRESSION,
    clex_Condition_Error_EVALUATION,

    clex_Condition_Error_COUNT,
} clex_Condition_Error;

typedef struct {
    clex_Lexer line;
    clex_Token token;
    const char *token_buffer;
    clex_Token *tokens;
    const char **token_buffers;
    unsigned token_count;
    unsigned long long token_capacity;

    clex_Condition_Request request;
    clex_String name;

    clex_Condition_Error error;
    clex_String error_token_string;
} clex_Condition;

#if !defined(CLEX_FUNCTION)
    #define CLEX_FUNCTION
#endif

CLEX_FUNCTION void                 clex_condition_answer_definition(clex_Condition *c, clex_String definition);
CLEX_FUNCTION void                 clex_condition_answer_value(clex_Condition *c, clex_Condition_Value value);
CLEX_FUNCTION clex_Condition_Value clex_condition_evaluate(clex_Condition *c, clex_Node *nodes);
CLEX_FUNCTION clex_Condition       clex_condition_init(clex_String text);
CLEX_FUNCTION _Bool                clex_condition_step(clex_Condition *c);
CLEX_FUNCTION _Bool                clex_conditional_enter(clex_Conditional *conditional, clex_Condition_Value value, _Bool is_else);
CLEX_FUNCTION clex_String          clex_directive_name(clex_String operand);
CLEX_FUNCTION clex_String          clex_directive_operand(const clex_Lexer *l);
CLEX_FUNCTION clex_Evaluation      clex_evaluate_preprocessor_expression(const clex_Token *tokens, const char **token_buffers, const clex_Node *nodes, unsigned root, _Bool *ok);
CLEX_FUNCTION int                  clex_get_current_location(const clex_Lexer *l, int *column, const char **path, const char **path_end);
CLEX_FUNCTION clex_Include         clex_include_operand(clex_String operand, _Bool *ok);
CLEX_FUNCTION clex_Lexer           clex_init(const char *path, const char *path_end, const char *start, const char *end, clex_Flags flags);
CLEX_FUNCTION _Bool                clex_lex(clex_Lexer *l);
CLEX_FUNCTION unsigned             clex_parse_expression(clex_Parser *p, _Bool *ok);
CLEX_FUNCTION _Bool                clex_push_expansion(clex_Lexer *l, clex_String name, clex_String definition, _Bool *ok);
CLEX_FUNCTION _Bool                clex_push_file(clex_Lexer *l, const char *path, const char *path_end, const char *start, const char *end);
CLEX_FUNCTION _Bool                clex_skip_conditional_group(clex_Lexer *l);
CLEX_FUNCTION clex_String          clex_token_string(const char *buffer, clex_Token token);
CLEX_FUNCTION clex_String          clex_token_string_current(const clex_Lexer *l);


#endif // CLEX_H


#if defined(CLEX_IMPLEMENTATION)


#if !defined(CLEX_ASSERT)
    #include <assert.h>
    #define CLEX_ASSERT assert
#endif

static void clex__condition_push(clex_Condition *c, const char *buffer, clex_Token token) {
    CLEX_ASSERT(c->token_count < c->token_capacity);
    c->tokens[c->token_count] = token;
    c->token_buffers[c->token_count] = buffer;
    c->token_count += 1;
}

CLEX_FUNCTION void clex_condition_answer_definition(clex_Condition *c, clex_String definition) {
    _Bool is_function_like = definition.start < definition.end && definition.start[0] == '(';

    if (is_function_like) {
        c->error = clex_Condition_Error_FUNCTION_LIKE_MACRO;
        c->error_token_string = c->name;
    } else {
        _Bool expansion_ok = 1;
        _Bool expanded = clex_push_expansion(&c->line, c->name, definition, &expansion_ok);
        if (!expansion_ok) c->error = clex_Condition_Error_EXPANSION_DEPTH;
        else if (!expanded) clex__condition_push(c, c->token_buffer, c->token);
    }
}

CLEX_FUNCTION void clex_condition_answer_value(clex_Condition *c, clex_Condition_Value value) {
    clex_Token token = c->token;
    const char *buffer = c->token_buffer;

    if (c->request != clex_Condition_Request_NAME) {
        static const char integer_text[] = "0 1";
        _Bool is_true = value == clex_Condition_Value_TRUE;
        buffer = integer_text;
        token = (clex_Token){
            .bits = (is_true ? 2u : 0u) << CLEX_TOKEN_KIND_BITS | clex_Token_INTEGER,
        };
    }

    if (value == clex_Condition_Value_UNKNOWN) token.bits = clex_token_start_index(token) << CLEX_TOKEN_KIND_BITS | clex_Token_UNKNOWN_VALUE;
    clex__condition_push(c, buffer, token);
}

CLEX_FUNCTION clex_Condition_Value clex_condition_evaluate(clex_Condition *c, clex_Node *nodes) {
    clex_Condition_Value value = clex_Condition_Value_FALSE;

    if (c->error == clex_Condition_Error_NONE && clex_token_kind(c->line.token) != clex_Token_END_OK) c->error = clex_Condition_Error_INVALID_TOKEN;

    if (c->error == clex_Condition_Error_NONE) {
        clex_Parser parser = { .tokens = c->tokens, .token_count = c->token_count, .nodes = nodes, .node_capacity = c->token_count };
        _Bool parse_ok = 0;
        unsigned root = clex_parse_expression(&parser, &parse_ok);
        parse_ok = parse_ok && parser.token_index == c->token_count;

        unsigned error_token_index = parser.token_index;
        if (parse_ok) {
            _Bool evaluate_ok = 0;
            clex_Evaluation evaluation = clex_evaluate_preprocessor_expression(c->tokens, c->token_buffers, nodes, root, &evaluate_ok);
            error_token_index = evaluation.error_token_index;

            if (!evaluate_ok) c->error = clex_Condition_Error_EVALUATION;
            else if (!evaluation.is_known) value = clex_Condition_Value_UNKNOWN;
            else if (evaluation.value != 0) value = clex_Condition_Value_TRUE;
        } else c->error = clex_Condition_Error_INVALID_EXPRESSION;

        if (c->error != clex_Condition_Error_NONE && error_token_index < c->token_count) c->error_token_string = clex_token_string(c->token_buffers[error_token_index], c->tokens[error_token_index]);
    }

    return value;
}

CLEX_FUNCTION clex_Condition clex_condition_init(clex_String text) {
    clex_Condition c = { .line = clex_init(0, 0, text.start, text.end, 0) };
    return c;
}

static _Bool clex__string_equals(const char *start, const char *end, const char *compare) {
    for (const char *c = start; c < end; c += 1) {
        unsigned long long i = (unsigned long long)(c - start);
        if (*c != compare[i]) return 0;
    }
    _Bool compare_has_same_length = compare[end - start] == 0;
    return compare_has_same_length;
}

static _Bool clex__string_starts_with(clex_String string, const char *prefix) {
    const char *c = string.start;
    while (*prefix != 0 && c < string.end && *c == *prefix) {
        c += 1;
        prefix += 1;
    }
    return *prefix == 0;
}

// TODO(felix): Expand function-like macros in `#if`.
CLEX_FUNCTION _Bool clex_condition_step(clex_Condition *c) {
    _Bool has_request = 0;

    for (_Bool lexing = c->error == clex_Condition_Error_NONE; lexing;) {
        _Bool has_room = c->token_count < c->token_capacity;
        if (!has_room) {
            c->request = clex_Condition_Request_TOKEN_MEMORY;
            has_request = 1;
        } else if (!clex_lex(&c->line)) lexing = 0;
        else {
            clex_Token token = c->line.token;
            const char *buffer = c->line.stack[c->line.depth].start;
            clex_String string = clex_token_string_current(&c->line);
            _Bool is_identifier = clex_token_kind(token) == clex_Token_IDENTIFIER;
            _Bool is_defined_operator = is_identifier && clex__string_equals(string.start, string.end, "defined");
            _Bool is_builtin = is_identifier && (clex__string_starts_with(string, "__has_") || clex__string_starts_with(string, "__is_target_"));

            if (is_defined_operator) {
                _Bool has_parenthesis = clex_lex(&c->line) && clex_token_kind(c->line.token) == '(';
                if (has_parenthesis) clex_lex(&c->line);
                _Bool operand_ok = clex_token_kind(c->line.token) == clex_Token_IDENTIFIER;
                c->name = clex_token_string_current(&c->line);
                if (has_parenthesis) operand_ok = operand_ok && clex_lex(&c->line) && clex_token_kind(c->line.token) == ')';

                c->request = clex_Condition_Request_DEFINED;
                has_request = operand_ok;
                if (!operand_ok) c->error = clex_Condition_Error_DEFINED_OPERAND;
            } else if (is_builtin) {
                _Bool operand_ok = clex_lex(&c->line) && clex_token_kind(c->line.token) == '(';
                for (unsigned nesting = 1; operand_ok && nesting > 0;) {
                    operand_ok = clex_lex(&c->line);
                    nesting += clex_token_kind(c->line.token) == '(';
                    nesting -= clex_token_kind(c->line.token) == ')';
                }

                c->name = string;
                c->request = clex_Condition_Request_BUILTIN;
                has_request = operand_ok;
                if (!operand_ok) c->error = clex_Condition_Error_BUILTIN_OPERAND;
            } else if (is_identifier) {
                c->token = token;
                c->token_buffer = buffer;
                c->name = string;
                c->request = clex_Condition_Request_NAME;
                has_request = 1;
            } else clex__condition_push(c, buffer, token);
        }

        lexing = lexing && !has_request && c->error == clex_Condition_Error_NONE;
    }

    return has_request;
}

CLEX_FUNCTION _Bool clex_conditional_enter(clex_Conditional *conditional, clex_Condition_Value value, _Bool is_else) {
    _Bool chain_is_decided = conditional->state == clex_Conditional_State_TAKEN;
    _Bool read_group = !chain_is_decided && value != clex_Condition_Value_FALSE;
    if (read_group) conditional->state = value == clex_Condition_Value_TRUE ? clex_Conditional_State_TAKEN : clex_Conditional_State_MAYBE_TAKEN;
    conditional->saw_else = is_else;
    return read_group;
}

static _Bool clex__is_nondigit(char c) {
    _Bool is = c == '_';
    is = is || ('A' <= c && c <= 'Z');
    is = is || ('a' <= c && c <= 'z');
    return is;
}

static _Bool clex__is_digit(char c) { return '0' <= c && c <= '9'; }

CLEX_FUNCTION clex_String clex_directive_name(clex_String operand) {
    clex_String name = { .start = operand.start, .end = operand.start };
    _Bool starts_identifier = operand.start < operand.end && (clex__is_nondigit(*operand.start) || *operand.start == '$');
    if (starts_identifier) {
        name.end += 1;
        while (name.end < operand.end && (clex__is_nondigit(*name.end) || clex__is_digit(*name.end) || *name.end == '$')) name.end += 1;
    }
    return name;
}

static _Bool clex__is_newline(const char *c) {
    if (*c == '\n') return 1;
    if (*c == '\r' && c[1] == '\n') return 1;
    return 0;
}

static unsigned clex__line_continuation_size(const char *c) {
    unsigned size = 0;
    if (*c == '\\' && clex__is_newline(&c[1])) size = 2 + (c[1] == '\r');
    return size;
}

static void clex__skip_horizontal_whitespace(clex_Cursor *c) {
    for (_Bool skipped = 1; skipped && c->c < c->end;) {
        _Bool is_blank = *c->c == ' ' || *c->c == '\t';
        unsigned continuation_size = clex__line_continuation_size(c->c);
        skipped = is_blank || continuation_size > 0;
        c->c += is_blank + continuation_size;
    }
}

static void clex__skip_to_newline(clex_Cursor *c) {
    const char *start = c->c;
    const char *at = start;

    for (_Bool found_line_end = 0; !found_line_end;) {
        while (at < c->end && *at != '\n' && *at != 0) at += 1;

        _Bool found_newline = at < c->end && *at == '\n';
        const char *newline = at;
        if (found_newline && newline > start && newline[-1] == '\r') newline -= 1;
        _Bool line_continues = found_newline && newline > start && newline[-1] == '\\';

        at = line_continues ? at + 1 : newline;
        found_line_end = !line_continues;
    }

    c->c = at;
}

CLEX_FUNCTION clex_String clex_directive_operand(const clex_Lexer *l) {
    clex_Cursor cursor = l->stack[l->depth];
    cursor.c = cursor.start + l->token_end_index;
    if (clex_token_kind(l->token) != clex_Token_DEFINE) clex__skip_horizontal_whitespace(&cursor);

    clex_String operand = { .start = cursor.c };
    clex__skip_to_newline(&cursor);
    operand.end = cursor.c;
    return operand;
}

typedef struct {
    long long value;
    _Bool is_known;
} clex__Value;

static clex__Value clex__evaluate(const clex_Token *tokens, const char **token_buffers, const clex_Node *nodes, unsigned node_index, unsigned *error_token_index, _Bool *ok);

static unsigned clex__digit_value(char c) {
    unsigned decimal_value = (unsigned)(c - '0');
    unsigned letter_value = (unsigned)((c | 0x20) - 'a');
    unsigned value = 36;
    if (decimal_value < 10) value = decimal_value;
    else if (letter_value < 26) value = letter_value + 10;
    return value;
}

static clex__Value clex__evaluate_speculatively(const clex_Token *tokens, const char **token_buffers, const clex_Node *nodes, unsigned node_index) {
    _Bool speculative_ok = 1;
    unsigned ignored_error_token_index = 0;
    clex__Value result = clex__evaluate(tokens, token_buffers, nodes, node_index, &ignored_error_token_index, &speculative_ok);
    result.is_known = result.is_known && speculative_ok;
    return result;
}

// TODO(felix): C11 6.10.1p4: Evaluate unsigned operands, including those with `u` suffixes, as uintmax_t, with the usual arithmetic conversions.
static clex__Value clex__evaluate(const clex_Token *tokens, const char **token_buffers, const clex_Node *nodes, unsigned node_index, unsigned *error_token_index, _Bool *ok) {
    clex_Node node = nodes[node_index];
    clex_Token token = tokens[node.token_index];
    clex_String string = clex_token_string(token_buffers[node.token_index], token);
    clex_Token_Kind operator = clex_token_kind(token);
    unsigned last_child = node_index - 1;
    unsigned long long result = 0;
    _Bool is_known = 1;
    _Bool node_ok = 1;

    switch (node.kind) {
        case clex_Node_LITERAL: case clex_Node_NAME: {
            is_known = operator != clex_Token_UNKNOWN_VALUE;
            if (is_known && node.kind == clex_Node_LITERAL) {
                _Bool is_integer = (operator & clex_Token_INTEGER) == clex_Token_INTEGER;
                _Bool is_character = operator >= clex_Token_CHARACTER && operator <= (clex_Token_CHARACTER | clex_Token_PREFIX_WIDE);
                node_ok = is_integer || is_character;

                // TODO(felix): Character constants with more than one character, with an encoding prefix, or of type char where char is signed.
                if (is_integer) {
                    unsigned base = 10;
                    if ((operator & clex_Token_BASE_MASK) == clex_Token_BASE_2) base = 2;
                    if ((operator & clex_Token_BASE_MASK) == clex_Token_BASE_8) base = 8;
                    if ((operator & clex_Token_BASE_MASK) == clex_Token_BASE_16) base = 16;
                    unsigned prefix_size = (base == 2 || base == 16) ? 2 : 0;

                    for (const char *c = string.start + prefix_size; c < string.end; c += 1) {
                        unsigned digit = clex__digit_value(*c);
                        _Bool overflows = digit < base && result > (~0ull - digit) / base;
                        node_ok = node_ok && !overflows;
                        if (digit < base) result = result * base + digit;
                    }
                }

                if (is_character) {
                    const char *c = string.start;
                    result = (unsigned char)*c;

                    if (*c == '\\') {
                        c += 1;
                        switch (*c) {
                            case 'a': result = '\a'; break;
                            case 'b': result = '\b'; break;
                            case 'f': result = '\f'; break;
                            case 'n': result = '\n'; break;
                            case 'r': result = '\r'; break;
                            case 't': result = '\t'; break;
                            case 'v': result = '\v'; break;
                            case 'x': {
                                result = 0;
                                for (c += 1; c < string.end; c += 1) result = result * 16 + clex__digit_value(*c);
                            } break;
                            case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': {
                                result = 0;
                                for (; c < string.end; c += 1) result = result * 8 + clex__digit_value(*c);
                            } break;
                            default: result = (unsigned char)*c; break;
                        }
                    }
                }
            }
        } break;
        case clex_Node_PREFIX: {
            clex__Value operand = clex__evaluate(tokens, token_buffers, nodes, last_child, error_token_index, ok);
            unsigned long long operand_bits = (unsigned long long)operand.value;
            is_known = operand.is_known;
            switch (operator) {
                case clex_Token_PLUS: result = operand_bits; break;
                case clex_Token_MINUS: result = 0ull - operand_bits; break;
                case clex_Token_BIT_NOT: result = ~operand_bits; break;
                case clex_Token_NOT: result = operand_bits == 0; break;
                default: node_ok = 0; break;
            }
        } break;
        case clex_Node_INFIX: {
            unsigned right_index = last_child;
            unsigned left_index = right_index - nodes[right_index].subtree_size;
            clex__Value left = clex__evaluate(tokens, token_buffers, nodes, left_index, error_token_index, ok);

            _Bool is_logical = operator == clex_Token_AND || operator == clex_Token_OR;
            _Bool deciding_value = operator == clex_Token_OR;
            _Bool left_decides = is_logical && left.is_known && (left.value != 0) == deciding_value;

            clex__Value right = { .value = 0, .is_known = 1 };
            if (is_logical && !left.is_known) right = clex__evaluate_speculatively(tokens, token_buffers, nodes, right_index);
            else if (!left_decides) right = clex__evaluate(tokens, token_buffers, nodes, right_index, error_token_index, ok);

            unsigned long long left_bits = (unsigned long long)left.value;
            unsigned long long right_bits = (unsigned long long)right.value;
            long long min = (long long)(1ull << 63);
            _Bool both_known = left.is_known && right.is_known;
            _Bool division_ok = !right.is_known || (right.value != 0 && !(both_known && left.value == min && right.value == -1));
            _Bool shift_ok = !right.is_known || (0 <= right.value && right.value < 64);
            is_known = both_known;

            switch (operator) {
                case clex_Token_AND: case clex_Token_OR: {
                    _Bool right_decides = right.is_known && (right.value != 0) == deciding_value;
                    is_known = left_decides || right_decides || both_known;
                    result = deciding_value;
                    if (!left_decides && !right_decides) result = !deciding_value;
                } break;
                case clex_Token_COMMA: {
                    is_known = right.is_known;
                    result = right_bits;
                } break;
                case clex_Token_PIPE: result = left_bits | right_bits; break;
                case clex_Token_CARET: result = left_bits ^ right_bits; break;
                case clex_Token_AMPERSAND: result = left_bits & right_bits; break;
                case clex_Token_EQUALITY_CHECK: result = left.value == right.value; break;
                case clex_Token_NOT_EQUALS: result = left.value != right.value; break;
                case clex_Token_LESS_THAN: result = left.value < right.value; break;
                case clex_Token_GREATER_THAN: result = left.value > right.value; break;
                case clex_Token_LESS_THAN_OR_EQUAL: result = left.value <= right.value; break;
                case clex_Token_GREATER_THAN_OR_EQUAL: result = left.value >= right.value; break;
                case clex_Token_LEFT_SHIFT: {
                    node_ok = shift_ok;
                    if (node_ok && both_known) result = left_bits << right.value;
                } break;
                case clex_Token_RIGHT_SHIFT: {
                    node_ok = shift_ok;
                    if (node_ok && both_known) result = (unsigned long long)(left.value >> right.value);
                } break;
                case clex_Token_PLUS: result = left_bits + right_bits; break;
                case clex_Token_MINUS: result = left_bits - right_bits; break;
                case clex_Token_ASTERISK: result = left_bits * right_bits; break;
                case clex_Token_DIVIDE: {
                    node_ok = division_ok;
                    if (node_ok && both_known) result = (unsigned long long)(left.value / right.value);
                } break;
                case clex_Token_MODULO: {
                    node_ok = division_ok;
                    if (node_ok && both_known) result = (unsigned long long)(left.value % right.value);
                } break;
                default: node_ok = 0; break;
            }
        } break;
        case clex_Node_TERNARY: {
            unsigned false_index = last_child;
            unsigned true_index = false_index - nodes[false_index].subtree_size;
            unsigned condition_index = true_index - nodes[true_index].subtree_size;
            clex__Value condition = clex__evaluate(tokens, token_buffers, nodes, condition_index, error_token_index, ok);

            if (condition.is_known) {
                unsigned chosen_index = condition.value != 0 ? true_index : false_index;
                clex__Value chosen = clex__evaluate(tokens, token_buffers, nodes, chosen_index, error_token_index, ok);
                result = (unsigned long long)chosen.value;
                is_known = chosen.is_known;
            } else {
                clex__Value if_true = clex__evaluate_speculatively(tokens, token_buffers, nodes, true_index);
                clex__Value if_false = clex__evaluate_speculatively(tokens, token_buffers, nodes, false_index);
                result = (unsigned long long)if_true.value;
                is_known = if_true.is_known && if_false.is_known && if_true.value == if_false.value;
            }
        } break;
        default: node_ok = 0; break;
    }

    if (*ok && !node_ok) {
        *ok = 0;
        *error_token_index = node.token_index;
    }

    if (!is_known) result = 0;
    clex__Value value = { .value = (long long)result, .is_known = is_known };
    return value;
}

CLEX_FUNCTION clex_Evaluation clex_evaluate_preprocessor_expression(const clex_Token *tokens, const char **token_buffers, const clex_Node *nodes, unsigned root, _Bool *ok) {
    _Bool evaluate_ok = 1;
    unsigned error_token_index = 0;
    clex__Value result = clex__evaluate(tokens, token_buffers, nodes, root, &error_token_index, &evaluate_ok);
    *ok = evaluate_ok;
    clex_Evaluation evaluation = { .value = result.value, .is_known = result.is_known, .error_token_index = error_token_index };
    return evaluation;
}

CLEX_FUNCTION int clex_get_current_location(const clex_Lexer *l, int *column, const char **path, const char **path_end) {
    int file_depth = l->depth;
    while (file_depth > 0 && l->stack[file_depth].macro_name.start != 0) file_depth -= 1;
    clex_Cursor cursor = l->stack[file_depth];
    *path = cursor.path;
    *path_end = cursor.path_end;

    int line = 1;
    *column = 1;

    for (const char *c = cursor.start; c < cursor.c; c += 1) {
        if (*c == '\n') {
            line += 1;
            *column = 1;
        } else *column += 1;
    }

    return line;
}

// TODO(felix): `#include` with a macro operand. Is this ever used?
CLEX_FUNCTION clex_Include clex_include_operand(clex_String operand, _Bool *ok) {
    clex_Include include = {0};
    _Bool has_opening = operand.start < operand.end && (*operand.start == '"' || *operand.start == '<');

    const char *closing = operand.start + 1;
    char closing_character = 0;
    if (has_opening) {
        include.is_system = *operand.start == '<';
        closing_character = include.is_system ? '>' : '"';
        while (closing < operand.end && *closing != closing_character) closing += 1;
    }

    _Bool path_is_valid = has_opening && closing < operand.end && closing > operand.start + 1;
    if (path_is_valid) include.path = (clex_String){ .start = operand.start + 1, .end = closing };

    *ok = path_is_valid;
    return include;
}

CLEX_FUNCTION clex_Lexer clex_init(const char *path, const char *path_end, const char *start, const char *end, clex_Flags flags) {
    clex_Lexer lexer = {
        .stack[0] = {
            .path = path,
            .path_end = path_end,
            .start = start,
            .end = end,
            .c = start,
        },
        .flags = flags,
    };
    return lexer;
}

static _Bool clex__is_at_end(const clex_Cursor *c) { return c->c >= c->end || *c->c == 0; }

static void clex__skip_identifier(clex_Cursor *c) {
    // identifier:
    //      identifier-start
    //      identifier identifier-continue
    // identifier-start:
    //      nondigit
    //      XID_Start character
    // identifier-continue:
    //      digit
    //      nondigit
    //      XID_Continue character
    // XID_Start, XID_continue:
    //      implementation-defined, something to do with unicode? ignore for now

    if (!clex__is_nondigit(*c->c) && *c->c != '$') return;
    c->c += 1;
    while (clex__is_nondigit(*c->c) || clex__is_digit(*c->c) || *c->c == '$') c->c += 1;
}

static _Bool clex__skip_escape_sequence(clex_Cursor *c) {
    _Bool ok = 0;
    CLEX_ASSERT(*c->c == '\\');

    switch (*(++c->c)) {
        case '"': case '\'': case '?': case '\\': case 'a': case 'b': case 'f': case 'n': case 'r': case 't': case 'v': {
            ok = 1;
            c->c += 1;
        } break;
        case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': {
            ok = 1;
            enum { OCTAL_DIGIT_COUNT_MAX = 3 };
            for (int i = 0; i < OCTAL_DIGIT_COUNT_MAX && '0' <= *c->c && *c->c <= '7'; i += 1) c->c += 1;
        } break;
        case 'x': {
            c->c += 1;
            const char *digits = c->c;
            for (_Bool is_hex_digit = 1; is_hex_digit; c->c += is_hex_digit) {
                char lowercase = *c->c | 0x20;
                is_hex_digit = clex__is_digit(*c->c) || ('a' <= lowercase && lowercase <= 'f');
            }
            ok = c->c > digits;
        } break;
        default: break;
    }

    return ok;
}

enum {
    clex__Character_BLANK = 1 << 0,
    clex__Character_IDENTIFIER_START = 1 << 1,
    clex__Character_DIGIT = 1 << 2,
    clex__Character_LONE_PUNCTUATOR = 1 << 3,
    clex__Character_OPERATOR = 1 << 4,
    clex__Character_OPERATOR_CAN_DOUBLE = 1 << 5,
    clex__Character_OPERATOR_CAN_ASSIGN = 1 << 6,
};
#define CLEX__LETTER clex__Character_IDENTIFIER_START
static const unsigned char clex__character_flags[256] = {
    [' '] = clex__Character_BLANK,
    ['\t'] = clex__Character_BLANK,
    ['\r'] = clex__Character_BLANK,
    ['\n'] = clex__Character_BLANK,

    ['a'] = CLEX__LETTER, ['b'] = CLEX__LETTER, ['c'] = CLEX__LETTER, ['d'] = CLEX__LETTER, ['e'] = CLEX__LETTER, ['f'] = CLEX__LETTER, ['g'] = CLEX__LETTER,
    ['h'] = CLEX__LETTER, ['i'] = CLEX__LETTER, ['j'] = CLEX__LETTER, ['k'] = CLEX__LETTER, ['l'] = CLEX__LETTER, ['m'] = CLEX__LETTER, ['n'] = CLEX__LETTER,
    ['o'] = CLEX__LETTER, ['p'] = CLEX__LETTER, ['q'] = CLEX__LETTER, ['r'] = CLEX__LETTER, ['s'] = CLEX__LETTER, ['t'] = CLEX__LETTER, ['u'] = CLEX__LETTER,
    ['v'] = CLEX__LETTER, ['w'] = CLEX__LETTER, ['x'] = CLEX__LETTER, ['y'] = CLEX__LETTER, ['z'] = CLEX__LETTER,

    ['A'] = CLEX__LETTER, ['B'] = CLEX__LETTER, ['C'] = CLEX__LETTER, ['D'] = CLEX__LETTER, ['E'] = CLEX__LETTER, ['F'] = CLEX__LETTER, ['G'] = CLEX__LETTER,
    ['H'] = CLEX__LETTER, ['I'] = CLEX__LETTER, ['J'] = CLEX__LETTER, ['K'] = CLEX__LETTER, ['L'] = CLEX__LETTER, ['M'] = CLEX__LETTER, ['N'] = CLEX__LETTER,
    ['O'] = CLEX__LETTER, ['P'] = CLEX__LETTER, ['Q'] = CLEX__LETTER, ['R'] = CLEX__LETTER, ['S'] = CLEX__LETTER, ['T'] = CLEX__LETTER, ['U'] = CLEX__LETTER,
    ['V'] = CLEX__LETTER, ['W'] = CLEX__LETTER, ['X'] = CLEX__LETTER, ['Y'] = CLEX__LETTER, ['Z'] = CLEX__LETTER,

    ['_'] = CLEX__LETTER, ['$'] = CLEX__LETTER,

    ['0'] = clex__Character_DIGIT, ['1'] = clex__Character_DIGIT, ['2'] = clex__Character_DIGIT, ['3'] = clex__Character_DIGIT, ['4'] = clex__Character_DIGIT,
    ['5'] = clex__Character_DIGIT, ['6'] = clex__Character_DIGIT, ['7'] = clex__Character_DIGIT, ['8'] = clex__Character_DIGIT, ['9'] = clex__Character_DIGIT,

    ['('] = clex__Character_LONE_PUNCTUATOR,
    [')'] = clex__Character_LONE_PUNCTUATOR,
    ['['] = clex__Character_LONE_PUNCTUATOR,
    [']'] = clex__Character_LONE_PUNCTUATOR,
    ['{'] = clex__Character_LONE_PUNCTUATOR,
    ['}'] = clex__Character_LONE_PUNCTUATOR,
    [','] = clex__Character_LONE_PUNCTUATOR,
    [':'] = clex__Character_LONE_PUNCTUATOR,
    [';'] = clex__Character_LONE_PUNCTUATOR,
    ['?'] = clex__Character_LONE_PUNCTUATOR,

    ['~'] = clex__Character_OPERATOR,
    ['='] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_DOUBLE,
    ['!'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_ASSIGN,
    ['%'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_ASSIGN,
    ['*'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_ASSIGN,
    ['/'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_ASSIGN,
    ['^'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_ASSIGN,
    ['&'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_DOUBLE | clex__Character_OPERATOR_CAN_ASSIGN,
    ['|'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_DOUBLE | clex__Character_OPERATOR_CAN_ASSIGN,
    ['+'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_DOUBLE | clex__Character_OPERATOR_CAN_ASSIGN,
    ['-'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_DOUBLE | clex__Character_OPERATOR_CAN_ASSIGN,
    ['<'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_DOUBLE | clex__Character_OPERATOR_CAN_ASSIGN,
    ['>'] = clex__Character_OPERATOR | clex__Character_OPERATOR_CAN_DOUBLE | clex__Character_OPERATOR_CAN_ASSIGN,
};
#undef CLEX__LETTER

CLEX_FUNCTION _Bool clex_lex(clex_Lexer *l) {
    enum { IDENTIFIER = clex__Character_IDENTIFIER_START | clex__Character_DIGIT };

    clex_Token_Kind kind = clex_Token_ERROR;
    clex_Token_Kind prefix = 0;
    const char *start = 0;
    const char *stop = 0;

    clex_Cursor *c = &l->stack[l->depth];
    const char *at = c->c;

    next_token:;

    while (at < c->end && ((clex__character_flags[(unsigned char)*at] & clex__Character_BLANK) || (*at == '\\' && at[1] != '\\'))) at += 1;

    if (at >= c->end || *at == 0) {
        c->c = at;
        if (l->depth > 0) {
            l->depth -= 1;
            c = &l->stack[l->depth];
            at = c->c;
            goto next_token;
        }
        kind = clex_Token_END_OK;
        start = at;
        stop = at;
        goto token_found;
    }

    start = at;
    unsigned char character_flags = clex__character_flags[(unsigned char)*at];

    // primary-expression:
    //      identifier
    //      constant
    //      string-literal
    //      ( expression )
    //      generic-selection
    // constant:
    //      integer-constant
    //      floating-constant
    //      enumeration-constant
    //      character-constant
    //      predefined-constant
    // string-literal:
    //      encoding-prefix[opt] " s-char-sequence[opt] "
    // expression:
    //      assignment-expression
    //      expression , assignment-expression
    // generic-selection:
    //      _Generic ( assignment-expression , generic-assoc-list )
    // assignment-expression:
    //      conditional-expression
    //      unary-expression assignment-operator assignment-expression
    // unary-expression:
    //      postfix-expression
    //      ++ unary-expression
    //      -- unary-expression
    //      unary-operator cast-expression
    //      sizeof unary-expression
    //      sizeof ( type-name )
    //      alignof ( type-name )
    // postfix-expression:
    //      primary-expression
    //      postfix-expression [ expression ]
    //      postfix-expression ( argument-expression-list[opt] )
    //      postfix-expression . identifier
    //      postfix-expression -> identifier
    //      postfix-expression ++
    //      postfix-expression --
    //      compound-literal
    // unary-operator: one of
    //      & * + - ~ !
    // assignment-operator: one of
    //      = *= /= %= += -= <<= >>= &= ^= |=

    if (character_flags & clex__Character_IDENTIFIER_START) {
        at += 1;
        while (clex__character_flags[(unsigned char)*at] & IDENTIFIER) at += 1;

        _Bool is_before_quote = *at == '"' || *at == '\'';
        if (is_before_quote) {
            _Bool is_one_character = at - start == 1;
            _Bool utf8_prefix = at - start == 2 && start[0] == 'u' && start[1] == '8';
            _Bool utf16_prefix = is_one_character && *start == 'u';
            _Bool utf32_prefix = is_one_character && *start == 'U';
            _Bool wide_prefix = is_one_character && *start == 'L';
            prefix |= utf8_prefix  * clex_Token_PREFIX_UTF8;
            prefix |= utf16_prefix * clex_Token_PREFIX_UTF16;
            prefix |= utf32_prefix * clex_Token_PREFIX_UTF32;
            prefix |= wide_prefix  * clex_Token_PREFIX_WIDE;
        }

        if (prefix == 0) {
            c->c = at;
            kind = clex_Token_IDENTIFIER;
            stop = at;
            goto token_found;
        }
    }

    if (character_flags & clex__Character_LONE_PUNCTUATOR) {
        c->c = at + 1;
        kind = (clex_Token_Kind)*at;
        stop = at + 1;
        goto token_found;
    }

    if (*at == '/' && at[1] == '/') {
        const char *comment = at + 2;
        c->c = comment;
        clex__skip_to_newline(c);
        at = c->c;

        if (!(l->flags & clex_Flag_PARSE_COMMENTS)) goto next_token;
        kind = clex_Token_COMMENT;
        start = comment;
        stop = at;
        goto token_found;
    }

    if (*at == '/' && at[1] == '*') {
        const char *comment = at + 2;
        at = comment;
        while (*at != 0 && !(*at == '*' && at[1] == '/')) at += 1;
        if (*at == 0) {
            c->c = comment;
            l->error_message = "block comment has no closing `*/`";
            goto error;
        }

        const char *comment_end = at;
        at += 2;
        c->c = at;

        if (!(l->flags & clex_Flag_PARSE_COMMENTS)) goto next_token;
        kind = clex_Token_COMMENT;
        start = comment;
        stop = comment_end;
        goto token_found;
    }

    if (character_flags & clex__Character_OPERATOR) {
        char operator = *at;
        _Bool is_arrow = operator == '-' && at[1] == '>';
        _Bool is_shift = operator == '<' || operator == '>';
        _Bool doubled = at[1] == operator && (character_flags & clex__Character_OPERATOR_CAN_DOUBLE);
        _Bool can_assign = (character_flags & clex__Character_OPERATOR_CAN_ASSIGN) && (!doubled || is_shift);
        at += 1 + (doubled || is_arrow);
        _Bool assignment = can_assign && !is_arrow && *at == '=';
        at += assignment;

        c->c = at;
        kind = (clex_Token_Kind)(operator + doubled * clex_Token__DOUBLED + assignment * clex_Token__THEN_EQUALS);
        if (is_arrow) kind = clex_Token_ARROW;
        stop = at;
        goto token_found;
    }

    if (character_flags & clex__Character_DIGIT) {
        _Bool is_zero = *at == '0';
        const char *digit = at + 1;
        while (!is_zero && (clex__character_flags[(unsigned char)*digit] & clex__Character_DIGIT)) digit += 1;

        _Bool is_plain_integer = !(clex__character_flags[(unsigned char)*digit] & IDENTIFIER) && *digit != '.';
        if (is_plain_integer) {
            c->c = digit;
            kind = clex_Token_INTEGER | (is_zero ? clex_Token_BASE_8 : clex_Token_BASE_10);
            stop = digit;
            goto token_found;
        }
    }

    c->c = at;
    switch (*at) {
        case '#': {
            // If we find non-whitespace between this and the last newline, this is a punctuator, not a preprocessor directive.
            _Bool is_directive = c->macro_name.start == 0;
            for (const char *back = &c->c[-1]; is_directive && back >= c->start && *back != '\n'; back -= 1) {
                is_directive = *back == ' ' || *back == '\t';
            }

            if (!is_directive) {
                kind = (clex_Token_Kind)(*c->c);
                start = c->c;
                stop = ++c->c;
                goto token_found;
            }

            c->c += 1;
            clex__skip_horizontal_whitespace(c);

            const char *directive = c->c;
            clex__skip_identifier(c);
            const char *directive_end = c->c;
            if (directive_end == directive) {
                l->error_message = "expected a directive name after `#`";
                goto error;
            }

            start = directive;
            stop = directive_end;
            _Bool is_missing_name = 0;
            if (clex__string_equals(directive, directive_end, "define")) {
                kind = clex_Token_DEFINE;

                clex_Cursor name = *c;
                clex__skip_horizontal_whitespace(&name);
                start = name.c;
                clex__skip_identifier(&name);
                stop = name.c;
                is_missing_name = start == stop;
            } else if (clex__string_equals(directive, directive_end, "elif")) {
                kind = clex_Token_ELIF;
            } else if (clex__string_equals(directive, directive_end, "else")) {
                kind = clex_Token_ELSE;
            } else if (clex__string_equals(directive, directive_end, "endif")) {
                kind = clex_Token_ENDIF;
            } else if (clex__string_equals(directive, directive_end, "error")) {
                kind = clex_Token_ERROR_DIRECTIVE;
            } else if (clex__string_equals(directive, directive_end, "if")) {
                kind = clex_Token_IF;

            } else if (clex__string_equals(directive, directive_end, "ifdef")) {
                kind = clex_Token_IFDEF;
            } else if (clex__string_equals(directive, directive_end, "ifndef")) {
                kind = clex_Token_IFNDEF;
            } else if (clex__string_equals(directive, directive_end, "include")) {
                kind = clex_Token_INCLUDE;
            } else if (clex__string_equals(directive, directive_end, "pragma")) {
                kind = clex_Token_PRAGMA;
            } else if (clex__string_equals(directive, directive_end, "undef")) {
                kind = clex_Token_UNDEF;
            }

            clex__skip_to_newline(c);
            if (kind == clex_Token_ERROR) {
                l->error_message = "unknown preprocessor directive";
                goto error;
            }
            if (is_missing_name) {
                l->error_message = "expected a macro name after `#define`";
                goto error;
            }
            goto token_found;
        } break;
        case '.': {
            _Bool starts_fraction = clex__is_digit(c->c[1]);
            if (starts_fraction) break;

            _Bool is_ellipsis = c->c[1] == '.' && c->c[2] == '.';
            const char *dot = c->c;
            c->c += 1 + 2 * is_ellipsis;

            kind = is_ellipsis ? clex_Token_ELLIPSIS : clex_Token_DOT;
            start = dot;
            stop = c->c;
            goto token_found;
        } break;
        case '\'': {
            if (c->c[1] == 0 || c->c[2] == 0) {
                l->error_message = "character constant has no closing quote";
                goto error;
            }

            c->c += 1;
            const char *character = c->c;

            const char *character_end = c->c + 1;
            if (*c->c == '\\') {
                if (!clex__skip_escape_sequence(c)) {
                    l->error_message = "invalid escape sequence in character constant";
                    goto error;
                }
                character_end = c->c;
            }

            if (*character_end != '\'') {
                l->error_message = "character constant has no closing quote after one character";
                goto error;
            }
            c->c = character_end + 1;

            kind = clex_Token_CHARACTER | prefix;
            start = character;
            stop = character_end;
            goto token_found;
        } break;
        case '"': {
            c->c += 1;
            if (*c->c == 0) {
                l->error_message = "string has no closing quote";
                goto error;
            }

            const char *string = c->c;

            while (*c->c != 0) {
                if (*c->c == '\\') {
                    if (!clex__skip_escape_sequence(c)) {
                        l->error_message = "invalid escape sequence in string";
                        goto error;
                    }
                    continue;
                }
                if (*c->c == '"') break;
                if (clex__is_newline(c->c)) {
                    l->error_message = "string has no closing quote before the end of the line";
                    goto error;
                }

                c->c += 1;
            }
            if (*c->c == 0) {
                l->error_message = "string has no closing quote";
                goto error;
            }

            const char *string_end = c->c++;
            kind = clex_Token_STRING | prefix;
            start = string;
            stop = string_end;
            goto token_found;
        } break;
        default: break;
    }

    // constant:
    //      integer-constant: before integer-suffix[opt]
    //          decimal-constant:
    //              nonzero-digit
    //              decimal-constant ,[opt] digit
    //          octal-constant:
    //              0
    //              octal-constant ,[opt] octal-digit
    //          hexadecimal-constant:
    //              hexadecimal-prefix hexadecimal-digit-sequence
    //          binary-constant
    //              binary-prefix binary-digit
    //              binary-constant ,[opt] binary-digit
    //      floating-constant:
    //          decimal-floating-constant: before floating-suffix[opt]
    //              fractional-constant exponent-part[opt]
    //              digit-sequence exponent-part
    //          hexadecimal-floating-constant: before floating-suffix[opt]
    //              hexadecimal-prefix hexadecimal-fractional-constant binary-exponent-part
    //              hexadecimal-prefix hexadecimal-digit-sequence binary-exponent-part
    //      enumeration-constant = identifier
    //      character-constant:
    //          encoding-prefix[opt] ' c-char-sequence '

    _Bool starts_number = clex__is_digit(*c->c) || (*c->c == '.' && clex__is_digit(c->c[1]));
    if (starts_number) {
        const char *number = c->c;

        unsigned base = 10;
        kind = clex_Token_INTEGER | clex_Token_BASE_10;
        if (*c->c == '0') switch (c->c[1] | 0x20) {
            case 'b': base = 2;  kind = clex_Token_INTEGER | clex_Token_BASE_2;  c->c += 2; break;
            case 'x': base = 16; kind = clex_Token_INTEGER | clex_Token_BASE_16; c->c += 2; break;
            case '.': break; // decimal fraction, as in 0.5
            default:  base = 8;  kind = clex_Token_INTEGER | clex_Token_BASE_8;  c->c += 1; break;
        }

        const char *digits = c->c;
        for (unsigned value = 0; value < base; c->c += value < base) {
            unsigned decimal_value = (unsigned)(*c->c - '0');
            unsigned letter_value = (unsigned)((*c->c | 0x20) - 'a');
            _Bool is_decimal_digit = decimal_value < 10;
            _Bool is_hex_letter = letter_value < 6;

            value = is_decimal_digit * decimal_value;
            value += is_hex_letter * (letter_value + 10);
            value += !(is_decimal_digit || is_hex_letter) * base;
        }

        // NOTE(felix): 0 is a complete octal constant, and a decimal like .5 can have no digits before the decimal point.
        _Bool is_prefix_without_digits = c->c == digits && (base == 2 || base == 16);
        _Bool is_digit_invalid_for_base = clex__is_digit(*c->c);
        if (is_prefix_without_digits || is_digit_invalid_for_base) {
            l->error_message = is_prefix_without_digits ? "expected digits after the number prefix" : "digit is not valid in the base of this number";
            goto error;
        }

        _Bool has_fraction = base == 10 && *c->c == '.';
        if (has_fraction) {
            c->c += 1;
            while (clex__is_digit(*c->c)) c->c += 1;
        }

        _Bool has_exponent = base == 10 && (*c->c | 0x20) == 'e';
        if (has_exponent) {
            const char *exponent_digits = c->c + 1;
            exponent_digits += *exponent_digits == '+' || *exponent_digits == '-';
            if (!clex__is_digit(*exponent_digits)) {
                l->error_message = "expected digits in the exponent";
                goto error;
            }

            c->c = exponent_digits;
            while (clex__is_digit(*c->c)) c->c += 1;
        }

        _Bool floating = has_fraction || has_exponent;
        const char *number_end = c->c;

        if (floating) kind = clex_Token_FLOAT;
        _Bool suffix_ok = 1;
        for (_Bool has_suffix = 1; has_suffix;) {
            char lowercase = *c->c | 0x20;
            char b_in_same_case = 'B' | (*c->c & 0x20);
            _Bool is_float = lowercase == 'f';
            _Bool is_unsigned = lowercase == 'u';
            _Bool is_long_long = lowercase == 'l' && c->c[1] == *c->c;
            _Bool is_long = lowercase == 'l' && !is_long_long;
            _Bool is_bit_precise = lowercase == 'w' && c->c[1] == b_in_same_case;

            has_suffix = is_float || is_unsigned || is_long || is_long_long || is_bit_precise;
            c->c += has_suffix + (is_long_long || is_bit_precise);

            if (has_suffix && floating) {
                suffix_ok = suffix_ok && kind == clex_Token_FLOAT && (is_float || is_long);
                kind = is_float ? clex_Token_FLOAT_SUFFIX_FLOAT : clex_Token_FLOAT_SUFFIX_LONG;
            } else if (has_suffix) {
                _Bool has_size_already = !!(kind & clex_Token_SUFFIX_SIZE_MASK);
                _Bool is_repeated = is_unsigned ? !!(kind & clex_Token_SUFFIX_UNSIGNED) : has_size_already;
                suffix_ok = suffix_ok && !is_float && !is_repeated;

                if (is_unsigned) kind |= clex_Token_SUFFIX_UNSIGNED;
                if (is_long) kind |= clex_Token_SUFFIX_LONG;
                if (is_long_long) kind |= clex_Token_SUFFIX_LONG_LONG;
                if (is_bit_precise) kind |= clex_Token_SUFFIX_BIT_PRECISE_INT;
            }
        }
        if (!suffix_ok) {
            l->error_message = "number has an invalid suffix";
            goto error;
        }

        start = number;
        stop = number_end;
        goto token_found;
    }

    l->error_message = "unexpected character";

    error:
    l->token = (clex_Token){0};
    l->token_end_index = 0;
    return 0;

    token_found:;
    unsigned long long start_index = (unsigned long long)(start - c->start);
    if (start_index > CLEX_TOKEN_START_INDEX_MAX) {
        l->error_message = "file is 16 MB or larger";
        goto error;
    }

    l->token.bits = (unsigned)start_index << CLEX_TOKEN_KIND_BITS | kind;
    l->token_end_index = (unsigned)(stop - c->start);
    return kind != clex_Token_END_OK;
}

static clex_Token_Kind clex__parse_peek(const clex_Parser *p) {
    clex_Token_Kind kind = clex_Token_END_OK;
    if (p->token_index < p->token_count) kind = clex_token_kind(p->tokens[p->token_index]);
    return kind;
}

static void clex__parse_push_node(clex_Parser *p, clex_Node_Kind kind, unsigned token_index, unsigned subtree_start, _Bool *ok) {
    *ok = *ok && p->node_count < p->node_capacity;
    if (*ok) {
        p->nodes[p->node_count] = (clex_Node){ .kind = kind, .token_index = token_index, .subtree_size = p->node_count + 1 - subtree_start };
        p->node_count += 1;
    }
}

static void clex__parse_expect(clex_Parser *p, clex_Token_Kind kind, _Bool *ok) {
    *ok = *ok && clex__parse_peek(p) == kind;
    p->token_index += *ok;
}

// TODO(felix): Postfix operators (calls, subscripts, member access, `++`, `--`), casts, `sizeof`, `alignof`, compound literals and `_Generic`, for parsing C.
static void clex__parse_expression(clex_Parser *p, unsigned min_binding_power, _Bool *ok) {
    enum {
        Binding_Power_COMMA          =  1,
        Binding_Power_ASSIGNMENT     =  2,
        Binding_Power_TERNARY        =  3,
        Binding_Power_LOGICAL_OR     =  4,
        Binding_Power_LOGICAL_AND    =  5,
        Binding_Power_BIT_OR         =  6,
        Binding_Power_BIT_XOR        =  7,
        Binding_Power_BIT_AND        =  8,
        Binding_Power_EQUALITY       =  9,
        Binding_Power_RELATIONAL     = 10,
        Binding_Power_SHIFT          = 11,
        Binding_Power_ADDITIVE       = 12,
        Binding_Power_MULTIPLICATIVE = 13,
        Binding_Power_PREFIX         = 14,
    };

    unsigned subtree_start = p->node_count;
    p->depth += 1;
    *ok = *ok && p->depth <= CLEX_PARSE_DEPTH_MAX;

    unsigned operator_index = p->token_index;
    clex_Token_Kind first_kind = clex__parse_peek(p);
    _Bool is_literal = first_kind >= clex_Token_STRING || first_kind == clex_Token_UNKNOWN_VALUE;
    if (*ok && is_literal) {
        p->token_index += 1;
        clex__parse_push_node(p, clex_Node_LITERAL, operator_index, subtree_start, ok);
    } else if (*ok) switch (first_kind) {
        case clex_Token_IDENTIFIER: {
            p->token_index += 1;
            clex__parse_push_node(p, clex_Node_NAME, operator_index, subtree_start, ok);
        } break;
        case clex_Token_OPEN_PAREN: {
            p->token_index += 1;
            clex__parse_expression(p, 0, ok);
            clex__parse_expect(p, clex_Token_CLOSE_PAREN, ok);
        } break;
        case clex_Token_PLUS: case clex_Token_MINUS: case clex_Token_NOT: case clex_Token_BIT_NOT:
        case clex_Token_ASTERISK: case clex_Token_AMPERSAND: case clex_Token_PLUS_PLUS: case clex_Token_MINUS_MINUS: {
            p->token_index += 1;
            clex__parse_expression(p, Binding_Power_PREFIX, ok);
            clex__parse_push_node(p, clex_Node_PREFIX, operator_index, subtree_start, ok);
        } break;
        default: *ok = 0; break;
    }

    for (_Bool continuing = *ok; continuing;) {
        clex_Token_Kind kind = clex__parse_peek(p);

        unsigned char left_power = 0;
        _Bool is_right_associative = 0;
        switch (kind) {
            case clex_Token_COMMA: left_power = Binding_Power_COMMA; break;
            case clex_Token_EQUALS: case clex_Token_MODULO_ASSIGN: case clex_Token_BIT_AND_ASSIGN: case clex_Token_MULTIPLY_ASSIGN:
            case clex_Token_PLUS_ASSIGN: case clex_Token_MINUS_ASSIGN: case clex_Token_DIVIDE_ASSIGN: case clex_Token_XOR_ASSIGN:
            case clex_Token_BIT_OR_ASSIGN: case clex_Token_LEFT_SHIFT_ASSIGN: case clex_Token_RIGHT_SHIFT_ASSIGN: {
                left_power = Binding_Power_ASSIGNMENT;
                is_right_associative = 1;
            } break;
            case clex_Token_QUESTION: {
                left_power = Binding_Power_TERNARY;
                is_right_associative = 1;
            } break;
            case clex_Token_OR: left_power = Binding_Power_LOGICAL_OR; break;
            case clex_Token_AND: left_power = Binding_Power_LOGICAL_AND; break;
            case clex_Token_PIPE: left_power = Binding_Power_BIT_OR; break;
            case clex_Token_CARET: left_power = Binding_Power_BIT_XOR; break;
            case clex_Token_AMPERSAND: left_power = Binding_Power_BIT_AND; break;
            case clex_Token_EQUALITY_CHECK: case clex_Token_NOT_EQUALS: left_power = Binding_Power_EQUALITY; break;
            case clex_Token_LESS_THAN: case clex_Token_GREATER_THAN: case clex_Token_LESS_THAN_OR_EQUAL: case clex_Token_GREATER_THAN_OR_EQUAL: {
                left_power = Binding_Power_RELATIONAL;
            } break;
            case clex_Token_LEFT_SHIFT: case clex_Token_RIGHT_SHIFT: left_power = Binding_Power_SHIFT; break;
            case clex_Token_PLUS: case clex_Token_MINUS: left_power = Binding_Power_ADDITIVE; break;
            case clex_Token_ASTERISK: case clex_Token_DIVIDE: case clex_Token_MODULO: left_power = Binding_Power_MULTIPLICATIVE; break;
            default: break;
        }

        continuing = left_power != 0 && left_power >= min_binding_power;
        if (continuing) {
            operator_index = p->token_index;
            p->token_index += 1;

            clex_Node_Kind node_kind = clex_Node_INFIX;
            if (kind == clex_Token_QUESTION) {
                node_kind = clex_Node_TERNARY;
                clex__parse_expression(p, 0, ok);
                clex__parse_expect(p, clex_Token_COLON, ok);
            }

            unsigned char right_power = (unsigned char)(left_power + !is_right_associative);
            clex__parse_expression(p, right_power, ok);
            clex__parse_push_node(p, node_kind, operator_index, subtree_start, ok);
            continuing = *ok;
        }
    }

    p->depth -= 1;
}

CLEX_FUNCTION unsigned clex_parse_expression(clex_Parser *p, _Bool *ok) {
    _Bool parse_ok = 1;
    clex__parse_expression(p, 0, &parse_ok);
    unsigned root = parse_ok ? p->node_count - 1 : 0;
    *ok = parse_ok;
    return root;
}

// TODO(felix): Function-like macros:
//  - read the arguments from the input and push each argument's range when the body names its parameter;
//  - `#` and `##`;
//  - full expansion of arguments before substitution.
// TODO(felix): A name that is not expanded because its macro is already being expanded must stay unexpandable afterwards (C11 6.10.3.4p2).
CLEX_FUNCTION _Bool clex_push_expansion(clex_Lexer *l, clex_String name, clex_String definition, _Bool *ok) {
    _Bool is_already_expanding = 0;
    for (int i = 0; i <= l->depth && !is_already_expanding; i += 1) {
        clex_String expanding = l->stack[i].macro_name;
        is_already_expanding = expanding.start != 0 && expanding.end - expanding.start == name.end - name.start;
        for (const char *x = expanding.start, *y = name.start; is_already_expanding && x < expanding.end; x += 1, y += 1) is_already_expanding = *x == *y;
    }

    _Bool has_space = l->depth + 1 < CLEX_EXPANSION_STACK_DEPTH;
    _Bool expanded = !is_already_expanding && has_space;
    if (expanded) {
        clex_Cursor *file = &l->stack[l->depth];
        l->depth += 1;
        l->stack[l->depth] = (clex_Cursor){
            .path = file->path,
            .path_end = file->path_end,
            .start = definition.start,
            .end = definition.end,
            .c = definition.start,
            .macro_name = name,
        };
    }

    *ok = has_space || is_already_expanding;
    return expanded;
}

CLEX_FUNCTION _Bool clex_push_file(clex_Lexer *l, const char *path, const char *path_end, const char *start, const char *end) {
    _Bool had_enough_space = 0;

    if (l->depth + 1 < CLEX_EXPANSION_STACK_DEPTH) {
        clex_Cursor cursor = {
            .path = path,
            .path_end = path_end,
            .start = start,
            .end = end,
            .c = start,
        };
        l->stack[++l->depth] = cursor;
        had_enough_space = 1;
    }

    return had_enough_space;
}

CLEX_FUNCTION _Bool clex_skip_conditional_group(clex_Lexer *l) {
    clex_Cursor *c = &l->stack[l->depth];
    _Bool is_at_end = clex__is_at_end(c);
    CLEX_ASSERT(is_at_end || *c->end == 0);

    static const _Bool stops_at[256] = { [0] = 1, ['#'] = 1, ['/'] = 1, ['"'] = 1, ['\''] = 1 };

    unsigned nesting = 0;
    _Bool found_group_end = 0;
    const char *at = c->c;
    while (!found_group_end && !is_at_end) {
        while (!stops_at[(unsigned char)*at]) at += 1;

        char ch = *at;
        switch (ch) {
            case '#': {
                const char *back = at;
                while (back > c->start && (back[-1] == ' ' || back[-1] == '\t')) back -= 1;
                _Bool is_directive = back == c->start || back[-1] == '\n';

                clex_Cursor probe = *c;
                probe.c = at + 1;
                if (is_directive) {
                    clex__skip_horizontal_whitespace(&probe);
                    const char *directive = probe.c;
                    clex__skip_identifier(&probe);
                    const char *directive_end = probe.c;

                    _Bool opens_group = clex__string_equals(directive, directive_end, "if");
                    opens_group = opens_group || clex__string_equals(directive, directive_end, "ifdef");
                    opens_group = opens_group || clex__string_equals(directive, directive_end, "ifndef");
                    _Bool closes_group = clex__string_equals(directive, directive_end, "endif");
                    _Bool continues_group = clex__string_equals(directive, directive_end, "elif") || clex__string_equals(directive, directive_end, "else");

                    found_group_end = nesting == 0 && (closes_group || continues_group);
                    nesting += opens_group;
                    nesting -= closes_group && !found_group_end;
                }
                if (!found_group_end) at = probe.c;
            } break;
            case '/': {
                if (at[1] == '/') {
                    c->c = at;
                    clex__skip_to_newline(c);
                    at = c->c;
                } else if (at[1] == '*') {
                    at += 2;
                    while (*at != 0 && !(*at == '*' && at[1] == '/')) at += 1;
                    if (*at != 0) at += 2;
                } else at += 1;
            } break;
            case '"': case '\'': {
                at += 1;
                while (*at != 0 && *at != ch && *at != '\n') {
                    unsigned continuation_size = clex__line_continuation_size(at);
                    _Bool is_escape = *at == '\\' && at[1] != 0;
                    at += continuation_size > 0 ? continuation_size : 1u + is_escape;
                }
                at += *at == ch;
            } break;
            default: is_at_end = 1; break;
        }
    }

    c->c = at;
    return found_group_end;
}

CLEX_FUNCTION clex_String clex_token_string(const char *buffer, clex_Token token) {
    clex_Token_Kind kind = clex_token_kind(token);
    const char *start = buffer + clex_token_start_index(token);
    clex_String string = { .start = start, .end = start };

    _Bool is_empty = kind == clex_Token_ERROR || kind == clex_Token_END_OK;
    _Bool is_name = kind == clex_Token_IDENTIFIER || kind == clex_Token_DEFINE;
    _Bool is_string = kind >= clex_Token_STRING && kind <= (clex_Token_STRING | clex_Token_PREFIX_WIDE);
    _Bool is_character = kind >= clex_Token_CHARACTER && kind <= (clex_Token_CHARACTER | clex_Token_PREFIX_WIDE);

    if (is_name) {
        enum { IDENTIFIER = clex__Character_IDENTIFIER_START | clex__Character_DIGIT };
        while (clex__character_flags[(unsigned char)*string.end] & IDENTIFIER) string.end += 1;
    } else if (kind == '#') {
        string.end += 1;
    } else if (!is_empty) {
        const char *opening = start;
        if (is_string || is_character) opening -= 1;
        if (kind == clex_Token_COMMENT) opening -= 2;

        const char *end_unknown = (const char *)-1;
        clex_Lexer lexer;
        lexer.stack[0] = (clex_Cursor){ .start = opening, .end = end_unknown, .c = opening };
        lexer.depth = 0;
        lexer.flags = clex_Flag_PARSE_COMMENTS;
        lexer.error_message = 0;
        clex_lex(&lexer);
        string = clex_token_string_current(&lexer);
    }

    return string;
}

CLEX_FUNCTION clex_String clex_token_string_current(const clex_Lexer *l) {
    const char *buffer = l->stack[l->depth].start;
    clex_String string = { .start = buffer + clex_token_start_index(l->token), .end = buffer + l->token_end_index };
    return string;
}

#endif // CLEX_IMPLEMENTATION
