// https://github.com/felix-u 2026-12-30
// Public domain. NO WARRANTY - use at your own risk

#if !defined(CPARSE_H)
#define CPARSE_H


typedef struct { const char *start, *end; } cparse_String;

typedef struct {
    cparse_String path;
    _Bool is_system;
} cparse_Include;

typedef unsigned char cparse_Token_Kind;
enum {
    cparse_Token_ERROR = 0,

    // Preprocessor
    cparse_Token_DEFINE,
    cparse_Token_ELIF,
    cparse_Token_ELSE,
    cparse_Token_ENDIF,
    cparse_Token_ERROR_DIRECTIVE,
    cparse_Token_IF,
    cparse_Token_IFDEF,
    cparse_Token_IFNDEF,
    cparse_Token_IMPORT,
    cparse_Token_INCLUDE,
    cparse_Token_INCLUDE_NEXT,
    cparse_Token_LINE,
    cparse_Token_PRAGMA,
    cparse_Token_UNDEF,
    cparse_Token_WARNING,
    cparse_Token__DIRECTIVE_LAST = cparse_Token_WARNING,

    cparse_Token_COMMENT,
    cparse_Token_IDENTIFIER,

    cparse_Token_END_OK,

    cparse_Token_NOT                  = '!',
    cparse_Token_HASHTAG              = '#',
    cparse_Token_MODULO               = '%',
    cparse_Token_AMPERSAND            = '&',
    cparse_Token_OPEN_PAREN           = '(',
    cparse_Token_CLOSE_PAREN          = ')',
    cparse_Token_ASTERISK             = '*',
    cparse_Token_PLUS                 = '+',
    cparse_Token_COMMA                = ',',
    cparse_Token_MINUS                = '-',
    cparse_Token_DOT                  = '.',
    cparse_Token_DIVIDE               = '/',
    cparse_Token_COLON                = ':',
    cparse_Token_SEMICOLON            = ';',
    cparse_Token_LESS_THAN            = '<',
    cparse_Token_EQUALS               = '=',
    cparse_Token_GREATER_THAN         = '>',
    cparse_Token_QUESTION             = '?',
    cparse_Token_OPEN_SQUARE_BRACKET  = '[',
    cparse_Token_CLOSE_SQUARE_BRACKET = ']',
    cparse_Token_CARET                = '^',
    cparse_Token_OPEN_CURLY           = '{',
    cparse_Token_PIPE                 = '|',
    cparse_Token_CLOSE_CURLY          = '}',
    cparse_Token_BIT_NOT              = '~',

    cparse_Token__THEN_EQUALS = 35,
    cparse_Token_NOT_EQUALS            = '!' + cparse_Token__THEN_EQUALS,
    cparse_Token_MODULO_ASSIGN         = '%' + cparse_Token__THEN_EQUALS,
    cparse_Token_BIT_AND_ASSIGN        = '&' + cparse_Token__THEN_EQUALS,
    cparse_Token_MULTIPLY_ASSIGN       = '*' + cparse_Token__THEN_EQUALS,
    cparse_Token_PLUS_ASSIGN           = '+' + cparse_Token__THEN_EQUALS,
    cparse_Token_MINUS_ASSIGN          = '-' + cparse_Token__THEN_EQUALS,
    cparse_Token_DIVIDE_ASSIGN         = '/' + cparse_Token__THEN_EQUALS,
    cparse_Token_LESS_THAN_OR_EQUAL    = '<' + cparse_Token__THEN_EQUALS,
    cparse_Token_GREATER_THAN_OR_EQUAL = '>' + cparse_Token__THEN_EQUALS,
    cparse_Token_XOR_ASSIGN            = '^' + cparse_Token__THEN_EQUALS,
    cparse_Token_BIT_OR_ASSIGN         = '|' + cparse_Token__THEN_EQUALS,

    cparse_Token__DOUBLED = 41,
    cparse_Token_AND            = '&' + cparse_Token__DOUBLED,
    cparse_Token_PLUS_PLUS      = '+' + cparse_Token__DOUBLED,
    cparse_Token_MINUS_MINUS    = '-' + cparse_Token__DOUBLED,
    cparse_Token_LEFT_SHIFT     = '<' + cparse_Token__DOUBLED,
    cparse_Token_EQUALITY_CHECK = '=' + cparse_Token__DOUBLED,
    cparse_Token_RIGHT_SHIFT    = '>' + cparse_Token__DOUBLED,
    cparse_Token_OR             = '|' + cparse_Token__DOUBLED,

    cparse_Token_LEFT_SHIFT_ASSIGN  = '<' + cparse_Token__DOUBLED + cparse_Token__THEN_EQUALS,
    cparse_Token_RIGHT_SHIFT_ASSIGN = '>' + cparse_Token__DOUBLED + cparse_Token__THEN_EQUALS,

    cparse_Token__INVALID_DOT_DOT            = '.' + cparse_Token__DOUBLED,
    cparse_Token__INVALID_MINUS_MINUS_EQUALS = '-' + cparse_Token__DOUBLED + cparse_Token__THEN_EQUALS,
    cparse_Token_ELLIPSIS = cparse_Token__INVALID_DOT_DOT,
    cparse_Token_ARROW    = cparse_Token__INVALID_MINUS_MINUS_EQUALS,

    cparse_Token__KEYWORD_FIRST = 139,
    cparse_Token_ALIGNOF = cparse_Token__KEYWORD_FIRST,
    cparse_Token_BREAK,
    cparse_Token_CASE,
    cparse_Token_CONTINUE,
    cparse_Token_DEFAULT,
    cparse_Token_DO,
    cparse_Token_KEYWORD_ELSE,
    cparse_Token_FOR,
    cparse_Token_GENERIC,
    cparse_Token_GOTO,
    cparse_Token_KEYWORD_IF,
    cparse_Token_RETURN,
    cparse_Token_SIZEOF,
    cparse_Token_STATIC_ASSERT,
    cparse_Token_SWITCH,
    cparse_Token_WHILE,
    cparse_Token_ASM,
    cparse_Token_EXTENSION,
    cparse_Token_PRAGMA_OPERATOR,
    cparse_Token__KEYWORD_LAST = cparse_Token_PRAGMA_OPERATOR,

    cparse_Token__DECLARATION_KEYWORD_FIRST = 166,
    cparse_Token_ALIGNAS = cparse_Token__DECLARATION_KEYWORD_FIRST,
    cparse_Token_ATOMIC,
    cparse_Token_AUTO,
    cparse_Token_BOOL,
    cparse_Token_CHAR,
    cparse_Token_COMPLEX,
    cparse_Token_CONST,
    cparse_Token_DOUBLE,
    cparse_Token_ENUM,
    cparse_Token_EXTERN,
    cparse_Token_KEYWORD_FLOAT,
    cparse_Token_IMAGINARY,
    cparse_Token_INLINE,
    cparse_Token_INT,
    cparse_Token_LONG,
    cparse_Token_NORETURN,
    cparse_Token_REGISTER,
    cparse_Token_RESTRICT,
    cparse_Token_SHORT,
    cparse_Token_SIGNED,
    cparse_Token_STATIC,
    cparse_Token_STRUCT,
    cparse_Token_THREAD_LOCAL,
    cparse_Token_TYPEDEF,
    cparse_Token_UNION,
    cparse_Token_UNSIGNED,
    cparse_Token_VOID,
    cparse_Token_VOLATILE,
    cparse_Token_ATTRIBUTE,
    cparse_Token_AUTO_TYPE,
    cparse_Token_BUILTIN_TYPE,
    cparse_Token_CALLING_CONVENTION,
    cparse_Token_DECLSPEC,
    cparse_Token_INT8,
    cparse_Token_INT16,
    cparse_Token_INT32,
    cparse_Token_INT64,
    cparse_Token_INT128,
    cparse_Token_POINTER_QUALIFIER,
    cparse_Token_TYPEOF,
    cparse_Token__DECLARATION_KEYWORD_LAST = cparse_Token_TYPEOF,

    cparse_Token_STRING = 0xd0,
    cparse_Token__STRING_LAST = 0xd4,

    cparse_Token_FLOAT,
    cparse_Token_FLOAT_SUFFIX_FLOAT,
    cparse_Token_FLOAT_SUFFIX_LONG,

    cparse_Token_CHARACTER = 0xd8,
    cparse_Token_CHARACTER_UTF16 = 0xda,
    cparse_Token_CHARACTER_UTF32 = 0xdb,
    cparse_Token_CHARACTER_WIDE = 0xdc,
    cparse_Token__CHARACTER_LAST = cparse_Token_CHARACTER_WIDE,

    cparse_Token_INTEGER = 0xe0,

    cparse_Token__VALUE_COUNT = 256,
};

typedef unsigned char cparse_Token_Flags;
enum {
    cparse_Token_Flag_PREFIX_UTF8  = 1 << 0,
    cparse_Token_Flag_PREFIX_UTF16 = 1 << 1,
    cparse_Token_Flag_PREFIX_UTF32 = cparse_Token_Flag_PREFIX_UTF8 | cparse_Token_Flag_PREFIX_UTF16,
    cparse_Token_Flag_PREFIX_WIDE  = 1 << 2,
    cparse_Token_Flag_PREFIX_MASK  = cparse_Token_Flag_PREFIX_UTF32 | cparse_Token_Flag_PREFIX_WIDE,

    cparse_Token_Flag_BASE_10   = 0,
    cparse_Token_Flag_BASE_2    = 1 << 0,
    cparse_Token_Flag_BASE_8    = 1 << 1,
    cparse_Token_Flag_BASE_16   = cparse_Token_Flag_BASE_2 | cparse_Token_Flag_BASE_8,
    cparse_Token_Flag_BASE_MASK = cparse_Token_Flag_BASE_16,

    cparse_Token_Flag_SUFFIX_UNSIGNED        = 1 << 2,
    cparse_Token_Flag_SUFFIX_LONG            = 1 << 3,
    cparse_Token_Flag_SUFFIX_LONG_LONG       = 1 << 4,
    cparse_Token_Flag_SUFFIX_BIT_PRECISE_INT = cparse_Token_Flag_SUFFIX_LONG | cparse_Token_Flag_SUFFIX_LONG_LONG,
    cparse_Token_Flag_SUFFIX_SIZE_MASK       = cparse_Token_Flag_SUFFIX_BIT_PRECISE_INT,
};

enum {
    CPARSE_TOKEN_KIND_BITS = 8,
    CPARSE_TOKEN_KIND_MASK = (1 << CPARSE_TOKEN_KIND_BITS) - 1,
    CPARSE_TOKEN_BYTE_INDEX_MAX = (1 << (32 - CPARSE_TOKEN_KIND_BITS)) - 1,
};

typedef struct {
    unsigned bits;
} cparse_Token;

#define cparse_token_kind(token) ((cparse_Token_Kind)((token).bits & CPARSE_TOKEN_KIND_MASK))
#define cparse_token_byte_index(token) ((token).bits >> CPARSE_TOKEN_KIND_BITS)

enum {
    CPARSE_TOKEN_SOURCE_PACK_BITS = 3,
    CPARSE_TOKEN_SOURCE_PACK_MASK = (1 << CPARSE_TOKEN_SOURCE_PACK_BITS) - 1,
    CPARSE_TOKEN_SOURCE_BUFFER_INDEX_BITS = 10,
    CPARSE_TOKEN_SOURCE_BUFFER_INDEX_MASK = (1 << CPARSE_TOKEN_SOURCE_BUFFER_INDEX_BITS) - 1,
    CPARSE_TOKEN_SOURCE_IDENTIFIER_INDEX_SHIFT = CPARSE_TOKEN_SOURCE_PACK_BITS + CPARSE_TOKEN_SOURCE_BUFFER_INDEX_BITS,
    CPARSE_TOKEN_SOURCE_IDENTIFIER_INDEX_MAX = (1 << (32 - CPARSE_TOKEN_SOURCE_IDENTIFIER_INDEX_SHIFT)) - 1,
};

typedef struct {
    unsigned bits;
} cparse_Token_Source;

#define cparse_token_source_buffer_index(source) (((source).bits >> CPARSE_TOKEN_SOURCE_PACK_BITS) & CPARSE_TOKEN_SOURCE_BUFFER_INDEX_MASK)
#define cparse_token_source_identifier_index(source) ((source).bits >> CPARSE_TOKEN_SOURCE_IDENTIFIER_INDEX_SHIFT)
#define cparse_token_source_pack_alignment(source) ((1u << ((source).bits & CPARSE_TOKEN_SOURCE_PACK_MASK)) >> 1)

enum {
    cparse__Macro_Token_Flag_NEVER_EXPAND = 1 << 0,
    cparse__Macro_Token_Flag_SPACE_BEFORE = 1 << 1,

    CPARSE__MACRO_TOKEN_FLAG_BITS = 2,
    CPARSE__MACRO_TOKEN_UNUSED_BITS = 6,
    CPARSE__MACRO_TOKEN_BUFFER_INDEX_SHIFT = CPARSE__MACRO_TOKEN_FLAG_BITS + CPARSE__MACRO_TOKEN_UNUSED_BITS,
};

typedef struct {
    cparse_Token token;
    unsigned buffer_index_and_flags;
} cparse__Macro_Token;

enum {
    cparse_Identifier_Flag_DEFINED = 1 << 0,
    cparse_Identifier_Flag_UNKNOWN = 1 << 1,

    CPARSE_IDENTIFIER_FLAG_BITS = 2,
    CPARSE_IDENTIFIER_UNUSED_BITS = 6,
    CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT = CPARSE_IDENTIFIER_FLAG_BITS + CPARSE_IDENTIFIER_UNUSED_BITS,
};

typedef struct {
    cparse_Token name;
    unsigned buffer_index_and_flags;
} cparse_Identifier;

typedef struct {
    cparse_Identifier identifier;
    unsigned identifier_index;
} cparse_Saved_Macro;

typedef enum {
    cparse_Flag_PARSE_COMMENTS = 1 << 0,
} cparse_Flags;

#if !defined(CPARSE_EXPANSION_STACK_DEPTH)
    // TODO(felix): Measure the typical nesting depth of real system headers.
    #define CPARSE_EXPANSION_STACK_DEPTH 64
#endif

#if !defined(CPARSE_EXPANSION_ROUND_COUNT_MAX)
    #define CPARSE_EXPANSION_ROUND_COUNT_MAX (1 << 26)
#endif

#if !defined(CPARSE_BUFFER_COUNT_MAX)
    #define CPARSE_BUFFER_COUNT_MAX 128
#endif
#if CPARSE_BUFFER_COUNT_MAX > 1024
    #error "CPARSE_BUFFER_COUNT_MAX must be at most 1024, because cparse_Token_Source has 10 bits for the buffer index"
#endif

enum { CPARSE_PACK_DEPTH_MAX = 32 };

enum {
    CPARSE_MEMORY_SIZE_DEFAULT = 2 * 1024 * 1024,
    CPARSE_SYMBOLS_MEMORY_SIZE_DEFAULT = 2 * 1024 * 1024,
};

typedef unsigned char cparse_Error_Kind;
enum {
    cparse_Error_NONE = 0,

    cparse_Error_BRACKET_NOT_CLOSED,
    cparse_Error_BUFFERS_FULL,
    cparse_Error_CHARACTER_NOT_CLOSED,
    cparse_Error_CHARACTER_UNEXPECTED,
    cparse_Error_CODE_TOO_DEEP,
    cparse_Error_COMMENT_NOT_CLOSED,
    cparse_Error_CONDITION_ANSWER_MISSING,
    cparse_Error_CONDITION_COLON_MISSING,
    cparse_Error_CONDITION_COLON_UNEXPECTED,
    cparse_Error_CONDITION_DEFINED_INVALID,
    cparse_Error_CONDITION_DIVISION_BY_ZERO,
    cparse_Error_CONDITION_NUMBER_TOO_LARGE,
    cparse_Error_CONDITION_OPERAND_MISSING,
    cparse_Error_CONDITION_OPERATOR_MISSING,
    cparse_Error_CONDITION_PARENTHESIS_NOT_CLOSED,
    cparse_Error_CONDITION_PARENTHESIS_NOT_OPENED,
    cparse_Error_CONDITION_SHIFT_INVALID,
    cparse_Error_CONDITION_TOO_DEEP,
    cparse_Error_DECLARATION_MISSING,
    cparse_Error_DIRECTIVE_NAME_MISSING,
    cparse_Error_DIRECTIVE_UNKNOWN,
    cparse_Error_ELSE_REPEATED,
    cparse_Error_ESCAPE_INVALID,
    cparse_Error_EXPANSION_STACK_FULL,
    cparse_Error_EXPANSION_TOO_LONG,
    cparse_Error_EXPRESSION_MISSING,
    cparse_Error_FILE_TOO_LARGE,
    cparse_Error_FUNCTION_RETURN_INVALID,
    cparse_Error_GENERATED_TEXT_FULL,
    cparse_Error_IDENTIFIERS_FULL,
    cparse_Error_IF_MISSING,
    cparse_Error_IF_NOT_CLOSED,
    cparse_Error_IF_TOO_DEEP,
    cparse_Error_INITIALIZER_NAME_UNKNOWN,
    cparse_Error_INITIALIZER_RANGE_UNSUPPORTED,
    cparse_Error_INITIALIZER_VALUE_EXTRA,
    cparse_Error_MACRO_ARGUMENTS_CONTAIN_DIRECTIVE,
    cparse_Error_MACRO_ARGUMENTS_FULL,
    cparse_Error_MACRO_ARGUMENTS_NOT_CLOSED,
    cparse_Error_MACRO_ARGUMENT_COUNT_WRONG,
    cparse_Error_MACRO_NAME_MISSING,
    cparse_Error_MACRO_PARAMETER_MISSING,
    cparse_Error_MACRO_PASTE_INVALID,
    cparse_Error_NAME_OR_BODY_MISSING,
    cparse_Error_NODES_FULL,
    cparse_Error_NUMBER_DIGITS_MISSING,
    cparse_Error_NUMBER_DIGIT_INVALID,
    cparse_Error_NUMBER_EXPONENT_MISSING,
    cparse_Error_NUMBER_SUFFIX_INVALID,
    cparse_Error_PRAGMA_MACRO_INVALID,
    cparse_Error_PRAGMA_PACK_INVALID,
    cparse_Error_SAVED_MACROS_FULL,
    cparse_Error_STRING_NOT_CLOSED,
    cparse_Error_SYMBOLS_FULL,
    cparse_Error_TOKENS_END_MISSING,
    cparse_Error_TOKENS_FULL,
    cparse_Error_TOKEN_MISSING,
    cparse_Error_TYPES_FULL,
    cparse_Error_TYPE_INVALID,
    cparse_Error_TYPE_MISSING,

    cparse_Error_COUNT,
};

typedef struct {
    unsigned buffer_index;
    unsigned byte_index;
} cparse_Location;

typedef struct {
    unsigned first_token_index;
    cparse_Location location;
    unsigned end_byte_index;
} cparse_Macro_Use;

typedef struct {
    cparse_Error_Kind kind;
    cparse_Token_Kind expected_token_kind;
    unsigned char padding[2];
    unsigned token_index;
    cparse_Location location;
} cparse_Error;

typedef enum {
    cparse_Cursor_Kind_FILE,
    cparse_Cursor_Kind_MACRO,
    cparse_Cursor_Kind_ARGUMENT,
    cparse_Cursor_Kind_CONDITION,

    cparse_Cursor_Kind_COUNT,
} cparse_Cursor_Kind;

typedef struct {
    cparse_Cursor_Kind kind;
    const char *start, *end;
    const char *c;
    unsigned buffer_index;
    unsigned identifier_index;
    unsigned macro_arguments_token_index;
    unsigned argument_token_index;
    unsigned arguments_end_token_index;
    unsigned open_if_count;
    unsigned long long open_if_else_bits;
    _Bool stops_at_end;
} cparse_Cursor;

typedef struct {
    cparse__Macro_Token name;
    unsigned identifier_index;
    unsigned body_buffer_index;
    unsigned body_byte_index;
    unsigned parameter_count;
    unsigned argument_count;
    unsigned first_token_index;
    unsigned nesting;
    _Bool is_open;
    _Bool is_variadic;
    _Bool is_in_file;
    unsigned char padding;
} cparse__Macro_Call;

typedef struct {
    cparse__Macro_Call call;
    unsigned first_token_index;
    unsigned space_before;
    int outer_expanding_depth;
} cparse__Interrupted_Call;

typedef struct cparse_Lexer cparse_Lexer;

struct cparse_Lexer {
    cparse_Cursor stack[CPARSE_EXPANSION_STACK_DEPTH];
    int depth;
    int expanding_depth;
    cparse__Macro_Call macro_call;
    cparse__Interrupted_Call *interrupted_call_from_depth;
    const char *buffers[CPARSE_BUFFER_COUNT_MAX];
    cparse_String paths[CPARSE_BUFFER_COUNT_MAX];
    unsigned buffer_count;
    cparse_Identifier *identifiers;
    unsigned identifier_capacity;
    unsigned identifier_count;
    cparse__Macro_Token *argument_tokens;
    unsigned argument_token_capacity;
    unsigned argument_token_count;
    unsigned finished_arguments_token_index;
    char *generated_text;
    unsigned generated_text_capacity;
    unsigned generated_text_size;
    unsigned saved_macro_count;
    cparse_Flags flags;
    cparse_Token token;
    unsigned token_end_byte_index;
    unsigned token_buffer_index;
    unsigned identifier_index;
    cparse_Macro_Use macro_use;
    cparse__Macro_Token token_to_read_again;
    unsigned token_to_read_again_end_byte_index;
    _Bool has_token_to_read_again;
    void *answer_user_data;
    unsigned char pack_bits;
    unsigned char saved_pack_bits[CPARSE_PACK_DEPTH_MAX];
    unsigned saved_pack_count;
    cparse_Error error;
};

typedef unsigned char cparse_Node_Kind;
enum {
    cparse_Node_ERROR = 0,

    cparse_Node_NAME,
    cparse_Node_LITERAL,

    cparse_Node_PREFIX,
    cparse_Node_POSTFIX,
    cparse_Node_INFIX,
    cparse_Node_TERNARY,
    cparse_Node_MEMBER,
    cparse_Node_INDEX,
    cparse_Node_CALL,
    cparse_Node_CAST,
    cparse_Node_COMPOUND_LITERAL,
    cparse_Node_GENERIC,
    cparse_Node_GENERIC_CASE,
    cparse_Node_STATEMENT_EXPRESSION,
    cparse_Node_TYPE,

    cparse_Node_SHORT_CIRCUIT_LEFT,
    cparse_Node_TERNARY_CONDITION,
    cparse_Node_TERNARY_LEFT,

    cparse_Node_DECLARATION,
    cparse_Node_FUNCTION_DEFINITION,
    cparse_Node_DECLARATOR,
    cparse_Node_PARAMETER,
    cparse_Node_BIT_FIELD,
    cparse_Node_INITIALIZER,
    cparse_Node_INITIALIZER_LIST,
    cparse_Node_DESIGNATOR_INDEX,
    cparse_Node_DESIGNATOR_MEMBER,
    cparse_Node_SPECIFIER,
    cparse_Node_ALIGNAS,
    cparse_Node_ATTRIBUTE,
    cparse_Node_STATIC_ASSERT,

    cparse_Node_POINTER,
    cparse_Node_CONST,
    cparse_Node_VOLATILE,
    cparse_Node_RESTRICT,
    cparse_Node_ATOMIC,
    cparse_Node_ARRAY,
    cparse_Node_FUNCTION,
    cparse_Node_PARAMETERS_OPEN,
    cparse_Node_ELLIPSIS,

    cparse_Node_NAMED_TYPE,
    cparse_Node_TYPEOF,
    cparse_Node_STRUCT,
    cparse_Node_UNION,
    cparse_Node_ENUM,
    cparse_Node_ENUMERATOR,
    cparse_Node_BODY_OPEN,

    cparse_Node_BLOCK,
    cparse_Node_BLOCK_OPEN,
    cparse_Node_STATEMENT,
    cparse_Node_EMPTY,
    cparse_Node_IF,
    cparse_Node_IF_CONDITION,
    cparse_Node_ELSE,
    cparse_Node_WHILE,
    cparse_Node_DO,
    cparse_Node_FOR,
    cparse_Node_LOOP_OPEN,
    cparse_Node_LOOP_CONDITION,
    cparse_Node_LOOP_STEP,
    cparse_Node_SWITCH,
    cparse_Node_SWITCH_OPEN,
    cparse_Node_CASE,
    cparse_Node_DEFAULT,
    cparse_Node_LABEL,
    cparse_Node_GOTO,
    cparse_Node_BREAK,
    cparse_Node_CONTINUE,
    cparse_Node_RETURN,
    cparse_Node_ASM,

    CPARSE_NODE_BASIC_TYPE_FIRST = 0xc0,
    cparse_Node_CHAR_SIGNED = CPARSE_NODE_BASIC_TYPE_FIRST,
    cparse_Node_SHORT,
    cparse_Node_INT,
    cparse_Node_LONG,
    cparse_Node_LONG_LONG,
    cparse_Node_INT128,

    cparse_Node_CHAR_UNSIGNED = 0xc8,
    cparse_Node_SHORT_UNSIGNED,
    cparse_Node_INT_UNSIGNED,
    cparse_Node_LONG_UNSIGNED,
    cparse_Node_LONG_LONG_UNSIGNED,
    cparse_Node_INT128_UNSIGNED,

    cparse_Node_FLOAT = 0xd0,
    cparse_Node_DOUBLE,
    cparse_Node_LONG_DOUBLE,

    cparse_Node_FLOAT_COMPLEX = 0xd8,
    cparse_Node_DOUBLE_COMPLEX,
    cparse_Node_LONG_DOUBLE_COMPLEX,

    cparse_Node_CHAR = 0xe0,
    cparse_Node_VOID,
    cparse_Node_BOOL,
    cparse_Node_AUTO_TYPE,

    cparse_Node__VALUE_COUNT = 256,
};

enum {
    CPARSE_NODE_KIND_BITS = 8,
    CPARSE_NODE_KIND_MASK = (1 << CPARSE_NODE_KIND_BITS) - 1,
    CPARSE_NODE_TOKEN_INDEX_MAX = (1 << (32 - CPARSE_NODE_KIND_BITS)) - 1,
};

typedef struct {
    unsigned kind_and_token_index;
    unsigned subtree_size;
} cparse_Node;

#define cparse_node_kind(node) ((cparse_Node_Kind)((node).kind_and_token_index & CPARSE_NODE_KIND_MASK))
#define cparse_node_token_index(node) ((node).kind_and_token_index >> CPARSE_NODE_KIND_BITS)

#if !defined(CPARSE_PARSER_DEPTH_MAX)
    #define CPARSE_PARSER_DEPTH_MAX 1024
#endif

typedef struct {
    unsigned kind_and_inner_type_index;
    unsigned detail;
    unsigned type_index_without_typedefs;
    unsigned plain_type_index;
} cparse_Type;

enum {
    CPARSE_TYPE_KIND_BITS = 8,
    CPARSE_TYPE_KIND_MASK = (1 << CPARSE_TYPE_KIND_BITS) - 1,
    CPARSE_TYPE_INDEX_MAX = (1 << (32 - CPARSE_TYPE_KIND_BITS)) - 1,

    CPARSE_TYPE_INDEX_FIRST_NOT_BASIC = 1 << CPARSE_TYPE_KIND_BITS,
};

enum {
    CPARSE_ARRAY_COUNT_MAX = 0x7ffffffd,
    CPARSE_ARRAY_COUNT_NONE = 0x7ffffffe,
    CPARSE_ARRAY_COUNT_UNKNOWN = 0x7fffffff,
};

#define cparse_type_flag(kind) (1u << ((unsigned)(kind) - (unsigned)cparse_Node_POINTER))
#define CPARSE_TYPE_ENUM cparse_type_flag(cparse_Node_ENUM)
#define CPARSE_TYPE_QUALIFIERS (cparse_type_flag(cparse_Node_CONST) | cparse_type_flag(cparse_Node_VOLATILE) | cparse_type_flag(cparse_Node_RESTRICT))
#define CPARSE_TYPE_TYPEDEF cparse_type_flag(cparse_Node_NAMED_TYPE)

#define cparse_type_kind(type) ((cparse_Node_Kind)((type).kind_and_inner_type_index & CPARSE_TYPE_KIND_MASK))
#define cparse_type_inner_type_index(type) ((type).kind_and_inner_type_index >> CPARSE_TYPE_KIND_BITS)

typedef struct {
    cparse_Node_Kind kind;
    unsigned detail;
} cparse__Type_Step;

typedef struct {
    cparse_Type *types;
    unsigned type_capacity;
    unsigned type_count;
    cparse_Error_Kind error_kind;
    cparse__Type_Step steps[CPARSE_PARSER_DEPTH_MAX];
} cparse_Types;

typedef struct {
    unsigned identifier_index;
    unsigned size;
    unsigned alignment;
    unsigned first_field_index;
    unsigned field_count;
    unsigned copied_field_count;
    _Bool has_pointer;
} cparse_Struct;

typedef struct {
    unsigned identifier_index;
    unsigned type_index;
    unsigned offset;
    unsigned token_index;
    unsigned declared_field_index;
} cparse_Field;

typedef struct {
    unsigned long long size;
    unsigned alignment;
} cparse_Layout;

typedef unsigned char cparse_Symbol_Kind;
enum {
    cparse_Symbol_UNKNOWN = 0,
    cparse_Symbol_ENUM_CONSTANT,
    cparse_Symbol_FUNCTION,
    cparse_Symbol_TAG,
    cparse_Symbol_TYPEDEF,
    cparse_Symbol_VARIABLE,
};

typedef struct {
    union {
        int enum_value;
        unsigned type_index;
    } data;
    unsigned identifier_index;
    unsigned hidden_symbol_index;
    unsigned declaration_token_index;
    unsigned definition_token_index;
    cparse_Symbol_Kind kind;
    _Bool enum_value_is_known;
    _Bool is_at_file_scope;
    _Bool is_global;
} cparse_Symbol;

typedef struct {
    unsigned local_symbol_count_before;
    _Bool is_at_file_scope;
    _Bool is_body;
    _Bool is_parameters;
    _Bool is_extern;
    _Bool is_typedef;
    unsigned char declaration_attribute_effects;
    _Bool layout_is_unknown;
    unsigned char pack_alignment;
} cparse_Scope;

typedef struct {
    unsigned char long_size;
    unsigned char long_double_size;
    unsigned char pointer_size;
    cparse_Node_Kind size_type;
    cparse_Node_Kind wide_character_type;
    _Bool enums_are_always_int;
    _Bool long_long_literals_are_always_signed;
} cparse_Target;

typedef struct {
    cparse_Target target;

    cparse_Symbol *symbols;
    unsigned symbol_capacity;
    unsigned file_symbol_count;
    unsigned local_symbol_count;

    unsigned *symbol_index_from_identifier_index;
    unsigned *symbol_or_type_index_from_node_index;
    unsigned node_capacity;
    unsigned nodes_read;

    cparse_Types types;

    cparse_Struct *structs;
    unsigned struct_capacity;
    unsigned struct_count;

    cparse_Field *fields;
    unsigned field_capacity;
    unsigned field_count;

    cparse_Scope *scopes;
    unsigned scope_count;
} cparse_Symbols;

typedef struct {
    unsigned long long bits;
    unsigned char size;
    _Bool is_unsigned;
    _Bool is_known;
    unsigned char padding[5];
} cparse_Constant;

typedef struct {
    unsigned node_index;
    unsigned last_node_index;
    unsigned operand_index;
    unsigned padding;
    cparse_Constant left_or_middle;
    cparse_Constant right;
} cparse__Constant_Level;

typedef struct {
    unsigned value_node_index;
    unsigned designator_node_index;
    unsigned type_index;
    unsigned offset;
    unsigned position;
    unsigned repeat_count;
    _Bool sets_whole_position;
    cparse_Error_Kind error_kind;
} cparse_Initializer_Value;

enum {
    cparse_Step_END,
    cparse_Step_ARRAY,
    cparse_Step_ATTRIBUTES,
    cparse_Step_BLOCK,
    cparse_Step_BLOCK_STATEMENT,
    cparse_Step_CALL_ARGUMENT,
    cparse_Step_DECLARATION,
    cparse_Step_DECLARATION_DECLARATOR,
    cparse_Step_DECLARATION_VALUE,
    cparse_Step_DECLARATOR,
    cparse_Step_DECLARATOR_END,
    cparse_Step_DECLARATOR_GROUP,
    cparse_Step_DECLARATOR_NAME,
    cparse_Step_DECLARATOR_SUFFIXES,
    cparse_Step_ENUMERATOR,
    cparse_Step_EXPRESSION,
    cparse_Step_EXPRESSION_AFTER_TYPE,
    cparse_Step_EXPRESSION_REST,
    cparse_Step_FOR_PART,
    cparse_Step_GENERIC_CASE,
    cparse_Step_IF_ELSE,
    cparse_Step_INITIALIZER_LIST,
    cparse_Step_INITIALIZER_LIST_ITEM,
    cparse_Step_LEAF,
    cparse_Step_PARAMETER,
    cparse_Step_RANGE_END,
    cparse_Step_SPECIFIERS,
    cparse_Step_STATEMENT,
    cparse_Step_STATEMENT_AFTER_LABEL,
    cparse_Step_STATIC_ASSERT,
    cparse_Step_STATIC_ASSERT_MESSAGE,
    cparse_Step_STRUCT_MEMBER,
    cparse_Step_TERNARY_LEFT_END,
    cparse_Step_TOKEN_SET,
    cparse_Step_TYPE_IN_PARENTHESES,
    cparse_Step_TYPE_NAME,
    cparse_Step_TYPE_OR_EXPRESSION_IN_PARENTHESES,
};
typedef unsigned char cparse_Step_Kind;

typedef struct {
    cparse_Step_Kind kind;
    cparse_Node_Kind node_kind;
    cparse_Token_Kind token_kind;
    unsigned char precedence;
    unsigned flags;
    unsigned token_index;
    unsigned first_node_index;
} cparse_Step;

typedef struct cparse_Parser cparse_Parser;
struct cparse_Parser {
    const cparse_Lexer *lexer;
    const cparse_Token *tokens;
    const cparse_Token_Source *token_sources;
    const cparse_Macro_Use *macro_uses;
    unsigned macro_use_count;
    unsigned token_count;
    unsigned token_index;
    unsigned token_limit;

    cparse_Node *nodes;
    unsigned node_capacity;
    unsigned node_count;
    unsigned node_index;
    unsigned nodes_read;

    cparse_Symbols *symbols;

    cparse_Error error;

    unsigned step_index;
    cparse_Step steps[CPARSE_PARSER_DEPTH_MAX];
    cparse__Constant_Level constant_levels[CPARSE_PARSER_DEPTH_MAX];
};

#if !defined(CPARSE_FUNCTION)
    #define CPARSE_FUNCTION
#endif

CPARSE_FUNCTION cparse_Type         cparse_called_function_type(const cparse_Parser *p, unsigned call_node_index);
CPARSE_FUNCTION unsigned            cparse_called_node_index(const cparse_Node *nodes, unsigned call_node_index);
CPARSE_FUNCTION cparse_Constant     cparse_constant_value(cparse_Parser *p, unsigned node_index);
CPARSE_FUNCTION cparse_String       cparse_directive_operand(const cparse_Lexer *l);
CPARSE_FUNCTION unsigned            cparse_field_index(const cparse_Symbols *t, unsigned struct_index, unsigned identifier_index);
CPARSE_FUNCTION unsigned            cparse_identifier_index(const cparse_Lexer *l, cparse_String name);
CPARSE_FUNCTION cparse_String       cparse_identifier_string(const cparse_Lexer *l, unsigned identifier_index);
CPARSE_FUNCTION cparse_Include      cparse_include_operand(cparse_String operand, _Bool *ok);
CPARSE_FUNCTION cparse_Lexer        cparse_init(cparse_String path, cparse_String text, void *memory, unsigned long long memory_size, cparse_Flags flags);
CPARSE_FUNCTION unsigned            cparse_initializer_list_values(cparse_Parser *p, unsigned list_node_index, unsigned type_index, cparse_Initializer_Value *values);
CPARSE_FUNCTION _Bool               cparse_lex(cparse_Lexer *l);
CPARSE_FUNCTION _Bool               cparse_lex_directive(cparse_Lexer *l);
CPARSE_FUNCTION unsigned            cparse_lex_values(cparse_Lexer *l, cparse_Token *tokens, unsigned token_capacity);
CPARSE_FUNCTION cparse_Location     cparse_location_current(const cparse_Lexer *l);
CPARSE_FUNCTION int                 cparse_location_line(const cparse_Lexer *l, cparse_Location location, int *column);
CPARSE_FUNCTION unsigned            cparse_member_field_index(const cparse_Parser *p, unsigned node_index);
CPARSE_FUNCTION _Bool               cparse_next_node(cparse_Parser *p);
CPARSE_FUNCTION unsigned            cparse_node_child_count(const cparse_Node *nodes, unsigned node_index);
CPARSE_FUNCTION _Bool               cparse_node_child_previous(const cparse_Node *nodes, unsigned node_index, unsigned *child_node_index);
CPARSE_FUNCTION unsigned            cparse_node_children(const cparse_Node *nodes, unsigned node_index, unsigned *children, unsigned child_capacity);
CPARSE_FUNCTION _Bool               cparse_node_is(const cparse_Parser *p, unsigned node_index, cparse_Node_Kind kind, cparse_Token_Kind token_kind);
CPARSE_FUNCTION cparse_Token_Kind   cparse_node_token_kind(const cparse_Parser *p, unsigned node_index);
CPARSE_FUNCTION unsigned            cparse_node_type_index(const cparse_Parser *p, unsigned node_index);
CPARSE_FUNCTION unsigned long long  cparse_number_value(cparse_String string, cparse_Token_Kind kind, _Bool *ok);
CPARSE_FUNCTION _Bool               cparse_parse(cparse_Parser *p);
CPARSE_FUNCTION _Bool               cparse_push_file(cparse_Lexer *l, cparse_String path, cparse_String text);
CPARSE_FUNCTION _Bool               cparse_skip_conditional_group(cparse_Lexer *l);
CPARSE_FUNCTION unsigned            cparse_symbol_index(const cparse_Symbols *t, unsigned identifier_index, _Bool is_tag);
CPARSE_FUNCTION cparse_Symbols      cparse_symbols_init(const cparse_Lexer *l, unsigned node_capacity, void *memory, unsigned long long memory_size, cparse_Target target);
CPARSE_FUNCTION cparse_String       cparse_text_before_directive(const cparse_Lexer *l);
CPARSE_FUNCTION unsigned            cparse_token_identifier_index(const cparse_Parser *p, unsigned token_index);
CPARSE_FUNCTION cparse_Location     cparse_token_location(const cparse_Parser *p, unsigned token_index);
CPARSE_FUNCTION cparse_Token_Source cparse_token_source_current(const cparse_Lexer *l);
CPARSE_FUNCTION cparse_String       cparse_token_string(const char *buffer, cparse_Token token);
CPARSE_FUNCTION cparse_String       cparse_token_string_at(const cparse_Parser *p, unsigned token_index);
CPARSE_FUNCTION cparse_String       cparse_token_string_current(const cparse_Lexer *l);
CPARSE_FUNCTION cparse_Location     cparse_token_use_location(const cparse_Parser *p, unsigned token_index);
CPARSE_FUNCTION _Bool               cparse_type_has_pointer(const cparse_Symbols *t, unsigned type_index);
CPARSE_FUNCTION cparse_Layout       cparse_type_layout(const cparse_Symbols *t, unsigned type_index);
CPARSE_FUNCTION cparse_Type         cparse_type_plain(const cparse_Types *t, unsigned type_index);
CPARSE_FUNCTION unsigned            cparse_type_skip(const cparse_Types *t, unsigned type_index, unsigned flags);
CPARSE_FUNCTION unsigned            cparse_type_wrap(cparse_Types *t, unsigned inner_type_index, cparse_Node_Kind kind, unsigned detail);
CPARSE_FUNCTION cparse_Types        cparse_types_init(void *memory, unsigned long long memory_size);

#endif // CPARSE_H

#if defined(CPARSE_IMPLEMENTATION)

#if !defined(CPARSE_ANSWER)
    #define CPARSE_ANSWER(user_data, l, name, argument) ((void)(user_data), (void)(l), (void)(name), (void)(argument), 0LL)
#endif

#if !defined(CPARSE_ASSERT)
    #include <assert.h>
    #define CPARSE_ASSERT assert
#endif

static _Bool cparse__string_equals(const char *start, const char *end, const char *compare) {
    _Bool equal = 1;
    for (const char *c = start; equal && c < end; c += 1) {
        unsigned long long i = (unsigned long long)(c - start);
        equal = *c == compare[i];
    }
    equal = equal && compare[end - start] == 0;
    return equal;
}

static unsigned long long cparse__block_comment_size(const char *text, const char *text_end) {
    unsigned long long size = 0;
    _Bool is_inside = 1;
    for (const char *c = text; c < text_end && is_inside; c += 1) {
        _Bool closes = *c == '*' && c[1] == '/';
        is_inside = *c != 0 && !closes;
        if (is_inside) size += 1;
    }
    return size;
}

static _Bool cparse__is_digit(char c) { return '0' <= c && c <= '9'; }

static _Bool cparse__is_newline(const char *c) {
    if (*c == '\n') return 1;
    if (*c == '\r' && c[1] == '\n') return 1;
    return 0;
}

static unsigned cparse__line_continuation_size(const char *c) {
    unsigned size = 0;
    if (*c == '\\' && cparse__is_newline(&c[1])) size = 2 + (c[1] == '\r');
    return size;
}

static void cparse__skip_horizontal_whitespace(cparse_Cursor *c) {
    const char *blank_end = c->c;
    const char *text_end = c->end;
    _Bool is_blank = 1;
    for (const char *at = blank_end; at < text_end && is_blank; at += 1) {
        unsigned continuation_size = 0;
        if (*at == '\\') continuation_size = cparse__line_continuation_size(at);
        is_blank = *at == ' ' || *at == '\t' || continuation_size > 0;
        if (continuation_size > 0) at += continuation_size - 1;
        if (is_blank) blank_end = at + 1;
    }
    c->c = blank_end;
}

static void cparse__skip_to_newline(cparse_Cursor *c) {
    const char *at = c->c;
    _Bool is_line_comment = 0;
    char quote = 0;

    while (at < c->end && *at != 0 && *at != '\n') {
        unsigned continuation_size = 0;
        if (*at == '\\') continuation_size = cparse__line_continuation_size(at);
        _Bool is_code = !is_line_comment && quote == 0;
        _Bool opens_block_comment = is_code && *at == '/' && at[1] == '*';

        char ch = *at;
        at += 1;
        if (continuation_size > 0) at += continuation_size - 1;
        else if (opens_block_comment) {
            at += 1;
            at += cparse__block_comment_size(at, c->end);
            if (at < c->end && *at != 0) at += 2;
        } else {
            _Bool opens_line_comment = is_code && ch == '/' && *at == '/';
            is_line_comment = is_line_comment || opens_line_comment;
            _Bool is_quote = ch == '"' || ch == '\'';
            _Bool is_escape = quote != 0 && ch == '\\' && *at != 0;
            if (is_code && is_quote) quote = ch;
            else if (ch == quote) quote = 0;
            if (is_escape) at += 1;
        }

        static const _Bool stops_at[256] = { [0] = 1, ['\n'] = 1, ['/'] = 1, ['"'] = 1, ['\''] = 1, ['\\'] = 1 };
        while (at < c->end && !stops_at[(unsigned char)*at]) at += 1;
    }

    _Bool line_ends_with_carriage_return = at > c->c && at < c->end && *at == '\n' && at[-1] == '\r';
    c->c = at - line_ends_with_carriage_return;
}

static cparse_Constant cparse__constant_convert(cparse_Constant constant, unsigned char size, _Bool is_unsigned) {
    unsigned unused_bit_count = 64 - 8u * size;
    unsigned long long moved = constant.bits << unused_bit_count;
    constant.bits = is_unsigned ? moved >> unused_bit_count : (unsigned long long)((long long)moved >> unused_bit_count);
    constant.size = size;
    constant.is_unsigned = is_unsigned;
    return constant;
}

static cparse_Node_Kind cparse__type_arithmetic_kind(const cparse_Symbols *t, unsigned type_index) {
    enum { SKIPPED = CPARSE_TYPE_QUALIFIERS | cparse_type_flag(cparse_Node_ATOMIC) };
    cparse_Type type = t->types.types[cparse_type_skip(&t->types, t->types.types[type_index].type_index_without_typedefs, SKIPPED)];
    cparse_Node_Kind kind = cparse_type_kind(type);
    _Bool is_enum = kind == cparse_Node_ENUM && t->structs[type.detail].alignment != 0;
    if (is_enum) kind = (cparse_Node_Kind)cparse_type_inner_type_index(type);

    _Bool is_plain_number = cparse_Node_CHAR_SIGNED <= kind && kind <= cparse_Node_CHAR;
    _Bool is_arithmetic = is_plain_number || kind == cparse_Node_BOOL;
    return is_arithmetic ? kind : (cparse_Node_Kind)0;
}

static cparse_Node_Kind cparse__integer_literal_type(cparse_Target target, cparse_Token_Kind token_kind, unsigned long long value) {
    cparse_Node_Kind rank = cparse_Node_INT;
    cparse_Token_Flags flags = (cparse_Token_Flags)token_kind;
    cparse_Token_Flags size_suffix = flags & cparse_Token_Flag_SUFFIX_SIZE_MASK;
    if (size_suffix == cparse_Token_Flag_SUFFIX_LONG) rank = cparse_Node_LONG;
    if (size_suffix == cparse_Token_Flag_SUFFIX_LONG_LONG) rank = cparse_Node_LONG_LONG;

    enum { UNSIGNED = (int)cparse_Node_INT_UNSIGNED - (int)cparse_Node_INT };
    cparse_Node_Kind type = 0;
    _Bool has_unsigned_suffix = !!(flags & cparse_Token_Flag_SUFFIX_UNSIGNED);
    _Bool may_become_unsigned = has_unsigned_suffix || (flags & cparse_Token_Flag_BASE_MASK) != cparse_Token_Flag_BASE_10;
    _Bool is_always_signed = !has_unsigned_suffix && target.long_long_literals_are_always_signed && size_suffix == cparse_Token_Flag_SUFFIX_LONG_LONG;
    for (; rank <= cparse_Node_LONG_LONG && type == 0; rank += 1) {
        unsigned size = 8;
        if (rank == cparse_Node_INT) size = 4;
        if (rank == cparse_Node_LONG) size = target.long_size;
        unsigned long long unsigned_max = ~0ull >> (64 - 8 * size);

        if (!has_unsigned_suffix && value <= unsigned_max / 2) type = rank;
        else if (may_become_unsigned && !is_always_signed && value <= unsigned_max) type = (cparse_Node_Kind)((unsigned)rank + UNSIGNED);
    }

    if (type == 0) type = is_always_signed ? cparse_Node_LONG_LONG : cparse_Node_LONG_LONG_UNSIGNED;
    if (size_suffix == cparse_Token_Flag_SUFFIX_BIT_PRECISE_INT) type = 0;
    return type;
}

CPARSE_FUNCTION cparse_Type cparse_called_function_type(const cparse_Parser *p, unsigned call_node_index) {
    enum { SKIPPED = CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS | cparse_type_flag(cparse_Node_ATOMIC) };
    const cparse_Types *t = &p->symbols->types;
    unsigned called_type_index = cparse_node_type_index(p, cparse_called_node_index(p->nodes, call_node_index));
    cparse_Type function = t->types[cparse_type_skip(t, called_type_index, SKIPPED)];
    if (cparse_type_kind(function) == cparse_Node_POINTER) function = t->types[cparse_type_skip(t, cparse_type_inner_type_index(function), SKIPPED)];
    return function;
}

CPARSE_FUNCTION unsigned cparse_called_node_index(const cparse_Node *nodes, unsigned call_node_index) {
    CPARSE_ASSERT(cparse_node_kind(nodes[call_node_index]) == cparse_Node_CALL);
    unsigned called_node_index = call_node_index;
    unsigned child_count_max = nodes[call_node_index].subtree_size - 1;
    for (unsigned i = 0; i < child_count_max && cparse_node_child_previous(nodes, call_node_index, &called_node_index); i += 1) {}
    return called_node_index;
}

CPARSE_FUNCTION cparse_Constant cparse_constant_value(cparse_Parser *p, unsigned node_index) {
    cparse_Target target = {0};
    if (p->symbols != 0) target = p->symbols->target;
    if (target.long_size == 0) target.long_size = sizeof(long);
    if (target.pointer_size == 0) target.pointer_size = sizeof(void *);

    const cparse_Node *nodes = p->nodes;
    unsigned part_count = nodes[node_index].subtree_size;
    unsigned level_count = 0;
    unsigned last_node_index = node_index;
    cparse_Constant value = {0};
    _Bool calculating = 1;
    for (unsigned operand_number = 0; calculating && operand_number < part_count; operand_number += 1) {
        node_index = last_node_index;
        for (unsigned infix_number = 0; infix_number < part_count && cparse_node_kind(nodes[node_index]) == cparse_Node_INFIX; infix_number += 1) {
            unsigned right_index = node_index - 1;
            cparse_Token_Kind operator_kind = cparse_node_token_kind(p, node_index);
            node_index = right_index - nodes[right_index].subtree_size - (operator_kind == cparse_Token_AND || operator_kind == cparse_Token_OR);
        }

        value = (cparse_Constant){ .size = sizeof(int) };
        unsigned operand_index = 0;
        cparse_Node node = nodes[node_index];
        unsigned token_index = cparse_node_token_index(node);
        cparse_Token_Kind token_kind = cparse_token_kind(p->tokens[token_index]);
        switch (cparse_node_kind(node)) {
            case cparse_Node_LITERAL: {
                _Bool is_character = token_kind == cparse_Token_CHARACTER;
                cparse_String string = cparse_token_string_at(p, token_index);
                if (is_character) {
                    _Bool is_escape = string.start[0] == '\\';
                    char after_escape = is_escape ? string.start[1] : 0;
                    _Bool is_octal_digit = '0' <= after_escape && after_escape <= '7';
                    _Bool is_escape_of_any_length = after_escape == 'x' || is_octal_digit;
                    _Bool is_one_character = is_escape_of_any_length || string.end - string.start == 1 + is_escape;
                    is_character = is_one_character;
                }

                _Bool is_integer = token_kind >= cparse_Token_INTEGER;
                if (is_integer || is_character) value.bits = cparse_number_value(string, token_kind, &value.is_known);

                if (is_integer) {
                    cparse_Node_Kind type = cparse__integer_literal_type(target, token_kind, value.bits);
                    value.is_unsigned = type >= cparse_Node_CHAR_UNSIGNED;
                    if (type == cparse_Node_LONG || type == cparse_Node_LONG_UNSIGNED) value.size = target.long_size;
                    if (type == cparse_Node_LONG_LONG || type == cparse_Node_LONG_LONG_UNSIGNED) value.size = sizeof(long long);
                    value.is_known = value.is_known && type != 0;
                }
            } break;
            case cparse_Node_NAME: {
                unsigned symbol_index = p->symbols != 0 ? p->symbols->symbol_or_type_index_from_node_index[node_index] : 0;
                cparse_Symbol symbol = {0};
                if (symbol_index != 0) symbol = p->symbols->symbols[symbol_index];
                value.is_known = symbol.kind == cparse_Symbol_ENUM_CONSTANT && symbol.enum_value_is_known;
                if (value.is_known) value.bits = (unsigned long long)(long long)symbol.data.enum_value;
            } break;
            case cparse_Node_PREFIX: {
                _Bool asks_layout = token_kind == cparse_Token_SIZEOF || token_kind == cparse_Token_ALIGNOF;
                _Bool has_type = cparse_node_kind(nodes[node_index - 1]) == cparse_Node_TYPE;
                _Bool asks_layout_of_type = asks_layout && has_type;
                _Bool asks_known_layout = token_kind == cparse_Token_SIZEOF || asks_layout_of_type;
                _Bool layout_can_be_known = p->symbols != 0 && asks_known_layout;
                if (layout_can_be_known) {
                    cparse_Layout layout = cparse_type_layout(p->symbols, cparse_node_type_index(p, node_index - 1));
                    value = (cparse_Constant){
                        .bits = token_kind == cparse_Token_SIZEOF ? layout.size : layout.alignment,
                        .size = target.pointer_size,
                        .is_unsigned = 1,
                        .is_known = layout.alignment != 0,
                    };
                }

                _Bool is_supported = token_kind == '+' || token_kind == '-' || token_kind == '~' || token_kind == '!' || token_kind == cparse_Token_EXTENSION;
                if (is_supported) operand_index = node_index - 1;
            } break;
            case cparse_Node_CAST: if (p->symbols != 0) operand_index = node_index - 1; break;
            case cparse_Node_TERNARY: {
                unsigned right_index = node_index - 1;
                unsigned middle_index = right_index - nodes[right_index].subtree_size - 1;
                _Bool has_middle = cparse_node_kind(nodes[middle_index]) != cparse_Node_TERNARY_CONDITION;
                if (has_middle) operand_index = right_index;
            } break;
            default: break;
        }

        for (unsigned finished_number = 0; calculating && operand_index == 0 && finished_number <= part_count; finished_number += 1) {
            value = cparse__constant_convert(value, value.size, value.is_unsigned);
            if (node_index < last_node_index) {
                unsigned infix_index = node_index + 1;
                while (infix_index < last_node_index && infix_index + 1 - nodes[infix_index].subtree_size > node_index) infix_index += 1;
                node_index = infix_index;
                operand_index = infix_index - 1;
            } else if (level_count > 0) {
                level_count -= 1;
                cparse__Constant_Level *level = &p->constant_levels[level_count];
                node_index = level->node_index;
                last_node_index = level->last_node_index;

                cparse_Token_Kind operator_kind = cparse_node_token_kind(p, node_index);
                switch (cparse_node_kind(nodes[node_index])) {
                    case cparse_Node_PREFIX: switch (operator_kind) {
                        case '-': value.bits = 0 - value.bits; break;
                        case '~': value.bits = ~value.bits; break;
                        case '!': value = (cparse_Constant){ .bits = value.bits == 0, .size = sizeof(int), .is_known = value.is_known }; break;
                        default: break;
                    } break;
                    case cparse_Node_CAST: {
                        unsigned type_node_index = level->operand_index - nodes[level->operand_index].subtree_size;
                        cparse_Node_Kind type_kind = cparse__type_arithmetic_kind(p->symbols, cparse_node_type_index(p, type_node_index));
                        _Bool is_bool = type_kind == cparse_Node_BOOL;
                        _Bool is_signed_kind = cparse_Node_CHAR_SIGNED <= type_kind && type_kind <= cparse_Node_LONG_LONG;
                        _Bool is_signed = type_kind == cparse_Node_CHAR || is_signed_kind;
                        _Bool is_unsigned = cparse_Node_CHAR_UNSIGNED <= type_kind && type_kind <= cparse_Node_LONG_LONG_UNSIGNED;
                        _Bool is_whole_number = is_bool || is_signed || is_unsigned;
                        value.is_known = value.is_known && is_whole_number;
                        if (value.is_known && is_bool) value.bits = value.bits != 0;
                        if (value.is_known && !is_bool) {
                            cparse_Layout layout = cparse_type_layout(p->symbols, (unsigned)type_kind);
                            value = cparse__constant_convert(value, (unsigned char)layout.size, is_unsigned);
                        }
                        _Bool becomes_int = is_bool || value.size < sizeof(int);
                        if (becomes_int) value = cparse__constant_convert(value, sizeof(int), 0);
                    } break;
                    case cparse_Node_TERNARY: {
                        unsigned right_index = node_index - 1;
                        unsigned middle_index = right_index - nodes[right_index].subtree_size - 1;
                        if (level->operand_index == right_index) {
                            level->right = value;
                            operand_index = middle_index;
                        } else if (level->operand_index == middle_index) {
                            level->left_or_middle = value;
                            operand_index = middle_index - nodes[middle_index].subtree_size - 1;
                        } else {
                            cparse_Constant condition = value;
                            cparse_Constant middle = level->left_or_middle;
                            cparse_Constant right = level->right;
                            value = condition.bits != 0 ? middle : right;
                            value.is_known = value.is_known && condition.is_known;
                            unsigned char size = middle.size > right.size ? middle.size : right.size;
                            _Bool middle_is_unsigned = middle.is_unsigned && middle.size == size;
                            _Bool right_is_unsigned = right.is_unsigned && right.size == size;
                            _Bool is_unsigned = middle_is_unsigned || right_is_unsigned;
                            value = cparse__constant_convert(value, size, is_unsigned);
                        }
                    } break;
                    default: {
                        _Bool is_shift = operator_kind == cparse_Token_LEFT_SHIFT || operator_kind == cparse_Token_RIGHT_SHIFT;

                        cparse_Constant left = level->left_or_middle;
                        cparse_Constant right = value;

                        unsigned char size = left.size > right.size ? left.size : right.size;
                        _Bool left_is_unsigned = left.is_unsigned && left.size == size;
                        _Bool right_is_unsigned = right.is_unsigned && right.size == size;
                        _Bool is_unsigned = left_is_unsigned || right_is_unsigned;
                        if (is_shift) {
                            size = left.size;
                            is_unsigned = left.is_unsigned;
                        } else {
                            left = cparse__constant_convert(left, size, is_unsigned);
                            right = cparse__constant_convert(right, size, is_unsigned);
                        }

                        value = (cparse_Constant){ .size = size, .is_unsigned = is_unsigned, .is_known = left.is_known && right.is_known };
                        long long left_signed = (long long)left.bits;
                        long long right_signed = (long long)right.bits;
                        _Bool is_less = is_unsigned ? left.bits < right.bits : left_signed < right_signed;
                        _Bool is_equal = left.bits == right.bits;
                        _Bool is_truth = 0;
                        _Bool gives_truth = 1;

                        switch (operator_kind) {
                            case '<': is_truth = is_less; break;
                            case '>': is_truth = !is_less && !is_equal; break;
                            case cparse_Token_LESS_THAN_OR_EQUAL: is_truth = is_less || is_equal; break;
                            case cparse_Token_GREATER_THAN_OR_EQUAL: is_truth = !is_less; break;
                            case cparse_Token_EQUALITY_CHECK: is_truth = is_equal; break;
                            case cparse_Token_NOT_EQUALS: is_truth = !is_equal; break;
                            case cparse_Token_AND: {
                                is_truth = left.bits != 0 && right.bits != 0;
                                _Bool right_is_known_or_skipped = left.bits == 0 || right.is_known;
                                value.is_known = left.is_known && right_is_known_or_skipped;
                            } break;
                            case cparse_Token_OR: {
                                is_truth = left.bits != 0 || right.bits != 0;
                                _Bool right_is_known_or_skipped = left.bits != 0 || right.is_known;
                                value.is_known = left.is_known && right_is_known_or_skipped;
                            } break;
                            default: gives_truth = 0; break;
                        }

                        if (gives_truth) value = (cparse_Constant){ .bits = is_truth, .size = sizeof(int), .is_known = value.is_known };
                        else switch (operator_kind) {
                            case '+': value.bits = left.bits + right.bits; break;
                            case '-': value.bits = left.bits - right.bits; break;
                            case '*': value.bits = left.bits * right.bits; break;
                            case '&': value.bits = left.bits & right.bits; break;
                            case '|': value.bits = left.bits | right.bits; break;
                            case '^': value.bits = left.bits ^ right.bits; break;
                            case '/': case '%': {
                                static const long long CPARSE__LONG_LONG_MIN = -0x7fffffffffffffff - 1;
                                _Bool overflows = !is_unsigned && left_signed == CPARSE__LONG_LONG_MIN && right_signed == -1;
                                value.is_known = value.is_known && right.bits != 0 && !overflows;
                                _Bool is_division = operator_kind == '/';
                                if (value.is_known && is_unsigned) value.bits = is_division ? left.bits / right.bits : left.bits % right.bits;
                                if (value.is_known && !is_unsigned) value.bits = (unsigned long long)(is_division ? left_signed / right_signed : left_signed % right_signed);
                            } break;
                            case cparse_Token_LEFT_SHIFT: case cparse_Token_RIGHT_SHIFT: {
                                unsigned long long bit_count = (unsigned long long)size * 8;
                                value.is_known = value.is_known && right.bits < bit_count;
                                _Bool is_left_shift = operator_kind == cparse_Token_LEFT_SHIFT;
                                if (value.is_known && is_left_shift) value.bits = left.bits << right.bits;
                                if (value.is_known && !is_left_shift) value.bits = is_unsigned ? left.bits >> right.bits : (unsigned long long)(left_signed >> right.bits);
                            } break;
                            default: value.is_known = 0; break;
                        }
                    } break;
                }
            } else calculating = 0;
        }

        if (calculating) {
            CPARSE_ASSERT(level_count < CPARSE_PARSER_DEPTH_MAX);
            cparse__Constant_Level *level = &p->constant_levels[level_count];
            level->node_index = node_index;
            level->last_node_index = last_node_index;
            level->operand_index = operand_index;
            if (cparse_node_kind(nodes[node_index]) == cparse_Node_INFIX) level->left_or_middle = value;
            level_count += 1;
            last_node_index = operand_index;
        }
    }
    return value;
}

CPARSE_FUNCTION cparse_String cparse_directive_operand(const cparse_Lexer *l) {
    cparse_Cursor cursor = l->stack[l->depth];
    cursor.c = cursor.start + l->token_end_byte_index;
    if (cparse_token_kind(l->token) != cparse_Token_DEFINE) cparse__skip_horizontal_whitespace(&cursor);

    cparse_String operand = { .start = cursor.c };
    cparse__skip_to_newline(&cursor);
    operand.end = cursor.c;
    return operand;
}

static unsigned cparse__digit_value(char c) {
    unsigned decimal_value = (unsigned)(c - '0');
    unsigned letter_value = (unsigned)((c | 0x20) - 'a');
    unsigned value = 36;
    if (decimal_value < 10) value = decimal_value;
    else if (letter_value < 26) value = letter_value + 10;
    return value;
}

CPARSE_FUNCTION unsigned cparse_field_index(const cparse_Symbols *t, unsigned struct_index, unsigned identifier_index) {
    unsigned found_field_index = 0;
    cparse_Struct owner = t->structs[struct_index];
    unsigned field_count = identifier_index != 0 ? owner.field_count + owner.copied_field_count : 0;
    for (unsigned i = 0; i < field_count && found_field_index == 0; i += 1) {
        unsigned field_index = owner.first_field_index + i;
        if (t->fields[field_index].identifier_index == identifier_index) found_field_index = field_index;
    }
    return found_field_index;
}

CPARSE_FUNCTION cparse_Location cparse_location_current(const cparse_Lexer *l) {
    int file_depth = l->depth;
    while (file_depth > 0 && l->stack[file_depth].kind != cparse_Cursor_Kind_FILE) file_depth -= 1;
    const cparse_Cursor *cursor = &l->stack[file_depth];
    return (cparse_Location){ .buffer_index = cursor->buffer_index, .byte_index = (unsigned)(cursor->c - cursor->start) };
}

CPARSE_FUNCTION int cparse_location_line(const cparse_Lexer *l, cparse_Location location, int *column) {
    *column = 1;

    const char *start = l->buffers[location.buffer_index];
    int line = 1;
    for (const char *c = start; c < start + location.byte_index; c += 1) {
        if (*c == '\n') {
            line += 1;
            *column = 1;
        } else *column += 1;
    }

    return line;
}

static void cparse__lexer_error(cparse_Lexer *l, cparse_Error_Kind kind) {
    if (l->error.kind == 0) l->error = (cparse_Error){ .kind = kind, .location = cparse_location_current(l) };
}

// TODO(felix): `#include` with a macro operand. Is this ever used?
CPARSE_FUNCTION cparse_String cparse_identifier_string(const cparse_Lexer *l, unsigned identifier_index) {
    cparse_Identifier identifier = l->identifiers[identifier_index];
    unsigned buffer_index = identifier.buffer_index_and_flags >> CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT;
    return cparse_token_string(l->buffers[buffer_index], identifier.name);
}

CPARSE_FUNCTION cparse_Include cparse_include_operand(cparse_String operand, _Bool *ok) {
    cparse_Include include = {0};
    char opening = operand.start < operand.end ? *operand.start : 0;
    _Bool has_opening = opening == '"' || opening == '<';

    const char *closing = operand.start + 1;
    if (has_opening) {
        include.is_system = *operand.start == '<';
        char closing_character = include.is_system ? '>' : '"';
        while (closing < operand.end && *closing != closing_character) closing += 1;
    }

    _Bool path_is_valid = has_opening && closing < operand.end && closing > operand.start + 1;
    if (path_is_valid) include.path = (cparse_String){ .start = operand.start + 1, .end = closing };

    *ok = path_is_valid;
    return include;
}

enum {
    cparse__BUFFER_INDEX_GENERATED_TEXT = 1,
    cparse__BUFFER_INDEX_KEYWORDS,
    cparse__BUFFER_INDEX_FIRST_PUSHED,
};

static unsigned cparse__identifier_find(const cparse_Lexer *l, cparse_String name);

CPARSE_FUNCTION unsigned cparse_identifier_index(const cparse_Lexer *l, cparse_String name) {
    unsigned identifier_index = cparse__identifier_find(l, name);
    _Bool is_known = l->identifiers[identifier_index].name.bits != 0;
    return is_known ? identifier_index : 0;
}

CPARSE_FUNCTION cparse_Lexer cparse_init(cparse_String path, cparse_String text, void *memory, unsigned long long memory_size, cparse_Flags flags) {
    cparse_Lexer lexer = {
        .stack[0] = {
            .start = text.start,
            .end = text.end,
            .c = text.start,
        },
        .buffers[0] = text.start,
        .paths[0] = path,
        .buffer_count = cparse__BUFFER_INDEX_FIRST_PUSHED,
        .flags = flags,
    };

    if (memory != 0) {
        CPARSE_ASSERT((unsigned long long)memory % sizeof(unsigned) == 0);
        CPARSE_ASSERT(memory_size <= CPARSE_TOKEN_BYTE_INDEX_MAX);

        unsigned size = (unsigned)memory_size;
        unsigned identifier_capacity = size / 4 / sizeof(cparse_Identifier);
        unsigned argument_token_capacity = size / 4 / sizeof(cparse__Macro_Token);
        CPARSE_ASSERT(identifier_capacity > 0 && argument_token_capacity > 0);
        CPARSE_ASSERT(identifier_capacity - 1 <= CPARSE_TOKEN_SOURCE_IDENTIFIER_INDEX_MAX);

        lexer.identifiers = memory;
        lexer.identifier_capacity = identifier_capacity;
        for (unsigned i = 0; i < identifier_capacity; i += 1) lexer.identifiers[i] = (cparse_Identifier){0};

        lexer.argument_tokens = (cparse__Macro_Token *)(lexer.identifiers + identifier_capacity);
        lexer.argument_token_capacity = argument_token_capacity;
        lexer.finished_arguments_token_index = argument_token_capacity;

        lexer.interrupted_call_from_depth = (cparse__Interrupted_Call *)(lexer.argument_tokens + argument_token_capacity);
        lexer.generated_text = (char *)(lexer.interrupted_call_from_depth + CPARSE_EXPANSION_STACK_DEPTH);
        unsigned generated_text_capacity = (unsigned)((char *)memory + size - lexer.generated_text);
        lexer.generated_text_capacity = generated_text_capacity / sizeof(unsigned) * sizeof(unsigned);
        lexer.buffers[cparse__BUFFER_INDEX_GENERATED_TEXT] = lexer.generated_text;

        typedef struct {
            char text[23];
            cparse_Token_Kind kind;
        } Keyword;

        static const Keyword keywords[] = {
            { "_Alignof", cparse_Token_ALIGNOF },
            { "__alignof", cparse_Token_ALIGNOF },
            { "__alignof__", cparse_Token_ALIGNOF },
            { "break", cparse_Token_BREAK },
            { "case", cparse_Token_CASE },
            { "continue", cparse_Token_CONTINUE },
            { "default", cparse_Token_DEFAULT },
            { "do", cparse_Token_DO },
            { "else", cparse_Token_KEYWORD_ELSE },
            { "for", cparse_Token_FOR },
            { "_Generic", cparse_Token_GENERIC },
            { "goto", cparse_Token_GOTO },
            { "if", cparse_Token_KEYWORD_IF },
            { "return", cparse_Token_RETURN },
            { "sizeof", cparse_Token_SIZEOF },
            { "_Static_assert", cparse_Token_STATIC_ASSERT },
            { "switch", cparse_Token_SWITCH },
            { "while", cparse_Token_WHILE },
            { "__asm", cparse_Token_ASM },
            { "__asm__", cparse_Token_ASM },
            { "__extension__", cparse_Token_EXTENSION },
            { "_Pragma", cparse_Token_PRAGMA_OPERATOR },
            { "__pragma", cparse_Token_PRAGMA_OPERATOR },
            { "_Alignas", cparse_Token_ALIGNAS },
            { "_Atomic", cparse_Token_ATOMIC },
            { "auto", cparse_Token_AUTO },
            { "_Bool", cparse_Token_BOOL },
            { "char", cparse_Token_CHAR },
            { "_Complex", cparse_Token_COMPLEX },
            { "__complex", cparse_Token_COMPLEX },
            { "__complex__", cparse_Token_COMPLEX },
            { "const", cparse_Token_CONST },
            { "__const", cparse_Token_CONST },
            { "__const__", cparse_Token_CONST },
            { "double", cparse_Token_DOUBLE },
            { "enum", cparse_Token_ENUM },
            { "extern", cparse_Token_EXTERN },
            { "float", cparse_Token_KEYWORD_FLOAT },
            { "_Imaginary", cparse_Token_IMAGINARY },
            { "inline", cparse_Token_INLINE },
            { "__forceinline", cparse_Token_INLINE },
            { "__inline", cparse_Token_INLINE },
            { "__inline__", cparse_Token_INLINE },
            { "int", cparse_Token_INT },
            { "long", cparse_Token_LONG },
            { "_Noreturn", cparse_Token_NORETURN },
            { "register", cparse_Token_REGISTER },
            { "restrict", cparse_Token_RESTRICT },
            { "__restrict", cparse_Token_RESTRICT },
            { "__restrict__", cparse_Token_RESTRICT },
            { "short", cparse_Token_SHORT },
            { "signed", cparse_Token_SIGNED },
            { "__signed", cparse_Token_SIGNED },
            { "__signed__", cparse_Token_SIGNED },
            { "static", cparse_Token_STATIC },
            { "struct", cparse_Token_STRUCT },
            { "_Thread_local", cparse_Token_THREAD_LOCAL },
            { "__thread", cparse_Token_THREAD_LOCAL },
            { "typedef", cparse_Token_TYPEDEF },
            { "union", cparse_Token_UNION },
            { "unsigned", cparse_Token_UNSIGNED },
            { "void", cparse_Token_VOID },
            { "volatile", cparse_Token_VOLATILE },
            { "__volatile", cparse_Token_VOLATILE },
            { "__volatile__", cparse_Token_VOLATILE },
            { "__attribute", cparse_Token_ATTRIBUTE },
            { "__attribute__", cparse_Token_ATTRIBUTE },
            { "__auto_type", cparse_Token_AUTO_TYPE },
            { "_Float16", cparse_Token_BUILTIN_TYPE },
            { "__builtin_ms_va_list", cparse_Token_BUILTIN_TYPE },
            { "__builtin_va_list", cparse_Token_BUILTIN_TYPE },
            { "__int128_t", cparse_Token_BUILTIN_TYPE },
            { "__uint128_t", cparse_Token_BUILTIN_TYPE },
            { "__cdecl", cparse_Token_CALLING_CONVENTION },
            { "__fastcall", cparse_Token_CALLING_CONVENTION },
            { "__pascal", cparse_Token_CALLING_CONVENTION },
            { "__regcall", cparse_Token_CALLING_CONVENTION },
            { "__stdcall", cparse_Token_CALLING_CONVENTION },
            { "__thiscall", cparse_Token_CALLING_CONVENTION },
            { "__vectorcall", cparse_Token_CALLING_CONVENTION },
            { "__declspec", cparse_Token_DECLSPEC },
            { "__int8", cparse_Token_INT8 },
            { "__int16", cparse_Token_INT16 },
            { "__int32", cparse_Token_INT32 },
            { "__int64", cparse_Token_INT64 },
            { "__int128", cparse_Token_INT128 },
            { "_Nonnull", cparse_Token_POINTER_QUALIFIER },
            { "_Null_unspecified", cparse_Token_POINTER_QUALIFIER },
            { "_Nullable", cparse_Token_POINTER_QUALIFIER },
            { "__ptr32", cparse_Token_POINTER_QUALIFIER },
            { "__ptr64", cparse_Token_POINTER_QUALIFIER },
            { "__sptr", cparse_Token_POINTER_QUALIFIER },
            { "__unaligned", cparse_Token_POINTER_QUALIFIER },
            { "__uptr", cparse_Token_POINTER_QUALIFIER },
            { "__w64", cparse_Token_POINTER_QUALIFIER },
            { "__typeof", cparse_Token_TYPEOF },
            { "__typeof__", cparse_Token_TYPEOF },
        };

        lexer.buffers[cparse__BUFFER_INDEX_KEYWORDS] = keywords[0].text;
        enum { KEYWORD_COUNT = sizeof keywords / sizeof keywords[0] };
        CPARSE_ASSERT(identifier_capacity > KEYWORD_COUNT);
        for (unsigned i = 0; i < KEYWORD_COUNT; i += 1) {
            const Keyword *keyword = &keywords[i];
            cparse_String name = { .start = keyword->text, .end = keyword->text };
            while (name.end < keyword->text + sizeof keyword->text && *name.end != 0) name.end += 1;
            unsigned name_byte_index = i * (unsigned)sizeof *keyword;
            lexer.identifiers[cparse__identifier_find(&lexer, name)] = (cparse_Identifier){
                .name.bits = name_byte_index << CPARSE_TOKEN_KIND_BITS | (unsigned)keyword->kind,
                .buffer_index_and_flags = (unsigned)cparse__BUFFER_INDEX_KEYWORDS << CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT | cparse_Identifier_Flag_UNKNOWN,
            };
        }
        lexer.identifier_count = KEYWORD_COUNT;
    }

    return lexer;
}


static _Bool cparse__skip_escape_sequence(cparse_Cursor *c) {
    CPARSE_ASSERT(*c->c == '\\');

    _Bool ok = 0;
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
            while (c->c < c->end && cparse__digit_value(*c->c) < 16) c->c += 1;
            ok = c->c > digits;
        } break;
        default: break;
    }

    return ok;
}

enum {
    cparse__Character_BLANK = 1 << 0,
    cparse__Character_IDENTIFIER_START = 1 << 1,
    cparse__Character_DIGIT = 1 << 2,
    cparse__Character_LONE_PUNCTUATOR = 1 << 3,
    cparse__Character_OPERATOR = 1 << 4,
    cparse__Character_OPERATOR_CAN_DOUBLE = 1 << 5,
    cparse__Character_OPERATOR_CAN_ASSIGN = 1 << 6,
};
#define CPARSE__LETTER cparse__Character_IDENTIFIER_START
static const unsigned char cparse__character_flags[256] = {
    [' '] = cparse__Character_BLANK,
    ['\t'] = cparse__Character_BLANK,
    ['\r'] = cparse__Character_BLANK,
    ['\n'] = cparse__Character_BLANK,
    ['\v'] = cparse__Character_BLANK,
    ['\f'] = cparse__Character_BLANK,

    ['a'] = CPARSE__LETTER, ['b'] = CPARSE__LETTER, ['c'] = CPARSE__LETTER, ['d'] = CPARSE__LETTER, ['e'] = CPARSE__LETTER, ['f'] = CPARSE__LETTER, ['g'] = CPARSE__LETTER,
    ['h'] = CPARSE__LETTER, ['i'] = CPARSE__LETTER, ['j'] = CPARSE__LETTER, ['k'] = CPARSE__LETTER, ['l'] = CPARSE__LETTER, ['m'] = CPARSE__LETTER, ['n'] = CPARSE__LETTER,
    ['o'] = CPARSE__LETTER, ['p'] = CPARSE__LETTER, ['q'] = CPARSE__LETTER, ['r'] = CPARSE__LETTER, ['s'] = CPARSE__LETTER, ['t'] = CPARSE__LETTER, ['u'] = CPARSE__LETTER,
    ['v'] = CPARSE__LETTER, ['w'] = CPARSE__LETTER, ['x'] = CPARSE__LETTER, ['y'] = CPARSE__LETTER, ['z'] = CPARSE__LETTER,

    ['A'] = CPARSE__LETTER, ['B'] = CPARSE__LETTER, ['C'] = CPARSE__LETTER, ['D'] = CPARSE__LETTER, ['E'] = CPARSE__LETTER, ['F'] = CPARSE__LETTER, ['G'] = CPARSE__LETTER,
    ['H'] = CPARSE__LETTER, ['I'] = CPARSE__LETTER, ['J'] = CPARSE__LETTER, ['K'] = CPARSE__LETTER, ['L'] = CPARSE__LETTER, ['M'] = CPARSE__LETTER, ['N'] = CPARSE__LETTER,
    ['O'] = CPARSE__LETTER, ['P'] = CPARSE__LETTER, ['Q'] = CPARSE__LETTER, ['R'] = CPARSE__LETTER, ['S'] = CPARSE__LETTER, ['T'] = CPARSE__LETTER, ['U'] = CPARSE__LETTER,
    ['V'] = CPARSE__LETTER, ['W'] = CPARSE__LETTER, ['X'] = CPARSE__LETTER, ['Y'] = CPARSE__LETTER, ['Z'] = CPARSE__LETTER,

    ['_'] = CPARSE__LETTER, ['$'] = CPARSE__LETTER,

    ['0'] = cparse__Character_DIGIT, ['1'] = cparse__Character_DIGIT, ['2'] = cparse__Character_DIGIT, ['3'] = cparse__Character_DIGIT, ['4'] = cparse__Character_DIGIT,
    ['5'] = cparse__Character_DIGIT, ['6'] = cparse__Character_DIGIT, ['7'] = cparse__Character_DIGIT, ['8'] = cparse__Character_DIGIT, ['9'] = cparse__Character_DIGIT,

    ['('] = cparse__Character_LONE_PUNCTUATOR,
    [')'] = cparse__Character_LONE_PUNCTUATOR,
    ['['] = cparse__Character_LONE_PUNCTUATOR,
    [']'] = cparse__Character_LONE_PUNCTUATOR,
    ['{'] = cparse__Character_LONE_PUNCTUATOR,
    ['}'] = cparse__Character_LONE_PUNCTUATOR,
    [','] = cparse__Character_LONE_PUNCTUATOR,
    [':'] = cparse__Character_LONE_PUNCTUATOR,
    [';'] = cparse__Character_LONE_PUNCTUATOR,
    ['?'] = cparse__Character_LONE_PUNCTUATOR,

    ['~'] = cparse__Character_OPERATOR,
    ['='] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_DOUBLE,
    ['!'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['%'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['*'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['/'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['^'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['&'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_DOUBLE | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['|'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_DOUBLE | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['+'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_DOUBLE | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['-'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_DOUBLE | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['<'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_DOUBLE | cparse__Character_OPERATOR_CAN_ASSIGN,
    ['>'] = cparse__Character_OPERATOR | cparse__Character_OPERATOR_CAN_DOUBLE | cparse__Character_OPERATOR_CAN_ASSIGN,
};
#undef CPARSE__LETTER

static void cparse__skip_identifier(cparse_Cursor *c) {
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

    const char *at = c->c;
    if (cparse__character_flags[(unsigned char)*at] & cparse__Character_IDENTIFIER_START) {
        at += 1;
        const char *text_end = c->end;
        while (at < text_end && (cparse__character_flags[(unsigned char)*at] & (cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT))) at += 1;
        c->c = at;
    }
}

static unsigned cparse__identifier_find(const cparse_Lexer *l, cparse_String name) {
    CPARSE_ASSERT(l->identifier_capacity > 1);

    enum { IDENTIFIER = cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT };
    static const unsigned hash_start = 2166136261;

    unsigned hash = hash_start;
    for (const char *c = name.start; c < name.end; c += 1) {
        static const unsigned hash_multiplier = 16777619;
        hash = (hash ^ (unsigned char)*c) * hash_multiplier;
    }

    unsigned identifier_index = 1 + (unsigned)(((unsigned long long)hash * (l->identifier_capacity - 1)) >> 32);
    _Bool searching = 1;
    unsigned identifier_capacity = l->identifier_capacity;
    for (unsigned probe_number = 0; searching && probe_number < identifier_capacity; probe_number += 1) {
        cparse_Identifier identifier = l->identifiers[identifier_index];
        _Bool is_empty = identifier.name.bits == 0;
        _Bool name_matches = 0;

        if (!is_empty) {
            const char *a = l->buffers[identifier.buffer_index_and_flags >> CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT] + cparse_token_byte_index(identifier.name);
            const char *b = name.start;
            while (b < name.end && *a == *b) {
                a += 1;
                b += 1;
            }
            _Bool macro_name_has_ended = !(cparse__character_flags[(unsigned char)*a] & IDENTIFIER);
            name_matches = b == name.end && macro_name_has_ended;
        }

        searching = !is_empty && !name_matches;
        if (searching) identifier_index = identifier_index + 1 < identifier_capacity ? identifier_index + 1 : 1;
    }
    CPARSE_ASSERT(!searching);

    return identifier_index;
}


static _Bool cparse__table_has_space(unsigned count, unsigned capacity) {
    enum { LOAD_PERCENT_MAX = 70 };
    return (count + 1ull) * 100 <= capacity * (unsigned long long)LOAD_PERCENT_MAX;
}

static inline cparse_Token_Kind cparse__token_kind_join(cparse_Token_Kind kind, cparse_Token_Flags flags) {
    return (cparse_Token_Kind)((unsigned)kind | (unsigned)flags);
}

static _Bool cparse__lex_text(cparse_Lexer *l) {
    enum { IDENTIFIER = cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT };

    cparse_Cursor *c = &l->stack[l->depth];
    const char *at = c->c;
    cparse_Token_Kind kind = cparse_Token_ERROR;
    cparse_Token_Flags prefix = 0;
    cparse_Error_Kind error = cparse_Error_NONE;
    const char *start = 0;
    const char *stop = 0;

    static const unsigned long long ROUND_COUNT_MAX = (unsigned long long)CPARSE_TOKEN_BYTE_INDEX_MAX * CPARSE_EXPANSION_STACK_DEPTH;
    for (unsigned long long round = 0; round < ROUND_COUNT_MAX && kind == cparse_Token_ERROR && error == cparse_Error_NONE; round += 1) {
        _Bool is_blank = 1;
        const char *blank_end_max = c->end;
        for (const char *blank = at; blank < blank_end_max && is_blank; blank += 1) {
            is_blank = cparse__character_flags[(unsigned char)*blank] & cparse__Character_BLANK;
            if (!is_blank && *blank == '\\') is_blank = blank[1] != '\\';
            if (is_blank) at = blank + 1;
        }

        start = at;
        unsigned char character_flags = at < c->end ? cparse__character_flags[(unsigned char)*at] : 0;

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

        _Bool starts_decimal = at < c->end && *at == '.' && cparse__is_digit(at[1]);
        if (character_flags & cparse__Character_IDENTIFIER_START) {
            at += 1;
            while (at < c->end && (cparse__character_flags[(unsigned char)*at] & IDENTIFIER)) at += 1;

            _Bool is_before_quote = *at == '"' || *at == '\'';
            if (is_before_quote) {
                _Bool utf8_prefix = at - start == 2 && start[0] == 'u' && start[1] == '8';
                if (utf8_prefix) prefix = cparse_Token_Flag_PREFIX_UTF8;
                _Bool is_one_character = at - start == 1;
                _Bool utf16_prefix = is_one_character && *start == 'u';
                if (utf16_prefix) prefix = cparse_Token_Flag_PREFIX_UTF16;
                _Bool utf32_prefix = is_one_character && *start == 'U';
                if (utf32_prefix) prefix = cparse_Token_Flag_PREFIX_UTF32;
                _Bool wide_prefix = is_one_character && *start == 'L';
                if (wide_prefix) prefix = cparse_Token_Flag_PREFIX_WIDE;
            }

            if (prefix == 0) {
                c->c = at;
                kind = cparse_Token_IDENTIFIER;
                stop = at;
            }
        } else if (character_flags & cparse__Character_LONE_PUNCTUATOR) {
            c->c = at + 1;
            kind = (cparse_Token_Kind)*at;
            stop = at + 1;
        } else if (at >= c->end || *at == 0) {
            c->c = at;
            if (c->open_if_count > 0) {
                error = cparse_Error_IF_NOT_CLOSED;
            } else if (l->depth > 0 && c->kind == cparse_Cursor_Kind_FILE) {
                l->depth -= 1;
                c = &l->stack[l->depth];
                at = c->c;
            } else {
                kind = cparse_Token_END_OK;
                stop = at;
            }
        } else if (*at == '/' && at[1] == '/') {
            c->c = at;
            cparse__skip_to_newline(c);
            at = c->c;
            if (l->flags & cparse_Flag_PARSE_COMMENTS) {
                kind = cparse_Token_COMMENT;
                start += 2;
                stop = at;
            }
        } else if (*at == '/' && at[1] == '*') {
            at += 2;
            c->c = at;
            at += cparse__block_comment_size(at, c->end);
            if (at >= c->end || *at == 0) {
                error = cparse_Error_COMMENT_NOT_CLOSED;
            } else {
                stop = at;
                at += 2;
                c->c = at;
                if (l->flags & cparse_Flag_PARSE_COMMENTS) {
                    kind = cparse_Token_COMMENT;
                    start += 2;
                }
            }
        } else if (character_flags & cparse__Character_OPERATOR) {
            char operator = *at;
            _Bool doubled = at[1] == operator && (character_flags & cparse__Character_OPERATOR_CAN_DOUBLE);
            _Bool is_arrow = operator == '-' && at[1] == '>';
            at += 1 + (doubled || is_arrow);
            _Bool is_shift = operator == '<' || operator == '>';
            _Bool is_single_or_shift = !doubled || is_shift;
            _Bool can_assign = (character_flags & cparse__Character_OPERATOR_CAN_ASSIGN) && is_single_or_shift;
            _Bool assignment = can_assign && !is_arrow && *at == '=';
            at += assignment;

            c->c = at;
            kind = (cparse_Token_Kind)(operator + doubled * (int)cparse_Token__DOUBLED + assignment * (int)cparse_Token__THEN_EQUALS);
            if (is_arrow) kind = cparse_Token_ARROW;
            stop = at;
        } else if ((character_flags & cparse__Character_DIGIT) || starts_decimal) {
            _Bool is_zero = *at == '0';
            const char *digit = at + 1;
            while (!is_zero && digit < c->end && (cparse__character_flags[(unsigned char)*digit] & cparse__Character_DIGIT)) digit += 1;

            _Bool is_plain_integer = *at != '.' && !(cparse__character_flags[(unsigned char)*digit] & IDENTIFIER) && *digit != '.';
            if (is_plain_integer) {
                c->c = digit;
                kind = cparse__token_kind_join(cparse_Token_INTEGER, is_zero ? cparse_Token_Flag_BASE_8 : cparse_Token_Flag_BASE_10);
                stop = digit;
            } else {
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

                c->c = at;
                kind = cparse__token_kind_join(cparse_Token_INTEGER, cparse_Token_Flag_BASE_10);
                unsigned base = 10;
                if (*at == '0') switch (at[1] | 0x20) {
                    case 'b': base = 2;  kind = cparse__token_kind_join(cparse_Token_INTEGER, cparse_Token_Flag_BASE_2);  c->c += 2; break;
                    case 'x': base = 16; kind = cparse__token_kind_join(cparse_Token_INTEGER, cparse_Token_Flag_BASE_16); c->c += 2; break;
                    case '.': break; // decimal fraction, as in 0.5
                    default:  base = 8;  kind = cparse__token_kind_join(cparse_Token_INTEGER, cparse_Token_Flag_BASE_8);  c->c += 1; break;
                }

                const char *digits = c->c;
                while (c->c < c->end && cparse__digit_value(*c->c) < base) c->c += 1;

                // NOTE(felix): 0 is a complete octal constant, and a decimal like .5 can have no digits before the decimal point.
                _Bool base_has_prefix = base == 2 || base == 16;
                _Bool is_prefix_without_digits = c->c == digits && base_has_prefix;
                _Bool is_digit_invalid_for_base = cparse__is_digit(*c->c);
                if (is_prefix_without_digits) error = cparse_Error_NUMBER_DIGITS_MISSING;
                else if (is_digit_invalid_for_base) error = cparse_Error_NUMBER_DIGIT_INVALID;

                _Bool has_fraction = base == 10 && *c->c == '.';
                if (has_fraction) {
                    c->c += 1;
                    while (c->c < c->end && cparse__is_digit(*c->c)) c->c += 1;
                }

                _Bool has_exponent = base == 10 && (*c->c | 0x20) == 'e';
                if (has_exponent) {
                    const char *exponent_digits = c->c + 1;
                    exponent_digits += *exponent_digits == '+' || *exponent_digits == '-';
                    if (cparse__is_digit(*exponent_digits)) {
                        c->c = exponent_digits;
                        while (c->c < c->end && cparse__is_digit(*c->c)) c->c += 1;
                    } else {
                        error = cparse_Error_NUMBER_EXPONENT_MISSING;
                    }
                }

                stop = c->c;
                _Bool floating = has_fraction || has_exponent;
                if (floating) kind = cparse_Token_FLOAT;
                enum { SUFFIX_COUNT_MAX = 3 };
                _Bool suffix_ok = 1;
                _Bool has_suffix = error == cparse_Error_NONE;
                for (int suffix_number = 0; has_suffix && suffix_number < SUFFIX_COUNT_MAX; suffix_number += 1) {
                    char lowercase = *c->c | 0x20;
                    _Bool is_float = lowercase == 'f';
                    _Bool is_unsigned = lowercase == 'u';
                    _Bool is_long_long = lowercase == 'l' && c->c[1] == *c->c;
                    _Bool is_long = lowercase == 'l' && !is_long_long;
                    char b_in_same_case = 'B' | (*c->c & 0x20);
                    _Bool is_bit_precise = lowercase == 'w' && c->c[1] == b_in_same_case;

                    has_suffix = is_float || is_unsigned || is_long || is_long_long || is_bit_precise;
                    c->c += has_suffix + (is_long_long || is_bit_precise);

                    if (has_suffix && floating) {
                        _Bool suffix_is_known = is_float || is_long;
                        suffix_ok = suffix_ok && kind == cparse_Token_FLOAT && suffix_is_known;
                        kind = is_float ? cparse_Token_FLOAT_SUFFIX_FLOAT : cparse_Token_FLOAT_SUFFIX_LONG;
                    } else if (has_suffix) {
                        cparse_Token_Flags flags = (cparse_Token_Flags)kind;
                        _Bool has_size_already = !!(flags & cparse_Token_Flag_SUFFIX_SIZE_MASK);
                        _Bool is_repeated = is_unsigned ? !!(flags & cparse_Token_Flag_SUFFIX_UNSIGNED) : has_size_already;
                        suffix_ok = suffix_ok && !is_float && !is_repeated;

                        cparse_Token_Flags suffix = 0;
                        if (is_unsigned) suffix = cparse_Token_Flag_SUFFIX_UNSIGNED;
                        if (is_long) suffix = cparse_Token_Flag_SUFFIX_LONG;
                        if (is_long_long) suffix = cparse_Token_Flag_SUFFIX_LONG_LONG;
                        if (is_bit_precise) suffix = cparse_Token_Flag_SUFFIX_BIT_PRECISE_INT;
                        kind = cparse__token_kind_join(kind, suffix);
                    }
                }
                if (!suffix_ok) error = cparse_Error_NUMBER_SUFFIX_INVALID;
            }
        } else if (*at == '.') {
            _Bool is_ellipsis = at[1] == '.' && at[2] == '.';
            c->c = at + 1 + 2 * is_ellipsis;
            kind = is_ellipsis ? cparse_Token_ELLIPSIS : cparse_Token_DOT;
            stop = c->c;
        } else if (*at == '"') {
            c->c = at + 1;
            _Bool escape_ok = 1;
            unsigned long long string_size_max = (unsigned long long)(c->end - at);
            for (unsigned long long i = 0; i < string_size_max && escape_ok && c->c < c->end && *c->c != 0 && *c->c != '"' && !cparse__is_newline(c->c); i += 1) {
                if (*c->c == '\\') {
                    unsigned line_continuation_size = cparse__line_continuation_size(c->c);
                    if (line_continuation_size > 0) c->c += line_continuation_size;
                    else escape_ok = cparse__skip_escape_sequence(c);
                } else c->c += 1;
            }

            if (!escape_ok) {
                error = cparse_Error_ESCAPE_INVALID;
            } else if (c->c >= c->end || *c->c != '"') {
                error = cparse_Error_STRING_NOT_CLOSED;
            } else {
                kind = cparse__token_kind_join(cparse_Token_STRING, prefix);
                start = at + 1;
                stop = c->c;
                c->c += 1;
            }
        } else if (*at == '\'') {
            _Bool has_character = at[1] != 0 && at[2] != 0;
            c->c = at + has_character;
            _Bool is_escape = has_character && at[1] == '\\';
            _Bool escape_ok = !is_escape || cparse__skip_escape_sequence(c);
            stop = is_escape ? c->c : at + 2;

            if (!escape_ok) {
                error = cparse_Error_ESCAPE_INVALID;
            } else if (!has_character || *stop != '\'') {
                error = cparse_Error_CHARACTER_NOT_CLOSED;
            } else {
                c->c = stop + 1;
                kind = cparse__token_kind_join(cparse_Token_CHARACTER, prefix);
                start = at + 1;
            }
        } else if (*at == '#') {
            // If we find non-whitespace between this and the last newline, this is a punctuator, not a preprocessor directive.
            _Bool is_directive = c->kind == cparse_Cursor_Kind_FILE;
            for (const char *back = at - 1; is_directive && back >= c->start && *back != '\n'; back -= 1) {
                is_directive = *back == ' ' || *back == '\t';
            }

            c->c = at + 1;
            if (is_directive) cparse__skip_horizontal_whitespace(c);
            const char *directive = c->c;
            if (is_directive) cparse__skip_identifier(c);
            const char *directive_end = c->c;

            _Bool is_line_number = cparse__is_digit(*directive);

            cparse_Cursor operand = *c;
            char after_slash = *directive == '/' ? directive[1] : 0;
            _Bool is_comment = after_slash == '/' || after_slash == '*';
            _Bool is_empty = c->c >= c->end || *directive == 0 || cparse__is_newline(directive) || is_comment;
            cparse__skip_horizontal_whitespace(&operand);
            cparse_String macro_name = { .start = operand.c };
            cparse__skip_identifier(&operand);
            macro_name.end = operand.c;

            _Bool has_name = directive_end > directive || is_line_number;
            if (is_directive && !is_empty && has_name) cparse__skip_to_newline(c);

            start = directive;
            stop = directive_end;
            if (!is_directive) {
                kind = (cparse_Token_Kind)*at;
                start = at;
                stop = at + 1;
            } else if (is_empty) {
                at = directive;
            } else if (!has_name) {
                error = cparse_Error_DIRECTIVE_NAME_MISSING;
            } else if (cparse__string_equals(directive, directive_end, "define")) {
                kind = cparse_Token_DEFINE;
                start = macro_name.start;
                stop = macro_name.end;
            } else if (cparse__string_equals(directive, directive_end, "elif")) {
                kind = cparse_Token_ELIF;
            } else if (cparse__string_equals(directive, directive_end, "else")) {
                kind = cparse_Token_ELSE;
            } else if (cparse__string_equals(directive, directive_end, "endif")) {
                kind = cparse_Token_ENDIF;
            } else if (cparse__string_equals(directive, directive_end, "error")) {
                kind = cparse_Token_ERROR_DIRECTIVE;
            } else if (cparse__string_equals(directive, directive_end, "if")) {
                kind = cparse_Token_IF;
            } else if (cparse__string_equals(directive, directive_end, "ifdef")) {
                kind = cparse_Token_IFDEF;
            } else if (cparse__string_equals(directive, directive_end, "ifndef")) {
                kind = cparse_Token_IFNDEF;
            } else if (cparse__string_equals(directive, directive_end, "import")) {
                kind = cparse_Token_IMPORT;
            } else if (cparse__string_equals(directive, directive_end, "include")) {
                kind = cparse_Token_INCLUDE;
            } else if (cparse__string_equals(directive, directive_end, "include_next")) {
                kind = cparse_Token_INCLUDE_NEXT;
            } else if (is_line_number || cparse__string_equals(directive, directive_end, "line")) {
                kind = cparse_Token_LINE;
            } else if (cparse__string_equals(directive, directive_end, "pragma")) {
                kind = cparse_Token_PRAGMA;
            } else if (cparse__string_equals(directive, directive_end, "undef")) {
                kind = cparse_Token_UNDEF;
            } else if (cparse__string_equals(directive, directive_end, "warning")) {
                kind = cparse_Token_WARNING;
            } else {
                error = cparse_Error_DIRECTIVE_UNKNOWN;
            }

            _Bool is_pragma_with_macros = l->identifiers != 0 && kind == cparse_Token_PRAGMA;
            _Bool is_pack = is_pragma_with_macros && cparse__string_equals(macro_name.start, macro_name.end, "pack");
            _Bool saves_macro = is_pragma_with_macros && cparse__string_equals(macro_name.start, macro_name.end, "push_macro");
            _Bool restores_macro = is_pragma_with_macros && cparse__string_equals(macro_name.start, macro_name.end, "pop_macro");
            if (saves_macro || restores_macro) {
                cparse__skip_horizontal_whitespace(&operand);
                _Bool operand_ok = operand.c < c->c && *operand.c == '(';
                operand.c += operand_ok;
                cparse__skip_horizontal_whitespace(&operand);
                operand_ok = operand_ok && *operand.c == '"';
                operand.c += operand_ok;

                macro_name.start = operand.c;
                cparse__skip_identifier(&operand);
                macro_name.end = operand.c;

                operand_ok = operand_ok && macro_name.start < macro_name.end && *operand.c == '"';
                operand.c += operand_ok;
                cparse__skip_horizontal_whitespace(&operand);
                operand_ok = operand_ok && *operand.c == ')';
                if (!operand_ok) error = cparse_Error_PRAGMA_MACRO_INVALID;
            }

            if (is_pack) {
                cparse__skip_horizontal_whitespace(&operand);
                _Bool pack_ok = operand.c < c->c && *operand.c == '(';
                operand.c += pack_ok;
                _Bool has_word = 0;
                _Bool has_number = 0;
                _Bool has_ended = 0;

                unsigned long long operand_size_max = (unsigned long long)(c->c - operand.start);
                for (unsigned long long i = 0; pack_ok && !has_ended && i < operand_size_max; i += 1) {
                    cparse__skip_horizontal_whitespace(&operand);
                    const char *word = operand.c;
                    if (cparse__is_digit(*word)) {
                        unsigned number = 0;
                        for (; operand.c < operand.end && cparse__is_digit(*operand.c) && number <= 16; operand.c += 1) number = number * 10 + cparse__digit_value(*operand.c);
                        pack_ok = !has_number && 0 < number && number <= 16 && (number & (number - 1)) == 0;
                        if (pack_ok) {
                            l->pack_bits = 0;
                            for (unsigned alignment_left = number; alignment_left > 0; alignment_left /= 2) l->pack_bits += 1;
                        }
                        has_number = 1;
                    } else if (*word != '$' && (cparse__character_flags[(unsigned char)*word] & cparse__Character_IDENTIFIER_START)) {
                        cparse__skip_identifier(&operand);
                        _Bool pushes = cparse__string_equals(word, operand.c, "push");
                        _Bool pops = cparse__string_equals(word, operand.c, "pop");
                        if (pushes) {
                            pack_ok = l->saved_pack_count < CPARSE_PACK_DEPTH_MAX;
                            if (pack_ok) {
                                l->saved_pack_bits[l->saved_pack_count] = l->pack_bits;
                                l->saved_pack_count += 1;
                            }
                        } else if (pops && l->saved_pack_count > 0) {
                            l->saved_pack_count -= 1;
                            l->pack_bits = l->saved_pack_bits[l->saved_pack_count];
                        }
                        has_word = 1;
                    }
                    cparse__skip_horizontal_whitespace(&operand);
                    has_ended = *operand.c == ')';
                    _Bool ends_or_continues = has_ended || *operand.c == ',';
                    pack_ok = pack_ok && ends_or_continues;
                    operand.c += pack_ok;
                }

                if (!pack_ok) error = cparse_Error_PRAGMA_PACK_INVALID;
                if (pack_ok && !has_word && !has_number) l->pack_bits = 0;
            }

            _Bool sets_macro = kind == cparse_Token_DEFINE || kind == cparse_Token_UNDEF;
            if (sets_macro && macro_name.start == macro_name.end) error = cparse_Error_MACRO_NAME_MISSING;

            _Bool sets_stored_macro = l->identifiers != 0 && sets_macro;
            _Bool changes_macros = sets_stored_macro || saves_macro || restores_macro;
            _Bool uses_identifier_table = error == cparse_Error_NONE && changes_macros;
            if (uses_identifier_table) {
                unsigned identifier_index = cparse__identifier_find(l, macro_name);
                cparse_Identifier *identifier = &l->identifiers[identifier_index];
                _Bool is_new = identifier->name.bits == 0;
                _Bool has_space = !is_new || cparse__table_has_space(l->identifier_count, l->identifier_capacity);
                _Bool memory_has_space = !saves_macro || l->generated_text_capacity - l->generated_text_size > sizeof(cparse_Saved_Macro);
                unsigned long long name_byte_index = (unsigned long long)(macro_name.start - c->start);

                if (name_byte_index > CPARSE_TOKEN_BYTE_INDEX_MAX) error = cparse_Error_FILE_TOO_LARGE;
                else if (!has_space) error = cparse_Error_IDENTIFIERS_FULL;
                else if (!memory_has_space) error = cparse_Error_SAVED_MACROS_FULL;

                _Bool table_ok = error == cparse_Error_NONE;
                _Bool writes_identifier = sets_macro || is_new;
                if (table_ok && writes_identifier) {
                    _Bool is_define = kind == cparse_Token_DEFINE;
                    unsigned flags = is_define ? cparse_Identifier_Flag_DEFINED : 0;
                    if (!sets_macro) flags |= cparse_Identifier_Flag_UNKNOWN;
                    identifier->buffer_index_and_flags = c->buffer_index << CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT | flags;
                    cparse_Token_Kind name_kind = is_new ? cparse_Token_IDENTIFIER : cparse_token_kind(identifier->name);
                    identifier->name.bits = (unsigned)name_byte_index << CPARSE_TOKEN_KIND_BITS | (unsigned)name_kind;
                    l->identifier_count += is_new;
                }

                if (table_ok && saves_macro) {
                    l->generated_text_capacity -= (unsigned)sizeof(cparse_Saved_Macro);
                    l->saved_macro_count += 1;
                    cparse_Saved_Macro *saved_macros = (cparse_Saved_Macro *)(void *)(l->generated_text + l->generated_text_capacity);
                    saved_macros[0] = (cparse_Saved_Macro){ .identifier = *identifier, .identifier_index = identifier_index };
                }

                if (table_ok && restores_macro) {
                    cparse_Saved_Macro *saved_macros = (cparse_Saved_Macro *)(void *)(l->generated_text + l->generated_text_capacity);
                    unsigned saved_macro_index = 0;
                    while (saved_macro_index < l->saved_macro_count && saved_macros[saved_macro_index].identifier_index != identifier_index) saved_macro_index += 1;

                    _Bool was_saved = saved_macro_index < l->saved_macro_count;
                    if (was_saved) {
                        *identifier = saved_macros[saved_macro_index].identifier;
                        for (unsigned i = saved_macro_index; i > 0; i -= 1) saved_macros[i] = saved_macros[i - 1];
                        l->generated_text_capacity += (unsigned)sizeof(cparse_Saved_Macro);
                        l->saved_macro_count -= 1;
                    }
                }

                if (sets_macro) {
                    kind = cparse_Token_ERROR;
                    at = c->c;
                }
            }
        } else {
            c->c = at;
            error = cparse_Error_CHARACTER_UNEXPECTED;
        }
    }

    unsigned long long start_byte_index = (unsigned long long)(start - c->start);
    if (error == cparse_Error_NONE && start_byte_index > CPARSE_TOKEN_BYTE_INDEX_MAX) error = cparse_Error_FILE_TOO_LARGE;

    cparse_Token token = {0};
    unsigned token_end_byte_index = 0;
    if (error == cparse_Error_NONE) {
        token.bits = (unsigned)start_byte_index << CPARSE_TOKEN_KIND_BITS | (unsigned)kind;
        token_end_byte_index = (unsigned)(stop - c->start);
        l->token_buffer_index = c->buffer_index;
    } else {
        cparse__lexer_error(l, error);
    }
    l->token = token;
    l->token_end_byte_index = token_end_byte_index;
    return error == cparse_Error_NONE && kind != cparse_Token_END_OK;
}

static _Bool cparse__token_is_conditional(cparse_Token_Kind kind) {
    _Bool opens = kind == cparse_Token_IF || kind == cparse_Token_IFDEF || kind == cparse_Token_IFNDEF;
    return opens || kind == cparse_Token_ELIF || kind == cparse_Token_ELSE || kind == cparse_Token_ENDIF;
}

static _Bool cparse__token_is_name(cparse_Token_Kind kind) {
    _Bool is_keyword = cparse_Token__KEYWORD_FIRST <= kind && kind <= cparse_Token__KEYWORD_LAST;
    _Bool is_declaration_keyword = cparse_Token__DECLARATION_KEYWORD_FIRST <= kind && kind <= cparse_Token__DECLARATION_KEYWORD_LAST;
    return kind == cparse_Token_IDENTIFIER || is_keyword || is_declaration_keyword;
}

static _Bool cparse__token_is_quoted(cparse_Token_Kind kind) {
    _Bool is_string = kind >= cparse_Token_STRING && kind <= cparse_Token__STRING_LAST;
    _Bool is_character = kind >= cparse_Token_CHARACTER && kind <= cparse_Token__CHARACTER_LAST;
    return is_string || is_character;
}

static const cparse__Macro_Token cparse__macro_token_end = { .token.bits = (unsigned)cparse_Token_END_OK };

typedef struct {
    const char *parameters;
    const char *body;
    unsigned parameter_count;
    _Bool has_parameters;
    _Bool is_variadic;
} cparse__Definition;

static cparse__Definition cparse__definition_get(const cparse_Lexer *l, unsigned identifier_index) {
    cparse_Identifier identifier = l->identifiers[identifier_index];
    const char *buffer = l->buffers[identifier.buffer_index_and_flags >> CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT];
    const char *end_max = buffer + CPARSE_TOKEN_BYTE_INDEX_MAX;
    cparse_Cursor name = { .c = buffer + cparse_token_byte_index(identifier.name), .end = end_max };
    cparse__skip_identifier(&name);

    cparse__Definition definition = { .body = name.c, .has_parameters = *name.c == '(' };
    if (definition.has_parameters) {
        definition.parameters = name.c + 1;
        _Bool is_empty = 1;
        const char *c = definition.parameters;
        for (; c < end_max && *c != ')' && *c != 0; c += 1) {
            definition.parameter_count += *c == ',';
            definition.is_variadic = definition.is_variadic || *c == '.';
            _Bool is_blank = *c == ' ' || *c == '\t';
            is_empty = is_empty && is_blank;
        }
        definition.parameter_count += !is_empty;
        definition.body = c + (*c == ')');
    }

    return definition;
}

static void cparse__argument_token_push(cparse_Lexer *l, cparse__Macro_Token token) {
    _Bool has_space = l->argument_token_count < l->finished_arguments_token_index;
    if (has_space) {
        l->argument_tokens[l->argument_token_count] = token;
        l->argument_token_count += 1;
    } else cparse__lexer_error(l, cparse_Error_MACRO_ARGUMENTS_FULL);
}

static unsigned cparse__arguments_finish(cparse_Lexer *l, unsigned first_token_index) {
    unsigned argument_token_count = l->argument_token_count;
    while (argument_token_count > first_token_index) {
        argument_token_count -= 1;
        l->finished_arguments_token_index -= 1;
        l->argument_tokens[l->finished_arguments_token_index] = l->argument_tokens[argument_token_count];
    }
    l->argument_token_count = argument_token_count;
    return l->finished_arguments_token_index;
}

static void cparse__cursor_pop(cparse_Lexer *l) {
    unsigned arguments_end_token_index = l->stack[l->depth].arguments_end_token_index;
    if (arguments_end_token_index != 0) l->finished_arguments_token_index = arguments_end_token_index;
    l->depth -= 1;
}

static void cparse__cursor_push(cparse_Lexer *l, cparse_Cursor cursor) {
    _Bool stack_has_space = l->depth + 1 < CPARSE_EXPANSION_STACK_DEPTH;
    if (stack_has_space) {
        l->depth += 1;
        l->stack[l->depth] = cursor;
    } else cparse__lexer_error(l, cparse_Error_EXPANSION_STACK_FULL);
}

static cparse_String cparse__macro_token_spelling(const cparse_Lexer *l, cparse__Macro_Token token) {
    const char *buffer = l->buffers[token.buffer_index_and_flags >> CPARSE__MACRO_TOKEN_BUFFER_INDEX_SHIFT];
    cparse_String spelling = cparse_token_string(buffer, token.token);
    cparse_Token_Kind kind = cparse_token_kind(token.token);

    if (cparse__token_is_quoted(kind)) {
        cparse_Token_Flags prefix = (cparse_Token_Flags)kind & cparse_Token_Flag_PREFIX_MASK;
        unsigned prefix_size = prefix != 0;
        if (prefix == cparse_Token_Flag_PREFIX_UTF8) prefix_size = 2;
        spelling.start -= prefix_size + 1;
        spelling.end += 1;
    } else if (kind >= cparse_Token_STRING) {
        enum { SUFFIX = cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT };
        const char *end_max = buffer + CPARSE_TOKEN_BYTE_INDEX_MAX;
        while (spelling.end < end_max && (cparse__character_flags[(unsigned char)*spelling.end] & SUFFIX)) spelling.end += 1;
    }

    return spelling;
}

static void cparse__generated_text_push(cparse_Lexer *l, char c) {
    _Bool has_space = l->generated_text_size + 1 < l->generated_text_capacity;
    if (has_space) {
        l->generated_text[l->generated_text_size] = c;
        l->generated_text_size += 1;
        l->generated_text[l->generated_text_size] = 0;
    } else cparse__lexer_error(l, cparse_Error_GENERATED_TEXT_FULL);
}

static cparse__Macro_Token cparse__lex_text_with_space(cparse_Lexer *l) {
    int depth_before = l->depth;
    const char *before = l->stack[l->depth].c;
    if (l->error.kind == 0) (void)cparse__lex_text(l);

    _Bool space_before = l->depth != depth_before;
    if (!space_before) {
        const char *text_end = l->stack[l->depth].end;
        while (before < text_end && *before == '\\' && cparse__line_continuation_size(before) > 0) {
            unsigned continuation_size = cparse__line_continuation_size(before);
            before += 1;
            before += continuation_size - 1;
        }
        char after_slash = *before == '/' ? before[1] : 0;
        _Bool is_comment = after_slash == '/' || after_slash == '*';
        space_before = (cparse__character_flags[(unsigned char)*before] & cparse__Character_BLANK) || is_comment;
    }

    unsigned flags = space_before ? cparse__Macro_Token_Flag_SPACE_BEFORE : 0;
    const cparse_Cursor *cursor = &l->stack[l->depth];
    cparse__Macro_Token token = {
        .token = l->token,
        .buffer_index_and_flags = cursor->buffer_index << CPARSE__MACRO_TOKEN_BUFFER_INDEX_SHIFT | flags,
    };
    if (l->error.kind != 0) token = cparse__macro_token_end;
    return token;
}

static _Bool cparse__macro_is_defined(const cparse_Lexer *l, cparse_String name) {
    cparse_Identifier identifier = l->identifiers[cparse__identifier_find(l, name)];
    _Bool is_known = identifier.name.bits != 0 && !(identifier.buffer_index_and_flags & cparse_Identifier_Flag_UNKNOWN);
    _Bool is_defined = !!(identifier.buffer_index_and_flags & cparse_Identifier_Flag_DEFINED);

    if (!is_known && l->answer_user_data != 0) {
        static const char defined[] = "defined";
        cparse_String question = { .start = defined, .end = defined + sizeof defined - 1 };
        is_defined = CPARSE_ANSWER(l->answer_user_data, l, question, name) != 0;
    }

    return is_defined;
}

static void cparse__token_read_again(cparse_Lexer *l, cparse__Macro_Token token) {
    l->has_token_to_read_again = 1;
    l->token_to_read_again = token;
    l->token_to_read_again_end_byte_index = l->token_end_byte_index;
}

typedef struct {
    unsigned long long bits;
    _Bool is_unsigned;
} cparse__Condition_Number;

typedef struct {
    cparse_Token_Kind operator;
    unsigned precedence;
    cparse__Condition_Number left;
    cparse__Condition_Number middle;
    _Bool was_used;
} cparse__Condition_Operator;

enum {
    cparse__Precedence_NONE,
    cparse__Precedence_COMMA,
    cparse__Precedence_ASSIGN,
    cparse__Precedence_TERNARY,
    cparse__Precedence_OR,
    cparse__Precedence_AND,
    cparse__Precedence_BIT_OR,
    cparse__Precedence_XOR,
    cparse__Precedence_BIT_AND,
    cparse__Precedence_EQUALITY,
    cparse__Precedence_COMPARE,
    cparse__Precedence_SHIFT,
    cparse__Precedence_ADD,
    cparse__Precedence_MULTIPLY,
    cparse__Precedence_PREFIX,
};

static const unsigned char cparse__infix_precedence[cparse_Token__VALUE_COUNT] = {
    [','] = cparse__Precedence_COMMA,

    ['='] = cparse__Precedence_ASSIGN,
    [cparse_Token_BIT_AND_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_BIT_OR_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_DIVIDE_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_LEFT_SHIFT_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_MINUS_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_MODULO_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_MULTIPLY_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_PLUS_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_RIGHT_SHIFT_ASSIGN] = cparse__Precedence_ASSIGN,
    [cparse_Token_XOR_ASSIGN] = cparse__Precedence_ASSIGN,

    ['?'] = cparse__Precedence_TERNARY,
    [cparse_Token_OR] = cparse__Precedence_OR,
    [cparse_Token_AND] = cparse__Precedence_AND,
    ['|'] = cparse__Precedence_BIT_OR,
    ['^'] = cparse__Precedence_XOR,
    ['&'] = cparse__Precedence_BIT_AND,

    [cparse_Token_EQUALITY_CHECK] = cparse__Precedence_EQUALITY,
    [cparse_Token_NOT_EQUALS] = cparse__Precedence_EQUALITY,

    ['<'] = cparse__Precedence_COMPARE,
    ['>'] = cparse__Precedence_COMPARE,
    [cparse_Token_LESS_THAN_OR_EQUAL] = cparse__Precedence_COMPARE,
    [cparse_Token_GREATER_THAN_OR_EQUAL] = cparse__Precedence_COMPARE,

    [cparse_Token_LEFT_SHIFT] = cparse__Precedence_SHIFT,
    [cparse_Token_RIGHT_SHIFT] = cparse__Precedence_SHIFT,

    ['+'] = cparse__Precedence_ADD,
    ['-'] = cparse__Precedence_ADD,

    ['*'] = cparse__Precedence_MULTIPLY,
    ['/'] = cparse__Precedence_MULTIPLY,
    ['%'] = cparse__Precedence_MULTIPLY,
};

static cparse__Macro_Token cparse__lex_macro(cparse_Lexer *l, _Bool expands) {
    enum { SPACE_BEFORE = cparse__Macro_Token_Flag_SPACE_BEFORE };

    cparse__Macro_Token result = cparse__macro_token_end;

    _Bool searching = l->error.kind == 0;
    for (unsigned round = 0; searching && round < CPARSE_EXPANSION_ROUND_COUNT_MAX; round += 1) {
        cparse__Macro_Token token = cparse__macro_token_end;
        _Bool has_token = 1;
        unsigned expanded_token_index = 0;
        unsigned expanded_space_before = 0;
        cparse_Cursor *cursor = &l->stack[l->depth];
        if (l->has_token_to_read_again) {
            l->has_token_to_read_again = 0;
            l->token_end_byte_index = l->token_to_read_again_end_byte_index;
            token = l->token_to_read_again;
        } else if (cursor->kind == cparse_Cursor_Kind_FILE || cursor->kind == cparse_Cursor_Kind_CONDITION) {
            token = cparse__lex_text_with_space(l);
        } else if (cursor->kind == cparse_Cursor_Kind_ARGUMENT) {
            token = l->argument_tokens[cursor->argument_token_index];
            _Bool has_ended = cparse_token_kind(token.token) == cparse_Token_END_OK;
            cursor->argument_token_index += !has_ended;
            has_token = !has_ended || cursor->stops_at_end;
            if (!has_token) cparse__cursor_pop(l);
        } else {
            unsigned first_token_index = l->argument_token_count;
            _Bool is_pasted = 0;

            _Bool reading_operand = 1;
            unsigned long long body_size_left = (unsigned long long)(cursor->end - cursor->c);
            for (unsigned long long operand_number = 0; reading_operand && operand_number <= body_size_left; operand_number += 1) {
                cparse__Macro_Token operand = cparse__lex_text_with_space(l);

                cparse__Definition definition = {0};
                cparse_Token_Kind kind = cparse_token_kind(operand.token);
                if (kind == cparse_Token_IDENTIFIER || kind == '#') definition = cparse__definition_get(l, cursor->identifier_index);
                _Bool makes_string = kind == '#' && definition.has_parameters;
                unsigned space_before = operand.buffer_index_and_flags & SPACE_BEFORE;
                if (makes_string) operand = cparse__lex_text_with_space(l);

                unsigned parameter_number = 0;
                _Bool maybe_parameter = definition.parameter_count > 0 && cparse_token_kind(operand.token) == cparse_Token_IDENTIFIER;
                if (maybe_parameter) {
                    cparse_String name = cparse__macro_token_spelling(l, operand);
                    unsigned parameters_passed = 0;
                    const char *c = definition.parameters;
                    const char *parameters_end = definition.body;

                    while (parameter_number == 0 && c < parameters_end && *c != ')') {
                        cparse_Cursor parameter = { .c = c, .end = parameters_end };
                        cparse__skip_identifier(&parameter);
                        _Bool is_name = parameter.c > c;
                        _Bool is_unnamed_variadic = !is_name && *c == '.';
                        _Bool name_matches = is_unnamed_variadic && cparse__string_equals(name.start, name.end, "__VA_ARGS__");

                        if (is_name) {
                            const char *a = c;
                            const char *b = name.start;
                            while (a < parameter.c && b < name.end && *a == *b) {
                                a += 1;
                                b += 1;
                            }
                            name_matches = a == parameter.c && b == name.end;
                        }

                        parameters_passed += is_name || is_unnamed_variadic;
                        if (name_matches) parameter_number = parameters_passed;

                        c += 1;
                        if (is_name) c += (unsigned long long)(parameter.c - c);
                        if (is_name || is_unnamed_variadic) {
                            while (c < parameters_end && *c == '.') c += 1;
                        }
                    }
                }

                unsigned argument_token_index = cursor->macro_arguments_token_index;
                unsigned argument_token_capacity = l->argument_token_capacity;
                for (unsigned i = 1; i < parameter_number; i += 1) {
                    while (argument_token_index < argument_token_capacity && cparse_token_kind(l->argument_tokens[argument_token_index].token) != cparse_Token_END_OK) argument_token_index += 1;
                    argument_token_index += 1;
                }

                if (makes_string && parameter_number == 0) cparse__lexer_error(l, cparse_Error_MACRO_PARAMETER_MISSING);
                static const unsigned generated_text_buffer = cparse__BUFFER_INDEX_GENERATED_TEXT << CPARSE__MACRO_TOKEN_BUFFER_INDEX_SHIFT;
                if (makes_string && parameter_number != 0) {
                    cparse__generated_text_push(l, '"');
                    unsigned byte_index = l->generated_text_size;

                    for (unsigned i = argument_token_index; i < argument_token_capacity && cparse_token_kind(l->argument_tokens[i].token) != cparse_Token_END_OK; i += 1) {
                        cparse__Macro_Token argument_token = l->argument_tokens[i];
                        cparse_String spelling = cparse__macro_token_spelling(l, argument_token);

                        if (i > argument_token_index && (argument_token.buffer_index_and_flags & SPACE_BEFORE)) cparse__generated_text_push(l, ' ');
                        _Bool is_quoted = cparse__token_is_quoted(cparse_token_kind(argument_token.token));
                        for (const char *c = spelling.start; c < spelling.end; c += 1) {
                            _Bool needs_escape = *c == '"' || *c == '\\';
                            if (is_quoted && needs_escape) cparse__generated_text_push(l, '\\');
                            cparse__generated_text_push(l, *c);
                        }
                    }

                    cparse__generated_text_push(l, '"');
                    cparse__generated_text_push(l, ' ');
                    operand = (cparse__Macro_Token){
                        .token.bits = byte_index << CPARSE_TOKEN_KIND_BITS | (unsigned)cparse_Token_STRING,
                        .buffer_index_and_flags = generated_text_buffer | space_before,
                    };
                    parameter_number = 0;
                }

                cparse_Cursor next = *cursor;
                cparse__skip_horizontal_whitespace(&next);
                _Bool pastes_next = next.c + 1 < next.end && next.c[0] == '#' && next.c[1] == '#';
                if (pastes_next) cursor->c = next.c + 2;

                if (pastes_next || is_pasted) {
                    unsigned operand_token_index = l->argument_token_count;
                    if (parameter_number != 0) {
                        for (unsigned i = argument_token_index; i < argument_token_capacity && cparse_token_kind(l->argument_tokens[i].token) != cparse_Token_END_OK; i += 1) cparse__argument_token_push(l, l->argument_tokens[i]);
                    } else if (kind != cparse_Token_END_OK) cparse__argument_token_push(l, operand);

                    _Bool operand_is_empty = l->argument_token_count == operand_token_index;
                    _Bool has_left = is_pasted && operand_token_index > first_token_index;
                    cparse__Macro_Token *left = has_left ? &l->argument_tokens[operand_token_index - 1] : 0;
                    _Bool is_variadic_argument = definition.is_variadic && parameter_number == definition.parameter_count;
                    _Bool is_after_comma = has_left && is_variadic_argument && cparse_token_kind(left->token) == ',';

                    if (is_after_comma) l->argument_token_count -= operand_is_empty;
                    else if (has_left && !operand_is_empty) {
                        unsigned byte_index = l->generated_text_size;
                        cparse_String halves[] = {
                            cparse__macro_token_spelling(l, *left),
                            cparse__macro_token_spelling(l, l->argument_tokens[operand_token_index]),
                        };
                        for (unsigned i = 0; i < sizeof halves / sizeof halves[0]; i += 1) {
                            for (const char *c = halves[i].start; c < halves[i].end; c += 1) cparse__generated_text_push(l, *c);
                        }
                        const char *pasted_end = l->generated_text + l->generated_text_size;
                        cparse__generated_text_push(l, ' ');

                        cparse_Lexer lexer = {
                            .stack = {
                                [0] = {
                                    .kind = cparse_Cursor_Kind_MACRO,
                                    .start = l->generated_text,
                                    .end = pasted_end,
                                    .c = l->generated_text + byte_index,
                                },
                            },
                        };
                        (void)cparse__lex_text(&lexer);

                        _Bool is_one_token = lexer.error.kind == 0 && lexer.stack[0].c == pasted_end && cparse_token_kind(lexer.token) != cparse_Token_END_OK;
                        if (!is_one_token) cparse__lexer_error(l, cparse_Error_MACRO_PASTE_INVALID);

                        *left = (cparse__Macro_Token){
                            .token = lexer.token,
                            .buffer_index_and_flags = generated_text_buffer | (left->buffer_index_and_flags & SPACE_BEFORE),
                        };
                        l->argument_token_count -= 1;
                        unsigned argument_token_count = l->argument_token_count;
                        for (unsigned i = operand_token_index; i < argument_token_count; i += 1) l->argument_tokens[i] = l->argument_tokens[i + 1];
                    }
                } else if (parameter_number != 0) {
                    unsigned argument_end_token_index = argument_token_index;
                    while (argument_end_token_index < argument_token_capacity && cparse_token_kind(l->argument_tokens[argument_end_token_index].token) != cparse_Token_END_OK) argument_end_token_index += 1;

                    expanded_token_index = l->argument_tokens[argument_end_token_index].buffer_index_and_flags;
                    _Bool was_expanded_before = expanded_token_index != 0;
                    if (was_expanded_before) expanded_space_before = space_before;
                    else {
                        cparse__cursor_push(l, (cparse_Cursor){ .kind = cparse_Cursor_Kind_ARGUMENT, .argument_token_index = argument_token_index, .stops_at_end = 1 });
                        l->interrupted_call_from_depth[l->depth] = (cparse__Interrupted_Call){
                            .call = l->macro_call,
                            .first_token_index = first_token_index,
                            .space_before = space_before,
                            .outer_expanding_depth = l->expanding_depth,
                        };
                        l->macro_call = (cparse__Macro_Call){0};
                        l->expanding_depth = l->depth;
                    }
                    has_token = 0;
                } else if (kind == cparse_Token_END_OK) {
                    cparse__cursor_pop(l);
                    has_token = 0;
                } else token = operand;

                is_pasted = is_pasted || pastes_next;
                reading_operand = pastes_next && l->error.kind == 0;
            }

            if (is_pasted) {
                cparse__argument_token_push(l, cparse__macro_token_end);
                unsigned arguments_end_token_index = l->finished_arguments_token_index;
                unsigned pasted_token_index = cparse__arguments_finish(l, first_token_index);
                cparse__cursor_push(l, (cparse_Cursor){ .kind = cparse_Cursor_Kind_ARGUMENT, .argument_token_index = pasted_token_index, .arguments_end_token_index = arguments_end_token_index });
                has_token = 0;
            }
        }

        cparse_Token_Kind kind = cparse_token_kind(token.token);
        cparse__Macro_Call *call = &l->macro_call;
        _Bool is_result = 0;
        _Bool call_is_complete = 0;
        if (!has_token || l->error.kind != 0) {
        } else if (cursor->kind == cparse_Cursor_Kind_FILE && cparse__token_is_conditional(kind)) {
            result = token;
            searching = 0;
        } else if (call->is_open && call->nesting == 0) {
            if (kind == '(') {
                call->nesting = 1;
                call->argument_count = 1;
            } else {
                if (kind != cparse_Token_END_OK) cparse__token_read_again(l, token);
                token = call->name;
                call->is_open = 0;
                is_result = 1;
            }
        } else if (call->is_open) {
            call->nesting += kind == '(';
            call->nesting -= kind == ')';

            cparse_Error_Kind error = 0;
            if (kind == cparse_Token_END_OK) error = cparse_Error_MACRO_ARGUMENTS_NOT_CLOSED;
            if (cparse_Token_ERROR < kind && kind <= cparse_Token__DIRECTIVE_LAST) error = cparse_Error_MACRO_ARGUMENTS_CONTAIN_DIRECTIVE;
            if (error != 0) cparse__lexer_error(l, error);

            _Bool is_in_variadic_argument = call->is_variadic && call->argument_count >= call->parameter_count;
            _Bool starts_next_argument = call->nesting == 1 && kind == ',' && !is_in_variadic_argument;
            call->argument_count += starts_next_argument;
            _Bool ends_argument = starts_next_argument || call->nesting == 0;
            cparse__argument_token_push(l, ends_argument ? cparse__macro_token_end : token);

            call_is_complete = call->nesting == 0;
            _Bool variadic_argument_is_missing = call_is_complete && call->is_variadic && call->argument_count + 1 == call->parameter_count;
            if (variadic_argument_is_missing) {
                cparse__argument_token_push(l, cparse__macro_token_end);
                call->argument_count += 1;
            }

            _Bool has_one_empty_argument = call->argument_count == 1 && l->argument_token_count == call->first_token_index + 1;
            _Bool is_empty_call = call->parameter_count == 0 && has_one_empty_argument;
            _Bool argument_count_ok = call->argument_count == call->parameter_count || is_empty_call;
            if (call_is_complete && !argument_count_ok) cparse__lexer_error(l, cparse_Error_MACRO_ARGUMENT_COUNT_WRONG);
        } else {
            _Bool expands_token = expands || l->expanding_depth != 0;
            _Bool is_in_file = cursor->kind == cparse_Cursor_Kind_FILE;
            if (expands_token && is_in_file) l->macro_use = (cparse_Macro_Use){0};

            _Bool can_expand = expands_token && cparse__token_is_name(kind) && !(token.buffer_index_and_flags & cparse__Macro_Token_Flag_NEVER_EXPAND);
            unsigned identifier_index = 0;
            cparse_Identifier identifier = {0};
            if (can_expand) {
                identifier_index = cparse__identifier_find(l, cparse__macro_token_spelling(l, token));
                identifier = l->identifiers[identifier_index];
                if (identifier.name.bits != 0) token.token.bits = (token.token.bits & ~(unsigned)CPARSE_TOKEN_KIND_MASK) | (unsigned)cparse_token_kind(identifier.name);
                can_expand = !!(identifier.buffer_index_and_flags & cparse_Identifier_Flag_DEFINED);
            }

            if (can_expand) {
                _Bool macro_is_reading_its_argument = 0;
                for (int depth = l->depth; can_expand && depth > 0; depth -= 1) {
                    const cparse_Cursor *outer = &l->stack[depth];
                    _Bool is_already_expanding = !macro_is_reading_its_argument && outer->kind == cparse_Cursor_Kind_MACRO && outer->identifier_index == identifier_index;
                    can_expand = !is_already_expanding;
                    macro_is_reading_its_argument = !macro_is_reading_its_argument && outer->stops_at_end;
                }
                if (!can_expand) token.buffer_index_and_flags |= cparse__Macro_Token_Flag_NEVER_EXPAND;
            }

            if (can_expand) {
                cparse__Definition definition = cparse__definition_get(l, identifier_index);
                unsigned body_buffer_index = identifier.buffer_index_and_flags >> CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT;
                *call = (cparse__Macro_Call){
                    .name = token,
                    .identifier_index = identifier_index,
                    .body_buffer_index = body_buffer_index,
                    .body_byte_index = (unsigned)(definition.body - l->buffers[body_buffer_index]),
                    .parameter_count = definition.parameter_count,
                    .first_token_index = l->argument_token_count,
                    .is_open = definition.has_parameters,
                    .is_variadic = definition.is_variadic,
                    .is_in_file = is_in_file,
                };
                call_is_complete = !definition.has_parameters;
            } else is_result = 1;
        }

        if (call_is_complete && l->error.kind == 0) {
            if (call->is_in_file) {
                const cparse_Cursor *file = &l->stack[l->depth];
                l->macro_use = (cparse_Macro_Use){
                    .location = {
                        .buffer_index = call->name.buffer_index_and_flags >> CPARSE__MACRO_TOKEN_BUFFER_INDEX_SHIFT,
                        .byte_index = cparse_token_byte_index(call->name.token),
                    },
                    .end_byte_index = (unsigned)(file->c - file->start),
                };
            }

            const char *body_start = l->buffers[call->body_buffer_index] + call->body_byte_index;
            unsigned arguments_end_token_index = l->finished_arguments_token_index;
            cparse_Cursor body = {
                .kind = cparse_Cursor_Kind_MACRO,
                .start = l->buffers[call->body_buffer_index],
                .end = l->buffers[call->body_buffer_index] + CPARSE_TOKEN_BYTE_INDEX_MAX,
                .c = body_start,
                .buffer_index = call->body_buffer_index,
                .identifier_index = call->identifier_index,
                .macro_arguments_token_index = cparse__arguments_finish(l, call->first_token_index),
                .arguments_end_token_index = arguments_end_token_index,
            };
            cparse__skip_to_newline(&body);
            body.end = body.c;
            body.c = body_start;
            cparse__cursor_push(l, body);
            call->is_open = 0;
        }

        _Bool is_in_argument = l->expanding_depth != 0;
        if (is_result && !is_in_argument) {
            result = token;
            searching = 0;
        } else if (is_result) {
            _Bool argument_has_ended = cparse_token_kind(token.token) == cparse_Token_END_OK;
            cparse__argument_token_push(l, argument_has_ended ? cparse__macro_token_end : token);
            if (argument_has_ended) {
                cparse__Interrupted_Call interrupted = l->interrupted_call_from_depth[l->depth];
                unsigned argument_end_token_index = l->stack[l->depth].argument_token_index;
                cparse__cursor_pop(l);
                expanded_token_index = cparse__arguments_finish(l, interrupted.first_token_index);
                expanded_space_before = interrupted.space_before;
                l->argument_tokens[argument_end_token_index].buffer_index_and_flags = expanded_token_index;
                l->macro_call = interrupted.call;
                l->expanding_depth = interrupted.outer_expanding_depth;
            }
        }

        if (expanded_token_index != 0) {
            cparse__Macro_Token *first = &l->argument_tokens[expanded_token_index];
            _Bool argument_is_empty = cparse_token_kind(first->token) == cparse_Token_END_OK;
            if (!argument_is_empty) first->buffer_index_and_flags = (first->buffer_index_and_flags & ~(unsigned)SPACE_BEFORE) | expanded_space_before;
            cparse__cursor_push(l, (cparse_Cursor){ .kind = cparse_Cursor_Kind_ARGUMENT, .argument_token_index = expanded_token_index });
        }

        searching = searching && l->error.kind == 0;
    }

    if (searching) cparse__lexer_error(l, cparse_Error_EXPANSION_TOO_LONG);
    if (l->error.kind != 0) result = cparse__macro_token_end;
    return result;
}

static unsigned cparse__type_index_without_typedefs_and_qualifiers(const cparse_Types *t, unsigned type_index) {
    return cparse_type_skip(t, t->types[type_index].type_index_without_typedefs, CPARSE_TYPE_QUALIFIERS);
}

typedef struct {
    unsigned type_index;
    unsigned offset;
    unsigned position;
} cparse__Initializer_Level;

static cparse_Field cparse__initializer_level_part(const cparse_Symbols *t, cparse__Initializer_Level level) {
    cparse_Type type = t->types.types[level.type_index];
    cparse_Field part = { .type_index = level.type_index };
    switch (cparse_type_kind(type)) {
        case cparse_Node_ARRAY: {
            part.type_index = cparse_type_inner_type_index(type);
            part.offset = level.position * (unsigned)cparse_type_layout(t, part.type_index).size;
        } break;
        case cparse_Node_STRUCT: case cparse_Node_UNION: part = t->fields[t->structs[type.detail].first_field_index + level.position]; break;
        default: break;
    }
    part.offset += level.offset;
    return part;
}

static unsigned cparse__initializer_level_part_count(const cparse_Symbols *t, cparse__Initializer_Level level) {
    cparse_Type type = t->types.types[level.type_index];
    unsigned count = 1;
    switch (cparse_type_kind(type)) {
        case cparse_Node_ARRAY: count = type.detail <= CPARSE_ARRAY_COUNT_MAX ? type.detail : 0xffffffff; break;
        case cparse_Node_STRUCT: count = t->structs[type.detail].field_count; break;
        case cparse_Node_UNION: count = t->structs[type.detail].field_count > 0; break;
        default: break;
    }
    return count;
}

CPARSE_FUNCTION unsigned cparse_initializer_list_values(cparse_Parser *p, unsigned list_node_index, unsigned type_index, cparse_Initializer_Value *values) {
    unsigned value_count = 0;
    const cparse_Node *nodes = p->nodes;
    unsigned child_count_max = nodes[list_node_index].subtree_size - 1;
    for (unsigned i = 0, child_index = list_node_index; i < child_count_max && cparse_node_child_previous(nodes, list_node_index, &child_index); i += 1) {
        cparse_Node_Kind kind = cparse_node_kind(nodes[child_index]);
        value_count += kind != cparse_Node_DESIGNATOR_INDEX && kind != cparse_Node_DESIGNATOR_MEMBER;
    }

    unsigned first_value_index = value_count;
    const cparse_Symbols *t = p->symbols;
    const cparse_Type *types = t->types.types;
    for (unsigned i = 0, child_index = list_node_index; i < child_count_max && cparse_node_child_previous(nodes, list_node_index, &child_index); i += 1) {
        cparse_Node_Kind kind = cparse_node_kind(nodes[child_index]);
        _Bool is_designator = kind == cparse_Node_DESIGNATOR_INDEX || kind == cparse_Node_DESIGNATOR_MEMBER;
        if (is_designator) values[first_value_index].designator_node_index = child_index;
        else {
            first_value_index -= 1;
            values[first_value_index] = (cparse_Initializer_Value){ .value_node_index = child_index, .repeat_count = 1 };
        }
    }

    enum { LEVEL_COUNT_MAX = 64 };
    cparse__Initializer_Level levels[LEVEL_COUNT_MAX] = {
        [0] = { .type_index = cparse_type_skip(&t->types, type_index, CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS) },
    };
    unsigned level_count = 1;

    for (unsigned value_index = 0; value_index < value_count; value_index += 1) {
        cparse_Initializer_Value *value = &values[value_index];
        _Bool is_list = cparse_node_kind(nodes[value->value_node_index]) == cparse_Node_INITIALIZER_LIST;
        unsigned value_type_index = is_list ? 0 : cparse__type_index_without_typedefs_and_qualifiers(&t->types, cparse_node_type_index(p, value->value_node_index));
        _Bool is_string = cparse_node_kind(nodes[value->value_node_index]) == cparse_Node_LITERAL && cparse_type_kind(types[value_type_index]) == cparse_Node_ARRAY;
        cparse_Field part = {0};
        unsigned first_position = 0;

        if (value->designator_node_index != 0) {
            level_count = 1;
            unsigned designator_count = 0;
            for (unsigned child_index = value->value_node_index; designator_count < child_count_max && child_index != value->designator_node_index; designator_count += 1) {
                (void)cparse_node_child_previous(nodes, list_node_index, &child_index);
            }

            for (unsigned designators_left = designator_count; designators_left > 0 && value->error_kind == 0; designators_left -= 1) {
                unsigned designator_index = value->value_node_index;
                for (unsigned i = 0; i < designators_left; i += 1) (void)cparse_node_child_previous(nodes, list_node_index, &designator_index);
                value->designator_node_index = designator_index;

                _Bool has_space = level_count < LEVEL_COUNT_MAX;
                _Bool is_first = designators_left == designator_count;
                if (!is_first && has_space) {
                    levels[level_count] = (cparse__Initializer_Level){ .type_index = cparse_type_skip(&t->types, part.type_index, CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS), .offset = part.offset };
                    level_count += 1;
                }

                _Bool is_found = 0;
                _Bool is_member = cparse_node_kind(nodes[designator_index]) == cparse_Node_DESIGNATOR_MEMBER;
                unsigned identifier_index = is_member ? cparse_token_identifier_index(p, cparse_node_token_index(nodes[designator_index])) : 0;
                _Bool is_searching = identifier_index != 0 && has_space;
                for (int level_number = 0; is_searching && level_number < LEVEL_COUNT_MAX; level_number += 1) {
                    is_found = 0;
                    _Bool is_in_nameless_struct = 0;
                    cparse__Initializer_Level *level = &levels[level_count - 1];
                    cparse_Type owner = types[level->type_index];
                    _Bool has_fields = cparse_type_kind(owner) == cparse_Node_STRUCT || cparse_type_kind(owner) == cparse_Node_UNION;
                    cparse_Struct owner_struct = t->structs[has_fields ? owner.detail : 0];
                    for (unsigned i = 0; i < owner_struct.field_count && !is_found; i += 1) {
                        cparse_Field field = t->fields[owner_struct.first_field_index + i];
                        cparse_Type field_type = types[cparse__type_index_without_typedefs_and_qualifiers(&t->types, field.type_index)];
                        is_in_nameless_struct = field.identifier_index == 0 && cparse_field_index(t, field_type.detail, identifier_index) != 0;
                        is_found = is_in_nameless_struct || field.identifier_index == identifier_index;
                        if (is_found) level->position = i;
                    }
                    if (is_found) part = cparse__initializer_level_part(t, *level);

                    has_space = level_count < LEVEL_COUNT_MAX;
                    is_searching = is_in_nameless_struct && has_space;
                    if (is_searching) {
                        level->position += 1;
                        levels[level_count] = (cparse__Initializer_Level){ .type_index = cparse_type_skip(&t->types, part.type_index, CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS), .offset = part.offset };
                        level_count += 1;
                    }
                }

                cparse__Initializer_Level *level = &levels[level_count - 1];
                _Bool is_index = !is_member && has_space && cparse_type_kind(types[level->type_index]) == cparse_Node_ARRAY;
                if (is_index) {
                    unsigned index_node_index = designator_index;
                    (void)cparse_node_child_previous(nodes, designator_index, &index_node_index);
                    cparse_Constant last = cparse_constant_value(p, index_node_index);
                    (void)cparse_node_child_previous(nodes, designator_index, &index_node_index);
                    cparse_Constant first = cparse_constant_value(p, index_node_index);

                    is_found = first.is_known && last.is_known && first.bits <= last.bits && last.bits < cparse__initializer_level_part_count(t, *level);
                    if (is_found) {
                        level->position = (unsigned)first.bits;
                        part = cparse__initializer_level_part(t, *level);
                        value->repeat_count = (unsigned)(last.bits - first.bits) + 1;
                    }
                }

                _Bool is_last = designators_left == 1;
                if (!has_space) value->error_kind = cparse_Error_CODE_TOO_DEEP;
                else if (!is_found) value->error_kind = cparse_Error_INITIALIZER_NAME_UNKNOWN;
                else if (value->repeat_count > 1 && !is_last) value->error_kind = cparse_Error_INITIALIZER_RANGE_UNSUPPORTED;
                if (is_first) first_position = levels[0].position - (level_count > 1);
                level->position += value->repeat_count;
            }
        } else {
            while (level_count > 1 && levels[level_count - 1].position >= cparse__initializer_level_part_count(t, levels[level_count - 1])) level_count -= 1;
            first_position = levels[0].position - (level_count > 1);

            cparse__Initializer_Level *level = &levels[level_count - 1];
            _Bool has_space = level->position < cparse__initializer_level_part_count(t, *level);
            if (has_space) part = cparse__initializer_level_part(t, *level);
            else value->error_kind = cparse_Error_INITIALIZER_VALUE_EXTRA;
            level->position += has_space;

            cparse_Type root = types[levels[0].type_index];
            _Bool is_first_string = is_string && value_index == 0 && cparse_type_kind(root) == cparse_Node_ARRAY;
            cparse_Node_Kind element_kind = is_first_string ? cparse_type_kind(types[cparse__type_index_without_typedefs_and_qualifiers(&t->types, cparse_type_inner_type_index(root))]) : cparse_Node_POINTER;
            _Bool sets_root = element_kind >= CPARSE_NODE_BASIC_TYPE_FIRST;
            if (sets_root) {
                part = (cparse_Field){ .type_index = type_index };
                levels[0].position = cparse__initializer_level_part_count(t, levels[0]);
            }
        }

        _Bool descends = !is_list && value->error_kind == 0;
        for (int level_number = 0; descends && level_number <= LEVEL_COUNT_MAX; level_number += 1) {
            cparse__Initializer_Level level = { .type_index = cparse_type_skip(&t->types, part.type_index, CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS), .offset = part.offset };
            cparse_Node_Kind kind = cparse_type_kind(types[level.type_index]);
            _Bool is_array = kind == cparse_Node_ARRAY;
            _Bool is_struct = kind == cparse_Node_STRUCT || kind == cparse_Node_UNION;
            _Bool is_unknown_struct = is_struct && value_type_index == 0;
            _Bool value_fits = value_type_index == cparse__type_index_without_typedefs_and_qualifiers(&t->types, part.type_index) || is_unknown_struct;
            if (is_array && is_string) {
                cparse_Node_Kind element_kind = cparse_type_kind(types[cparse__type_index_without_typedefs_and_qualifiers(&t->types, cparse_type_inner_type_index(types[level.type_index]))]);
                value_fits = value_fits || element_kind >= CPARSE_NODE_BASIC_TYPE_FIRST;
            }

            _Bool has_parts = is_array || is_struct;
            descends = has_parts && !value_fits && cparse__initializer_level_part_count(t, level) > 0;
            if (descends && level_count == LEVEL_COUNT_MAX) value->error_kind = cparse_Error_CODE_TOO_DEEP;
            if (descends && value->repeat_count > 1) value->error_kind = cparse_Error_INITIALIZER_RANGE_UNSUPPORTED;
            descends = descends && value->error_kind == 0;
            if (descends) {
                part = cparse__initializer_level_part(t, level);
                level.position = 1;
                levels[level_count] = level;
                level_count += 1;
            }
        }

        value->type_index = part.type_index;
        value->offset = part.offset;
        value->position = first_position;
        value->sets_whole_position = level_count == 1;
    }
    return value_count;
}

CPARSE_FUNCTION _Bool cparse_lex(cparse_Lexer *l) {
    _Bool found_token = 0;
    unsigned identifier_index = 0;
    cparse_Cursor *text_file = &l->stack[l->depth];
    _Bool is_reading_file = text_file->kind == cparse_Cursor_Kind_FILE && !l->has_token_to_read_again;
    _Bool maybe_macro = l->identifiers != 0;

    _Bool is_ordinary = 0;
    if (is_reading_file) {
        const char *at = text_file->c;
        const char *end = text_file->end;
        while (at < end && (cparse__character_flags[(unsigned char)*at] & cparse__Character_BLANK)) at += 1;

        const char *stop = at;
        cparse_Token_Kind kind = cparse_Token_ERROR;
        unsigned hash = 2166136261u;
        unsigned flags = at < end ? cparse__character_flags[(unsigned char)*at] : 0;
        if (flags & cparse__Character_LONE_PUNCTUATOR) {
            kind = (cparse_Token_Kind)*at;
            stop = at + 1;
        } else if (flags & cparse__Character_DIGIT) {
            stop = at + 1;
            _Bool is_zero = *at == '0';
            while (!is_zero && stop < end && (cparse__character_flags[(unsigned char)*stop] & cparse__Character_DIGIT)) stop += 1;
            _Bool is_plain_integer = !(cparse__character_flags[(unsigned char)*stop] & (cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT)) && *stop != '.';
            if (is_plain_integer) kind = (cparse_Token_Kind)((unsigned)cparse_Token_INTEGER | (unsigned)(is_zero ? cparse_Token_Flag_BASE_8 : cparse_Token_Flag_BASE_10));
        } else if (flags & cparse__Character_IDENTIFIER_START) {
            while (stop < end && (cparse__character_flags[(unsigned char)*stop] & (cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT))) {
                hash = (hash ^ (unsigned char)*stop) * 16777619u;
                stop += 1;
            }
            _Bool is_before_quote = *stop == '"' || *stop == '\'';
            if (!is_before_quote) kind = cparse_Token_IDENTIFIER;
        } else if ((flags & cparse__Character_OPERATOR) && *at != '/') {
            char operator = *at;
            _Bool doubled = at[1] == operator && (flags & cparse__Character_OPERATOR_CAN_DOUBLE);
            _Bool is_arrow = operator == '-' && at[1] == '>';
            stop = at + 1 + (doubled || is_arrow);
            _Bool is_shift = operator == '<' || operator == '>';
            _Bool is_single_or_shift = !doubled || is_shift;
            _Bool can_assign = (flags & cparse__Character_OPERATOR_CAN_ASSIGN) && is_single_or_shift;
            _Bool assignment = can_assign && !is_arrow && *stop == '=';
            stop += assignment;
            kind = (cparse_Token_Kind)(operator + doubled * (int)cparse_Token__DOUBLED + assignment * (int)cparse_Token__THEN_EQUALS);
            if (is_arrow) kind = cparse_Token_ARROW;
        }

        unsigned long long start_byte_index = (unsigned long long)(at - text_file->start);
        is_ordinary = kind != cparse_Token_ERROR && start_byte_index <= CPARSE_TOKEN_BYTE_INDEX_MAX;

        if (is_ordinary && maybe_macro && kind == cparse_Token_IDENTIFIER) {
            unsigned identifier_capacity = l->identifier_capacity;
            identifier_index = 1 + (unsigned)(((unsigned long long)hash * (identifier_capacity - 1)) >> 32);
            _Bool searching = 1;
            for (unsigned probe_number = 0; searching && probe_number < identifier_capacity; probe_number += 1) {
                const cparse_Identifier *identifier = &l->identifiers[identifier_index];
                if (identifier->name.bits == 0) searching = 0;
                else {
                    const char *a = l->buffers[identifier->buffer_index_and_flags >> CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT] + cparse_token_byte_index(identifier->name);
                    const char *b = at;
                    while (b < stop && *a == *b) {
                        a += 1;
                        b += 1;
                    }
                    searching = b < stop || (cparse__character_flags[(unsigned char)*a] & (cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT));
                    if (searching) identifier_index = identifier_index + 1 < identifier_capacity ? identifier_index + 1 : 1;
                }
            }
            CPARSE_ASSERT(!searching);

            const cparse_Identifier *identifier = &l->identifiers[identifier_index];
            if (identifier->name.bits != 0) {
                is_ordinary = !(identifier->buffer_index_and_flags & cparse_Identifier_Flag_DEFINED);
                kind = cparse_token_kind(identifier->name);
                if (kind != cparse_Token_IDENTIFIER) identifier_index = 0;
            }
            if (!is_ordinary) identifier_index = 0;
        }

        if (is_ordinary) {
            text_file->c = stop;
            l->macro_use = (cparse_Macro_Use){0};
            l->token.bits = (unsigned)start_byte_index << CPARSE_TOKEN_KIND_BITS | (unsigned)kind;
            l->token_end_byte_index = (unsigned)(stop - text_file->start);
            l->token_buffer_index = text_file->buffer_index;
            found_token = 1;
        }
    }

    if (!is_ordinary) {
        _Bool is_conditional = 0;
        if (is_reading_file || !maybe_macro) {
            l->macro_use = (cparse_Macro_Use){0};
            found_token = cparse__lex_text(l);
            cparse_Token_Kind kind = cparse_token_kind(l->token);
            is_conditional = maybe_macro && kind <= cparse_Token__DIRECTIVE_LAST && cparse__token_is_conditional(kind);
            _Bool is_conditional_or_name = is_conditional || kind == cparse_Token_IDENTIFIER;
            maybe_macro = maybe_macro && is_conditional_or_name;
        }

        if (maybe_macro && is_reading_file) {
            identifier_index = cparse__identifier_find(l, cparse_token_string_current(l));
            cparse_Identifier identifier = l->identifiers[identifier_index];
            maybe_macro = is_conditional || (identifier.buffer_index_and_flags & cparse_Identifier_Flag_DEFINED);
            _Bool is_known = !maybe_macro && identifier.name.bits != 0;
            if (is_known) l->token.bits = (l->token.bits & ~(unsigned)CPARSE_TOKEN_KIND_MASK) | (unsigned)cparse_token_kind(identifier.name);
            if (maybe_macro) {
                cparse__token_read_again(l, (cparse__Macro_Token){
                    .token = l->token,
                    .buffer_index_and_flags = l->token_buffer_index << CPARSE__MACRO_TOKEN_BUFFER_INDEX_SHIFT,
                });
            }
            _Bool is_name = !maybe_macro && cparse_token_kind(l->token) == cparse_Token_IDENTIFIER;
            if (!is_name) identifier_index = 0;
        }

        if (maybe_macro) {
            cparse__Macro_Token expanded = cparse__lex_macro(l, 1);
            for (unsigned directive_number = 0; directive_number <= CPARSE_TOKEN_BYTE_INDEX_MAX && l->error.kind == 0 && cparse__token_is_conditional(cparse_token_kind(expanded.token)); directive_number += 1) {
                enum { OPEN_IF_COUNT_MAX = 64 };
                cparse_Cursor *cursor = &l->stack[l->depth];
                cparse_Token_Kind kind = cparse_token_kind(expanded.token);
                _Bool opens = kind == cparse_Token_IF || kind == cparse_Token_IFDEF || kind == cparse_Token_IFNDEF;

                if (opens && cursor->open_if_count == OPEN_IF_COUNT_MAX) cparse__lexer_error(l, cparse_Error_IF_TOO_DEEP);
                else if (opens) {
                    cursor->open_if_else_bits &= ~(1ull << cursor->open_if_count);
                    cursor->open_if_count += 1;
                } else if (cursor->open_if_count == 0) cparse__lexer_error(l, cparse_Error_IF_MISSING);

                _Bool branch_was_read = !opens;
                _Bool skipping = l->error.kind == 0;
                unsigned long long file_size_left = (unsigned long long)(cursor->end - cursor->c);
                for (unsigned long long group_number = 0; skipping && group_number <= file_size_left; group_number += 1) {
                    unsigned long long else_bit = 1ull << (cursor->open_if_count - 1);
                    _Bool continues = kind == cparse_Token_ELIF || kind == cparse_Token_ELSE;
                    if (continues && (cursor->open_if_else_bits & else_bit)) cparse__lexer_error(l, cparse_Error_ELSE_REPEATED);

                    switch (kind) {
                        case cparse_Token_ENDIF: {
                            cursor->open_if_count -= 1;
                            skipping = 0;
                        } break;
                        case cparse_Token_ELSE: {
                            cursor->open_if_else_bits |= else_bit;
                            skipping = branch_was_read;
                        } break;
                        case cparse_Token_IFDEF: case cparse_Token_IFNDEF: {
                            cparse_String operand = cparse_directive_operand(l);
                            cparse_Cursor name = { .c = operand.start, .end = operand.end };
                            cparse_String macro_name = { .start = name.c };
                            cparse__skip_identifier(&name);
                            macro_name.end = name.c;
                            if (macro_name.start == macro_name.end) cparse__lexer_error(l, cparse_Error_MACRO_NAME_MISSING);
                            else {
                                _Bool is_defined = cparse__macro_is_defined(l, macro_name);
                                skipping = is_defined != (kind == cparse_Token_IFDEF);
                            }
                        } break;
                        default: {
                            skipping = branch_was_read;
                            if (!branch_was_read) {
                                enum { OPERATOR_COUNT_MAX = 64 };

                                cparse_String text = cparse_directive_operand(l);
                                cparse_Cursor file = l->stack[l->depth];
                                cparse__cursor_push(l, (cparse_Cursor){
                                    .kind = cparse_Cursor_Kind_CONDITION,
                                    .start = file.start,
                                    .end = text.end,
                                    .c = text.start,
                                    .buffer_index = file.buffer_index,
                                    .stops_at_end = 1,
                                });
                                cparse__Macro_Call interrupted_call = l->macro_call;
                                l->macro_call = (cparse__Macro_Call){0};

                                cparse__Condition_Operator operators[OPERATOR_COUNT_MAX] = {0};
                                unsigned operator_count = 0;
                                cparse__Condition_Number number = {0};
                                _Bool is_used = 1;
                                _Bool wants_operand = 1;
                                cparse_Error_Kind error = 0;
                                _Bool reading = l->error.kind == 0;
                                for (unsigned token_number = 0; reading && token_number < CPARSE_EXPANSION_ROUND_COUNT_MAX; token_number += 1) {
                                    cparse__Macro_Token token = cparse__lex_macro(l, 1);
                                    cparse_Token_Kind token_kind = cparse_token_kind(token.token);
                                    if (cparse__token_is_name(token_kind)) token_kind = cparse_Token_IDENTIFIER;
                                    _Bool was_used = is_used;
                                    _Bool pushes = 0;
                                    unsigned precedence = cparse__Precedence_NONE;

                                    if (wants_operand) {
                                        _Bool is_integer = token_kind >= cparse_Token_INTEGER;
                                        _Bool is_character = token_kind >= cparse_Token_CHARACTER && token_kind <= cparse_Token__CHARACTER_LAST;
                                        cparse_String string = {0};
                                        if (is_integer || is_character || token_kind == cparse_Token_IDENTIFIER) {
                                            unsigned buffer_index = token.buffer_index_and_flags >> CPARSE__MACRO_TOKEN_BUFFER_INDEX_SHIFT;
                                            string = cparse_token_string(l->buffers[buffer_index], token.token);
                                        }
                                        wants_operand = 0;
                                        number = (cparse__Condition_Number){0};

                                        if (is_integer || is_character) {
                                            _Bool number_ok = 0;
                                            number.bits = cparse_number_value(string, token_kind, &number_ok);
                                            _Bool needs_unsigned = ((cparse_Token_Flags)token_kind & cparse_Token_Flag_SUFFIX_UNSIGNED) || number.bits >> 63;
                                            number.is_unsigned = is_integer && needs_unsigned;
                                            if (!number_ok) error = cparse_Error_CONDITION_NUMBER_TOO_LARGE;
                                        } else switch (token_kind) {
                                            case cparse_Token_IDENTIFIER: {
                                                _Bool is_defined_operator = cparse__string_equals(string.start, string.end, "defined");
                                                if (is_defined_operator) {
                                                    cparse__Macro_Token name = cparse__lex_macro(l, 0);
                                                    _Bool has_parenthesis = cparse_token_kind(name.token) == '(';
                                                    if (has_parenthesis) name = cparse__lex_macro(l, 0);
                                                    _Bool name_ok = cparse_token_kind(name.token) == cparse_Token_IDENTIFIER;
                                                    if (name_ok) number.bits = cparse__macro_is_defined(l, cparse__macro_token_spelling(l, name));
                                                    if (has_parenthesis) name_ok = name_ok && cparse_token_kind(cparse__lex_macro(l, 0).token) == ')';
                                                    if (!name_ok) error = cparse_Error_CONDITION_DEFINED_INVALID;
                                                }

                                                cparse_Identifier identifier = l->identifiers[cparse__identifier_find(l, string)];
                                                _Bool is_known = identifier.name.bits != 0 && !(identifier.buffer_index_and_flags & cparse_Identifier_Flag_UNKNOWN);
                                                if (!is_defined_operator && !is_known) {
                                                    cparse__Macro_Token argument_token = cparse__lex_macro(l, 0);
                                                    cparse_Token_Kind argument_token_kind = cparse_token_kind(argument_token.token);
                                                    _Bool has_argument = argument_token_kind == '(';
                                                    cparse_String argument = {0};

                                                    if (has_argument) {
                                                        unsigned argument_byte_index = l->generated_text_size;

                                                        cparse_Cursor *condition = &l->stack[l->depth];
                                                        _Bool is_in_text = condition->kind != cparse_Cursor_Kind_ARGUMENT;
                                                        if (is_in_text) cparse__skip_horizontal_whitespace(condition);
                                                        _Bool is_header_name = is_in_text && condition->c < condition->end && *condition->c == '<';
                                                        const char *header_name_end = condition->c;
                                                        const char *condition_end = condition->end;
                                                        while (is_header_name && header_name_end < condition_end) {
                                                            is_header_name = *header_name_end != '>';
                                                            cparse__generated_text_push(l, *header_name_end);
                                                            header_name_end += 1;
                                                        }
                                                        condition->c = header_name_end;

                                                        unsigned nesting = 1;
                                                        for (unsigned token_number_in_argument = 0; nesting > 0 && token_number_in_argument < CPARSE_EXPANSION_ROUND_COUNT_MAX; token_number_in_argument += 1) {
                                                            argument_token = cparse__lex_macro(l, 0);
                                                            argument_token_kind = cparse_token_kind(argument_token.token);
                                                            nesting += argument_token_kind == '(';
                                                            nesting -= argument_token_kind == ')';

                                                            _Bool has_ended = argument_token_kind == cparse_Token_END_OK;
                                                            if (has_ended) cparse__lexer_error(l, cparse_Error_CONDITION_PARENTHESIS_NOT_CLOSED);
                                                            if (l->error.kind != 0) nesting = 0;
                                                            else if (nesting > 0) {
                                                                _Bool is_first = l->generated_text_size == argument_byte_index;
                                                                _Bool has_space = argument_token.buffer_index_and_flags & cparse__Macro_Token_Flag_SPACE_BEFORE;
                                                                if (has_space && !is_first) cparse__generated_text_push(l, ' ');

                                                                cparse_String spelling = cparse__macro_token_spelling(l, argument_token);
                                                                for (const char *c = spelling.start; c < spelling.end; c += 1) cparse__generated_text_push(l, *c);
                                                            }
                                                        }

                                                        if (nesting > 0) cparse__lexer_error(l, cparse_Error_EXPANSION_TOO_LONG);
                                                        argument.start = l->generated_text + argument_byte_index;
                                                        argument.end = l->generated_text + l->generated_text_size;
                                                        cparse__generated_text_push(l, ' ');
                                                    } else if (argument_token_kind != cparse_Token_END_OK) cparse__token_read_again(l, argument_token);

                                                    _Bool can_answer = l->answer_user_data != 0 && l->error.kind == 0;
                                                    if (can_answer && is_used) number.bits = (unsigned long long)CPARSE_ANSWER(l->answer_user_data, l, string, argument);
                                                    else if (!can_answer && has_argument) error = cparse_Error_CONDITION_ANSWER_MISSING;
                                                }
                                            } break;
                                            case '(': {
                                                pushes = 1;
                                            } break;
                                            case '+': case '-': case '!': case '~': {
                                                pushes = 1;
                                                precedence = cparse__Precedence_PREFIX;
                                            } break;
                                            default: error = cparse_Error_CONDITION_OPERAND_MISSING; break;
                                        }
                                    } else {
                                        precedence = cparse__infix_precedence[token_kind];
                                        _Bool is_operator = precedence >= cparse__Precedence_TERNARY;
                                        _Bool ends_operand = token_kind == ')' || token_kind == ':' || token_kind == cparse_Token_END_OK;
                                        if (!is_operator && !ends_operand) error = cparse_Error_CONDITION_OPERATOR_MISSING;

                                        unsigned precedence_to_finish = precedence + (precedence == cparse__Precedence_NONE || token_kind == '?');
                                        while (operator_count > 0 && operators[operator_count - 1].precedence >= precedence_to_finish) {
                                            operator_count -= 1;
                                            cparse__Condition_Number right = number;
                                            cparse__Condition_Operator finished = operators[operator_count];
                                            _Bool is_unary = finished.precedence == cparse__Precedence_PREFIX;
                                            cparse__Condition_Number left = finished.left;
                                            _Bool left_makes_unsigned = !is_unary && left.is_unsigned;
                                            _Bool is_unsigned = right.is_unsigned || left_makes_unsigned;
                                            number = (cparse__Condition_Number){ .is_unsigned = is_unsigned };

                                            long long left_signed = (long long)left.bits;
                                            long long right_signed = (long long)right.bits;
                                            _Bool is_less = is_unsigned ? left.bits < right.bits : left_signed < right_signed;
                                            _Bool is_greater = is_unsigned ? left.bits > right.bits : left_signed > right_signed;
                                            switch (finished.operator) {
                                                case '!': number = (cparse__Condition_Number){ .bits = right.bits == 0 }; break;
                                                case '~': number.bits = ~right.bits; break;
                                                case '+': number.bits = is_unary ? right.bits : left.bits + right.bits; break;
                                                case '-': number.bits = is_unary ? 0 - right.bits : left.bits - right.bits; break;
                                                case '*': number.bits = left.bits * right.bits; break;
                                                case '|': number.bits = left.bits | right.bits; break;
                                                case '^': number.bits = left.bits ^ right.bits; break;
                                                case '&': number.bits = left.bits & right.bits; break;
                                                case cparse_Token_OR: number = (cparse__Condition_Number){ .bits = left.bits != 0 || right.bits != 0 }; break;
                                                case cparse_Token_AND: number = (cparse__Condition_Number){ .bits = left.bits != 0 && right.bits != 0 }; break;
                                                case cparse_Token_EQUALITY_CHECK: number = (cparse__Condition_Number){ .bits = left.bits == right.bits }; break;
                                                case cparse_Token_NOT_EQUALS: number = (cparse__Condition_Number){ .bits = left.bits != right.bits }; break;
                                                case '<': number = (cparse__Condition_Number){ .bits = is_less }; break;
                                                case '>': number = (cparse__Condition_Number){ .bits = is_greater }; break;
                                                case cparse_Token_LESS_THAN_OR_EQUAL: number = (cparse__Condition_Number){ .bits = !is_greater }; break;
                                                case cparse_Token_GREATER_THAN_OR_EQUAL: number = (cparse__Condition_Number){ .bits = !is_less }; break;
                                                case cparse_Token_LEFT_SHIFT: case cparse_Token_RIGHT_SHIFT: {
                                                    number.is_unsigned = left.is_unsigned;
                                                    _Bool shift_ok = right.bits < 64;
                                                    _Bool is_left_shift = finished.operator == cparse_Token_LEFT_SHIFT;
                                                    if (shift_ok && is_left_shift) number.bits = left.bits << right.bits;
                                                    else if (shift_ok) number.bits = left.is_unsigned ? left.bits >> right.bits : (unsigned long long)(left_signed >> right.bits);
                                                    else if (finished.was_used) error = cparse_Error_CONDITION_SHIFT_INVALID;
                                                } break;
                                                case '/': case '%': {
                                                    static const unsigned long long smallest_bits = 1ull << 63;
                                                    _Bool overflows = !is_unsigned && left.bits == smallest_bits && right_signed == -1;
                                                    _Bool division_ok = right.bits != 0 && !overflows;
                                                    if (!division_ok && finished.was_used) error = overflows ? cparse_Error_CONDITION_NUMBER_TOO_LARGE : cparse_Error_CONDITION_DIVISION_BY_ZERO;

                                                    _Bool is_division = finished.operator == '/';
                                                    if (division_ok && is_unsigned) number.bits = is_division ? left.bits / right.bits : left.bits % right.bits;
                                                    if (division_ok && !is_unsigned) number.bits = (unsigned long long)(is_division ? left_signed / right_signed : left_signed % right_signed);
                                                } break;
                                                case ':': {
                                                    number.is_unsigned = finished.middle.is_unsigned || right.is_unsigned;
                                                    number.bits = left.bits != 0 ? finished.middle.bits : right.bits;
                                                } break;
                                                default: break;
                                            }
                                            is_used = finished.was_used;
                                        }

                                        cparse_Token_Kind open_operator = operator_count > 0 ? operators[operator_count - 1].operator : cparse_Token_END_OK;
                                        if (token_kind == ')') {
                                            if (open_operator == '(') operator_count -= 1;
                                            else error = cparse_Error_CONDITION_PARENTHESIS_NOT_OPENED;
                                        } else if (token_kind == ':') {
                                            if (open_operator == '?') {
                                                cparse__Condition_Operator *ternary = &operators[operator_count - 1];
                                                ternary->operator = ':';
                                                ternary->precedence = cparse__Precedence_TERNARY;
                                                ternary->middle = number;
                                                is_used = ternary->was_used && ternary->left.bits == 0;
                                                wants_operand = 1;
                                            } else error = cparse_Error_CONDITION_COLON_UNEXPECTED;
                                        } else if (token_kind == cparse_Token_END_OK) {
                                            if (open_operator == '(') error = cparse_Error_CONDITION_PARENTHESIS_NOT_CLOSED;
                                            if (open_operator == '?') error = cparse_Error_CONDITION_COLON_MISSING;
                                            reading = 0;
                                        } else {
                                            pushes = 1;
                                            was_used = is_used;
                                            if (token_kind == '?') precedence = cparse__Precedence_NONE;
                                            _Bool right_is_skipped = token_kind == cparse_Token_OR && number.bits != 0;
                                            _Bool zero_skips_right = token_kind == cparse_Token_AND || token_kind == '?';
                                            _Bool is_skipped_by_zero = zero_skips_right && number.bits == 0;
                                            right_is_skipped = right_is_skipped || is_skipped_by_zero;
                                            is_used = is_used && !right_is_skipped;
                                        }
                                    }

                                    if (pushes) {
                                        _Bool has_space = operator_count < OPERATOR_COUNT_MAX;
                                        if (has_space) {
                                            operators[operator_count] = (cparse__Condition_Operator){
                                                .operator = token_kind,
                                                .precedence = precedence,
                                                .left = number,
                                                .was_used = was_used,
                                            };
                                            operator_count += 1;
                                        } else error = cparse_Error_CONDITION_TOO_DEEP;
                                        wants_operand = 1;
                                    }

                                    if (error != 0) cparse__lexer_error(l, error);
                                    reading = reading && l->error.kind == 0;
                                }

                                if (reading) cparse__lexer_error(l, cparse_Error_EXPANSION_TOO_LONG);
                                if (l->error.kind == 0) cparse__cursor_pop(l);
                                l->macro_call = interrupted_call;
                                skipping = number.bits == 0;
                            }
                        } break;
                    }

                    skipping = skipping && l->error.kind == 0;
                    if (skipping) {
                        _Bool found_group_end = cparse_skip_conditional_group(l);
                        if (found_group_end) (void)cparse__lex_text(l);
                        else cparse__lexer_error(l, cparse_Error_IF_NOT_CLOSED);
                        kind = cparse_token_kind(l->token);
                    }
                    skipping = skipping && l->error.kind == 0;
                }

                expanded = cparse__lex_macro(l, 1);
            }

            l->token = expanded.token;
            l->token_buffer_index = expanded.buffer_index_and_flags >> CPARSE__MACRO_TOKEN_BUFFER_INDEX_SHIFT;
            cparse_Token_Kind kind = cparse_token_kind(expanded.token);
            _Bool is_directive = cparse_Token_ERROR < kind && kind <= cparse_Token__DIRECTIVE_LAST;
            if (!is_directive) l->token_end_byte_index = 0;
            if (l->error.kind != 0) l->token = (cparse_Token){0};
            found_token = l->error.kind == 0 && kind != cparse_Token_END_OK;
            if (found_token && kind == cparse_Token_IDENTIFIER) identifier_index = cparse__identifier_find(l, cparse_token_string_current(l));
        }
    }

    l->identifier_index = identifier_index;
    _Bool is_new_name = identifier_index != 0 && l->identifiers[identifier_index].name.bits == 0;
    if (is_new_name) {
        found_token = cparse__table_has_space(l->identifier_count, l->identifier_capacity);
        if (found_token) {
            l->identifiers[identifier_index] = (cparse_Identifier){
                .name = l->token,
                .buffer_index_and_flags = l->token_buffer_index << CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT | cparse_Identifier_Flag_UNKNOWN,
            };
            l->identifier_count += 1;
        } else {
            cparse__lexer_error(l, cparse_Error_IDENTIFIERS_FULL);
            l->token = (cparse_Token){0};
            l->identifier_index = 0;
        }
    }

    return found_token;
}

static _Bool cparse__skip_to_directive(cparse_Cursor *c) {
    _Bool is_at_end = 0;
    _Bool found_directive = 0;
    const char *at = c->c;
    unsigned long long size_left = (unsigned long long)(c->end - c->c);
    for (unsigned long long stop_number = 0; !found_directive && !is_at_end && stop_number <= size_left; stop_number += 1) {
        static const _Bool stops_at[256] = { [0] = 1, ['#'] = 1, ['/'] = 1, ['"'] = 1, ['\''] = 1 };
        while (at < c->end && !stops_at[(unsigned char)*at]) at += 1;

        char ch = at < c->end ? *at : 0;
        switch (ch) {
            case '#': {
                const char *back = at;
                static const _Bool is_blank[256] = { [' '] = 1, ['\t'] = 1 };
                while (back > c->start && is_blank[(unsigned char)back[-1]]) back -= 1;
                found_directive = back == c->start || back[-1] == '\n';
                at += !found_directive;
            } break;
            case '/': {
                if (at[1] == '/') {
                    c->c = at;
                    cparse__skip_to_newline(c);
                    at = c->c;
                } else if (at[1] == '*') {
                    at += 2;
                    at += cparse__block_comment_size(at, c->end);
                    if (at < c->end && *at != 0) at += 2;
                } else at += 1;
            } break;
            case '"': case '\'': {
                at += 1;
                while (at < c->end && *at != 0 && *at != ch && *at != '\n') {
                    unsigned continuation_size = cparse__line_continuation_size(at);
                    _Bool is_escape = *at == '\\' && at[1] != 0;
                    at += 1;
                    if (continuation_size > 0) at += continuation_size - 1;
                    else if (is_escape) at += 1;
                }
                at += *at == ch;
            } break;
            default: is_at_end = 1; break;
        }
    }

    c->c = at;
    return found_directive;
}

CPARSE_FUNCTION _Bool cparse_lex_directive(cparse_Lexer *l) {
    (void)cparse__skip_to_directive(&l->stack[l->depth]);
    return cparse__lex_text(l);
}

CPARSE_FUNCTION unsigned cparse_lex_values(cparse_Lexer *l, cparse_Token *tokens, unsigned token_capacity) {
    unsigned token_count = 0;
    cparse_Cursor *file = &l->stack[l->depth];
    const char *file_start = file->start;
    const char *file_end = file->end;
    const char *at = file->c;
    _Bool reading = file->kind == cparse_Cursor_Kind_FILE && !l->has_token_to_read_again;
    for (unsigned value_number = 0; reading && value_number < token_capacity; value_number += 1) {
        while (at < file_end && (cparse__character_flags[(unsigned char)*at] & cparse__Character_BLANK)) at += 1;

        unsigned kind = 0;
        const char *stop = at;
        if (at < file_end) {
            char character = *at;
            if (character == ',') {
                kind = ',';
                stop = at + 1;
            } else if (cparse__character_flags[(unsigned char)character] & cparse__Character_DIGIT) {
                stop = at + 1;
                if (character != '0') while (stop < file_end && (cparse__character_flags[(unsigned char)*stop] & cparse__Character_DIGIT)) stop += 1;
                _Bool is_plain = !(cparse__character_flags[(unsigned char)*stop] & (cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT)) && *stop != '.';
                if (is_plain) kind = (unsigned)cparse_Token_INTEGER | (unsigned)(character == '0' ? cparse_Token_Flag_BASE_8 : cparse_Token_Flag_BASE_10);
            } else if (character == '-' && (cparse__character_flags[(unsigned char)at[1]] & cparse__Character_DIGIT)) {
                kind = '-';
                stop = at + 1;
            }
        }

        unsigned long long byte_index = (unsigned long long)(at - file_start);
        reading = kind != 0 && byte_index <= CPARSE_TOKEN_BYTE_INDEX_MAX;
        if (reading) {
            tokens[token_count].bits = (unsigned)byte_index << CPARSE_TOKEN_KIND_BITS | kind;
            token_count += 1;
            at = stop;
            file->c = stop;
        }
    }

    if (token_count > 0) {
        l->macro_use = (cparse_Macro_Use){0};
        l->identifier_index = 0;
        l->token = tokens[token_count - 1];
        l->token_buffer_index = file->buffer_index;
        l->token_end_byte_index = (unsigned)(file->c - file_start);
    }
    return token_count;
}

CPARSE_FUNCTION unsigned cparse_member_field_index(const cparse_Parser *p, unsigned node_index) {
    CPARSE_ASSERT(cparse_node_kind(p->nodes[node_index]) == cparse_Node_MEMBER);
    enum { SKIPPED = CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS | cparse_type_flag(cparse_Node_ATOMIC) };
    const cparse_Symbols *t = p->symbols;
    cparse_Type owner = t->types.types[cparse_type_skip(&t->types, cparse_node_type_index(p, node_index - 1), SKIPPED)];
    unsigned token_index = cparse_node_token_index(p->nodes[node_index]);
    _Bool is_through_pointer = cparse_token_kind(p->tokens[token_index - 1]) == cparse_Token_ARROW;
    if (is_through_pointer) {
        _Bool is_pointer = cparse_type_kind(owner) == cparse_Node_POINTER || cparse_type_kind(owner) == cparse_Node_ARRAY;
        owner = t->types.types[is_pointer ? cparse_type_skip(&t->types, cparse_type_inner_type_index(owner), SKIPPED) : 0];
    }

    _Bool has_fields = cparse_type_kind(owner) == cparse_Node_STRUCT || cparse_type_kind(owner) == cparse_Node_UNION;
    return has_fields ? cparse_field_index(t, owner.detail, cparse_token_identifier_index(p, token_index)) : 0;
}

CPARSE_FUNCTION _Bool cparse_next_node(cparse_Parser *p) {
    _Bool has_node = p->nodes_read < p->node_count;
    if (has_node) {
        p->node_index = p->nodes_read;
        p->nodes_read += 1;
    }
    return has_node;
}

static void cparse__parser_error(cparse_Parser *p, cparse_Error_Kind kind) {
    if (p->error.kind == 0) {
        p->error.kind = kind;
        p->error.token_index = p->token_index;
        if (p->error.token_index >= p->token_count) p->error.token_index = p->token_count > 0 ? p->token_count - 1 : 0;
        _Bool has_location = p->lexer != 0 && p->token_count > 0;
        if (has_location) p->error.location = cparse_token_use_location(p, p->error.token_index);
    }
    p->token_limit = 0;
}

static cparse_Token_Kind cparse__token_kind_past_limit(cparse_Parser *p, unsigned token_index) {
    cparse_Token_Kind kind = cparse_Token_END_OK;
    if (p->error.kind == 0) {
        if (token_index >= p->token_count) cparse__parser_error(p, cparse_Error_TOKENS_END_MISSING);
        else if (token_index > CPARSE_NODE_TOKEN_INDEX_MAX) cparse__parser_error(p, cparse_Error_TOKENS_FULL);
        else {
            kind = cparse_token_kind(p->tokens[token_index]);
            p->token_limit = p->token_count;
            if (p->token_limit > CPARSE_NODE_TOKEN_INDEX_MAX) p->token_limit = CPARSE_NODE_TOKEN_INDEX_MAX;
        }
    }
    return kind;
}

#define cparse__token_kind_at(p, at_token_index) ((at_token_index) < (p)->token_limit ? cparse_token_kind((p)->tokens[(at_token_index)]) : cparse__token_kind_past_limit((p), (at_token_index)))
#define cparse__token_kind_now(p) cparse__token_kind_at((p), (p)->token_index)

static inline void cparse__node_push(cparse_Parser *p, cparse_Node_Kind kind, unsigned token_index, unsigned first_node_index) {
    if (p->node_count < p->node_capacity) {
        cparse_Node *node = p->nodes + p->node_count;
        node->kind_and_token_index = token_index << CPARSE_NODE_KIND_BITS | (unsigned)kind;
        node->subtree_size = p->node_count - first_node_index + 1;
        p->node_count += 1;
    } else cparse__parser_error(p, cparse_Error_NODES_FULL);
}

static void cparse__expect(cparse_Parser *p, cparse_Token_Kind kind) {
    if (cparse__token_kind_now(p) == kind) p->token_index += 1;
    else {
        if (p->error.kind == 0) p->error.expected_token_kind = kind;
        cparse__parser_error(p, cparse_Error_TOKEN_MISSING);
    }
}

static _Bool cparse__token_is_declaration_keyword(cparse_Token_Kind kind) {
    return cparse_Token__DECLARATION_KEYWORD_FIRST <= kind && kind <= cparse_Token__DECLARATION_KEYWORD_LAST;
}

static unsigned cparse__symbol_declare(cparse_Parser *p, unsigned node_index, cparse_Symbol_Kind kind, unsigned type_index) {
    unsigned token_index = cparse_node_token_index(p->nodes[node_index]);
    unsigned identifier_index = cparse_token_identifier_index(p, token_index);
    CPARSE_ASSERT(identifier_index != 0);

    cparse_Symbols *t = p->symbols;
    cparse_Scope scope = t->scopes[t->scope_count - 1];
    unsigned existing_symbol_index = scope.is_at_file_scope ? cparse_symbol_index(t, identifier_index, kind == cparse_Symbol_TAG) : 0;
    _Bool is_declared_again = existing_symbol_index != 0;
    _Bool has_space = is_declared_again || t->file_symbol_count + t->local_symbol_count < t->symbol_capacity;

    unsigned symbol_index = 0;
    if (!has_space) cparse__parser_error(p, cparse_Error_SYMBOLS_FULL);
    else {
        unsigned hidden_symbol_index = t->symbol_index_from_identifier_index[identifier_index];
        if (is_declared_again) {
            symbol_index = existing_symbol_index;
            hidden_symbol_index = t->symbols[symbol_index].hidden_symbol_index;
        } else if (scope.is_at_file_scope) {
            symbol_index = t->file_symbol_count;
            t->file_symbol_count += 1;
        } else {
            t->local_symbol_count += 1;
            symbol_index = t->symbol_capacity - t->local_symbol_count;
        }

        cparse_Symbol existing = t->symbols[existing_symbol_index];
        unsigned definition_token_index = existing.definition_token_index;
        _Bool is_variable_definition = kind == cparse_Symbol_VARIABLE && !scope.is_extern && definition_token_index == 0;
        if (is_variable_definition) definition_token_index = token_index;

        _Bool scope_is_global = scope.is_at_file_scope || scope.is_extern;
        _Bool is_global_variable = kind == cparse_Symbol_VARIABLE && scope_is_global;
        t->symbols[symbol_index] = (cparse_Symbol){
            .data.type_index = type_index,
            .identifier_index = identifier_index,
            .hidden_symbol_index = hidden_symbol_index,
            .declaration_token_index = is_declared_again ? existing.declaration_token_index : token_index,
            .definition_token_index = definition_token_index,
            .kind = kind,
            .is_at_file_scope = scope.is_at_file_scope,
            .is_global = kind == cparse_Symbol_FUNCTION || is_global_variable,
        };
        if (!is_declared_again) t->symbol_index_from_identifier_index[identifier_index] = symbol_index;
    }

    return symbol_index;
}

static unsigned cparse__tag_type(cparse_Parser *p, unsigned node_index, cparse_Node_Kind kind, _Bool has_body) {
    cparse_Symbols *t = p->symbols;
    unsigned token_index = cparse_node_token_index(p->nodes[node_index]);
    _Bool has_name = cparse_token_kind(p->tokens[token_index]) == cparse_Token_IDENTIFIER;
    unsigned identifier_index = has_name ? cparse_token_identifier_index(p, token_index) : 0;
    unsigned symbol_index = has_name ? cparse_symbol_index(t, identifier_index, 1) : 0;

    if (symbol_index != 0 && has_body) {
        unsigned scope_index = t->scope_count - 1;
        while (scope_index > 0 && t->scopes[scope_index].is_body) scope_index -= 1;
        unsigned local_symbol_number = t->symbol_capacity - symbol_index;
        cparse_Symbol symbol = t->symbols[symbol_index];
        _Bool is_in_this_scope = symbol.is_at_file_scope ? t->scopes[scope_index].is_at_file_scope : local_symbol_number > t->scopes[scope_index].local_symbol_count_before;

        cparse_Struct existing = t->structs[t->types.types[symbol.data.type_index].detail];
        _Bool has_no_body_yet = existing.alignment == 0 && existing.field_count == 0;
        if (!is_in_this_scope || !has_no_body_yet) symbol_index = 0;
    }

    unsigned type_index = t->symbols[symbol_index].data.type_index;
    if (symbol_index == 0) {
        _Bool has_space = t->struct_count < t->struct_capacity;
        if (!has_space) cparse__parser_error(p, cparse_Error_SYMBOLS_FULL);
        else {
            unsigned struct_index = t->struct_count;
            t->struct_count += 1;
            t->structs[struct_index] = (cparse_Struct){ .identifier_index = identifier_index };

            unsigned inner_type_index = kind == cparse_Node_ENUM ? (unsigned)cparse_Node_INT : 0;
            type_index = cparse_type_wrap(&t->types, inner_type_index, kind, struct_index);
            if (has_name) (void)cparse__symbol_declare(p, node_index, cparse_Symbol_TAG, type_index);
        }
    }

    return type_index;
}

static unsigned cparse__type_before(const cparse_Parser *p, unsigned node_index) {
    static const _Bool is_not_type[cparse_Node__VALUE_COUNT] = {
        [cparse_Node_ALIGNAS] = 1,
        [cparse_Node_ATTRIBUTE] = 1,
        [cparse_Node_BIT_FIELD] = 1,
        [cparse_Node_DECLARATOR] = 1,
        [cparse_Node_INITIALIZER] = 1,
        [cparse_Node_SPECIFIER] = 1,
    };
    unsigned type_node_index = node_index - 1;
    for (unsigned i = 0; i < node_index && is_not_type[cparse_node_kind(p->nodes[type_node_index])]; i += 1) type_node_index -= p->nodes[type_node_index].subtree_size;
    return p->symbols->symbol_or_type_index_from_node_index[type_node_index];
}

enum {
    cparse__Attribute_Effect_LAYOUT = 1 << 0,
    cparse__Attribute_Effect_TYPE = 1 << 1,
};

static unsigned char cparse__attribute_effects(const cparse_Parser *p, unsigned token_index) {
    unsigned effects = 0;

    cparse_Token_Kind kind = cparse_token_kind(p->tokens[token_index]);
    _Bool can_have_effect = kind == cparse_Token_ATTRIBUTE || kind == cparse_Token_DECLSPEC;
    unsigned nesting = can_have_effect ? 1 : 0;
    unsigned token_count = p->token_count;
    for (token_index += 2; nesting > 0 && token_index < token_count; token_index += 1) {
        kind = cparse_token_kind(p->tokens[token_index]);
        nesting += kind == '(';
        nesting -= kind == ')';
        if (kind == cparse_Token_IDENTIFIER) {
            static const struct {
                const char *name;
                unsigned char effects;
            } attributes[] = {
                { "align", cparse__Attribute_Effect_LAYOUT },
                { "aligned", cparse__Attribute_Effect_LAYOUT },
                { "__aligned__", cparse__Attribute_Effect_LAYOUT },
                { "packed", cparse__Attribute_Effect_LAYOUT },
                { "__packed__", cparse__Attribute_Effect_LAYOUT },
                { "ms_struct", cparse__Attribute_Effect_LAYOUT },
                { "gcc_struct", cparse__Attribute_Effect_LAYOUT },
                { "mode", cparse__Attribute_Effect_LAYOUT | cparse__Attribute_Effect_TYPE },
                { "__mode__", cparse__Attribute_Effect_LAYOUT | cparse__Attribute_Effect_TYPE },
                { "vector_size", cparse__Attribute_Effect_LAYOUT | cparse__Attribute_Effect_TYPE },
                { "__vector_size__", cparse__Attribute_Effect_LAYOUT | cparse__Attribute_Effect_TYPE },
                { "ext_vector_type", cparse__Attribute_Effect_LAYOUT | cparse__Attribute_Effect_TYPE },
                { "__ext_vector_type__", cparse__Attribute_Effect_LAYOUT | cparse__Attribute_Effect_TYPE },
                { "neon_vector_type", cparse__Attribute_Effect_LAYOUT | cparse__Attribute_Effect_TYPE },
                { "__neon_vector_type__", cparse__Attribute_Effect_LAYOUT | cparse__Attribute_Effect_TYPE },
            };

            cparse_String name = cparse_token_string_at(p, token_index);
            for (unsigned i = 0; i < sizeof attributes / sizeof attributes[0]; i += 1) {
                if (cparse__string_equals(name.start, name.end, attributes[i].name)) effects |= attributes[i].effects;
            }
        }
    }

    return (unsigned char)effects;
}

static unsigned cparse__type_of_value(cparse_Types *t, unsigned type_index) {
    _Bool is_basic = type_index < CPARSE_TYPE_INDEX_FIRST_NOT_BASIC;
    if (is_basic) return type_index;

    enum { QUALIFIERS = CPARSE_TYPE_QUALIFIERS | cparse_type_flag(cparse_Node_ATOMIC) };
    unsigned unqualified = cparse_type_skip(t, type_index, QUALIFIERS);
    unsigned without_typedefs = t->types[unqualified].type_index_without_typedefs;
    unsigned unqualified_without_typedefs = cparse_type_skip(t, without_typedefs, QUALIFIERS);

    unsigned result = unqualified;
    unsigned below_typedefs = cparse_type_skip(t, type_index, QUALIFIERS | CPARSE_TYPE_TYPEDEF);
    cparse_Node_Kind kind = cparse_type_kind(t->types[below_typedefs]);
    if (kind == cparse_Node_ARRAY) result = cparse_type_wrap(t, cparse_type_inner_type_index(t->types[below_typedefs]), cparse_Node_POINTER, 0);
    else if (kind == cparse_Node_FUNCTION) result = cparse_type_wrap(t, below_typedefs, cparse_Node_POINTER, 0);
    else if (without_typedefs != unqualified_without_typedefs) result = unqualified_without_typedefs;
    return result;
}

static unsigned cparse__type_pointed_to(cparse_Types *t, unsigned type_index) {
    type_index = cparse_type_skip(t, cparse__type_of_value(t, type_index), CPARSE_TYPE_TYPEDEF);
    cparse_Type type = t->types[type_index];
    return cparse_type_kind(type) == cparse_Node_POINTER ? cparse_type_inner_type_index(type) : 0;
}

static cparse_Node_Kind cparse__arithmetic_type_common(cparse_Target target, cparse_Node_Kind left, cparse_Node_Kind right) {
    enum {
        RANK_MASK = 7,
        UNSIGNED = (int)cparse_Node_INT_UNSIGNED - (int)cparse_Node_INT,
        COMPLEX = (int)cparse_Node_FLOAT_COMPLEX - (int)cparse_Node_FLOAT,
    };
    static const _Bool becomes_int[cparse_Node__VALUE_COUNT] = {
        [cparse_Node_BOOL] = 1,
        [cparse_Node_CHAR] = 1,
        [cparse_Node_CHAR_SIGNED] = 1,
        [cparse_Node_CHAR_UNSIGNED] = 1,
        [cparse_Node_SHORT] = 1,
        [cparse_Node_SHORT_UNSIGNED] = 1,
    };
    _Bool is_known = left != 0 && right != 0;
    if (becomes_int[left]) left = cparse_Node_INT;
    if (becomes_int[right]) right = cparse_Node_INT;

    _Bool left_is_float = left >= cparse_Node_FLOAT;
    _Bool left_is_unsigned = !left_is_float && left >= cparse_Node_CHAR_UNSIGNED;
    _Bool right_is_float = right >= cparse_Node_FLOAT;
    _Bool right_is_unsigned = !right_is_float && right >= cparse_Node_CHAR_UNSIGNED;

    cparse_Node_Kind higher = ((unsigned)left & RANK_MASK) > ((unsigned)right & RANK_MASK) ? left : right;
    cparse_Node_Kind result = higher;
    if (left_is_float != right_is_float) result = left_is_float ? left : right;
    else if (left_is_float) {
        _Bool is_complex = left >= cparse_Node_FLOAT_COMPLEX || right >= cparse_Node_FLOAT_COMPLEX;
        result = (cparse_Node_Kind)((unsigned)cparse_Node_FLOAT + ((unsigned)higher & RANK_MASK) + (is_complex ? COMPLEX : 0));
    } else if (left_is_unsigned != right_is_unsigned) {
        cparse_Node_Kind signed_type = left_is_unsigned ? right : left;
        cparse_Node_Kind unsigned_type = left_is_unsigned ? left : right;
        _Bool signed_has_higher_rank = ((unsigned)signed_type & RANK_MASK) > ((unsigned)unsigned_type & RANK_MASK);

        _Bool long_is_int_sized = signed_type == cparse_Node_LONG && target.long_size == sizeof(int);
        _Bool long_long_is_long_sized = signed_type == cparse_Node_LONG_LONG && unsigned_type == cparse_Node_LONG_UNSIGNED && target.long_size == sizeof(long long);
        _Bool signed_is_larger = signed_has_higher_rank && !long_is_int_sized && !long_long_is_long_sized;

        if (signed_is_larger) result = signed_type;
        else if (signed_has_higher_rank) result = (cparse_Node_Kind)((unsigned)signed_type + UNSIGNED);
        else result = unsigned_type;
    }

    return is_known ? result : (cparse_Node_Kind)0;
}

static unsigned cparse__array_type_complete(cparse_Parser *p, unsigned type_index, unsigned value_node_index) {
    cparse_Symbols *t = p->symbols;
    cparse_Types *types = &t->types;

    cparse_Type array = types->types[cparse_type_skip(types, type_index, CPARSE_TYPE_TYPEDEF)];
    _Bool needs_count = cparse_type_kind(array) == cparse_Node_ARRAY && array.detail == CPARSE_ARRAY_COUNT_NONE;
    if (needs_count) {
        const cparse_Node *nodes = p->nodes;
        unsigned element_type_index = cparse_type_inner_type_index(array);
        unsigned element_without_typedefs = types->types[cparse__type_of_value(types, element_type_index)].type_index_without_typedefs;
        cparse_Node_Kind element_kind = cparse_type_kind(types->types[element_without_typedefs]);
        cparse_Type element = types->types[cparse_type_skip(types, types->types[element_type_index].type_index_without_typedefs, CPARSE_TYPE_QUALIFIERS)];
        _Bool element_is_array = cparse_type_kind(element) == cparse_Node_ARRAY;
        _Bool element_has_parts = element_is_array || element_kind == cparse_Node_STRUCT || element_kind == cparse_Node_UNION;

        _Bool is_list = cparse_node_kind(nodes[value_node_index]) == cparse_Node_INITIALIZER_LIST;
        _Bool has_one_part = is_list && nodes[value_node_index].subtree_size == 2;
        unsigned string_node_index = has_one_part ? value_node_index - 1 : value_node_index;
        cparse_Type string = types->types[t->symbol_or_type_index_from_node_index[string_node_index]];
        _Bool is_string = cparse_node_kind(nodes[string_node_index]) == cparse_Node_LITERAL && cparse_type_kind(string) == cparse_Node_ARRAY;
        is_string = is_string && !element_has_parts && element_kind != cparse_Node_POINTER;

        unsigned long long count = 0;
        _Bool count_ok = is_list || is_string;
        if (is_string) count = string.detail;
        else if (is_list) {
            unsigned count_after_designator = 0;
            unsigned part_count_max = nodes[value_node_index].subtree_size - 1;
            for (unsigned i = 0, part_index = value_node_index; i < part_count_max && cparse_node_child_previous(nodes, value_node_index, &part_index); i += 1) {
                unsigned previous_index = part_index;
                _Bool has_previous = cparse_node_child_previous(nodes, value_node_index, &previous_index);
                cparse_Node_Kind previous_kind = has_previous ? cparse_node_kind(nodes[previous_index]) : (cparse_Node_Kind)0;
                _Bool is_after_designator = previous_kind == cparse_Node_DESIGNATOR_INDEX || previous_kind == cparse_Node_DESIGNATOR_MEMBER;

                cparse_Node_Kind part_kind = cparse_node_kind(nodes[part_index]);
                _Bool is_designator = part_kind == cparse_Node_DESIGNATOR_INDEX || part_kind == cparse_Node_DESIGNATOR_MEMBER;
                if (is_designator) {
                    if (is_after_designator) count_ok = count_ok && count_after_designator == 1;
                    else {
                        cparse_Constant index = {0};
                        if (part_kind == cparse_Node_DESIGNATOR_INDEX) index = cparse_constant_value(p, part_index - 1);
                        count_ok = count_ok && index.is_known && index.bits <= CPARSE_ARRAY_COUNT_MAX;
                        if (index.bits + count_after_designator > count) count = index.bits + count_after_designator;
                        count_after_designator = 0;
                    }
                } else {
                    count_after_designator += 1;
                    _Bool fills_element = !element_has_parts || part_kind == cparse_Node_INITIALIZER_LIST;
                    if (!fills_element) {
                        unsigned part_type_index = cparse__type_of_value(types, cparse_node_type_index(p, part_index));
                        fills_element = !element_is_array && types->types[part_type_index].type_index_without_typedefs == element_without_typedefs;
                    }
                    _Bool has_own_element = fills_element || is_after_designator;
                    count_ok = count_ok && has_own_element;
                }
            }
            if (count_after_designator > count) count = count_after_designator;
        }

        count_ok = count_ok && count <= CPARSE_ARRAY_COUNT_MAX;
        type_index = cparse_type_wrap(types, element_type_index, cparse_Node_ARRAY, count_ok ? (unsigned)count : CPARSE_ARRAY_COUNT_UNKNOWN);
    }

    return type_index;
}

static void cparse__symbols_update(cparse_Parser *p) {
    cparse_Symbols *t = p->symbols;
    const cparse_Node *nodes = p->nodes;

    unsigned node_count = p->node_count;
    for (unsigned node_index = t->nodes_read; node_index < node_count; node_index += 1) {
        cparse_Node node = nodes[node_index];
        unsigned token_index = cparse_node_token_index(node);
        cparse_Token_Kind token_kind = cparse_token_kind(p->tokens[token_index]);
        cparse_Scope *scope = &t->scopes[t->scope_count - 1];
        unsigned *symbol_or_type_index = &t->symbol_or_type_index_from_node_index[node_index];
        *symbol_or_type_index = 0;

        cparse_Node_Kind kind = cparse_node_kind(node);
        _Bool is_basic_type = kind >= CPARSE_NODE_BASIC_TYPE_FIRST;
        if (is_basic_type) *symbol_or_type_index = (unsigned)kind;

        switch (kind) {
            case cparse_Node_BLOCK_OPEN: case cparse_Node_BODY_OPEN: case cparse_Node_PARAMETERS_OPEN: {
                _Bool follows_declarator = node_index > 0 && cparse_node_kind(nodes[node_index - 1]) == cparse_Node_DECLARATOR;
                _Bool is_body = kind == cparse_Node_BODY_OPEN;

                if (is_body) {
                    unsigned keyword_token_index = token_index;
                    cparse_Token_Kind keyword = token_kind;
                    while (keyword_token_index > 0 && keyword != cparse_Token_ENUM && keyword != cparse_Token_STRUCT && keyword != cparse_Token_UNION) {
                        keyword_token_index -= 1;
                        keyword = cparse_token_kind(p->tokens[keyword_token_index]);
                    }
                    cparse_Node_Kind tag_kind = cparse_Node_STRUCT;
                    if (keyword == cparse_Token_ENUM) tag_kind = cparse_Node_ENUM;
                    if (keyword == cparse_Token_UNION) tag_kind = cparse_Node_UNION;
                    *symbol_or_type_index = cparse__tag_type(p, node_index, tag_kind, is_body);
                }

                CPARSE_ASSERT(t->scope_count < CPARSE_PARSER_DEPTH_MAX);
                t->scopes[t->scope_count] = (cparse_Scope){
                    .local_symbol_count_before = t->local_symbol_count,
                    .is_at_file_scope = scope->is_at_file_scope && is_body,
                    .is_body = is_body,
                    .is_parameters = kind == cparse_Node_PARAMETERS_OPEN,
                    .pack_alignment = is_body ? (unsigned char)cparse_token_source_pack_alignment(p->token_sources[token_index]) : 0,
                };
                t->scope_count += 1;

                _Bool is_statement_expression = token_index > 0 && cparse_token_kind(p->tokens[token_index - 1]) == '(';
                _Bool is_function_body = kind == cparse_Node_BLOCK_OPEN && follows_declarator && !is_statement_expression;
                if (is_function_body) {
                    unsigned declarator_index = node_index - 1;
                    cparse_Symbol *function = &t->symbols[t->symbol_or_type_index_from_node_index[declarator_index]];
                    if (function->definition_token_index == 0) function->definition_token_index = cparse_node_token_index(nodes[declarator_index]);

                    unsigned function_index = declarator_index - 1;
                    for (unsigned i = 0; i < node_index && cparse_node_kind(nodes[function_index]) != cparse_Node_FUNCTION; i += 1) function_index -= nodes[function_index].subtree_size;

                    unsigned parameter_count_max = nodes[function_index].subtree_size - 1;
                    for (unsigned i = 0, parameter_index = function_index; i < parameter_count_max && cparse_node_child_previous(nodes, function_index, &parameter_index); i += 1) {
                        unsigned name_index = parameter_index - 1;
                        _Bool is_parameter = cparse_node_kind(nodes[parameter_index]) == cparse_Node_PARAMETER;
                        _Bool has_name = is_parameter && cparse_node_kind(nodes[name_index]) == cparse_Node_DECLARATOR;
                        if (has_name) {
                            unsigned *parameter_symbol_index = &t->symbol_or_type_index_from_node_index[name_index];
                            *parameter_symbol_index = cparse__symbol_declare(p, name_index, cparse_Symbol_VARIABLE, t->symbols[*parameter_symbol_index].data.type_index);
                        }
                    }
                }
            } break;
            case cparse_Node_BLOCK: case cparse_Node_ENUM: case cparse_Node_FOR: case cparse_Node_FUNCTION: case cparse_Node_STRUCT: case cparse_Node_UNION: {
                _Bool is_struct_or_enum = kind == cparse_Node_ENUM || kind == cparse_Node_STRUCT || kind == cparse_Node_UNION;
                unsigned body_open_index = node_index + 1 - node.subtree_size;
                while (body_open_index < node_index && is_struct_or_enum && cparse_node_kind(nodes[body_open_index]) == cparse_Node_ATTRIBUTE) body_open_index += 1;
                _Bool has_body = is_struct_or_enum && body_open_index < node_index;
                _Bool has_scope = !is_struct_or_enum || has_body;
                if (has_scope) t->scope_count -= 1;

                _Bool shows_hidden_symbols = has_scope && !scope->is_body;
                unsigned local_symbol_count_before = scope->local_symbol_count_before;
                for (unsigned i = t->local_symbol_count; shows_hidden_symbols && i > local_symbol_count_before; i -= 1) {
                    cparse_Symbol symbol = t->symbols[t->symbol_capacity - i];
                    t->symbol_index_from_identifier_index[symbol.identifier_index] = symbol.hidden_symbol_index;
                }

                if (kind == cparse_Node_FUNCTION) {
                    unsigned parameters_type_index = t->symbol_or_type_index_from_node_index[node_index - 1];
                    unsigned return_type_index = cparse__type_before(p, node_index + 1 - node.subtree_size);
                    *symbol_or_type_index = cparse_type_wrap(&t->types, return_type_index, kind, parameters_type_index);
                } else if (has_body) *symbol_or_type_index = t->symbol_or_type_index_from_node_index[body_open_index];
                else if (is_struct_or_enum) *symbol_or_type_index = cparse__tag_type(p, node_index, kind, has_body);

                _Bool has_enumerators = has_body && kind == cparse_Node_ENUM;
                if (has_enumerators) {
                    _Bool has_negative = 0;
                    _Bool values_are_known = 1;
                    unsigned enumerator_count_max = nodes[node_index].subtree_size - 1;
                    for (unsigned i = 0, enumerator_index = node_index; i < enumerator_count_max && cparse_node_child_previous(nodes, node_index, &enumerator_index) && enumerator_index > body_open_index; i += 1) {
                        cparse_Symbol enumerator = t->symbols[t->symbol_or_type_index_from_node_index[enumerator_index]];
                        has_negative = has_negative || enumerator.data.enum_value < 0;
                        values_are_known = values_are_known && enumerator.enum_value_is_known;
                    }
                    values_are_known = values_are_known || t->target.enums_are_always_int;

                    unsigned struct_index = t->types.types[*symbol_or_type_index].detail;
                    _Bool is_unsigned = !t->target.enums_are_always_int && !has_negative;
                    if (is_unsigned) {
                        *symbol_or_type_index = cparse_type_wrap(&t->types, (unsigned)cparse_Node_INT_UNSIGNED, kind, struct_index);
                        _Bool has_name = token_kind == cparse_Token_IDENTIFIER;
                        if (has_name) {
                            unsigned identifier_index = cparse_token_identifier_index(p, token_index);
                            t->symbols[cparse_symbol_index(t, identifier_index, 1)].data.type_index = *symbol_or_type_index;
                        }
                    }

                    _Bool layout_ok = values_are_known && t->scopes[t->scope_count - 1].declaration_attribute_effects == 0;
                    if (layout_ok) {
                        t->structs[struct_index].size = sizeof(int);
                        t->structs[struct_index].alignment = sizeof(int);
                    }
                }

                _Bool has_fields = has_body && kind != cparse_Node_ENUM;
                if (has_fields) {
                    cparse_Struct *result = &t->structs[t->types.types[*symbol_or_type_index].detail];
                    result->first_field_index = t->field_count;

                    unsigned declaration_count_max = nodes[node_index].subtree_size - 1;
                    for (unsigned declaration_number = 0, declaration_index = node_index; declaration_number < declaration_count_max && cparse_node_child_previous(nodes, node_index, &declaration_index); declaration_number += 1) {
                        _Bool type_is_unknown = 0;
                        unsigned first_part_index = declaration_index + 1 - nodes[declaration_index].subtree_size;
                        for (unsigned i = first_part_index; scope->layout_is_unknown && i < declaration_index; i += 1) {
                            _Bool is_attribute = cparse_node_kind(nodes[i]) == cparse_Node_ATTRIBUTE;
                            if (is_attribute) type_is_unknown = type_is_unknown || (cparse__attribute_effects(p, cparse_node_token_index(nodes[i])) & cparse__Attribute_Effect_TYPE);
                        }

                        _Bool is_declaration = cparse_node_kind(nodes[declaration_index]) == cparse_Node_DECLARATION;
                        _Bool has_declarator = 0;
                        _Bool is_bit_field = 0;
                        unsigned part_count_max = nodes[declaration_index].subtree_size - 1;
                        for (unsigned i = 0, part_index = declaration_index; i < part_count_max && is_declaration && cparse_node_child_previous(nodes, declaration_index, &part_index); i += 1) {
                            cparse_Node_Kind part_kind = cparse_node_kind(nodes[part_index]);
                            _Bool is_nameless_struct = 0;
                            if (part_kind == cparse_Node_STRUCT || part_kind == cparse_Node_UNION) {
                                cparse_Token_Kind name_kind = cparse_node_token_kind(p, part_index);
                                is_nameless_struct = !has_declarator && name_kind != cparse_Token_IDENTIFIER;
                            }
                            has_declarator = has_declarator || part_kind == cparse_Node_DECLARATOR || part_kind == cparse_Node_BIT_FIELD;

                            _Bool is_field = is_nameless_struct || part_kind == cparse_Node_DECLARATOR;
                            _Bool has_space = t->field_count < t->field_capacity;
                            if (is_field && !has_space) cparse__parser_error(p, cparse_Error_SYMBOLS_FULL);
                            if (is_field && has_space) {
                                cparse_Field field = {0};
                                if (is_nameless_struct) field.type_index = t->symbol_or_type_index_from_node_index[part_index];
                                else {
                                    field.type_index = cparse__type_before(p, part_index);
                                    field.token_index = cparse_node_token_index(nodes[part_index]);
                                    field.identifier_index = cparse_token_identifier_index(p, field.token_index);
                                }
                                cparse_Node_Kind arithmetic_kind = cparse__type_arithmetic_kind(t, field.type_index);
                                _Bool promotion_depends_on_width = is_bit_field && cparse__arithmetic_type_common(t->target, arithmetic_kind, arithmetic_kind) != cparse_Node_INT;
                                if (type_is_unknown || promotion_depends_on_width) field.type_index = 0;
                                t->fields[t->field_count] = field;
                                t->field_count += 1;
                            }
                            is_bit_field = part_kind == cparse_Node_BIT_FIELD;
                        }
                    }

                    unsigned field_count = t->field_count - result->first_field_index;
                    result->field_count = field_count;
                    cparse_Field *fields = &t->fields[result->first_field_index];
                    for (unsigned i = 0; i < field_count / 2; i += 1) {
                        cparse_Field swapped = fields[i];
                        fields[i] = fields[field_count - 1 - i];
                        fields[field_count - 1 - i] = swapped;
                    }
                    for (unsigned i = 0; i < field_count; i += 1) fields[i].declared_field_index = result->first_field_index + i;

                    unsigned long long size = 0;
                    unsigned alignment = 1;
                    _Bool layout_ok = !scope->layout_is_unknown && t->scopes[t->scope_count - 1].declaration_attribute_effects == 0;
                    for (unsigned i = 0; i < field_count && layout_ok; i += 1) {
                        cparse_Type type = t->types.types[t->types.types[fields[i].type_index].type_index_without_typedefs];
                        _Bool is_array_without_count = cparse_type_kind(type) == cparse_Node_ARRAY && type.detail == CPARSE_ARRAY_COUNT_NONE;
                        unsigned type_index = is_array_without_count ? cparse_type_inner_type_index(type) : fields[i].type_index;
                        cparse_Layout layout = cparse_type_layout(t, type_index);
                        if (is_array_without_count) layout.size = 0;
                        layout_ok = layout.alignment != 0;

                        if (scope->pack_alignment != 0 && layout.alignment > scope->pack_alignment) layout.alignment = scope->pack_alignment;
                        if (layout_ok) {
                            unsigned long long offset = 0;
                            if (kind == cparse_Node_STRUCT) offset = (size + layout.alignment - 1) / layout.alignment * layout.alignment;
                            fields[i].offset = (unsigned)offset;
                            if (offset + layout.size > size) size = offset + layout.size;
                            if (layout.alignment > alignment) alignment = layout.alignment;
                        }
                    }

                    for (unsigned i = 0; i < field_count; i += 1) result->has_pointer = result->has_pointer || cparse_type_has_pointer(t, fields[i].type_index);

                    for (unsigned i = 0; i < field_count; i += 1) if (fields[i].identifier_index == 0) {
                        cparse_Struct nameless = t->structs[t->types.types[cparse_type_skip(&t->types, fields[i].type_index, CPARSE_TYPE_QUALIFIERS)].detail];
                        for (unsigned k = 0; k < nameless.field_count + nameless.copied_field_count; k += 1) {
                            cparse_Field copy = t->fields[nameless.first_field_index + k];
                            copy.offset += fields[i].offset;
                            if (t->field_count == t->field_capacity) cparse__parser_error(p, cparse_Error_SYMBOLS_FULL);
                            else if (copy.identifier_index != 0) {
                                t->fields[t->field_count] = copy;
                                t->field_count += 1;
                                result->copied_field_count += 1;
                            }
                        }
                    }

                    size = (size + alignment - 1) / alignment * alignment;
                    layout_ok = layout_ok && size <= 0xffffffff;
                    if (layout_ok) {
                        result->size = (unsigned)size;
                        result->alignment = alignment;
                    }
                }
            } break;
            case cparse_Node_ALIGNAS: scope->declaration_attribute_effects |= cparse__Attribute_Effect_LAYOUT; break;
            case cparse_Node_ARRAY: {
                unsigned count = CPARSE_ARRAY_COUNT_NONE;
                _Bool has_count = node.subtree_size > 1;
                if (has_count) {
                    cparse_Constant value = cparse_constant_value(p, node_index - 1);
                    _Bool count_ok = value.is_known && value.bits <= CPARSE_ARRAY_COUNT_MAX;
                    count = count_ok ? (unsigned)value.bits : CPARSE_ARRAY_COUNT_UNKNOWN;
                }
                *symbol_or_type_index = cparse_type_wrap(&t->types, cparse__type_before(p, node_index + 1 - node.subtree_size), kind, count);
            } break;
            case cparse_Node_ATOMIC: case cparse_Node_CONST: case cparse_Node_POINTER: case cparse_Node_RESTRICT: case cparse_Node_VOLATILE: {
                *symbol_or_type_index = cparse_type_wrap(&t->types, cparse__type_before(p, node_index), kind, 0);
            } break;
            case cparse_Node_ATTRIBUTE: {
                unsigned char effects = cparse__attribute_effects(p, token_index);
                scope->declaration_attribute_effects |= effects;

                cparse_Node_Kind previous_kind = node_index > 0 ? cparse_node_kind(nodes[node_index - 1]) : cparse_Node_ERROR;
                _Bool is_after_struct = previous_kind == cparse_Node_ENUM || previous_kind == cparse_Node_STRUCT || previous_kind == cparse_Node_UNION;
                _Bool changes_struct = effects != 0 && is_after_struct && nodes[node_index - 1].subtree_size > 1;
                if (changes_struct) t->structs[t->types.types[t->symbol_or_type_index_from_node_index[node_index - 1]].detail].alignment = 0;
            } break;
            case cparse_Node_BIT_FIELD: scope->layout_is_unknown = 1; break;
            case cparse_Node_ELLIPSIS: {
                unsigned previous_parameter_type_index = t->symbol_or_type_index_from_node_index[node_index - 1];
                *symbol_or_type_index = cparse_type_wrap(&t->types, 0, kind, previous_parameter_type_index);
            } break;
            case cparse_Node_PARAMETER: {
                unsigned type_index = cparse__type_before(p, node_index);
                cparse_Node declarator = nodes[node_index - 1];
                _Bool has_name = cparse_node_kind(declarator) == cparse_Node_DECLARATOR;
                if (has_name) type_index = t->symbols[t->symbol_or_type_index_from_node_index[node_index - 1]].data.type_index;

                unsigned previous_parameter_type_index = t->symbol_or_type_index_from_node_index[node_index - node.subtree_size];
                *symbol_or_type_index = cparse_type_wrap(&t->types, type_index, kind, previous_parameter_type_index);
                scope->declaration_attribute_effects = 0;
            } break;
            case cparse_Node_TYPE: *symbol_or_type_index = cparse__type_before(p, node_index); break;
            case cparse_Node_TYPEOF: *symbol_or_type_index = cparse_node_type_index(p, node_index - 1); break;
            case cparse_Node_DECLARATION: {
                scope->layout_is_unknown = scope->layout_is_unknown || scope->declaration_attribute_effects != 0;
                scope->declaration_attribute_effects = 0;
                scope->is_extern = 0;
                scope->is_typedef = 0;
            } break;
            case cparse_Node_DECLARATOR: {
                _Bool is_function = !scope->is_parameters && node.subtree_size > 1 && cparse_node_kind(nodes[node_index - 1]) == cparse_Node_FUNCTION;
                cparse_Symbol_Kind symbol_kind = is_function ? cparse_Symbol_FUNCTION : cparse_Symbol_VARIABLE;
                if (scope->is_typedef) symbol_kind = cparse_Symbol_TYPEDEF;

                _Bool declares_name = token_kind == cparse_Token_IDENTIFIER && !scope->is_body;
                if (declares_name) {
                    _Bool type_is_unknown = !!(scope->declaration_attribute_effects & cparse__Attribute_Effect_TYPE);
                    _Bool typedef_has_attribute = symbol_kind == cparse_Symbol_TYPEDEF && scope->declaration_attribute_effects != 0;
                    type_is_unknown = type_is_unknown || typedef_has_attribute;
                    unsigned type_index = type_is_unknown ? 0 : cparse__type_before(p, node_index);
                    if (scope->is_parameters) {
                        cparse_Type type = t->types.types[t->types.types[type_index].type_index_without_typedefs];
                        _Bool is_array = cparse_type_kind(type) == cparse_Node_ARRAY;
                        if (is_array) type_index = cparse_type_inner_type_index(type);
                        _Bool is_function_type = cparse_type_kind(type) == cparse_Node_FUNCTION;
                        if (is_array || is_function_type) type_index = cparse_type_wrap(&t->types, type_index, cparse_Node_POINTER, 0);
                    }
                    *symbol_or_type_index = cparse__symbol_declare(p, node_index, symbol_kind, type_index);
                }
            } break;
            case cparse_Node_ENUMERATOR: {
                _Bool has_value = node.subtree_size > 1 && cparse_node_kind(nodes[node_index - 1]) != cparse_Node_ATTRIBUTE;
                unsigned previous_index = node_index - node.subtree_size;
                _Bool is_first = cparse_node_kind(nodes[previous_index]) != cparse_Node_ENUMERATOR;

                cparse_Constant value = { .is_known = 1 };
                if (has_value) value = cparse_constant_value(p, node_index - 1);
                else if (!is_first) {
                    cparse_Symbol previous = t->symbols[t->symbol_or_type_index_from_node_index[previous_index]];
                    value.bits = (unsigned long long)((long long)previous.data.enum_value + 1);
                    value.is_known = previous.enum_value_is_known;
                }

                unsigned symbol_index = cparse__symbol_declare(p, node_index, cparse_Symbol_ENUM_CONSTANT, 0);
                *symbol_or_type_index = symbol_index;
                if (symbol_index != 0) {
                    static const long long INT_VALUE_MAX = 0x7fffffff;
                    long long enum_value = (long long)value.bits;
                    _Bool is_too_large = value.is_unsigned && enum_value < 0;
                    _Bool fits_in_enum = -INT_VALUE_MAX - 1 <= enum_value && enum_value <= INT_VALUE_MAX && !is_too_large;
                    _Bool enum_value_is_known = value.is_known && fits_in_enum;
                    t->symbols[symbol_index].data.enum_value = enum_value_is_known ? (int)enum_value : 0;
                    t->symbols[symbol_index].enum_value_is_known = enum_value_is_known;
                }
            } break;
            case cparse_Node_NAME: case cparse_Node_NAMED_TYPE: {
                unsigned identifier_index = cparse_token_identifier_index(p, token_index);
                unsigned symbol_index = cparse_symbol_index(t, identifier_index, 0);
                if (kind == cparse_Node_NAME) *symbol_or_type_index = symbol_index;
                else *symbol_or_type_index = cparse_type_wrap(&t->types, t->symbols[symbol_index].data.type_index, kind, identifier_index);
            } break;
            case cparse_Node_CALL: {
                unsigned function_type_index = cparse__type_pointed_to(&t->types, cparse_node_type_index(p, cparse_called_node_index(nodes, node_index)));
                cparse_Type function = t->types.types[cparse_type_skip(&t->types, function_type_index, CPARSE_TYPE_TYPEDEF)];
                _Bool is_function = cparse_type_kind(function) == cparse_Node_FUNCTION;
                if (is_function) *symbol_or_type_index = cparse__type_of_value(&t->types, cparse_type_inner_type_index(function));
            } break;
            case cparse_Node_CAST: {
                unsigned type_node_index = node_index - 1 - nodes[node_index - 1].subtree_size;
                *symbol_or_type_index = cparse__type_of_value(&t->types, t->symbol_or_type_index_from_node_index[type_node_index]);
            } break;
            case cparse_Node_COMPOUND_LITERAL: {
                unsigned type_node_index = node_index - 1 - nodes[node_index - 1].subtree_size;
                *symbol_or_type_index = cparse__array_type_complete(p, t->symbol_or_type_index_from_node_index[type_node_index], node_index - 1);
            } break;
            case cparse_Node_GENERIC: {
                unsigned control_index = node_index;
                unsigned child_count_max = nodes[node_index].subtree_size - 1;
                for (unsigned i = 0; i < child_count_max && cparse_node_child_previous(nodes, node_index, &control_index); i += 1) {}
                unsigned control_type_index = cparse__type_of_value(&t->types, cparse_node_type_index(p, control_index));
                control_type_index = t->types.types[control_type_index].type_index_without_typedefs;

                unsigned default_type_index = 0;
                unsigned matching_type_index = 0;
                _Bool has_match = 0;
                _Bool types_are_known = control_type_index != 0 && cparse_type_kind(t->types.types[control_type_index]) != cparse_Node_ENUM;
                for (unsigned i = 0, case_index = node_index; i < child_count_max && cparse_node_child_previous(nodes, node_index, &case_index) && case_index != control_index; i += 1) {
                    unsigned value_index = case_index - 1;
                    _Bool is_default = nodes[case_index].subtree_size == 1 + nodes[value_index].subtree_size;
                    if (is_default) default_type_index = cparse_node_type_index(p, value_index);
                    else {
                        unsigned type_node_index = value_index - nodes[value_index].subtree_size;
                        unsigned case_type_index = t->types.types[t->symbol_or_type_index_from_node_index[type_node_index]].type_index_without_typedefs;
                        _Bool matches = case_type_index == control_type_index;
                        if (matches) matching_type_index = cparse_node_type_index(p, value_index);
                        has_match = has_match || matches;
                        types_are_known = types_are_known && case_type_index != 0;
                    }
                }
                if (types_are_known) *symbol_or_type_index = has_match ? matching_type_index : default_type_index;
            } break;
            case cparse_Node_INDEX: {
                unsigned index_index = node_index - 1;
                unsigned array_index = index_index - nodes[index_index].subtree_size;
                unsigned element_type_index = cparse__type_pointed_to(&t->types, cparse_node_type_index(p, array_index));
                if (element_type_index == 0) element_type_index = cparse__type_pointed_to(&t->types, cparse_node_type_index(p, index_index));
                *symbol_or_type_index = element_type_index;
            } break;
            case cparse_Node_INFIX: {
                _Bool is_logic = token_kind == cparse_Token_AND || token_kind == cparse_Token_OR;
                unsigned right_index = node_index - 1;
                unsigned left_index = right_index - nodes[right_index].subtree_size - is_logic;
                unsigned left_type_index = cparse__type_of_value(&t->types, cparse_node_type_index(p, left_index));
                unsigned right_type_index = cparse__type_of_value(&t->types, cparse_node_type_index(p, right_index));
                cparse_Node_Kind left_kind = cparse__type_arithmetic_kind(t, left_type_index);
                cparse_Node_Kind right_kind = cparse__type_arithmetic_kind(t, right_type_index);
                _Bool left_is_pointer = cparse_type_kind(t->types.types[cparse_type_skip(&t->types, left_type_index, CPARSE_TYPE_TYPEDEF)]) == cparse_Node_POINTER;
                _Bool right_is_pointer = cparse_type_kind(t->types.types[cparse_type_skip(&t->types, right_type_index, CPARSE_TYPE_TYPEDEF)]) == cparse_Node_POINTER;

                switch (token_kind) {
                    case ',': *symbol_or_type_index = right_type_index; break;
                    case '=':
                    case cparse_Token_BIT_AND_ASSIGN: case cparse_Token_BIT_OR_ASSIGN: case cparse_Token_DIVIDE_ASSIGN: case cparse_Token_LEFT_SHIFT_ASSIGN:
                    case cparse_Token_MINUS_ASSIGN: case cparse_Token_MODULO_ASSIGN: case cparse_Token_MULTIPLY_ASSIGN: case cparse_Token_PLUS_ASSIGN:
                    case cparse_Token_RIGHT_SHIFT_ASSIGN: case cparse_Token_XOR_ASSIGN: {
                        *symbol_or_type_index = left_type_index;
                    } break;
                    case '<': case '>':
                    case cparse_Token_AND: case cparse_Token_EQUALITY_CHECK: case cparse_Token_GREATER_THAN_OR_EQUAL:
                    case cparse_Token_LESS_THAN_OR_EQUAL: case cparse_Token_NOT_EQUALS: case cparse_Token_OR: {
                        _Bool left_ok = left_kind != 0 || left_is_pointer;
                        _Bool right_ok = right_kind != 0 || right_is_pointer;
                        _Bool operands_ok = left_ok && right_ok;
                        if (operands_ok) *symbol_or_type_index = (unsigned)cparse_Node_INT;
                    } break;
                    case cparse_Token_LEFT_SHIFT: case cparse_Token_RIGHT_SHIFT: {
                        *symbol_or_type_index = (unsigned)cparse__arithmetic_type_common(t->target, left_kind, left_kind);
                    } break;
                    default: {
                        _Bool can_move_pointer = token_kind == '+' || token_kind == '-';
                        if (can_move_pointer && left_is_pointer && right_kind != 0) *symbol_or_type_index = left_type_index;
                        else if (token_kind == '+' && left_kind != 0 && right_is_pointer) *symbol_or_type_index = right_type_index;
                        else if (token_kind == '-' && left_is_pointer && right_is_pointer) {
                            enum { UNSIGNED = (int)cparse_Node_INT_UNSIGNED - (int)cparse_Node_INT };
                            *symbol_or_type_index = (unsigned)t->target.size_type - UNSIGNED;
                        } else *symbol_or_type_index = (unsigned)cparse__arithmetic_type_common(t->target, left_kind, right_kind);
                    } break;
                }
            } break;
            case cparse_Node_INITIALIZER: {
                unsigned symbol_index = t->symbol_or_type_index_from_node_index[node_index - node.subtree_size];
                unsigned type_index = t->symbols[symbol_index].data.type_index;
                unsigned value_index = node_index - 1;
                if (type_index == (unsigned)cparse_Node_AUTO_TYPE) type_index = cparse__type_of_value(&t->types, cparse_node_type_index(p, value_index));
                else type_index = cparse__array_type_complete(p, type_index, value_index);
                t->symbols[symbol_index].data.type_index = type_index;
            } break;
            case cparse_Node_LITERAL: {
                _Bool is_string = cparse_Token_STRING <= token_kind && token_kind <= cparse_Token__STRING_LAST;
                if (is_string) {
                    cparse_Token_Flags prefix = 0;
                    unsigned count = 1;
                    _Bool is_ascii = 1;
                    _Bool reading = 1;
                    for (unsigned string_number = 0; reading && string_number <= CPARSE_NODE_TOKEN_INDEX_MAX; string_number += 1) {
                        prefix |= (cparse_Token_Flags)token_kind & cparse_Token_Flag_PREFIX_MASK;
                        cparse_String string = cparse_token_string_at(p, token_index);
                        for (const char *c = string.start; c < string.end;) {
                            unsigned line_continuation_size = cparse__line_continuation_size(c);
                            _Bool is_escape = line_continuation_size == 0 && *c == '\\';
                            c += 1;
                            char first = is_escape ? *c : line_continuation_size == 0 ? c[-1] : 0;
                            is_ascii = is_ascii && (unsigned char)first < 0x80;
                            if (is_escape) c += 1;
                            if (line_continuation_size > 0) c += line_continuation_size - 1;

                            _Bool is_hexadecimal = is_escape && first == 'x';
                            unsigned digits_left = 0;
                            if (is_hexadecimal) digits_left = ~0u;
                            _Bool is_octal = is_escape && cparse__digit_value(first) < 8;
                            if (is_octal) digits_left = 2;
                            unsigned base = is_hexadecimal ? 16 : 8;
                            for (; digits_left > 0 && c < string.end && cparse__digit_value(*c) < base; c += 1) digits_left -= 1;
                            count += line_continuation_size == 0;
                        }
                        token_index += 1;
                        token_kind = cparse__token_kind_at(p, token_index);
                        reading = cparse_Token_STRING <= token_kind && token_kind <= cparse_Token__STRING_LAST;
                    }

                    static const cparse_Node_Kind character_types[(unsigned)cparse_Token_Flag_PREFIX_MASK + 1] = {
                        [0] = cparse_Node_CHAR,
                        [(unsigned)cparse_Token_Flag_PREFIX_UTF8] = cparse_Node_CHAR,
                        [(unsigned)cparse_Token_Flag_PREFIX_UTF16] = cparse_Node_SHORT_UNSIGNED,
                        [(unsigned)cparse_Token_Flag_PREFIX_UTF32] = cparse_Node_INT_UNSIGNED,
                    };
                    cparse_Node_Kind character_type = prefix == cparse_Token_Flag_PREFIX_WIDE ? t->target.wide_character_type : character_types[(unsigned)prefix];
                    if (character_type != 0) {
                        _Bool count_ok = character_type == cparse_Node_CHAR || is_ascii;
                        *symbol_or_type_index = cparse_type_wrap(&t->types, (unsigned)character_type, cparse_Node_ARRAY, count_ok ? count : CPARSE_ARRAY_COUNT_UNKNOWN);
                    }
                } else switch (token_kind) {
                    case cparse_Token_CHARACTER: *symbol_or_type_index = (unsigned)cparse_Node_INT; break;
                    case cparse_Token_CHARACTER_UTF16: *symbol_or_type_index = (unsigned)cparse_Node_SHORT_UNSIGNED; break;
                    case cparse_Token_CHARACTER_UTF32: *symbol_or_type_index = (unsigned)cparse_Node_INT_UNSIGNED; break;
                    case cparse_Token_CHARACTER_WIDE: *symbol_or_type_index = (unsigned)t->target.wide_character_type; break;
                    case cparse_Token_FLOAT: *symbol_or_type_index = (unsigned)cparse_Node_DOUBLE; break;
                    case cparse_Token_FLOAT_SUFFIX_FLOAT: *symbol_or_type_index = (unsigned)cparse_Node_FLOAT; break;
                    case cparse_Token_FLOAT_SUFFIX_LONG: *symbol_or_type_index = (unsigned)cparse_Node_LONG_DOUBLE; break;
                    default: break;
                }
            } break;
            case cparse_Node_MEMBER: {
                enum { SKIPPED = CPARSE_TYPE_QUALIFIERS | cparse_type_flag(cparse_Node_ATOMIC) };
                unsigned owner_type_index = cparse_node_type_index(p, node_index - 1);
                _Bool is_through_pointer = cparse_token_kind(p->tokens[token_index - 1]) == cparse_Token_ARROW;
                if (is_through_pointer) owner_type_index = cparse__type_pointed_to(&t->types, owner_type_index);
                owner_type_index = t->types.types[owner_type_index].type_index_without_typedefs;

                cparse_Type owner = t->types.types[cparse_type_skip(&t->types, owner_type_index, SKIPPED)];
                _Bool has_fields = cparse_type_kind(owner) == cparse_Node_STRUCT || cparse_type_kind(owner) == cparse_Node_UNION;
                if (has_fields) {
                    enum { QUALIFIER_COUNT = cparse_Node_ATOMIC - cparse_Node_CONST + 1 };
                    unsigned identifier_index = cparse_token_identifier_index(p, token_index);
                    unsigned type_index = t->fields[cparse_field_index(t, owner.detail, identifier_index)].type_index;
                    cparse_Type outer = t->types.types[owner_type_index];
                    for (int qualifier_number = 0; qualifier_number < QUALIFIER_COUNT && type_index != 0 && cparse_type_kind(outer) != cparse_type_kind(owner); qualifier_number += 1) {
                        type_index = cparse_type_wrap(&t->types, type_index, cparse_type_kind(outer), 0);
                        outer = t->types.types[cparse_type_inner_type_index(outer)];
                    }
                    *symbol_or_type_index = type_index;
                }
            } break;
            case cparse_Node_POSTFIX: *symbol_or_type_index = cparse__type_of_value(&t->types, cparse_node_type_index(p, node_index - 1)); break;
            case cparse_Node_PREFIX: {
                unsigned operand_type_index = cparse_node_type_index(p, node_index - 1);
                unsigned value_type_index = cparse__type_of_value(&t->types, operand_type_index);
                cparse_Node_Kind arithmetic_kind = cparse__type_arithmetic_kind(t, value_type_index);
                switch (token_kind) {
                    case '&': if (operand_type_index != 0) *symbol_or_type_index = cparse_type_wrap(&t->types, operand_type_index, cparse_Node_POINTER, 0); break;
                    case '*': *symbol_or_type_index = cparse__type_pointed_to(&t->types, value_type_index); break;
                    case '!': {
                        _Bool is_pointer = cparse_type_kind(t->types.types[cparse_type_skip(&t->types, value_type_index, CPARSE_TYPE_TYPEDEF)]) == cparse_Node_POINTER;
                        if (arithmetic_kind != 0 || is_pointer) *symbol_or_type_index = (unsigned)cparse_Node_INT;
                    } break;
                    case '+': case '-': case '~': *symbol_or_type_index = (unsigned)cparse__arithmetic_type_common(t->target, arithmetic_kind, arithmetic_kind); break;
                    case cparse_Token_MINUS_MINUS: case cparse_Token_PLUS_PLUS: *symbol_or_type_index = value_type_index; break;
                    case cparse_Token_ALIGNOF: case cparse_Token_SIZEOF: *symbol_or_type_index = (unsigned)t->target.size_type; break;
                    case cparse_Token_EXTENSION: *symbol_or_type_index = operand_type_index; break;
                    default: break;
                }
            } break;
            case cparse_Node_SPECIFIER: {
                scope->is_extern = scope->is_extern || token_kind == cparse_Token_EXTERN;
                scope->is_typedef = scope->is_typedef || token_kind == cparse_Token_TYPEDEF;
            } break;
            case cparse_Node_STATEMENT_EXPRESSION: {
                unsigned last_index = node_index - 2;
                _Bool has_value = cparse_node_kind(nodes[last_index]) == cparse_Node_STATEMENT && nodes[last_index].subtree_size > 1;
                *symbol_or_type_index = has_value ? cparse__type_of_value(&t->types, cparse_node_type_index(p, last_index - 1)) : (unsigned)cparse_Node_VOID;
                if (cparse_node_kind(nodes[last_index]) == cparse_Node_LABEL) *symbol_or_type_index = 0;
            } break;
            case cparse_Node_TERNARY: {
                enum { LEFT, RIGHT, SIDE_COUNT };
                unsigned right_index = node_index - 1;
                unsigned left_index = right_index - nodes[right_index].subtree_size - 1;
                if (cparse_node_kind(nodes[left_index]) == cparse_Node_TERNARY_CONDITION) left_index -= 1;
                unsigned value_indices[SIDE_COUNT] = { left_index, right_index };

                unsigned type_indices[SIDE_COUNT] = {0};
                unsigned pointed_to[SIDE_COUNT] = {0};
                unsigned pointed_to_unqualified[SIDE_COUNT] = {0};
                _Bool is_null[SIDE_COUNT] = {0};
                cparse_Node_Kind arithmetic_kinds[SIDE_COUNT] = {0};
                unsigned qualifiers = 0;

                for (unsigned side = 0; side < SIDE_COUNT; side += 1) {
                    unsigned value_index = value_indices[side];
                    type_indices[side] = cparse__type_of_value(&t->types, cparse_node_type_index(p, value_index));
                    arithmetic_kinds[side] = cparse__type_arithmetic_kind(t, type_indices[side]);
                    pointed_to[side] = cparse__type_pointed_to(&t->types, type_indices[side]);

                    unsigned without_typedefs = t->types.types[pointed_to[side]].type_index_without_typedefs;
                    pointed_to_unqualified[side] = cparse_type_skip(&t->types, without_typedefs, CPARSE_TYPE_QUALIFIERS);
                    enum { QUALIFIER_COUNT = cparse_Node_ATOMIC - cparse_Node_CONST + 1 };
                    for (int qualifier_number = 0; qualifier_number < QUALIFIER_COUNT && without_typedefs != pointed_to_unqualified[side]; qualifier_number += 1) {
                        qualifiers |= cparse_type_flag(cparse_type_kind(t->types.types[without_typedefs]));
                        without_typedefs = cparse_type_inner_type_index(t->types.types[without_typedefs]);
                    }

                    _Bool is_cast_to_void_pointer = cparse_node_kind(nodes[value_index]) == cparse_Node_CAST && t->types.types[pointed_to[side]].type_index_without_typedefs == (unsigned)cparse_Node_VOID;
                    _Bool can_be_null = arithmetic_kinds[side] != 0 || is_cast_to_void_pointer;
                    cparse_Constant value = {0};
                    if (can_be_null) {
                        unsigned null_index = is_cast_to_void_pointer ? value_index - 1 : value_index;
                        value = cparse_constant_value(p, null_index);
                    }
                    is_null[side] = value.is_known && value.bits == 0;
                }

                _Bool both_are_pointers = pointed_to[LEFT] != 0 && pointed_to[RIGHT] != 0;
                _Bool types_are_same = t->types.types[type_indices[LEFT]].type_index_without_typedefs == t->types.types[type_indices[RIGHT]].type_index_without_typedefs;

                _Bool one_is_void_pointer = pointed_to_unqualified[LEFT] == (unsigned)cparse_Node_VOID || pointed_to_unqualified[RIGHT] == (unsigned)cparse_Node_VOID;
                _Bool pointed_to_types_fit = one_is_void_pointer || pointed_to_unqualified[LEFT] == pointed_to_unqualified[RIGHT];
                if (arithmetic_kinds[LEFT] != 0 && arithmetic_kinds[RIGHT] != 0) {
                    *symbol_or_type_index = (unsigned)cparse__arithmetic_type_common(t->target, arithmetic_kinds[LEFT], arithmetic_kinds[RIGHT]);
                } else if (types_are_same) *symbol_or_type_index = type_indices[LEFT];
                else if (pointed_to[LEFT] != 0 && is_null[RIGHT]) *symbol_or_type_index = type_indices[LEFT];
                else if (pointed_to[RIGHT] != 0 && is_null[LEFT]) *symbol_or_type_index = type_indices[RIGHT];
                else if (both_are_pointers && pointed_to_types_fit) {
                    unsigned type_index = one_is_void_pointer ? (unsigned)cparse_Node_VOID : pointed_to_unqualified[LEFT];
                    for (cparse_Node_Kind qualifier = cparse_Node_CONST; qualifier <= cparse_Node_RESTRICT; qualifier += 1) {
                        if (qualifiers & cparse_type_flag(qualifier)) type_index = cparse_type_wrap(&t->types, type_index, qualifier, 0);
                    }
                    *symbol_or_type_index = cparse_type_wrap(&t->types, type_index, cparse_Node_POINTER, 0);
                }
            } break;
            default: break;
        }
    }
    t->nodes_read = node_count;

    if (t->types.error_kind != 0) cparse__parser_error(p, t->types.error_kind);
}

static _Bool cparse__type_is_at(cparse_Parser *p, unsigned token_index) {
    cparse_Token_Kind kind = cparse__token_kind_at(p, token_index);
    _Bool is_type = cparse__token_is_declaration_keyword(kind);
    if (kind == cparse_Token_IDENTIFIER) {
        cparse_Symbols *t = p->symbols;
        cparse__symbols_update(p);
        unsigned identifier_index = cparse_token_identifier_index(p, token_index);
        is_type = t->symbols[cparse_symbol_index(t, identifier_index, 0)].kind == cparse_Symbol_TYPEDEF;
    }
    return is_type;
}

static cparse_Node_Kind cparse__qualifier_node_kind(cparse_Token_Kind kind) {
    cparse_Node_Kind node_kind = 0;
    switch (kind) {
        case cparse_Token_ATOMIC: node_kind = cparse_Node_ATOMIC; break;
        case cparse_Token_CONST: node_kind = cparse_Node_CONST; break;
        case cparse_Token_RESTRICT: node_kind = cparse_Node_RESTRICT; break;
        case cparse_Token_VOLATILE: node_kind = cparse_Node_VOLATILE; break;
        default: break;
    }
    return node_kind;
}

static void cparse__skip_brackets(cparse_Parser *p) {
    unsigned nesting = 0;
    _Bool is_inside = 1;
    for (unsigned token_number = 0; is_inside && token_number <= CPARSE_NODE_TOKEN_INDEX_MAX; token_number += 1) {
        cparse_Token_Kind kind = cparse__token_kind_now(p);
        if (kind == '(' || kind == '[' || kind == '{') nesting += 1;
        if (kind == ')' || kind == ']' || kind == '}') nesting -= 1;
        if (kind == cparse_Token_END_OK || kind == cparse_Token_ERROR) {
            cparse__parser_error(p, cparse_Error_BRACKET_NOT_CLOSED);
            nesting = 0;
        }
        p->token_index += 1;
        is_inside = nesting > 0;
    }
}

static _Bool cparse__token_is_attribute(cparse_Token_Kind kind) {
    _Bool is_attribute = kind == cparse_Token_ASM || kind == cparse_Token_ATTRIBUTE || kind == cparse_Token_CALLING_CONVENTION;
    return is_attribute || kind == cparse_Token_DECLSPEC || kind == cparse_Token_EXTENSION || kind == cparse_Token_POINTER_QUALIFIER;
}

static void cparse__parse_attributes(cparse_Parser *p) {
    cparse_Token_Kind kind = cparse__token_kind_now(p);
    for (unsigned attribute_number = 0; attribute_number <= CPARSE_NODE_TOKEN_INDEX_MAX && cparse__token_is_attribute(kind); attribute_number += 1) {
        if (kind != cparse_Token_EXTENSION) cparse__node_push(p, cparse_Node_ATTRIBUTE, p->token_index, p->node_count);
        p->token_index += 1;

        _Bool has_brackets = kind == cparse_Token_ASM || kind == cparse_Token_ATTRIBUTE || kind == cparse_Token_DECLSPEC;
        if (has_brackets) {
            if (cparse__token_kind_now(p) == '(') cparse__skip_brackets(p);
            else cparse__expect(p, '(');
        }
        kind = cparse__token_kind_now(p);
    }
}

static void cparse__parse_asm(cparse_Parser *p) {
    unsigned token_index = p->token_index;
    p->token_index += 1;
    _Bool is_word = 1;
    for (unsigned word_number = 0; word_number <= CPARSE_NODE_TOKEN_INDEX_MAX && is_word; word_number += 1) {
        cparse_Token_Kind kind = cparse__token_kind_now(p);
        is_word = kind == cparse_Token_GOTO || kind == cparse_Token_VOLATILE;
        p->token_index += is_word;
    }
    cparse__skip_brackets(p);
    cparse__expect(p, ';');
    cparse__node_push(p, cparse_Node_ASM, token_index, p->node_count);
}

CPARSE_FUNCTION unsigned cparse_node_child_count(const cparse_Node *nodes, unsigned node_index) {
    unsigned count = 0;
    unsigned child_count_max = nodes[node_index].subtree_size - 1;
    for (unsigned i = 0, child_node_index = node_index; i < child_count_max && cparse_node_child_previous(nodes, node_index, &child_node_index); i += 1) count += 1;
    return count;
}

CPARSE_FUNCTION _Bool cparse_node_child_previous(const cparse_Node *nodes, unsigned node_index, unsigned *child_node_index) {
    unsigned end_node_index = *child_node_index;
    if (end_node_index != node_index) end_node_index += 1 - nodes[end_node_index].subtree_size;

    unsigned first_node_index = node_index + 1 - nodes[node_index].subtree_size;
    _Bool has_child = end_node_index > first_node_index;
    if (has_child) *child_node_index = end_node_index - 1;
    return has_child;
}

CPARSE_FUNCTION unsigned cparse_node_children(const cparse_Node *nodes, unsigned node_index, unsigned *children, unsigned child_capacity) {
    unsigned child_count = cparse_node_child_count(nodes, node_index);
    for (unsigned i = 0, child_node_index = node_index; i < child_count && cparse_node_child_previous(nodes, node_index, &child_node_index); i += 1) {
        unsigned child_position = child_count - 1 - i;
        if (child_position < child_capacity) children[child_position] = child_node_index;
    }
    return child_count;
}

CPARSE_FUNCTION _Bool cparse_node_is(const cparse_Parser *p, unsigned node_index, cparse_Node_Kind kind, cparse_Token_Kind token_kind) {
    return cparse_node_kind(p->nodes[node_index]) == kind && cparse_node_token_kind(p, node_index) == token_kind;
}

CPARSE_FUNCTION cparse_Token_Kind cparse_node_token_kind(const cparse_Parser *p, unsigned node_index) {
    return cparse_token_kind(p->tokens[cparse_node_token_index(p->nodes[node_index])]);
}

CPARSE_FUNCTION unsigned cparse_node_type_index(const cparse_Parser *p, unsigned node_index) {
    const cparse_Symbols *t = p->symbols;
    unsigned type_index = t->symbol_or_type_index_from_node_index[node_index];
    cparse_Node_Kind kind = cparse_node_kind(p->nodes[node_index]);
    _Bool has_symbol = kind == cparse_Node_NAME || kind == cparse_Node_DECLARATOR || kind == cparse_Node_ENUMERATOR;
    if (has_symbol) {
        cparse_Symbol symbol = t->symbols[type_index];
        type_index = symbol.kind == cparse_Symbol_ENUM_CONSTANT ? (unsigned)cparse_Node_INT : symbol.data.type_index;
    }

    unsigned token_index = cparse_node_token_index(p->nodes[node_index]);
    cparse_Token_Kind token_kind = cparse_token_kind(p->tokens[token_index]);
    _Bool is_integer = kind == cparse_Node_LITERAL && token_kind >= cparse_Token_INTEGER;
    if (is_integer) {
        _Bool value_ok = 0;
        unsigned long long value = cparse_number_value(cparse_token_string_at(p, token_index), token_kind, &value_ok);
        type_index = value_ok ? (unsigned)cparse__integer_literal_type(t->target, token_kind, value) : 0;
    }
    return type_index;
}

CPARSE_FUNCTION unsigned long long cparse_number_value(cparse_String string, cparse_Token_Kind kind, _Bool *ok) {
    unsigned long long value = 0;
    _Bool value_ok = 1;
    _Bool is_integer = kind >= cparse_Token_INTEGER;

    if (is_integer) {
        static const unsigned bases[] = {
            [(unsigned)cparse_Token_Flag_BASE_10] = 10,
            [(unsigned)cparse_Token_Flag_BASE_2] = 2,
            [(unsigned)cparse_Token_Flag_BASE_8] = 8,
            [(unsigned)cparse_Token_Flag_BASE_16] = 16,
        };
        unsigned base = bases[(unsigned)kind & (unsigned)cparse_Token_Flag_BASE_MASK];
        _Bool has_prefix = base == 2 || base == 16;
        for (const char *c = string.start + 2 * has_prefix; c < string.end && cparse__digit_value(*c) < base; c += 1) {
            unsigned digit = cparse__digit_value(*c);
            value_ok = value_ok && value <= (~0ull - digit) / base;
            value = value * base + digit;
        }
    } else {
        const char *c = string.start;
        _Bool is_escape = *c == '\\';
        c += is_escape;
        _Bool is_hexadecimal = is_escape && *c == 'x';
        _Bool is_octal = is_escape && cparse__digit_value(*c) < 8;

        if (is_hexadecimal || is_octal) {
            c += is_hexadecimal;
            unsigned base = is_hexadecimal ? 16 : 8;
            for (; c < string.end; c += 1) value = value * base + cparse__digit_value(*c);
        } else {
            value = (unsigned char)*c;
            static const char escapes[256] = { ['a'] = '\a', ['b'] = '\b', ['f'] = '\f', ['n'] = '\n', ['r'] = '\r', ['t'] = '\t', ['v'] = '\v' };
            _Bool has_special_value = is_escape && escapes[value] != 0;
            if (has_special_value) value = (unsigned char)escapes[value];
        }

        _Bool is_signed_char = kind == cparse_Token_CHARACTER;
        if (is_signed_char) value = (unsigned long long)(signed char)value;
    }

    *ok = value_ok;
    return value;
}

static void cparse__steps_push(cparse_Parser *p, const cparse_Step *steps, unsigned step_count) {
    _Bool has_space = step_count <= p->step_index;
    if (has_space) {
        p->step_index -= step_count;
        for (unsigned i = 0; i < step_count; i += 1) p->steps[p->step_index + i] = steps[i];
    } else cparse__parser_error(p, cparse_Error_CODE_TOO_DEEP);
}

#define CPARSE__STEPS_PUSH(p, ...) cparse__steps_push((p), (cparse_Step[]){ __VA_ARGS__ }, (unsigned)(sizeof((cparse_Step[]){ __VA_ARGS__ }) / sizeof(cparse_Step)))

CPARSE_FUNCTION _Bool cparse_parse(cparse_Parser *p) {
    p->step_index = CPARSE_PARSER_DEPTH_MAX;
    p->token_limit = 0;
    if (p->node_count == 0) p->nodes_read = 0;
    CPARSE_ASSERT(p->symbols != 0);
    CPARSE_ASSERT(p->lexer != 0 && p->token_sources != 0);
    CPARSE_ASSERT(p->node_capacity <= p->symbols->node_capacity);
    p->symbols->nodes_read = p->node_count;
    if (p->node_count == 0) p->symbols->local_symbol_count = 0;

    cparse_Token_Kind first_kind = cparse__token_kind_now(p);
    _Bool has_ended = first_kind == cparse_Token_END_OK;
    if (has_ended) {
    } else if (first_kind == ';') {
        cparse__node_push(p, cparse_Node_EMPTY, p->token_index, p->node_count);
        p->token_index += 1;
    } else if (first_kind == cparse_Token_ASM) cparse__parse_asm(p);
    else if (first_kind == cparse_Token_STATIC_ASSERT) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_STATIC_ASSERT });
    else if (first_kind == cparse_Token_EXTENSION || cparse__type_is_at(p, p->token_index)) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_DECLARATION });
    else cparse__parser_error(p, cparse_Error_DECLARATION_MISSING);

    enum {
        DECLARATION_IS_FIELD = 1 << 0,
        DECLARATION_HAS_DECLARATOR = 1 << 1,
        DECLARATOR_CAN_BE_NAMED = 1 << 0,
        DECLARATOR_MUST_BE_NAMED = 1 << 1,
        DECLARATOR_IS_INNER = 1 << 2,
        LIST_HAS_ITEM = 1 << 0,
        LIST_ITEM_HAS_DESIGNATOR = 1 << 1,
        TYPE_CAN_BE_CAST = 1 << 0,
    };

    enum { STEPS_PER_TOKEN_MAX = 64 };
    static const unsigned long long STEP_COUNT_MAX = (unsigned long long)STEPS_PER_TOKEN_MAX * CPARSE_NODE_TOKEN_INDEX_MAX;
    unsigned declarator_name_token_index = 0;
    for (unsigned long long step_number = 0; step_number < STEP_COUNT_MAX && p->step_index < CPARSE_PARSER_DEPTH_MAX && p->error.kind == 0; step_number += 1) {
        cparse_Step step = p->steps[p->step_index];
        p->step_index += 1;
        unsigned token_index = p->token_index;
        unsigned first_node_index = p->node_count;

        switch (step.kind) {
            case cparse_Step_END: {
                if (step.token_kind != 0) cparse__expect(p, step.token_kind);
                if (step.node_kind != 0) cparse__node_push(p, step.node_kind, step.token_index, step.first_node_index);
            } break;
            case cparse_Step_LEAF: {
                if (step.token_kind != 0) cparse__expect(p, step.token_kind);
                cparse__node_push(p, step.node_kind, step.token_index, first_node_index);
            } break;
            case cparse_Step_TOKEN_SET: p->token_index = step.token_index; break;

            case cparse_Step_EXPRESSION: case cparse_Step_EXPRESSION_REST: {
                _Bool needs_operand = step.kind == cparse_Step_EXPRESSION;
                if (needs_operand) step.first_node_index = first_node_index;
                if (step.token_kind != 0) cparse__expect(p, step.token_kind);
                if (step.node_kind != 0) cparse__node_push(p, step.node_kind, step.token_index, step.first_node_index);

                step.kind = cparse_Step_EXPRESSION_REST;
                _Bool reading = p->error.kind == 0;
                for (unsigned part_number = 0; reading && part_number <= CPARSE_NODE_TOKEN_INDEX_MAX; part_number += 1) {
                    step.token_index = p->token_index;
                    step.token_kind = 0;
                    step.node_kind = 0;
                    cparse_Token_Kind kind = cparse__token_kind_now(p);
                    unsigned precedence = cparse__infix_precedence[kind];
                    if (needs_operand) {
                        needs_operand = 0;
                        static const _Bool is_prefix_operator[cparse_Token__VALUE_COUNT] = {
                            ['!'] = 1, ['&'] = 1, ['*'] = 1, ['+'] = 1, ['-'] = 1, ['~'] = 1,
                            [cparse_Token_ALIGNOF] = 1,
                            [cparse_Token_EXTENSION] = 1,
                            [cparse_Token_MINUS_MINUS] = 1,
                            [cparse_Token_PLUS_PLUS] = 1,
                            [cparse_Token_SIZEOF] = 1,
                        };
                        if (kind == cparse_Token_IDENTIFIER) {
                            cparse__node_push(p, cparse_Node_NAME, step.token_index, step.first_node_index);
                            p->token_index += 1;
                        } else if (kind >= cparse_Token_STRING) {
                            cparse__node_push(p, cparse_Node_LITERAL, step.token_index, step.first_node_index);
                            p->token_index += 1;
                            cparse_Token_Kind next_kind = cparse__token_kind_now(p);
                            for (unsigned string_number = 0; string_number <= CPARSE_NODE_TOKEN_INDEX_MAX && kind <= cparse_Token__STRING_LAST && cparse_Token_STRING <= next_kind && next_kind <= cparse_Token__STRING_LAST; string_number += 1) {
                                p->token_index += 1;
                                next_kind = cparse__token_kind_now(p);
                            }
                        } else if (kind == '(') {
                            _Bool is_block = cparse__token_kind_at(p, step.token_index + 1) == '{';
                            _Bool is_type = !is_block && cparse__type_is_at(p, step.token_index + 1);
                            if (is_block) {
                                p->token_index += 1;
                                step.token_kind = ')';
                                step.node_kind = cparse_Node_STATEMENT_EXPRESSION;
                                CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_BLOCK }, step);
                                reading = 0;
                            } else if (is_type) {
                                CPARSE__STEPS_PUSH(p,
                                    { .kind = cparse_Step_TYPE_IN_PARENTHESES },
                                    { .kind = cparse_Step_EXPRESSION_AFTER_TYPE, .flags = TYPE_CAN_BE_CAST, .token_index = step.token_index, .first_node_index = step.first_node_index },
                                    step,
                                );
                                reading = 0;
                            } else {
                                p->token_index += 1;
                                step.token_kind = ')';
                                CPARSE__STEPS_PUSH(p, step);
                                step.precedence = cparse__Precedence_COMMA;
                                needs_operand = 1;
                            }
                        } else if (is_prefix_operator[kind]) {
                            p->token_index += 1;
                            step.node_kind = cparse_Node_PREFIX;
                            CPARSE__STEPS_PUSH(p, step);

                            _Bool can_have_type = kind == cparse_Token_ALIGNOF || kind == cparse_Token_SIZEOF;
                            _Bool has_type = can_have_type && cparse__token_kind_now(p) == '(' && cparse__type_is_at(p, step.token_index + 2);
                            if (has_type) {
                                CPARSE__STEPS_PUSH(p,
                                    { .kind = cparse_Step_TYPE_IN_PARENTHESES },
                                    { .kind = cparse_Step_EXPRESSION_AFTER_TYPE, .token_index = step.token_index + 1, .first_node_index = step.first_node_index },
                                );
                                reading = 0;
                            } else {
                                step.precedence = cparse__Precedence_PREFIX;
                                needs_operand = 1;
                            }
                        } else if (kind == cparse_Token_GENERIC) {
                            p->token_index += 1;
                            CPARSE__STEPS_PUSH(p,
                                { .token_kind = '(' },
                                { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_ASSIGN },
                                { .kind = cparse_Step_GENERIC_CASE, .token_index = step.token_index, .first_node_index = step.first_node_index },
                                step,
                            );
                            reading = 0;
                        } else cparse__parser_error(p, cparse_Error_EXPRESSION_MISSING);
                    } else if (kind == '(') {
                        p->token_index += 1;
                        CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_CALL_ARGUMENT, .token_index = step.token_index, .first_node_index = step.first_node_index }, step);
                        reading = 0;
                    } else if (kind == '[') {
                        p->token_index += 1;
                        step.token_kind = ']';
                        step.node_kind = cparse_Node_INDEX;
                        CPARSE__STEPS_PUSH(p, step);
                        step.precedence = cparse__Precedence_COMMA;
                        needs_operand = 1;
                    } else if (kind == '.' || kind == cparse_Token_ARROW) {
                        p->token_index += 1;
                        cparse__node_push(p, cparse_Node_MEMBER, p->token_index, step.first_node_index);
                        cparse__expect(p, cparse_Token_IDENTIFIER);
                    } else if (kind == cparse_Token_PLUS_PLUS || kind == cparse_Token_MINUS_MINUS) {
                        p->token_index += 1;
                        cparse__node_push(p, cparse_Node_POSTFIX, step.token_index, step.first_node_index);
                    } else if (precedence == cparse__Precedence_NONE || precedence < step.precedence) {
                        reading = 0;
                    } else if (kind == '?') {
                        p->token_index += 1;
                        cparse__node_push(p, cparse_Node_TERNARY_CONDITION, step.token_index, p->node_count);
                        step.node_kind = cparse_Node_TERNARY;
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_TERNARY_LEFT_END },
                            { .token_kind = ':' },
                            { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_TERNARY },
                            step,
                        );
                        if (cparse__token_kind_now(p) != ':') CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA });
                        reading = 0;
                    } else {
                        p->token_index += 1;
                        _Bool is_short_circuit = precedence == cparse__Precedence_AND || precedence == cparse__Precedence_OR;
                        if (is_short_circuit) cparse__node_push(p, cparse_Node_SHORT_CIRCUIT_LEFT, step.token_index, p->node_count);
                        step.node_kind = cparse_Node_INFIX;
                        CPARSE__STEPS_PUSH(p, step);
                        unsigned right_precedence = precedence == cparse__Precedence_ASSIGN ? precedence : precedence + 1;
                        step.precedence = (unsigned char)right_precedence;
                        needs_operand = 1;
                    }

                    if (needs_operand) step.first_node_index = p->node_count;
                    reading = reading && p->error.kind == 0;
                }
            } break;
            case cparse_Step_EXPRESSION_AFTER_TYPE: {
                _Bool is_literal = cparse__token_kind_now(p) == '{';
                if (is_literal) {
                    CPARSE__STEPS_PUSH(p,
                        { .kind = cparse_Step_INITIALIZER_LIST },
                        { .node_kind = cparse_Node_COMPOUND_LITERAL, .token_index = step.token_index, .first_node_index = step.first_node_index },
                    );
                } else if (step.flags & TYPE_CAN_BE_CAST) {
                    CPARSE__STEPS_PUSH(p,
                        { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_PREFIX },
                        { .node_kind = cparse_Node_CAST, .token_index = step.token_index, .first_node_index = step.first_node_index },
                    );
                }
            } break;
            case cparse_Step_CALL_ARGUMENT: {
                _Bool reading_simple_arguments = p->step_index >= 2;
                for (unsigned argument_number = 0; reading_simple_arguments && argument_number <= CPARSE_NODE_TOKEN_INDEX_MAX; argument_number += 1) {
                    enum { ARGUMENT_TOKEN_COUNT_MAX = 3 };
                    unsigned simple_token_index = p->token_index;
                    reading_simple_arguments = simple_token_index + ARGUMENT_TOKEN_COUNT_MAX <= p->token_limit && p->node_count < p->node_capacity;
                    if (reading_simple_arguments) {
                        const cparse_Token *argument_tokens = p->tokens + simple_token_index;
                        unsigned has_comma = !!(step.flags & LIST_HAS_ITEM);
                        _Bool is_separated = has_comma == 0 || cparse_token_kind(argument_tokens[0]) == ',';
                        cparse_Token_Kind end_kind = cparse_token_kind(argument_tokens[has_comma + 1]);
                        _Bool is_ended = end_kind == ',' || end_kind == ')';
                        cparse_Token_Kind operand_kind = cparse_token_kind(argument_tokens[has_comma]);
                        _Bool is_operand = operand_kind >= cparse_Token_STRING || operand_kind == cparse_Token_IDENTIFIER;
                        reading_simple_arguments = is_separated && is_ended && is_operand;
                        if (reading_simple_arguments) {
                            cparse_Node *argument_node = p->nodes + p->node_count;
                            cparse_Node_Kind argument_node_kind = operand_kind == cparse_Token_IDENTIFIER ? cparse_Node_NAME : cparse_Node_LITERAL;
                            argument_node->kind_and_token_index = (simple_token_index + has_comma) << CPARSE_NODE_KIND_BITS | (unsigned)argument_node_kind;
                            argument_node->subtree_size = 1;
                            p->node_count += 1;
                            p->token_index = simple_token_index + has_comma + 1;
                            step.flags = LIST_HAS_ITEM;
                        }
                    }
                }

                first_node_index = p->node_count;
                _Bool is_first = !(step.flags & LIST_HAS_ITEM);
                _Bool has_argument = is_first ? cparse__token_kind_now(p) != ')' : cparse__token_kind_now(p) == ',';
                if (has_argument) {
                    if (!is_first) p->token_index += 1;
                    unsigned argument_token_index = p->token_index;
                    cparse_Token_Kind argument_kind = cparse__token_kind_now(p);

                    _Bool is_type = cparse__token_is_declaration_keyword(argument_kind);
                    if (argument_kind == cparse_Token_IDENTIFIER && cparse__token_kind_at(p, argument_token_index + 1) == '*') {
                        unsigned after_stars_token_index = argument_token_index + 2;
                        while (after_stars_token_index <= CPARSE_NODE_TOKEN_INDEX_MAX && cparse__token_kind_at(p, after_stars_token_index) == '*') after_stars_token_index += 1;
                        cparse_Token_Kind after_stars_kind = cparse__token_kind_at(p, after_stars_token_index);
                        is_type = after_stars_kind == ')' || after_stars_kind == ',';
                    }

                    step.flags = LIST_HAS_ITEM;
                    if (is_type) {
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_TYPE_NAME },
                            { .node_kind = cparse_Node_TYPE, .token_index = argument_token_index, .first_node_index = first_node_index },
                            step,
                        );
                    } else CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_ASSIGN }, step);
                } else {
                    cparse__expect(p, ')');
                    cparse__node_push(p, cparse_Node_CALL, step.token_index, step.first_node_index);
                }
            } break;
            case cparse_Step_GENERIC_CASE: {
                _Bool has_case = cparse__token_kind_now(p) == ',';
                if (has_case) {
                    p->token_index += 1;
                    unsigned case_token_index = p->token_index;
                    CPARSE__STEPS_PUSH(p,
                        { .token_kind = ':' },
                        { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_ASSIGN },
                        { .node_kind = cparse_Node_GENERIC_CASE, .token_index = case_token_index, .first_node_index = first_node_index },
                        step,
                    );
                    if (cparse__token_kind_now(p) == cparse_Token_DEFAULT) p->token_index += 1;
                    else CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_TYPE_NAME }, { .node_kind = cparse_Node_TYPE, .token_index = case_token_index, .first_node_index = first_node_index });
                } else {
                    cparse__expect(p, ')');
                    cparse__node_push(p, cparse_Node_GENERIC, step.token_index, step.first_node_index);
                }
            } break;
            case cparse_Step_RANGE_END: {
                _Bool has_end = cparse__token_kind_now(p) == cparse_Token_ELLIPSIS;
                if (has_end) {
                    p->token_index += 1;
                    CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_TERNARY });
                }
            } break;
            case cparse_Step_TERNARY_LEFT_END: cparse__node_push(p, cparse_Node_TERNARY_LEFT, token_index, first_node_index); break;

            case cparse_Step_INITIALIZER_LIST: {
                CPARSE__STEPS_PUSH(p, { .token_kind = '{' }, { .kind = cparse_Step_INITIALIZER_LIST_ITEM, .token_index = token_index, .first_node_index = first_node_index });
            } break;
            case cparse_Step_INITIALIZER_LIST_ITEM: {
                _Bool has_designator = !!(step.flags & LIST_ITEM_HAS_DESIGNATOR);

                _Bool reading_simple_items = !has_designator && p->step_index >= 2;
                for (unsigned item_number = 0; reading_simple_items && item_number <= CPARSE_NODE_TOKEN_INDEX_MAX; item_number += 1) {
                    enum { ITEM_TOKEN_COUNT_MAX = 4 };
                    unsigned item_token_index = p->token_index;
                    reading_simple_items = item_token_index + ITEM_TOKEN_COUNT_MAX <= p->token_limit && p->node_count + 2 <= p->node_capacity;
                    if (reading_simple_items) {
                        const cparse_Token *item_tokens = p->tokens + item_token_index;
                        unsigned has_comma = !!(step.flags & LIST_HAS_ITEM);
                        _Bool is_separated = has_comma == 0 || cparse_token_kind(item_tokens[0]) == ',';
                        unsigned is_negated = cparse_token_kind(item_tokens[has_comma]) == '-';
                        unsigned literal_position = has_comma + is_negated;
                        cparse_Token_Kind end_kind = cparse_token_kind(item_tokens[literal_position + 1]);
                        _Bool is_ended = end_kind == ',' || end_kind == '}';
                        cparse_Token_Kind literal_kind = cparse_token_kind(item_tokens[literal_position]);
                        _Bool is_operand = literal_kind >= cparse_Token_STRING || literal_kind == cparse_Token_IDENTIFIER;
                        reading_simple_items = is_separated && is_ended && is_operand;
                        if (reading_simple_items) {
                            cparse_Node *item_node = p->nodes + p->node_count;
                            cparse_Node_Kind item_kind = literal_kind == cparse_Token_IDENTIFIER ? cparse_Node_NAME : cparse_Node_LITERAL;
                            item_node->kind_and_token_index = (item_token_index + literal_position) << CPARSE_NODE_KIND_BITS | (unsigned)item_kind;
                            item_node->subtree_size = 1;
                            if (is_negated) {
                                item_node[1].kind_and_token_index = (item_token_index + has_comma) << CPARSE_NODE_KIND_BITS | (unsigned)cparse_Node_PREFIX;
                                item_node[1].subtree_size = 2;
                            }
                            p->node_count += 1 + is_negated;
                            p->token_index = item_token_index + literal_position + 1;
                            step.flags = LIST_HAS_ITEM;
                        }
                    }
                }

                _Bool is_after_item = (step.flags & LIST_HAS_ITEM) && !has_designator;
                if (is_after_item && cparse__token_kind_now(p) != '}') cparse__expect(p, ',');

                for (unsigned designator_number = 0; designator_number <= CPARSE_NODE_TOKEN_INDEX_MAX && cparse__token_kind_now(p) == '.'; designator_number += 1) {
                    has_designator = 1;
                    p->token_index += 1;
                    cparse__node_push(p, cparse_Node_DESIGNATOR_MEMBER, p->token_index, p->node_count);
                    cparse__expect(p, cparse_Token_IDENTIFIER);
                }

                cparse_Token_Kind kind = cparse__token_kind_now(p);
                if (kind == '[') {
                    unsigned index_token_index = p->token_index;
                    p->token_index += 1;
                    step.flags = LIST_ITEM_HAS_DESIGNATOR;
                    CPARSE__STEPS_PUSH(p,
                        { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_TERNARY },
                        { .kind = cparse_Step_RANGE_END },
                        { .token_kind = ']', .node_kind = cparse_Node_DESIGNATOR_INDEX, .token_index = index_token_index, .first_node_index = p->node_count },
                        step,
                    );
                } else if (has_designator || kind != '}') {
                    if (has_designator) cparse__expect(p, '=');
                    step.flags = LIST_HAS_ITEM;
                    _Bool is_list = cparse__token_kind_now(p) == '{';
                    CPARSE__STEPS_PUSH(p, { .kind = is_list ? cparse_Step_INITIALIZER_LIST : cparse_Step_EXPRESSION, .precedence = cparse__Precedence_ASSIGN }, step);
                } else {
                    p->token_index += 1;
                    cparse__node_push(p, cparse_Node_INITIALIZER_LIST, step.token_index, step.first_node_index);
                }
            } break;

            case cparse_Step_TYPE_IN_PARENTHESES: {
                CPARSE__STEPS_PUSH(p,
                    { .token_kind = '(' },
                    { .kind = cparse_Step_TYPE_NAME },
                    { .token_kind = ')', .node_kind = cparse_Node_TYPE, .token_index = token_index, .first_node_index = first_node_index },
                );
            } break;
            case cparse_Step_TYPE_NAME: CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_SPECIFIERS }, { .kind = cparse_Step_DECLARATOR }); break;
            case cparse_Step_TYPE_OR_EXPRESSION_IN_PARENTHESES: {
                _Bool is_type = cparse__type_is_at(p, token_index + 1);
                if (is_type) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_TYPE_IN_PARENTHESES });
                else CPARSE__STEPS_PUSH(p, { .token_kind = '(' }, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA }, { .token_kind = ')' });
            } break;

            case cparse_Step_SPECIFIERS: {
                enum {
                    WORD_SIGNED = 1 << 0,
                    WORD_UNSIGNED = 1 << 1,
                    WORD_CHAR = 1 << 2,
                    WORD_SHORT = 1 << 3,
                    WORD_INT = 1 << 4,
                    WORD_LONG = 1 << 5,
                    WORD_LONG_LONG = 1 << 6,
                    WORD_INT128 = 1 << 7,
                    WORD_FLOAT = 1 << 8,
                    WORD_DOUBLE = 1 << 9,
                    WORD_COMPLEX = 1 << 10,
                    WORD_VOID = 1 << 11,
                    WORD_BOOL = 1 << 12,
                    WORD_AUTO_TYPE = 1 << 13,
                    HAS_TYPE = 1 << 14,
                };
                _Bool has_type = !!(step.flags & HAS_TYPE);
                unsigned words = step.flags & ~(unsigned)HAS_TYPE;
                unsigned words_token_index = step.token_index;
                _Bool is_complete = 0;

                _Bool reading = 1;
                for (unsigned specifier_number = 0; reading && specifier_number <= CPARSE_NODE_TOKEN_INDEX_MAX; specifier_number += 1) {

                    first_node_index = p->node_count;
                    token_index = p->token_index;
                    cparse_Token_Kind kind = cparse__token_kind_now(p);
                    cparse_Node_Kind qualifier = cparse__qualifier_node_kind(kind);
                    static const unsigned short word_from_kind[cparse_Token__VALUE_COUNT] = {
                        [cparse_Token_AUTO_TYPE] = WORD_AUTO_TYPE,
                        [cparse_Token_BOOL] = WORD_BOOL,
                        [cparse_Token_CHAR] = WORD_CHAR,
                        [cparse_Token_COMPLEX] = WORD_COMPLEX,
                        [cparse_Token_DOUBLE] = WORD_DOUBLE,
                        [cparse_Token_INT] = WORD_INT,
                        [cparse_Token_INT128] = WORD_INT128,
                        [cparse_Token_INT16] = WORD_SHORT,
                        [cparse_Token_INT32] = WORD_INT,
                        [cparse_Token_INT64] = WORD_LONG_LONG,
                        [cparse_Token_INT8] = WORD_CHAR,
                        [cparse_Token_KEYWORD_FLOAT] = WORD_FLOAT,
                        [cparse_Token_LONG] = WORD_LONG,
                        [cparse_Token_SHORT] = WORD_SHORT,
                        [cparse_Token_SIGNED] = WORD_SIGNED,
                        [cparse_Token_UNSIGNED] = WORD_UNSIGNED,
                        [cparse_Token_VOID] = WORD_VOID,
                    };
                    unsigned word = word_from_kind[kind];

                    static const _Bool is_storage[cparse_Token__VALUE_COUNT] = {
                        [cparse_Token_AUTO] = 1,
                        [cparse_Token_EXTERN] = 1,
                        [cparse_Token_INLINE] = 1,
                        [cparse_Token_NORETURN] = 1,
                        [cparse_Token_REGISTER] = 1,
                        [cparse_Token_STATIC] = 1,
                        [cparse_Token_THREAD_LOCAL] = 1,
                        [cparse_Token_TYPEDEF] = 1,
                    };
                    if (is_storage[kind]) {
                        cparse__node_push(p, cparse_Node_SPECIFIER, token_index, first_node_index);
                        p->token_index += 1;
                    } else if (kind == cparse_Token_ATOMIC && cparse__token_kind_at(p, token_index + 1) == '(') {
                        p->token_index += 2;
                        reading = 0;
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_TYPE_NAME },
                            { .kind = cparse_Step_LEAF, .token_kind = ')', .node_kind = cparse_Node_ATOMIC, .token_index = token_index },
                            { .kind = cparse_Step_SPECIFIERS, .flags = words | HAS_TYPE, .token_index = words_token_index },
                        );
                    } else if (qualifier) {
                        CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_LEAF, .node_kind = qualifier, .token_index = token_index });
                        p->token_index += 1;
                    } else if (word && !has_type) {
                        if (words == 0) words_token_index = token_index;
                        if (word == WORD_LONG && (words & WORD_LONG)) {
                            words &= ~(unsigned)WORD_LONG;
                            word = WORD_LONG_LONG;
                        }
                        if (words & word) cparse__parser_error(p, cparse_Error_TYPE_INVALID);
                        words |= word;
                        p->token_index += 1;
                    } else if (cparse__token_is_attribute(kind)) {
                        cparse__parse_attributes(p);
                    } else if (kind == cparse_Token_ALIGNAS) {
                        p->token_index += 1;
                        reading = 0;
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_TYPE_OR_EXPRESSION_IN_PARENTHESES },
                            { .node_kind = cparse_Node_ALIGNAS, .token_index = token_index, .first_node_index = first_node_index },
                            { .kind = cparse_Step_SPECIFIERS, .flags = words | (has_type ? HAS_TYPE : 0), .token_index = words_token_index },
                        );
                    } else if (has_type || words) {
                        reading = 0;
                        is_complete = 1;
                    } else if (kind == cparse_Token_IDENTIFIER || kind == cparse_Token_BUILTIN_TYPE) {
                        cparse__node_push(p, cparse_Node_NAMED_TYPE, token_index, first_node_index);
                        p->token_index += 1;
                        has_type = 1;
                    } else if (kind == cparse_Token_TYPEOF) {
                        p->token_index += 1;
                        reading = 0;
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_TYPE_OR_EXPRESSION_IN_PARENTHESES },
                            { .node_kind = cparse_Node_TYPEOF, .token_index = token_index, .first_node_index = first_node_index },
                            { .kind = cparse_Step_SPECIFIERS, .flags = HAS_TYPE },
                        );
                    } else if (kind == cparse_Token_ENUM || kind == cparse_Token_STRUCT || kind == cparse_Token_UNION) {
                        p->token_index += 1;
                        cparse__parse_attributes(p);

                        unsigned name_token_index = token_index;
                        _Bool has_name = cparse__token_kind_now(p) == cparse_Token_IDENTIFIER;
                        if (has_name) {
                            name_token_index = p->token_index;
                            p->token_index += 1;
                        }

                        cparse_Node_Kind node_kind = cparse_Node_STRUCT;
                        if (kind == cparse_Token_ENUM) node_kind = cparse_Node_ENUM;
                        if (kind == cparse_Token_UNION) node_kind = cparse_Node_UNION;
                        _Bool has_body = cparse__token_kind_now(p) == '{';
                        if (has_body) {
                            cparse__node_push(p, cparse_Node_BODY_OPEN, name_token_index, p->node_count);
                            p->token_index += 1;
                            reading = 0;
                            CPARSE__STEPS_PUSH(p,
                                { .kind = kind == cparse_Token_ENUM ? cparse_Step_ENUMERATOR : cparse_Step_STRUCT_MEMBER, .node_kind = node_kind, .token_index = name_token_index, .first_node_index = first_node_index },
                                { .kind = cparse_Step_SPECIFIERS, .flags = HAS_TYPE },
                            );
                        } else if (has_name) {
                            cparse__node_push(p, node_kind, name_token_index, first_node_index);
                            has_type = 1;
                        } else cparse__parser_error(p, cparse_Error_NAME_OR_BODY_MISSING);
                    } else cparse__parser_error(p, cparse_Error_TYPE_MISSING);

                    reading = reading && p->error.kind == 0;
                }

                if (is_complete && words) {
                    unsigned base = words & ~(unsigned)(WORD_SIGNED | WORD_UNSIGNED);
                    _Bool int_can_be_left_out = !!(base & (WORD_SHORT | WORD_LONG | WORD_LONG_LONG));
                    if (int_can_be_left_out) base &= ~(unsigned)WORD_INT;
                    if (base == 0) base = WORD_INT;

                    cparse_Node_Kind node_kind = 0;
                    _Bool can_have_sign = 1;
                    _Bool has_sign = !!(words & (WORD_SIGNED | WORD_UNSIGNED));
                    _Bool is_unsigned = !!(words & WORD_UNSIGNED);
                    _Bool ok = !(is_unsigned && (words & WORD_SIGNED));
                    switch (base) {
                        case WORD_CHAR: node_kind = has_sign ? cparse_Node_CHAR_SIGNED : cparse_Node_CHAR; break;
                        case WORD_SHORT: node_kind = cparse_Node_SHORT; break;
                        case WORD_INT: node_kind = cparse_Node_INT; break;
                        case WORD_LONG: node_kind = cparse_Node_LONG; break;
                        case WORD_LONG_LONG: node_kind = cparse_Node_LONG_LONG; break;
                        case WORD_INT128: node_kind = cparse_Node_INT128; break;
                        default: {
                            can_have_sign = 0;
                            switch (base) {
                                case WORD_FLOAT: node_kind = cparse_Node_FLOAT; break;
                                case WORD_DOUBLE: node_kind = cparse_Node_DOUBLE; break;
                                case WORD_LONG | WORD_DOUBLE: node_kind = cparse_Node_LONG_DOUBLE; break;
                                case WORD_FLOAT | WORD_COMPLEX: node_kind = cparse_Node_FLOAT_COMPLEX; break;
                                case WORD_DOUBLE | WORD_COMPLEX: node_kind = cparse_Node_DOUBLE_COMPLEX; break;
                                case WORD_LONG | WORD_DOUBLE | WORD_COMPLEX: node_kind = cparse_Node_LONG_DOUBLE_COMPLEX; break;
                                case WORD_VOID: node_kind = cparse_Node_VOID; break;
                                case WORD_BOOL: node_kind = cparse_Node_BOOL; break;
                                case WORD_AUTO_TYPE: node_kind = cparse_Node_AUTO_TYPE; break;
                                default: ok = 0; break;
                            }
                        } break;
                    }
                    _Bool sign_ok = can_have_sign || !has_sign;
                    ok = ok && sign_ok;
                    if (is_unsigned) node_kind = (cparse_Node_Kind)((int)node_kind + (int)cparse_Node_INT_UNSIGNED - (int)cparse_Node_INT);

                    if (ok) cparse__node_push(p, node_kind, words_token_index, p->node_count);
                    else cparse__parser_error(p, cparse_Error_TYPE_INVALID);
                }
            } break;
            case cparse_Step_ENUMERATOR: {
                _Bool is_first = !(step.flags & LIST_HAS_ITEM);
                if (!is_first && cparse__token_kind_now(p) != '}') cparse__expect(p, ',');
                _Bool has_enumerator = cparse__token_kind_now(p) != '}';
                if (has_enumerator) {
                    unsigned enumerator_token_index = p->token_index;
                    cparse__expect(p, cparse_Token_IDENTIFIER);
                    cparse__parse_attributes(p);

                    step.flags = LIST_HAS_ITEM;
                    CPARSE__STEPS_PUSH(p, { .node_kind = cparse_Node_ENUMERATOR, .token_index = enumerator_token_index, .first_node_index = first_node_index }, step);

                    _Bool has_value = cparse__token_kind_now(p) == '=';
                    if (has_value) {
                        p->token_index += 1;
                        CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_TERNARY });
                    }
                } else {
                    p->token_index += 1;
                    cparse__node_push(p, cparse_Node_ENUM, step.token_index, step.first_node_index);
                }
            } break;
            case cparse_Step_STRUCT_MEMBER: {
                for (unsigned i = 0; i <= CPARSE_NODE_TOKEN_INDEX_MAX && cparse__token_kind_now(p) == ';'; i += 1) p->token_index += 1;
                cparse_Token_Kind kind = cparse__token_kind_now(p);
                if (kind == '}') {
                    p->token_index += 1;
                    cparse__node_push(p, step.node_kind, step.token_index, step.first_node_index);
                } else if (kind == cparse_Token_STATIC_ASSERT) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_STATIC_ASSERT }, step);
                else CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_DECLARATION, .flags = DECLARATION_IS_FIELD }, step);
            } break;

            case cparse_Step_DECLARATOR: {
                _Bool can_be_named = !!(step.flags & DECLARATOR_CAN_BE_NAMED);
                _Bool has_end = can_be_named && !(step.flags & DECLARATOR_IS_INNER);
                if (has_end) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_DECLARATOR_END, .first_node_index = first_node_index });

                _Bool reading = 1;
                for (unsigned pointer_number = 0; reading && pointer_number <= CPARSE_NODE_TOKEN_INDEX_MAX; pointer_number += 1) {
                    cparse_Token_Kind kind = cparse__token_kind_now(p);
                    cparse_Node_Kind node_kind = kind == '*' ? cparse_Node_POINTER : cparse__qualifier_node_kind(kind);
                    if (node_kind) {
                        cparse__node_push(p, node_kind, p->token_index, p->node_count);
                        p->token_index += 1;
                    } else if (cparse__token_is_attribute(kind)) cparse__parse_attributes(p);
                    else reading = 0;
                }

                unsigned name_or_group_token_index = p->token_index;
                cparse_Token_Kind kind = cparse__token_kind_now(p);
                _Bool must_be_named = !!(step.flags & DECLARATOR_MUST_BE_NAMED);
                _Bool is_group = kind == '(';
                if (is_group && !must_be_named) {
                    cparse_Token_Kind next_kind = cparse__token_kind_at(p, name_or_group_token_index + 1);
                    _Bool is_parameter_type = !cparse__token_is_attribute(next_kind) && cparse__type_is_at(p, name_or_group_token_index + 1);
                    _Bool opens_parameters = next_kind == ')' || is_parameter_type;
                    is_group = !opens_parameters;
                }

                if (is_group) {
                    cparse__skip_brackets(p);
                    CPARSE__STEPS_PUSH(p,
                        { .kind = cparse_Step_DECLARATOR_SUFFIXES },
                        { .kind = cparse_Step_DECLARATOR_GROUP, .flags = step.flags | DECLARATOR_IS_INNER, .token_index = name_or_group_token_index },
                    );
                } else {
                    _Bool has_name = kind == cparse_Token_IDENTIFIER && can_be_named;
                    if (has_name) p->token_index += 1;
                    else if (must_be_named) cparse__expect(p, cparse_Token_IDENTIFIER);
                    declarator_name_token_index = has_name ? name_or_group_token_index : 0;
                    cparse_Token_Kind suffix_kind = cparse__token_kind_now(p);
                    _Bool has_suffix = suffix_kind == '[' || suffix_kind == '(';
                    if (has_suffix) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_DECLARATOR_SUFFIXES }, { .kind = cparse_Step_DECLARATOR_NAME, .token_index = declarator_name_token_index });
                }
            } break;
            case cparse_Step_DECLARATOR_END: {
                cparse__parse_attributes(p);
                if (declarator_name_token_index != 0) cparse__node_push(p, cparse_Node_DECLARATOR, declarator_name_token_index, step.first_node_index);
            } break;
            case cparse_Step_DECLARATOR_GROUP: {
                p->token_index = step.token_index + 1;
                CPARSE__STEPS_PUSH(p,
                    { .kind = cparse_Step_DECLARATOR, .flags = step.flags },
                    { .token_kind = ')' },
                    { .kind = cparse_Step_TOKEN_SET, .token_index = token_index },
                );
            } break;
            case cparse_Step_DECLARATOR_NAME: declarator_name_token_index = step.token_index; break;
            case cparse_Step_DECLARATOR_SUFFIXES: {
                for (unsigned array_number = 0; array_number <= CPARSE_NODE_TOKEN_INDEX_MAX && cparse__token_kind_now(p) == '['; array_number += 1) {
                    CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_ARRAY, .token_index = p->token_index });
                    cparse__skip_brackets(p);
                }

                _Bool has_parameters = cparse__token_kind_now(p) == '(';
                if (has_parameters) {
                    cparse__node_push(p, cparse_Node_PARAMETERS_OPEN, p->token_index, first_node_index);
                    CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_PARAMETER, .token_index = p->token_index, .first_node_index = first_node_index });
                    p->token_index += 1;
                }
            } break;
            case cparse_Step_ARRAY: {
                p->token_index = step.token_index + 1;
                _Bool is_word = 1;
                for (unsigned word_number = 0; word_number <= CPARSE_NODE_TOKEN_INDEX_MAX && is_word; word_number += 1) {
                    cparse_Token_Kind kind = cparse__token_kind_now(p);
                    is_word = kind == cparse_Token_STATIC || cparse__qualifier_node_kind(kind);
                    p->token_index += is_word;
                }

                CPARSE__STEPS_PUSH(p,
                    { .token_kind = ']', .node_kind = cparse_Node_ARRAY, .token_index = step.token_index, .first_node_index = first_node_index },
                    { .kind = cparse_Step_TOKEN_SET, .token_index = token_index },
                );
                _Bool is_star = cparse__token_kind_now(p) == '*' && cparse__token_kind_at(p, p->token_index + 1) == ']';
                if (is_star) p->token_index += 1;
                else if (cparse__token_kind_now(p) != ']') CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_ASSIGN });
            } break;
            case cparse_Step_PARAMETER: {
                _Bool is_first = !(step.flags & LIST_HAS_ITEM);
                _Bool has_parameter = is_first ? cparse__token_kind_now(p) != ')' : cparse__token_kind_now(p) == ',';
                if (has_parameter && !is_first) p->token_index += 1;

                _Bool is_ellipsis = has_parameter && cparse__token_kind_now(p) == cparse_Token_ELLIPSIS;
                if (is_ellipsis) {
                    cparse__node_push(p, cparse_Node_ELLIPSIS, p->token_index, first_node_index);
                    p->token_index += 1;
                }

                if (has_parameter && !is_ellipsis) {
                    step.flags = LIST_HAS_ITEM;
                    CPARSE__STEPS_PUSH(p,
                        { .kind = cparse_Step_SPECIFIERS },
                        { .kind = cparse_Step_DECLARATOR, .flags = DECLARATOR_CAN_BE_NAMED },
                        { .node_kind = cparse_Node_PARAMETER, .token_index = p->token_index, .first_node_index = first_node_index },
                        step,
                    );
                } else {
                    cparse__expect(p, ')');
                    cparse__node_push(p, cparse_Node_FUNCTION, step.token_index, step.first_node_index);

                    cparse_Token_Kind after_kind = cparse__token_kind_now(p);
                    if (after_kind == '(' || after_kind == '[') cparse__parser_error(p, cparse_Error_FUNCTION_RETURN_INVALID);
                }
            } break;

            case cparse_Step_DECLARATION: {
                CPARSE__STEPS_PUSH(p,
                    { .kind = cparse_Step_SPECIFIERS },
                    { .kind = cparse_Step_DECLARATION_DECLARATOR, .flags = step.flags, .token_index = token_index, .first_node_index = first_node_index },
                );
            } break;
            case cparse_Step_DECLARATION_DECLARATOR: {
                _Bool is_first = !(step.flags & DECLARATION_HAS_DECLARATOR);
                _Bool has_declarator = is_first ? cparse__token_kind_now(p) != ';' : cparse__token_kind_now(p) == ',';
                if (has_declarator) {
                    if (!is_first) {
                        p->token_index += 1;
                        cparse__parse_attributes(p);
                    }
                    step.kind = cparse_Step_DECLARATION_VALUE;
                    CPARSE__STEPS_PUSH(p, step);
                    _Bool is_nameless_bit_field = (step.flags & DECLARATION_IS_FIELD) && cparse__token_kind_now(p) == ':';
                    if (!is_nameless_bit_field) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_DECLARATOR, .flags = DECLARATOR_CAN_BE_NAMED | DECLARATOR_MUST_BE_NAMED });
                } else {
                    cparse__expect(p, ';');
                    cparse__node_push(p, cparse_Node_DECLARATION, step.token_index, step.first_node_index);
                }
            } break;
            case cparse_Step_DECLARATION_VALUE: {
                step.kind = cparse_Step_DECLARATION_DECLARATOR;
                step.flags |= DECLARATION_HAS_DECLARATOR;

                _Bool is_field = !!(step.flags & DECLARATION_IS_FIELD);
                cparse_Token_Kind kind = cparse__token_kind_now(p);
                if (is_field && kind == ':') {
                    p->token_index += 1;
                    CPARSE__STEPS_PUSH(p,
                        { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_TERNARY },
                        { .node_kind = cparse_Node_BIT_FIELD, .token_index = token_index, .first_node_index = first_node_index },
                        { .kind = cparse_Step_ATTRIBUTES },
                        step,
                    );
                } else if (!is_field && kind == '=') {
                    p->token_index += 1;
                    _Bool is_list = cparse__token_kind_now(p) == '{';
                    CPARSE__STEPS_PUSH(p,
                        { .kind = is_list ? cparse_Step_INITIALIZER_LIST : cparse_Step_EXPRESSION, .precedence = cparse__Precedence_ASSIGN },
                        { .node_kind = cparse_Node_INITIALIZER, .token_index = token_index, .first_node_index = first_node_index },
                        step,
                    );
                } else if (!is_field && kind == '{') {
                    unsigned child_node_index = first_node_index - 1;
                    _Bool is_function = 0;
                    unsigned child_count_max = p->nodes[first_node_index - 1].subtree_size - 1;
                    for (unsigned i = 0; i < child_count_max && !is_function && cparse_node_child_previous(p->nodes, first_node_index - 1, &child_node_index); i += 1) is_function = cparse_node_kind(p->nodes[child_node_index]) == cparse_Node_FUNCTION;
                    if (is_function) {
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_BLOCK },
                            { .node_kind = cparse_Node_FUNCTION_DEFINITION, .token_index = step.token_index, .first_node_index = step.first_node_index },
                        );
                    } else cparse__expect(p, ';');
                } else CPARSE__STEPS_PUSH(p, step);
            } break;
            case cparse_Step_ATTRIBUTES: cparse__parse_attributes(p); break;
            case cparse_Step_STATIC_ASSERT: {
                p->token_index += 1;
                CPARSE__STEPS_PUSH(p,
                    { .token_kind = '(' },
                    { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_TERNARY },
                    { .kind = cparse_Step_STATIC_ASSERT_MESSAGE },
                    { .token_kind = ')' },
                    { .token_kind = ';', .node_kind = cparse_Node_STATIC_ASSERT, .token_index = token_index, .first_node_index = first_node_index },
                );
            } break;
            case cparse_Step_STATIC_ASSERT_MESSAGE: {
                _Bool has_message = cparse__token_kind_now(p) == ',';
                if (has_message) {
                    p->token_index += 1;
                    CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_ASSIGN });
                }
            } break;

            case cparse_Step_BLOCK: {
                cparse__node_push(p, cparse_Node_BLOCK_OPEN, token_index, first_node_index);
                CPARSE__STEPS_PUSH(p, { .token_kind = '{' }, { .kind = cparse_Step_BLOCK_STATEMENT, .token_index = token_index, .first_node_index = first_node_index });
            } break;
            case cparse_Step_BLOCK_STATEMENT: {
                _Bool has_statement = cparse__token_kind_now(p) != '}';
                if (has_statement) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_STATEMENT }, step);
                else {
                    p->token_index += 1;
                    cparse__node_push(p, cparse_Node_BLOCK, step.token_index, step.first_node_index);
                }
            } break;
            case cparse_Step_FOR_PART: {
                _Bool is_empty = cparse__token_kind_now(p) == step.token_kind;
                if (is_empty) cparse__node_push(p, cparse_Node_EMPTY, token_index, first_node_index);
                else CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA });
            } break;
            case cparse_Step_IF_ELSE: {
                _Bool has_else = cparse__token_kind_now(p) == cparse_Token_KEYWORD_ELSE;
                if (has_else) {
                    cparse__node_push(p, cparse_Node_ELSE, token_index, first_node_index);
                    p->token_index += 1;
                    CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_STATEMENT });
                }
            } break;
            case cparse_Step_STATEMENT_AFTER_LABEL: {
                _Bool has_statement = cparse__token_kind_now(p) != '}';
                if (has_statement) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_STATEMENT });
            } break;
            case cparse_Step_STATEMENT: {
                cparse_Step end = { .token_index = token_index, .first_node_index = first_node_index };
                cparse_Token_Kind kind = cparse__token_kind_now(p);
                _Bool is_declaration = 0;
                _Bool is_expression = 0;

                switch (kind) {
                    case '{': CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_BLOCK }); break;
                    case ';': {
                        p->token_index += 1;
                        cparse__node_push(p, cparse_Node_EMPTY, token_index, first_node_index);
                    } break;
                    case cparse_Token_KEYWORD_IF: {
                        p->token_index += 1;
                        end.node_kind = cparse_Node_IF;
                        CPARSE__STEPS_PUSH(p,
                            { .token_kind = '(' },
                            { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA },
                            { .kind = cparse_Step_LEAF, .token_kind = ')', .node_kind = cparse_Node_IF_CONDITION, .token_index = token_index },
                            { .kind = cparse_Step_STATEMENT },
                            { .kind = cparse_Step_IF_ELSE },
                            end,
                        );
                    } break;
                    case cparse_Token_WHILE: {
                        p->token_index += 1;
                        cparse__node_push(p, cparse_Node_LOOP_OPEN, token_index, first_node_index);
                        end.node_kind = cparse_Node_WHILE;
                        CPARSE__STEPS_PUSH(p,
                            { .token_kind = '(' },
                            { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA },
                            { .kind = cparse_Step_LEAF, .token_kind = ')', .node_kind = cparse_Node_LOOP_CONDITION, .token_index = token_index },
                            { .kind = cparse_Step_STATEMENT },
                            end,
                        );
                    } break;
                    case cparse_Token_DO: {
                        p->token_index += 1;
                        cparse__node_push(p, cparse_Node_LOOP_OPEN, token_index, first_node_index);
                        end.token_kind = ';';
                        end.node_kind = cparse_Node_DO;
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_STATEMENT },
                            { .kind = cparse_Step_LEAF, .node_kind = cparse_Node_LOOP_STEP, .token_index = token_index },
                            { .token_kind = cparse_Token_WHILE },
                            { .token_kind = '(' },
                            { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA },
                            { .token_kind = ')' },
                            end,
                        );
                    } break;
                    case cparse_Token_FOR: {
                        p->token_index += 1;
                        cparse__node_push(p, cparse_Node_BLOCK_OPEN, token_index, first_node_index);
                        cparse__expect(p, '(');
                        end.node_kind = cparse_Node_FOR;
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_LEAF, .node_kind = cparse_Node_LOOP_OPEN, .token_index = token_index },
                            { .kind = cparse_Step_FOR_PART, .token_kind = ';' },
                            { .kind = cparse_Step_LEAF, .token_kind = ';', .node_kind = cparse_Node_LOOP_CONDITION, .token_index = token_index },
                            { .kind = cparse_Step_FOR_PART, .token_kind = ')' },
                            { .kind = cparse_Step_LEAF, .token_kind = ')', .node_kind = cparse_Node_LOOP_STEP, .token_index = token_index },
                            { .kind = cparse_Step_STATEMENT },
                            end,
                        );
                        _Bool starts_with_declaration = cparse__type_is_at(p, p->token_index);
                        if (starts_with_declaration) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_DECLARATION });
                        else CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_FOR_PART, .token_kind = ';' }, { .token_kind = ';' });
                    } break;
                    case cparse_Token_SWITCH: {
                        p->token_index += 1;
                        end.node_kind = cparse_Node_SWITCH;
                        CPARSE__STEPS_PUSH(p,
                            { .token_kind = '(' },
                            { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA },
                            { .kind = cparse_Step_LEAF, .token_kind = ')', .node_kind = cparse_Node_SWITCH_OPEN, .token_index = token_index },
                            { .kind = cparse_Step_STATEMENT },
                            end,
                        );
                    } break;
                    case cparse_Token_CASE: {
                        p->token_index += 1;
                        end.token_kind = ':';
                        end.node_kind = cparse_Node_CASE;
                        CPARSE__STEPS_PUSH(p,
                            { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_TERNARY },
                            { .kind = cparse_Step_RANGE_END },
                            end,
                            { .kind = cparse_Step_STATEMENT_AFTER_LABEL },
                        );
                    } break;
                    case cparse_Token_DEFAULT: {
                        p->token_index += 1;
                        end.token_kind = ':';
                        end.node_kind = cparse_Node_DEFAULT;
                        CPARSE__STEPS_PUSH(p, end, { .kind = cparse_Step_STATEMENT_AFTER_LABEL });
                    } break;
                    case cparse_Token_GOTO: {
                        p->token_index += 1;
                        cparse__node_push(p, cparse_Node_GOTO, p->token_index, first_node_index);
                        cparse__expect(p, cparse_Token_IDENTIFIER);
                        cparse__expect(p, ';');
                    } break;
                    case cparse_Token_BREAK:
                    case cparse_Token_CONTINUE: {
                        p->token_index += 1;
                        cparse__expect(p, ';');
                        cparse__node_push(p, kind == cparse_Token_BREAK ? cparse_Node_BREAK : cparse_Node_CONTINUE, token_index, first_node_index);
                    } break;
                    case cparse_Token_RETURN: {
                        p->token_index += 1;
                        end.token_kind = ';';
                        end.node_kind = cparse_Node_RETURN;
                        CPARSE__STEPS_PUSH(p, end);
                        if (cparse__token_kind_now(p) != ';') CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA });
                    } break;
                    case cparse_Token_ASM: cparse__parse_asm(p); break;
                    case cparse_Token_STATIC_ASSERT: CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_STATIC_ASSERT }); break;
                    case cparse_Token_ATTRIBUTE: {
                        p->token_index += 1;
                        cparse__skip_brackets(p);
                        _Bool is_alone = cparse__token_kind_now(p) == ';';
                        p->token_index = token_index;
                        if (is_alone) {
                            cparse__parse_attributes(p);
                            cparse__node_push(p, cparse_Node_EMPTY, p->token_index, first_node_index);
                            p->token_index += 1;
                        } else is_declaration = 1;
                    } break;
                    case cparse_Token_EXTENSION: {
                        is_declaration = cparse__type_is_at(p, token_index + 1);
                        is_expression = !is_declaration;
                    } break;
                    case cparse_Token_IDENTIFIER: {
                        _Bool is_label = cparse__token_kind_at(p, token_index + 1) == ':';
                        if (is_label) {
                            p->token_index += 2;
                            cparse__node_push(p, cparse_Node_LABEL, token_index, first_node_index);
                            CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_STATEMENT_AFTER_LABEL });
                        } else {
                            is_declaration = cparse__type_is_at(p, token_index);
                            is_expression = !is_declaration;
                        }
                    } break;
                    default: {
                        is_declaration = cparse__token_is_declaration_keyword(kind);
                        is_expression = !is_declaration;
                    } break;
                }

                if (is_declaration) CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_DECLARATION });
                if (is_expression) {
                    end.token_kind = ';';
                    end.node_kind = cparse_Node_STATEMENT;
                    CPARSE__STEPS_PUSH(p, { .kind = cparse_Step_EXPRESSION, .precedence = cparse__Precedence_COMMA }, end);
                }
            } break;
            default: break;
        }
    }

    CPARSE_ASSERT(p->step_index == CPARSE_PARSER_DEPTH_MAX || p->error.kind != 0);
    if (p->symbols != 0 && p->error.kind == 0) cparse__symbols_update(p);

    cparse_Symbols *t = p->symbols;
    _Bool leaves_scopes_open = t != 0 && p->error.kind != 0 && t->scope_count > 1;
    if (leaves_scopes_open) {
        unsigned local_symbol_count_before = t->scopes[1].local_symbol_count_before;
        for (unsigned i = t->local_symbol_count; i > local_symbol_count_before; i -= 1) {
            cparse_Symbol symbol = t->symbols[t->symbol_capacity - i];
            t->symbol_index_from_identifier_index[symbol.identifier_index] = symbol.hidden_symbol_index;
        }
        t->scope_count = 1;
    }
    return !has_ended && p->error.kind == 0;
}

CPARSE_FUNCTION _Bool cparse_push_file(cparse_Lexer *l, cparse_String path, cparse_String text) {
    _Bool stack_has_space = l->depth + 1 < CPARSE_EXPANSION_STACK_DEPTH;
    _Bool buffers_have_space = l->buffer_count < CPARSE_BUFFER_COUNT_MAX;
    _Bool ok = stack_has_space && buffers_have_space;

    if (ok) {
        l->depth += 1;
        l->stack[l->depth] = (cparse_Cursor){
            .start = text.start,
            .end = text.end,
            .c = text.start,
            .buffer_index = l->buffer_count,
        };
        l->buffers[l->buffer_count] = text.start;
        l->paths[l->buffer_count] = path;
        l->buffer_count += 1;
    } else if (!stack_has_space) cparse__lexer_error(l, cparse_Error_EXPANSION_STACK_FULL);
    else cparse__lexer_error(l, cparse_Error_BUFFERS_FULL);

    return ok;
}

CPARSE_FUNCTION _Bool cparse_skip_conditional_group(cparse_Lexer *l) {
    unsigned nesting = 0;
    _Bool found_group_end = 0;
    _Bool found_directive = 1;
    cparse_Cursor *c = &l->stack[l->depth];
    unsigned long long size_left = (unsigned long long)(c->end - c->c);
    for (unsigned long long directive_number = 0; !found_group_end && found_directive && directive_number <= size_left; directive_number += 1) {
        found_directive = cparse__skip_to_directive(c);
        if (found_directive) {
            cparse_Cursor probe = *c;
            probe.c += 1;
            cparse__skip_horizontal_whitespace(&probe);
            const char *directive = probe.c;
            cparse__skip_identifier(&probe);
            const char *directive_end = probe.c;

            _Bool opens_group = cparse__string_equals(directive, directive_end, "if");
            opens_group = opens_group || cparse__string_equals(directive, directive_end, "ifdef");
            opens_group = opens_group || cparse__string_equals(directive, directive_end, "ifndef");
            _Bool closes_group = cparse__string_equals(directive, directive_end, "endif");
            _Bool continues_group = cparse__string_equals(directive, directive_end, "elif") || cparse__string_equals(directive, directive_end, "else");

            _Bool ends_branch = closes_group || continues_group;
            found_group_end = nesting == 0 && ends_branch;
            nesting += opens_group;
            nesting -= closes_group && !found_group_end;
            if (!found_group_end) c->c = probe.c;
        }
    }
    return found_group_end;
}

CPARSE_FUNCTION unsigned cparse_symbol_index(const cparse_Symbols *t, unsigned identifier_index, _Bool is_tag) {
    unsigned symbol_index = t->symbol_index_from_identifier_index[identifier_index];
    unsigned hidden_symbol_number = 0;
    while (symbol_index != 0 && (t->symbols[symbol_index].kind == cparse_Symbol_TAG) != is_tag && hidden_symbol_number < t->symbol_capacity) {
        hidden_symbol_number += 1;
        symbol_index = t->symbols[symbol_index].hidden_symbol_index;
    }
    CPARSE_ASSERT(hidden_symbol_number < t->symbol_capacity);
    return symbol_index;
}

CPARSE_FUNCTION cparse_Symbols cparse_symbols_init(const cparse_Lexer *l, unsigned node_capacity, void *memory, unsigned long long memory_size, cparse_Target target) {
    CPARSE_ASSERT((unsigned long long)memory % sizeof(unsigned) == 0);
    CPARSE_ASSERT(target.long_size == 4 || target.long_size == 8);
    CPARSE_ASSERT(target.long_double_size == 8 || target.long_double_size == 16);
    CPARSE_ASSERT(target.pointer_size == 4 || target.pointer_size == 8);
    CPARSE_ASSERT(cparse_Node_INT_UNSIGNED <= target.size_type && target.size_type <= cparse_Node_LONG_LONG_UNSIGNED);

    cparse_Symbols t = { .target = target, .file_symbol_count = 1, .struct_count = 1, .field_count = 1, .node_capacity = node_capacity, .scope_count = 1 };
    t.symbol_index_from_identifier_index = memory;
    t.symbol_or_type_index_from_node_index = t.symbol_index_from_identifier_index + l->identifier_capacity;
    t.scopes = (cparse_Scope *)(t.symbol_or_type_index_from_node_index + node_capacity);

    enum { SHARED_SIZE_MIN = 64 * 1024 };
    char *shared = (char *)(t.scopes + CPARSE_PARSER_DEPTH_MAX);
    unsigned long long size_before_shared = (unsigned long long)(shared - (char *)memory);
    CPARSE_ASSERT(memory_size >= size_before_shared + SHARED_SIZE_MIN);
    unsigned long long quarter_size = (memory_size - size_before_shared) / 4 / sizeof(unsigned) * sizeof(unsigned);

    t.types = cparse_types_init(shared, quarter_size);
    t.structs = (cparse_Struct *)(void *)(shared + quarter_size);
    t.struct_capacity = (unsigned)(quarter_size / sizeof(cparse_Struct));
    t.fields = (cparse_Field *)(void *)(shared + 2 * quarter_size);
    t.field_capacity = (unsigned)(quarter_size / sizeof(cparse_Field));
    t.symbols = (cparse_Symbol *)(void *)(shared + 3 * quarter_size);
    t.symbol_capacity = (unsigned)(quarter_size / sizeof(cparse_Symbol));

    unsigned identifier_capacity = l->identifier_capacity;
    for (unsigned i = 0; i < identifier_capacity; i += 1) t.symbol_index_from_identifier_index[i] = 0;
    t.scopes[0] = (cparse_Scope){ .is_at_file_scope = 1 };
    t.structs[0] = (cparse_Struct){0};
    t.fields[0] = (cparse_Field){0};
    t.symbols[0] = (cparse_Symbol){0};
    return t;
}

CPARSE_FUNCTION cparse_String cparse_text_before_directive(const cparse_Lexer *l) {
    cparse_Cursor cursor = l->stack[l->depth];
    cparse_String text = { .start = cursor.c };
    (void)cparse__skip_to_directive(&cursor);
    text.end = cursor.c;
    return text;
}

CPARSE_FUNCTION unsigned cparse_token_identifier_index(const cparse_Parser *p, unsigned token_index) {
    return cparse_token_source_identifier_index(p->token_sources[token_index]);
}

CPARSE_FUNCTION cparse_Location cparse_token_location(const cparse_Parser *p, unsigned token_index) {
    while (token_index > 0 && cparse_token_source_buffer_index(p->token_sources[token_index]) == cparse__BUFFER_INDEX_GENERATED_TEXT) token_index -= 1;
    return (cparse_Location){ .buffer_index = cparse_token_source_buffer_index(p->token_sources[token_index]), .byte_index = cparse_token_byte_index(p->tokens[token_index]) };
}

CPARSE_FUNCTION cparse_Token_Source cparse_token_source_current(const cparse_Lexer *l) {
    return (cparse_Token_Source){ .bits = l->identifier_index << CPARSE_TOKEN_SOURCE_IDENTIFIER_INDEX_SHIFT | l->token_buffer_index << CPARSE_TOKEN_SOURCE_PACK_BITS | l->pack_bits };
}

CPARSE_FUNCTION cparse_String cparse_token_string(const char *buffer, cparse_Token token) {
    const char *start = buffer + cparse_token_byte_index(token);
    const char *end = start;
    const char *end_max = buffer + CPARSE_TOKEN_BYTE_INDEX_MAX;

    cparse_Token_Kind kind = cparse_token_kind(token);
    _Bool is_directive = cparse_Token_ERROR < kind && kind <= cparse_Token__DIRECTIVE_LAST;
    _Bool is_name = is_directive || cparse__token_is_name(kind);
    _Bool is_float = cparse_Token_FLOAT <= kind && kind <= cparse_Token_FLOAT_SUFFIX_LONG;

    if (is_name) {
        enum { IDENTIFIER = cparse__Character_IDENTIFIER_START | cparse__Character_DIGIT };
        while (end < end_max && (cparse__character_flags[(unsigned char)*end] & IDENTIFIER)) end += 1;
    } else if (kind >= cparse_Token_INTEGER) {
        unsigned base_flags = (unsigned)kind & (unsigned)cparse_Token_Flag_BASE_MASK;
        _Bool has_prefix = base_flags == (unsigned)cparse_Token_Flag_BASE_2 || base_flags == (unsigned)cparse_Token_Flag_BASE_16;
        end += 2 * has_prefix;
        unsigned base = base_flags == (unsigned)cparse_Token_Flag_BASE_16 ? 16 : 10;
        while (end < end_max && cparse__digit_value(*end) < base) end += 1;
    } else if (cparse__token_is_quoted(kind)) {
        char quote = start[-1];
        while (end < end_max && *end != quote) {
            unsigned escape_size = *end == '\\';
            end += 1;
            end += escape_size;
        }
    } else if (kind == cparse_Token_COMMENT) {
        _Bool is_block = start[-1] == '*';
        cparse_Cursor comment = { .start = start, .end = end_max, .c = start };
        if (is_block) comment.c += cparse__block_comment_size(start, end_max);
        else cparse__skip_to_newline(&comment);
        end = comment.c;
    } else if (is_float) {
        while (end < end_max && cparse__is_digit(*end)) end += 1;
        end += *end == '.';
        while (end < end_max && cparse__is_digit(*end)) end += 1;
        _Bool has_exponent = (*end | 0x20) == 'e';
        if (has_exponent) {
            end += 1;
            end += *end == '+' || *end == '-';
            while (end < end_max && cparse__is_digit(*end)) end += 1;
        }
    } else switch (kind) {
        case cparse_Token_ERROR: case cparse_Token_END_OK: break;
        case cparse_Token_ARROW: end += 2; break;
        case cparse_Token_ELLIPSIS: case cparse_Token_LEFT_SHIFT_ASSIGN: case cparse_Token_RIGHT_SHIFT_ASSIGN: end += 3; break;
        default: end += 1 + (kind != (cparse_Token_Kind)*start); break;
    }

    return (cparse_String){ .start = start, .end = end };
}

CPARSE_FUNCTION cparse_String cparse_token_string_at(const cparse_Parser *p, unsigned token_index) {
    return cparse_token_string(p->lexer->buffers[cparse_token_source_buffer_index(p->token_sources[token_index])], p->tokens[token_index]);
}

CPARSE_FUNCTION cparse_String cparse_token_string_current(const cparse_Lexer *l) {
    cparse_String string = {0};
    _Bool token_is_in_current_text = l->token_end_byte_index != 0;
    if (token_is_in_current_text) {
        const char *buffer = l->stack[l->depth].start;
        string.start = buffer + cparse_token_byte_index(l->token);
        string.end = buffer + l->token_end_byte_index;
    } else string = cparse_token_string(l->buffers[l->token_buffer_index], l->token);
    return string;
}

// TODO(felix): Size of bitfields, packed, aligned, SIMD, va_list.
CPARSE_FUNCTION cparse_Location cparse_token_use_location(const cparse_Parser *p, unsigned token_index) {
    unsigned use_index = 0;
    unsigned use_count = p->macro_use_count;
    for (unsigned step = (CPARSE_NODE_TOKEN_INDEX_MAX + 1u) / 2; step > 0; step /= 2) {
        _Bool starts_before = use_index + step <= use_count && p->macro_uses[use_index + step - 1].first_token_index <= token_index;
        if (starts_before) use_index += step;
    }
    cparse_Location location = cparse_token_location(p, token_index);
    if (use_index > 0) {
        cparse_Macro_Use use = p->macro_uses[use_index - 1];
        _Bool is_from_macro = use.end_byte_index != 0;
        _Bool is_generated = cparse_token_source_buffer_index(p->token_sources[token_index]) == cparse__BUFFER_INDEX_GENERATED_TEXT;
        _Bool is_argument = !is_generated && location.buffer_index == use.location.buffer_index && use.location.byte_index <= location.byte_index && location.byte_index < use.end_byte_index;
        if (is_from_macro && !is_argument) location = use.location;
    }
    return location;
}

CPARSE_FUNCTION _Bool cparse_type_has_pointer(const cparse_Symbols *t, unsigned type_index) {
    cparse_Type type = cparse_type_plain(&t->types, type_index);
    unsigned array_number = 0;
    while (cparse_type_kind(type) == cparse_Node_ARRAY && array_number < t->types.type_count) {
        array_number += 1;
        type = cparse_type_plain(&t->types, cparse_type_inner_type_index(type));
    }
    CPARSE_ASSERT(array_number <= t->types.type_count);
    cparse_Node_Kind kind = cparse_type_kind(type);
    _Bool is_struct = kind == cparse_Node_STRUCT || kind == cparse_Node_UNION;
    _Bool struct_has_pointer = is_struct && t->structs[type.detail].has_pointer;
    return kind == cparse_Node_POINTER || struct_has_pointer;
}

CPARSE_FUNCTION cparse_Layout cparse_type_layout(const cparse_Symbols *t, unsigned type_index) {
    const cparse_Type *types = t->types.types;
    type_index = cparse_type_skip(&t->types, types[type_index].type_index_without_typedefs, CPARSE_TYPE_QUALIFIERS);
    _Bool count_ok = 1;
    unsigned long long count = 1;
    unsigned array_number = 0;
    while (count_ok && cparse_type_kind(types[type_index]) == cparse_Node_ARRAY && array_number < t->types.type_count) {
        array_number += 1;
        unsigned array_count = types[type_index].detail;
        _Bool product_fits = array_count == 0 || count <= 0xffffffff / array_count;
        count_ok = array_count <= CPARSE_ARRAY_COUNT_MAX && product_fits;
        count *= array_count;
        type_index = cparse_type_skip(&t->types, cparse_type_inner_type_index(types[type_index]), CPARSE_TYPE_QUALIFIERS);
    }
    CPARSE_ASSERT(array_number <= t->types.type_count);

    _Bool is_atomic = cparse_type_kind(types[type_index]) == cparse_Node_ATOMIC;
    if (is_atomic) type_index = cparse_type_inner_type_index(types[type_index]);

    cparse_Type type = types[type_index];
    cparse_Layout layout = {0};
    unsigned size = 0;
    switch (cparse_type_kind(type)) {
        case cparse_Node_BOOL: case cparse_Node_CHAR: case cparse_Node_CHAR_SIGNED: case cparse_Node_CHAR_UNSIGNED: size = 1; break;
        case cparse_Node_SHORT: case cparse_Node_SHORT_UNSIGNED: size = 2; break;
        case cparse_Node_FLOAT: case cparse_Node_INT: case cparse_Node_INT_UNSIGNED: size = 4; break;
        case cparse_Node_DOUBLE: case cparse_Node_LONG_LONG: case cparse_Node_LONG_LONG_UNSIGNED: size = 8; break;
        case cparse_Node_INT128: case cparse_Node_INT128_UNSIGNED: size = 16; break;
        case cparse_Node_LONG: case cparse_Node_LONG_UNSIGNED: size = t->target.long_size; break;
        case cparse_Node_LONG_DOUBLE: size = t->target.long_double_size; break;
        case cparse_Node_POINTER: size = t->target.pointer_size; break;
        case cparse_Node_FLOAT_COMPLEX: layout = (cparse_Layout){ .size = 8, .alignment = 4 }; break;
        case cparse_Node_DOUBLE_COMPLEX: layout = (cparse_Layout){ .size = 16, .alignment = 8 }; break;
        case cparse_Node_ENUM: case cparse_Node_STRUCT: case cparse_Node_UNION: {
            cparse_Struct found = t->structs[type.detail];
            layout = (cparse_Layout){ .size = found.size, .alignment = found.alignment };
        } break;
        default: break;
    }
    if (size != 0) layout = (cparse_Layout){ .size = size, .alignment = size };

    if (is_atomic) {
        _Bool is_word_size = layout.size == 1 || layout.size == 2 || layout.size == 4 || layout.size == 8;
        _Bool is_one_word = layout.alignment != 0 && is_word_size;
        layout = is_one_word ? (cparse_Layout){ .size = layout.size, .alignment = (unsigned)layout.size } : (cparse_Layout){0};
    }

    layout.size *= count;
    if (!count_ok) layout = (cparse_Layout){0};
    return layout;
}

CPARSE_FUNCTION cparse_Type cparse_type_plain(const cparse_Types *t, unsigned type_index) {
    return t->types[t->types[type_index].plain_type_index];
}

CPARSE_FUNCTION unsigned cparse_type_skip(const cparse_Types *t, unsigned type_index, unsigned flags) {
    _Bool wants_plain = flags == (CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
    if (wants_plain) type_index = t->types[type_index].plain_type_index;
    _Bool skips = !wants_plain && type_index >= CPARSE_TYPE_INDEX_FIRST_NOT_BASIC;
    unsigned type_capacity = t->type_capacity;
    for (unsigned skip_number = 0; skips && skip_number < type_capacity; skip_number += 1) {
        unsigned kind_and_inner_type_index = t->types[type_index].kind_and_inner_type_index;
        cparse_Node_Kind kind = (cparse_Node_Kind)(kind_and_inner_type_index & CPARSE_TYPE_KIND_MASK);
        skips = cparse_Node_POINTER <= kind && kind <= cparse_Node_ENUM && (flags & cparse_type_flag(kind));
        if (skips) type_index = kind_and_inner_type_index >> CPARSE_TYPE_KIND_BITS;
    }
    return type_index;
}

CPARSE_FUNCTION unsigned cparse_type_wrap(cparse_Types *t, unsigned inner_type_index, cparse_Node_Kind kind, unsigned detail) {
    enum { SET_TYPE_WITHOUT_TYPEDEFS = cparse_Node_ERROR };
    CPARSE_ASSERT(inner_type_index < t->type_capacity);
    CPARSE_ASSERT(kind != cparse_Node_ERROR);

    t->steps[0] = (cparse__Type_Step){ .kind = kind, .detail = detail };
    unsigned type_index = inner_type_index;
    unsigned type_capacity = t->type_capacity;
    unsigned step_count = 1;
    for (unsigned step_number = 0; step_count > 0 && step_number < type_capacity; step_number += 1) {
        step_count -= 1;
        kind = t->steps[step_count].kind;
        detail = t->steps[step_count].detail;

        enum { STEP_COUNT_ADDED_MAX = 2 };
        if (step_count + STEP_COUNT_ADDED_MAX > CPARSE_PARSER_DEPTH_MAX) {
            t->error_kind = cparse_Error_CODE_TOO_DEEP;
            type_index = 0;
            step_count = 0;
        } else if (kind == SET_TYPE_WITHOUT_TYPEDEFS) {
            t->types[detail].type_index_without_typedefs = type_index;
            type_index = detail;
        } else if (kind >= CPARSE_NODE_BASIC_TYPE_FIRST) type_index = (unsigned)kind;
        else {
            inner_type_index = type_index;
            _Bool is_qualifier = cparse_Node_CONST <= kind && kind <= cparse_Node_ATOMIC;
            cparse_Type inner = t->types[inner_type_index];
            cparse_Node_Kind inner_kind = cparse_type_kind(inner);
            _Bool inner_is_qualifier = cparse_Node_CONST <= inner_kind && inner_kind <= cparse_Node_ATOMIC;
            _Bool is_out_of_order = inner_is_qualifier && kind > inner_kind;
            _Bool belongs_inside = is_out_of_order || inner_kind == cparse_Node_ARRAY;
            _Bool goes_inside = is_qualifier && belongs_inside;
            _Bool is_parameter = kind == cparse_Node_PARAMETER;
            _Bool drops_qualifier = is_parameter && inner_is_qualifier && inner_kind != cparse_Node_ATOMIC;
            _Bool inner_becomes_pointer = inner_kind == cparse_Node_ARRAY || inner_kind == cparse_Node_FUNCTION;
            _Bool becomes_pointer = is_parameter && inner_becomes_pointer;

            if (goes_inside) {
                type_index = cparse_type_inner_type_index(inner);
                t->steps[step_count] = (cparse__Type_Step){ .kind = inner_kind, .detail = inner.detail };
                t->steps[step_count + 1] = (cparse__Type_Step){ .kind = kind, .detail = detail };
                step_count += 2;
            } else if (drops_qualifier) {
                type_index = cparse_type_inner_type_index(inner);
                step_count += 1;
            } else if (becomes_pointer) {
                if (inner_kind == cparse_Node_ARRAY) type_index = cparse_type_inner_type_index(inner);
                t->steps[step_count + 1] = (cparse__Type_Step){ .kind = cparse_Node_POINTER };
                step_count += 2;
            } else if (is_qualifier && kind == inner_kind) {
            } else if (t->error_kind != 0) type_index = 0;
            else {
                enum { FIRST = CPARSE_TYPE_INDEX_FIRST_NOT_BASIC };
                static const unsigned long long hash_multiplier = 0x9e3779b97f4a7c15;
                cparse_Type type = { .kind_and_inner_type_index = inner_type_index << CPARSE_TYPE_KIND_BITS | (unsigned)kind, .detail = detail };
                unsigned long long bits = (unsigned long long)type.kind_and_inner_type_index << 32 | type.detail;
                unsigned hash = (unsigned)(((bits ^ bits >> 32) * hash_multiplier) >> 32);
                type_index = FIRST + (unsigned)(((unsigned long long)hash * (t->type_capacity - FIRST)) >> 32);
                _Bool is_new = 0;
                _Bool searching = 1;
                for (unsigned probe_number = 0; searching && probe_number < type_capacity; probe_number += 1) {
                    const cparse_Type *existing = t->types + type_index;
                    is_new = existing->kind_and_inner_type_index == 0;
                    _Bool matches = existing->kind_and_inner_type_index == type.kind_and_inner_type_index && existing->detail == type.detail;
                    searching = !is_new && !matches;
                    if (searching) type_index = type_index + 1 < type_capacity ? type_index + 1 : FIRST;
                }
                CPARSE_ASSERT(!searching);

                _Bool has_space = !is_new || cparse__table_has_space(t->type_count, t->type_capacity - FIRST);
                if (!has_space) {
                    t->error_kind = cparse_Error_TYPES_FULL;
                    type_index = 0;
                } else if (is_new) {
                    type.type_index_without_typedefs = type_index;
                    _Bool is_plain_qualifier = is_qualifier && kind != cparse_Node_ATOMIC;
                    _Bool wraps_plain = kind == cparse_Node_NAMED_TYPE || is_plain_qualifier;
                    type.plain_type_index = wraps_plain ? inner.plain_type_index : type_index;
                    t->types[type_index] = type;
                    t->type_count += 1;

                    _Bool is_typedef = kind == cparse_Node_NAMED_TYPE;
                    unsigned inner_without_typedefs = inner.type_index_without_typedefs;
                    if (is_typedef && inner_without_typedefs != 0) t->types[type_index].type_index_without_typedefs = inner_without_typedefs;

                    _Bool detail_is_type = kind == cparse_Node_ELLIPSIS || kind == cparse_Node_FUNCTION || kind == cparse_Node_PARAMETER;
                    unsigned detail_without_typedefs = detail_is_type ? t->types[detail].type_index_without_typedefs : detail;
                    _Bool contains_typedef = inner_without_typedefs != inner_type_index || detail_without_typedefs != detail;
                    if (!is_typedef && contains_typedef) {
                        t->steps[step_count] = (cparse__Type_Step){ .kind = SET_TYPE_WITHOUT_TYPEDEFS, .detail = type_index };
                        t->steps[step_count + 1] = (cparse__Type_Step){ .kind = kind, .detail = detail_without_typedefs };
                        step_count += 2;
                        type_index = inner_without_typedefs;
                    }
                }
            }
        }
    }
    CPARSE_ASSERT(step_count == 0);

    return type_index;
}

CPARSE_FUNCTION cparse_Types cparse_types_init(void *memory, unsigned long long memory_size) {
    CPARSE_ASSERT((unsigned long long)memory % sizeof(unsigned) == 0);

    unsigned long long type_capacity = memory_size / sizeof(cparse_Type);
    if (type_capacity > CPARSE_TYPE_INDEX_MAX) type_capacity = CPARSE_TYPE_INDEX_MAX;
    CPARSE_ASSERT(type_capacity > CPARSE_TYPE_INDEX_FIRST_NOT_BASIC);

    cparse_Types types = { .types = memory, .type_capacity = (unsigned)type_capacity };
    for (unsigned i = 0; i < types.type_capacity; i += 1) types.types[i] = (cparse_Type){0};
    for (unsigned kind = (unsigned)CPARSE_NODE_BASIC_TYPE_FIRST; kind < CPARSE_TYPE_INDEX_FIRST_NOT_BASIC; kind += 1) {
        types.types[kind] = (cparse_Type){ .kind_and_inner_type_index = kind, .type_index_without_typedefs = kind, .plain_type_index = kind };
    }
    return types;
}

#endif // CPARSE_IMPLEMENTATION
