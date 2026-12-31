// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk


// This library assumes it's run on a 64-bit little-endian processor.


#if !defined(OBJECT_H)
#define OBJECT_H


#if !defined(OBJECT_FUNCTION)
    #define OBJECT_FUNCTION
#endif

#if !defined(OBJECT_STATIC_ASSERT)
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
        #define OBJECT_STATIC_ASSERT(expression, message) _Static_assert(expression, message)
    #else
        #define OBJECT__GLUE(a, b) a##b
        #define OBJECT__GLUE_GLUE(a, b) OBJECT__GLUE(a, b)
        #define OBJECT_STATIC_ASSERT(expression, message) typedef char OBJECT__GLUE_GLUE(object__static_assert_line_, __LINE__)[(expression) ? 1 : -1]
    #endif
#endif

typedef unsigned char object_Format;
enum {
    object_Format_COFF = 0,
    object_Format_ELF_X86_64,
    object_Format_MACHO_IOS,
    object_Format_MACHO_IOS_SIMULATOR,
    object_Format_MACHO_MACOS,
    object_Format_WASM,
};

typedef struct {
    const char *name;
    unsigned name_length;
    unsigned offset;
    unsigned size;
} object_Symbol;

typedef struct {
    const void *data;
    const object_Symbol *symbols;
    unsigned data_size;
    unsigned symbol_count;
    object_Format format;
    _Bool data_is_writable;
} object_File;

typedef struct {
    unsigned long long size;
    unsigned long long data_offset;
} object_Layout;

// COFF:
//      https://learn.microsoft.com/en-us/windows/win32/debug/pe-format

typedef unsigned short object_COFF_File_Header_Flags;
enum {
    object_COFF_File_Header_RELOCS_STRIPPED         = 1 <<  0,
    object_COFF_File_Header_EXECUTABLE_IMAGE        = 1 <<  1,
    object_COFF_File_Header_LINE_NUMS_STRIPPED      = 1 <<  2, // deprecated, should be 0
    object_COFF_File_Header_LOCAL_SYMS_STRIPPED     = 1 <<  3, // deprecated, should be 0
    object_COFF_File_Header_AGGRESSIVE_WS_TRIM      = 1 <<  4, // deprecated, should be 0
    object_COFF_File_Header_LARGE_ADDRESS_AWARE     = 1 <<  5,
    object_COFF_File_Header_BYTES_REVERSED_LO       = 1 <<  7, // deprecated, should be 0
    object_COFF_File_Header_32BIT_MACHINE           = 1 <<  8,
    object_COFF_File_Header_DEBUG_STRIPPED          = 1 <<  9,
    object_COFF_File_Header_REMOVABLE_RUN_FROM_SWAP = 1 << 10,
    object_COFF_File_Header_NET_RUN_FROM_SWAP       = 1 << 11,
    object_COFF_File_Header_SYSTEM                  = 1 << 12,
    object_COFF_File_Header_DLL                     = 1 << 13,
    object_COFF_File_Header_UP_SYSTEM_ONLY          = 1 << 14,
    object_COFF_File_Header_BYTES_REVERSED_HI       = 1 << 15, // deprecated, should be 0
};

typedef unsigned short object_COFF_Machine;
enum {
    object_COFF_Machine_UNKNOWN = 0x0000,
    object_COFF_Machine_AMD64   = 0x8664,
    object_COFF_Machine_ARM64   = 0xaa64,
};

typedef struct {
    object_COFF_Machine machine; // also given as "magic"
    unsigned short number_of_sections;
    unsigned time_date_stamp;
    unsigned pointer_to_symbol_table;
    unsigned number_of_symbols;
    unsigned short size_of_optional_header;
    object_COFF_File_Header_Flags flags;
} object_COFF_File_Header;
OBJECT_STATIC_ASSERT(sizeof(object_COFF_File_Header) == 20, "code assumes no added padding");

typedef unsigned object_COFF_Section_Header_Flags;
enum {
    object_COFF_Section_Header_TYPE_NO_PAD            = 1 <<  3, // deprecated, use ALIGN_1BYTES
    object_COFF_Section_Header_CNT_CODE               = 1 <<  5,
    object_COFF_Section_Header_CNT_INITIALIZED_DATA   = 1 <<  6,
    object_COFF_Section_Header_CNT_UNINITIALIZED_DATA = 1 <<  7,
    object_COFF_Section_Header_LNK_OTHER              = 1 <<  8, // reserved for future use
    object_COFF_Section_Header_LNK_INFO               = 1 <<  9,
    object_COFF_Section_Header_LNK_REMOVE             = 1 << 11,
    object_COFF_Section_Header_LNK_COMDAT             = 1 << 12,
    object_COFF_Section_Header_GPREL                  = 1 << 15,
    object_COFF_Section_Header_MEM_PURGEABLE          = 1 << 17, // reserved for future use
    object_COFF_Section_Header_MEM_16BIT              = 1 << 17, // reserved for future use
    object_COFF_Section_Header_MEM_LOCKED             = 1 << 18, // reserved for future use
    object_COFF_Section_Header_MEM_PRELOAD            = 1 << 19, // reserved for future use
    object_COFF_Section_Header_ALIGN_1BYTES           = 1 << 20,
    object_COFF_Section_Header_ALIGN_2BYTES           = 2 << 20,
    object_COFF_Section_Header_ALIGN_4BYTES           = 3 << 20,
    object_COFF_Section_Header_ALIGN_8BYTES           = 4 << 20,
    object_COFF_Section_Header_ALIGN_16BYTES          = 5 << 20,
    object_COFF_Section_Header_ALIGN_32BYTES          = 6 << 20,
    object_COFF_Section_Header_ALIGN_64BYTES          = 7 << 20,
    object_COFF_Section_Header_ALIGN_128BYTES         = 8 << 20,
    object_COFF_Section_Header_ALIGN_256BYTES         = 9 << 20,
    object_COFF_Section_Header_ALIGN_512BYTES         = 10 << 20,
    object_COFF_Section_Header_ALIGN_1024BYTES        = 11 << 20,
    object_COFF_Section_Header_ALIGN_2048BYTES        = 12 << 20,
    object_COFF_Section_Header_ALIGN_4096BYTES        = 13 << 20,
    object_COFF_Section_Header_ALIGN_8192BYTES        = 14 << 20,
    object_COFF_Section_Header_LNK_NRELOC_OVFL        = 1 << 24,
    object_COFF_Section_Header_MEM_DISCARDABLE        = 1 << 25,
    object_COFF_Section_Header_MEM_NOT_CACHED         = 1 << 26,
    object_COFF_Section_Header_MEM_NOT_PAGED          = 1 << 27,
    object_COFF_Section_Header_MEM_SHARED             = 1 << 28,
    object_COFF_Section_Header_MEM_EXECUTE            = 1 << 29,
    object_COFF_Section_Header_MEM_READ               = 1 << 30,
    // NOTE(felix): this bypasses error "enumerator value is not representable in the underlying type". I suppose the anonymous enum is treated as a signed int while parsing
    #define object_COFF_Section_Header_MEM_WRITE ((object_COFF_Section_Header_Flags)(1u << 31))
};

typedef struct {
    char name[8];
    unsigned virtual_size;
    unsigned virtual_address;
    unsigned size_of_raw_data;
    unsigned pointer_to_raw_data;
    unsigned pointer_to_relocations;
    unsigned pointer_to_line_numbers;
    unsigned short number_of_relocations;
    unsigned short number_of_line_numbers;
    object_COFF_Section_Header_Flags flags;
} object_COFF_Section_Header;
OBJECT_STATIC_ASSERT(sizeof(object_COFF_Section_Header) == 40, "code assumes no added padding");

typedef unsigned short object_COFF_Relocation_Type;
enum {
    object_COFF_Relocation_Type_AMD64_ADDR32NB = 0x0003,
    object_COFF_Relocation_Type_ARM64_ADDR32NB = 0x0002,
};

typedef struct {
    unsigned virtual_address;
    unsigned symbol_table_index;
    object_COFF_Relocation_Type type;
} object_COFF_Relocation;
#define OBJECT_COFF_RELOCATION_SIZE 10
OBJECT_STATIC_ASSERT(sizeof(object_COFF_Relocation) == OBJECT_COFF_RELOCATION_SIZE + 2, "code assumes 2 added trailing padding bytes");

typedef struct {
    unsigned characteristics;
    unsigned time_date_stamp;
    unsigned short major_version;
    unsigned short minor_version;
    unsigned short number_of_name_entries;
    unsigned short number_of_id_entries;
} object_COFF_Resource_Directory;
OBJECT_STATIC_ASSERT(sizeof(object_COFF_Resource_Directory) == 16, "code assumes no added padding");

#define OBJECT_COFF_RESOURCE_DIRECTORY_ENTRY_OFFSET_IS_SUBDIRECTORY 0x80000000
typedef struct {
    unsigned id;
    unsigned offset;
} object_COFF_Resource_Directory_Entry;
OBJECT_STATIC_ASSERT(sizeof(object_COFF_Resource_Directory_Entry) == 8, "code assumes no added padding");

typedef struct {
    unsigned data_rva;
    unsigned size;
    unsigned codepage;
    unsigned reserved;
} object_COFF_Resource_Data_Entry;
OBJECT_STATIC_ASSERT(sizeof(object_COFF_Resource_Data_Entry) == 16, "code assumes no added padding");

typedef enum {
    object_COFF_Resource_Type_ICON = 3,
    object_COFF_Resource_Type_GROUP_ICON = 14,
} object_COFF_Resource_Type;

typedef unsigned short object_COFF_Icon_Group_Type;
enum {
    object_COFF_Icon_Group_Type_ICON = 1,
    object_COFF_Icon_Group_Type_CURSOR = 2,
};

typedef struct {
    unsigned short reserved;
    object_COFF_Icon_Group_Type type;
    unsigned short number_of_entries;
} object_COFF_Icon_Group;
OBJECT_STATIC_ASSERT(sizeof(object_COFF_Icon_Group) == 6, "code assumes no added padding");

typedef struct {
    unsigned char width;
    unsigned char height;
    unsigned char number_of_colors;
    unsigned char reserved;
    unsigned short planes;
    unsigned short bits_per_pixel;
    unsigned image_size;
    unsigned short image_id;
} object_COFF_Icon_Group_Entry;
#define OBJECT_COFF_ICON_GROUP_ENTRY_SIZE 14
OBJECT_STATIC_ASSERT(sizeof(object_COFF_Icon_Group_Entry) == OBJECT_COFF_ICON_GROUP_ENTRY_SIZE + 2, "code assumes 2 added trailing padding bytes");

typedef struct {
    object_COFF_Resource_Type type;
    unsigned id;
    const void *data;
    unsigned data_size;
} object_COFF_Resource;

typedef union {
    char short_name[8];
    struct { unsigned zeroes, offset; } string_table;
} object_COFF_Symbol_Name;

// docs: "Microsoft tools rely on Visual C++ debug format for most symbolic information and generally use only four storage-class values: EXTERNAL (2), STATIC (3), FUNCTION (101), and STATIC (103)"
typedef unsigned char object_COFF_Symbol_Storage_Class;
enum {
    object_COFF_Symbol_Storage_Class_END_OF_FUNCTION     = 255,
    object_COFF_Symbol_Storage_Class_NULL                =   0,
    object_COFF_Symbol_Storage_Class_AUTOMATIC           =   1,
    object_COFF_Symbol_Storage_Class_EXTERNAL            =   2, // symbol.value = (symbol.section_number == 0) ? size : offset within section
    object_COFF_Symbol_Storage_Class_STATIC              =   3, // symbol.value = symbol offset within section
    object_COFF_Symbol_Storage_Class_REGISTER            =   4,
    object_COFF_Symbol_Storage_Class_EXTERNAL_DEF        =   5,
    object_COFF_Symbol_Storage_Class_LABEL               =   6,
    object_COFF_Symbol_Storage_Class_UNDEFINED_LABEL     =   7,
    object_COFF_Symbol_Storage_Class_MEMBER_OF_STRUCT    =   8,
    object_COFF_Symbol_Storage_Class_ARGUMENT            =   9,
    object_COFF_Symbol_Storage_Class_STRUCT_TAG          =  10,
    object_COFF_Symbol_Storage_Class_MEMBER_OF_UNION     =  11,
    object_COFF_Symbol_Storage_Class_UNION_TAG           =  12,
    object_COFF_Symbol_Storage_Class_TYPE_DEFINITION     =  13,
    object_COFF_Symbol_Storage_Class_UNDEFINED_STATIC    =  14,
    object_COFF_Symbol_Storage_Class_ENUM_TAG            =  15,
    object_COFF_Symbol_Storage_Class_MEMBER_OF_ENUM      =  16,
    object_COFF_Symbol_Storage_Class_REGISTER_PARAM      =  17,
    object_COFF_Symbol_Storage_Class_BIT_FIELD           =  18,
    object_COFF_Symbol_Storage_Class_BLOCK               = 100,
    object_COFF_Symbol_Storage_Class_FUNCTION            = 101,
    object_COFF_Symbol_Storage_Class_END_OF_STRUCT       = 102,
    object_COFF_Symbol_Storage_Class_CLASS_FILE          = 103,
    object_COFF_Symbol_Storage_Class_CLASS_SECTION       = 104,
    object_COFF_Symbol_Storage_Class_CLASS_WEAK_EXTERNAL = 105,
    object_COFF_Symbol_Storage_Class_CLASS_CLR_TOKEN     = 107,
};

typedef short object_COFF_Symbol_Section_Number;
enum {
    object_COFF_Symbol_Section_Number_UNDEFINED = 0,
    object_COFF_Symbol_Section_Number_ABSOLUTE = -1,
    object_COFF_Symbol_Section_Number_DEBUG = -2,
};

typedef unsigned char object_COFF_Symbol_Component_Type;
enum {
    // docs: "Microsoft tools generally do not use this field and set the LSB to 0"
    object_COFF_Symbol_Base_Type_NULL   =  0, // none or unknown
    object_COFF_Symbol_Base_Type_VOID   =  1, // no valid type; void pointers or functions
    object_COFF_Symbol_Base_Type_CHAR   =  2,
    object_COFF_Symbol_Base_Type_SHORT  =  3,
    object_COFF_Symbol_Base_Type_INT    =  4,
    object_COFF_Symbol_Base_Type_LONG   =  5,
    object_COFF_Symbol_Base_Type_FLOAT  =  6,
    object_COFF_Symbol_Base_Type_DOUBLE =  7,
    object_COFF_Symbol_Base_Type_STRUCT =  8,
    object_COFF_Symbol_Base_Type_UNION  =  9,
    object_COFF_Symbol_Base_Type_ENUM   = 10,
    object_COFF_Symbol_Base_Type_MOE    = 11, // member of enum
    object_COFF_Symbol_Base_Type_BYTE   = 12,
    object_COFF_Symbol_Base_Type_WORD   = 13,
    object_COFF_Symbol_Base_Type_UINT   = 14,
    object_COFF_Symbol_Base_Type_DWORD  = 15,

    // docs: "Microsoft tools use this field only to indicate whether the symbol is a function, so that the only two resulting values are 0x0 and 0x20 for the Type field. However, other tools can use this field to communicate more information."
    object_COFF_Symbol_Complex_Type_NULL     = 0, // no derived type; simple scalar variable
    object_COFF_Symbol_Complex_Type_POINTER  = 1,
    object_COFF_Symbol_Complex_Type_FUNCTION = 2,
    object_COFF_Symbol_Complex_Type_ARRAY    = 3,
};
typedef struct {
    object_COFF_Symbol_Component_Type complex;
    object_COFF_Symbol_Component_Type base;
} object_COFF_Symbol_Type;

typedef struct {
    object_COFF_Symbol_Name name;
    unsigned value;
    object_COFF_Symbol_Section_Number section_number;
    object_COFF_Symbol_Type type;
    object_COFF_Symbol_Storage_Class storage_class;
    unsigned char number_of_aux_symbols;
} object_COFF_Symbol;
#define OBJECT_COFF_SYMBOL_SIZE 18 // for this one, memcpy by this, not sizeof!
OBJECT_STATIC_ASSERT(sizeof(object_COFF_Symbol) == OBJECT_COFF_SYMBOL_SIZE + 2, "code assumes 2 added trailing padding bytes");

// ELF:
//      https://gabi.xinuos.com

typedef struct {
    unsigned char magic[4];
    unsigned char class_64_bit;
    unsigned char little_endian;
    unsigned char ident_version;
    unsigned char os_abi;
    unsigned char ident_padding[8];
    unsigned short type;
    unsigned short machine;
    unsigned version;
    unsigned long long entry_address;
    unsigned long long program_headers_offset;
    unsigned long long section_headers_offset;
    unsigned flags;
    unsigned short file_header_size;
    unsigned short program_header_size;
    unsigned short number_of_program_headers;
    unsigned short section_header_size;
    unsigned short number_of_sections;
    unsigned short section_names_section_index;
} object_ELF_File_Header;
OBJECT_STATIC_ASSERT(sizeof(object_ELF_File_Header) == 64, "code assumes no added padding");

typedef struct {
    unsigned name_offset;
    unsigned type;
    unsigned long long flags;
    unsigned long long address;
    unsigned long long file_offset;
    unsigned long long size;
    unsigned linked_section_index;
    unsigned info;
    unsigned long long alignment;
    unsigned long long entry_size;
} object_ELF_Section_Header;
OBJECT_STATIC_ASSERT(sizeof(object_ELF_Section_Header) == 64, "code assumes no added padding");

typedef struct {
    unsigned name_offset;
    unsigned char type_and_binding;
    unsigned char visibility;
    unsigned short section_index;
    unsigned long long offset_in_section;
    unsigned long long size;
} object_ELF_Symbol;
OBJECT_STATIC_ASSERT(sizeof(object_ELF_Symbol) == 24, "code assumes no added padding");

// MachO:
//      https://en.wikipedia.org/wiki/Mach-O
//      https://github.com/aidansteele/osx-abi-macho-file-format-reference

typedef unsigned object_MachO_CPU_Type;
enum {
    object_MachO_CPU_Type_ARCH_ABI64      = 0x01000000,
    object_MachO_CPU_Type_ARCH_ABI64_32   = 0x02000000,
    #define object_MachO_CPU_Type_ARCH_MASK 0xff000000

    object_MachO_CPU_Type_VAX                = 0x00000001,
    object_MachO_CPU_Type_ROMP               = 0x00000002,
    object_MachO_CPU_Type_NS32032            = 0x00000004,
    object_MachO_CPU_Type_NS32332            = 0x00000005,
    object_MachO_CPU_Type_MC680X0            = 0x00000006,
    object_MachO_CPU_Type_X86                = 0x00000007,
    object_MachO_CPU_Type_MIPS               = 0x00000008,
    object_MachO_CPU_Type_NS32352            = 0x00000009,
    object_MachO_CPU_Type_HP_PA              = 0x0000000b,
    object_MachO_CPU_Type_ARM                = 0x0000000c,
    object_MachO_CPU_Type_MC88000            = 0x0000000d,
    object_MachO_CPU_Type_SPARC              = 0x0000000e,
    object_MachO_CPU_Type_I860_BIG_ENDIAN    = 0x0000000f,
    object_MachO_CPU_Type_I860_LITTLE_ENDIAN = 0x00000010,
    object_MachO_CPU_Type_RS6000             = 0x00000011,
    object_MachO_CPU_Type_POWERPC            = 0x00000012,
    object_MachO_CPU_Type_RISCV              = 0x00000018,

    object_MachO_CPU_Type_ARM64 = object_MachO_CPU_Type_ARM | object_MachO_CPU_Type_ARCH_ABI64,
};

typedef unsigned object_MachO_CPU_Subtype;
enum {
    #define object_MachO_CPU_Subtype_LIB64 0x80000000

    object_MachO_CPU_Subtype_ARM_ALL       = 0x00,
    object_MachO_CPU_Subtype_ARM_A500_ARCH = 0x01,
    object_MachO_CPU_Subtype_ARM_A500      = 0x02,
    object_MachO_CPU_Subtype_ARM_A440      = 0x03,
    object_MachO_CPU_Subtype_ARM_M4        = 0x04,
    object_MachO_CPU_Subtype_ARM_V4T       = 0x05,
    object_MachO_CPU_Subtype_ARM_V6        = 0x06,
    object_MachO_CPU_Subtype_ARM_V5TEJ     = 0x07,
    object_MachO_CPU_Subtype_ARM_XSCALE    = 0x08,
    object_MachO_CPU_Subtype_ARM_V7        = 0x09,
    object_MachO_CPU_Subtype_ARM_V7F       = 0x0a,
    object_MachO_CPU_Subtype_ARM_V7S       = 0x0b,
    object_MachO_CPU_Subtype_ARM_V7K       = 0x0c,
    object_MachO_CPU_Subtype_ARM_V8        = 0x0d,
    object_MachO_CPU_Subtype_ARM_V6M       = 0x0e,
    object_MachO_CPU_Subtype_ARM_V7M       = 0x0f,
    object_MachO_CPU_Subtype_ARM_V7EM      = 0x10,

    object_MachO_CPU_Subtype_X86_ALL            = 0x03,
    object_MachO_CPU_Subtype_X86_486            = 0x04,
    object_MachO_CPU_Subtype_X86_486SX          = 0x84,
    object_MachO_CPU_Subtype_X86_PENTIUM_M5     = 0x56,
    object_MachO_CPU_Subtype_X86_CELERON        = 0x67,
    object_MachO_CPU_Subtype_X86_CELERON_MOBILE = 0x77,
    object_MachO_CPU_Subtype_X86_PENTIUM_3      = 0x08,
    object_MachO_CPU_Subtype_X86_PENTIUM_3_M    = 0x18,
    object_MachO_CPU_Subtype_X86_PENTIUM_3_XEON = 0x28,
    object_MachO_CPU_Subtype_X86_PENTIUM_4      = 0x0a,
    object_MachO_CPU_Subtype_X86_ITANIUM        = 0x0b,
    object_MachO_CPU_Subtype_X86_ITANIUM_2      = 0x1b,
    object_MachO_CPU_Subtype_X86_XEON           = 0x0c,
    object_MachO_CPU_Subtype_X86_XEON_MP        = 0x1c,
};

typedef unsigned object_MachO_File_Type;
enum {
    object_MachO_File_Type_RELOCATABLE_OBJECT                          = 0x01,
    object_MachO_File_Type_DEMAND_PAGED_EXECUTABLE                     = 0x02,
    object_MachO_File_Type_FIXED_VM_SHARED_LIBRARY                     = 0x03,
    object_MachO_File_Type_CORE                                        = 0x04,
    object_MachO_File_Type_PRELOADED_EXECUTABLE                        = 0x05,
    object_MachO_File_Type_DYNAMICALLY_BOUND_SHARED_LIBRARY            = 0x06,
    object_MachO_File_Type_DYNAMIC_LINK_EDITOR                         = 0x07,
    object_MachO_File_Type_DYNAMICALLY_BOUND_BUNDLE                    = 0x08,
    object_MachO_File_Type_SHARED_LIBRARY_STUB_FOR_STATIC_LINKING_ONLY = 0x09,
    object_MachO_File_Type_COMPANION_WITH_ONLY_DEBUG_SECTIONS          = 0x0a,
    object_MachO_File_Type_X86_64_KEXTS                                = 0x0b,
    object_MachO_File_Type_MACHOS_SHARING_SINGLE_LINKEDIT              = 0x0c,
};

typedef unsigned object_MachO_File_Flags;
enum {
    object_MachO_File_HAS_NO_UNDEFINED_REFERENCES                          = 1 <<  0,
    object_MachO_File_IS_INCREMENTAL_LINK_OUTPUT_CANT_LINK_EDIT            = 1 <<  1,
    object_MachO_File_IS_DYNAMIC_LINK_INPUT_CANT_STATICALLY_LINK_EDIT      = 1 <<  2,
    object_MachO_File_UNDEFINED_REFERENCES_BOUND_BY_DYNAMIC_LINKER_AT_LOAD = 1 <<  3,
    object_MachO_File_DYNAMIC_UNDEFINED_REFERENCES_PREBOUND                = 1 <<  4,
    object_MachO_File_HAS_SPLIT_READ_ONLY_AND_READ_WRITE_SEGMENTS          = 1 <<  5,
    object_MachO_File_LAZY_SHARED_LIB_INIT_ROUTINE                         = 1 <<  6, // obsolete
    object_MachO_File_2_LEVEL_NAMESPACE_BINDINGS                           = 1 <<  7,
    object_MachO_File_FORCE_FLAT_NAMESPACE_BINDINGS                        = 1 <<  8,
    object_MachO_File_NO_MULTI_SYMBOL_DEFINITIONS                          = 1 <<  9,
    object_MachO_File_DYLD_DONT_NOTIFY_PREBINDING_AGENT                    = 1 << 10,
    object_MachO_File_NOT_PREBOUND                                         = 1 << 11,
    object_MachO_File_BINDS_ALL_2_LEVEL_NAMESPACE_MODULES_OF_DEPENDENTS    = 1 << 12,
    object_MachO_File_SAFE_TO_SUBDIVIDE_SECTIONS_FOR_DEAD_CODE_STRIPPING   = 1 << 13,
    object_MachO_File_CANONICALIZED_VIA_UNPREBIND                          = 1 << 14,
    object_MachO_File_CONTAINS_EXTERNAL_WEAK_SYMBOLS                       = 1 << 15,
    object_MachO_File_USES_WEAK_SYMBOLS                                    = 1 << 16,
    object_MachO_File_ALL_STACKS_HAVE_STACK_EXECUTION_PRIVILEGE            = 1 << 17,
    object_MachO_File_SAFE_TO_USE_WITH_UID_0                               = 1 << 18,
    object_MachO_File_SAFE_TO_USE_WITH_UGID_TRUE                           = 1 << 19,
    object_MachO_File_DYLIB_LINKER_IGNORE_DEPENDENT_DYLIB_REEXPORTS        = 1 << 20,
    object_MachO_File_LOAD_AT_RANDOM_ADDRESS                               = 1 << 21,
    object_MachO_File_DYLIB_LINKER_LAZY_LOAD_COMMAND_CREATION              = 1 << 22,
    object_MachO_File_CONTAINS_S_THREAD_LOCAL_VARIABLES_SECTION            = 1 << 23,
    object_MachO_File_ALWAYS_RUN_WITH_NON_EXECUTABLE_HEAP                  = 1 << 24,
    object_MachO_File_CODE_LINKED_FOR_APP                                  = 1 << 25,
    object_MachO_File_NLIST_TABLE_OMITS_SOME_SYMBOLS_IN_DYLD_INFO          = 1 << 26,
    object_MachO_File_ALLOW_SPECIAL_LOAD_COMMANDS_ON_OTHER_OS              = 1 << 27,
    #define object_MachO_File_DYLIB_PART_OF_DYLD_SHARED_CACHE               (1 << 31)
};

typedef unsigned object_MachO_File_Header_Magic;
#define object_MachO_File_Header_Magic_LITTLE_ENDIAN_32_BIT 0xfeedface
#define object_MachO_File_Header_Magic_LITTLE_ENDIAN_64_BIT 0xfeedfacf
#define object_MachO_File_Header_Magic_BIG_ENDIAN_32_BIT 0xcefaedfe
#define object_MachO_File_Header_Magic_BIG_ENDIAN_64_BIT 0xcffaedfe

typedef struct {
    object_MachO_File_Header_Magic magic;
    object_MachO_CPU_Type cpu_type;
    object_MachO_CPU_Subtype cpu_subtype;
    object_MachO_File_Type file_type;
    unsigned number_of_load_commands;
    unsigned size_of_load_commands;
    object_MachO_File_Flags flags;
    unsigned reserved_;
} object_MachO_File_Header;
OBJECT_STATIC_ASSERT(sizeof(object_MachO_File_Header) == 32, "code assumes no added padding");

typedef unsigned object_MachO_Load_Command_Type;
enum {
    object_MachO_Load_Command_Type_SEGMENT_32_BIT    = 0x01,
    object_MachO_Load_Command_Type_SYMBOL_TABLE      = 0x02,
    object_MachO_Load_Command_Type_SYMBOL_TABLE_INFO = 0x0b,
    object_MachO_Load_Command_Type_SEGMENT_64_BIT    = 0x19,
    object_MachO_Load_Command_Type_MIN_OS_VERSION    = 0x32,
    #define object_MachO_Load_Command_Type_NECESSARY 0x80000000 // bit flag, #defined because "unrepresentable in underlying type"
};

typedef unsigned object_MachO_Memory_Permissions;
enum {
    object_MachO_Memory_Permission_READ    = 1 <<  0,
    object_MachO_Memory_Permission_WRITE   = 1 <<  1,
    object_MachO_Memory_Permission_EXECUTE = 1 <<  2,
};

typedef unsigned object_MachO_Segment_Flags;
enum {
    object_MachO_Segment_Flag_CONTENTS_HIGH_LOW_ZERO       = 1 <<  0, // for stacks in core files
    object_MachO_Segment_Flag_VM_ALLOCATED_BY_FIXED_VM_LIB = 1 <<  4,
    object_MachO_Segment_Flag_NO_RELOCATION                = 1 <<  8,
    object_MachO_Segment_Flag_PROTECTED                    = 1 << 12,
    object_MachO_Segment_Flag_READ_ONLY_AFTER_RELOCATIONS  = 1 << 16,
};

typedef struct {
    object_MachO_Load_Command_Type type;
    unsigned command_size;
    char segment_name[16];
    unsigned long long address;
    unsigned long long address_size;
    unsigned long long file_offset;
    unsigned long long size; // bytes from file offset
    object_MachO_Memory_Permissions max_memory_protections;
    object_MachO_Memory_Permissions initial_virtual_memory_protections;
    unsigned number_of_sections;
    object_MachO_Segment_Flags flag32;
} object_MachO_Load_Command_Segment_64_Bit;
OBJECT_STATIC_ASSERT(sizeof(object_MachO_Load_Command_Segment_64_Bit) == 72, "code assumes no added padding");

typedef unsigned object_MachO_Segment_Section_Flag_Or_Type;
enum {
    #define object_MachO_Segment_Section_Flag_ONLY_MACHINE_INSTRUCTIONS    ((object_MachO_Segment_Section_Flag_Or_Type)1 << 31)
    object_MachO_Segment_Section_Flag_CONTAINS_COALESCED_SYMBOLS          = 1 << 30,
    object_MachO_Segment_Section_Flag_STRIP_STATIC_SYMBOLS_IF_MH_DYLDLINK = 1 << 29,
    object_MachO_Segment_Section_Flag_NO_DEAD_STRIPPING                   = 1 << 28,
    object_MachO_Segment_Section_Flag_LIVE_BLOCKS_CONTAGIOUS              = 1 << 27,
    object_MachO_Segment_Section_Flag_I386_CODE_STUB                      = 1 << 26,
    object_MachO_Segment_Section_Flag_DEBUG                               = 1 << 25,
    object_MachO_Segment_Section_Flag_SOME_MACHINE_INSTRUCTIONS           = 1 << 10,
    object_MachO_Segment_Section_Flag_HAS_EXTERNAL_RELOCATIONS            = 1 <<  9,
    object_MachO_Segment_Section_Flag_HAS_LOCAL_RELOCATIONS               = 1 <<  8,

    object_MachO_Segment_Section_Type_ONLY_NON_LAZY_SYMBOL_POINTERS                   = 6 << 0,
    object_MachO_Segment_Section_Type_ONLY_LAZY_SYMBOL_POINTERS                       = 7 << 0,
    object_MachO_Segment_Section_Type_ONLY_SYMBOL_STUBS                               = 8 << 0,
    object_MachO_Segment_Section_Type_ZERO_FILL_ON_DEMAND                             = 12 << 0,
    object_MachO_Segment_Section_Type_ONLY_LAZY_SYMBOL_POINTERS_TO_LAZY_LOADED_DYLIBS = 16 << 0,
};

typedef struct {
    char name[16];
    char segment_name[16];
    unsigned long long address;
    unsigned long long size;
    unsigned file_offset;
    unsigned alignment_power_of_2;
    unsigned relocations_file_offset;
    unsigned number_of_relocations;
    object_MachO_Segment_Section_Flag_Or_Type flag_or_type;
    unsigned reserved1_, reserved2_, reserved3_;
} object_MachO_Segment_Section_64_Bit;
OBJECT_STATIC_ASSERT(sizeof(object_MachO_Segment_Section_64_Bit) == 80, "code assumes no added padding");

typedef struct {
    object_MachO_Load_Command_Type type;
    unsigned command_size;
    unsigned symbols_file_offset;
    unsigned number_of_symbols;
    unsigned string_table_file_offset;
    unsigned string_table_size;
} object_MachO_Load_Command_Symbol_Table;
OBJECT_STATIC_ASSERT(sizeof(object_MachO_Load_Command_Symbol_Table) == 24, "code assumes no added padding");

typedef struct {
    object_MachO_Load_Command_Type type;
    unsigned command_size;
    unsigned local_symbol_index;
    unsigned number_of_local_symbols;
    unsigned external_symbols_index;
    unsigned number_of_external_symbols;
    unsigned undefined_symbols_index;
    unsigned number_of_undefined_symbols;
    unsigned content_table_offset;
    unsigned number_of_content_table_entries;
    unsigned module_table_offset;
    unsigned number_of_module_table_entries;
    unsigned referenced_symbol_table_offset;
    unsigned number_of_referenced_symbol_table_entries;
    unsigned indirect_symbol_table_offset;
    unsigned number_of_indirect_symbol_table_entries;
    unsigned external_relocation_offset;
    unsigned number_of_external_relocation_entries;
    unsigned local_relocation_offset;
    unsigned number_of_local_relocation_entries;
} object_MachO_Load_Command_Symbol_Table_Info;
OBJECT_STATIC_ASSERT(sizeof(object_MachO_Load_Command_Symbol_Table_Info) == 80, "code assumes no added padding");

typedef unsigned object_MachO_Platform_Type;
enum {
    object_MachO_Platform_MACOS              = 0x01,
    object_MachO_Platform_IOS                = 0x02,
    object_MachO_Platform_TVOS               = 0x03,
    object_MachO_Platform_WATCHOS            = 0x04,
    object_MachO_Platform_BRIDGEOS           = 0x05,
    object_MachO_Platform_MAC_CATALYST       = 0x06,
    object_MachO_Platform_IOS_SIMULATOR      = 0x07,
    object_MachO_Platform_TVOS_SIMULATOR     = 0x08,
    object_MachO_Platform_WATCHOS_SIMULATOR  = 0x09,
    object_MachO_Platform_DRIVERKIT          = 0x0a,
    object_MachO_Platform_VISIONOS           = 0x0b,
    object_MachO_Platform_VISIONOS_SIMULATOR = 0x0c,
};

typedef struct {
    object_MachO_Load_Command_Type type;
    unsigned command_size;
    object_MachO_Platform_Type platform_type;
    unsigned min_os_version;
    unsigned sdk_version;
    unsigned number_of_tools_used;
} object_MachO_Load_Command_Min_OS_Version;
OBJECT_STATIC_ASSERT(sizeof(object_MachO_Load_Command_Min_OS_Version) == 24, "code assumes no added padding");

typedef unsigned char object_MachO_Symbol_Type;
enum {
    object_MachO_Symbol_Type_UNDEFINED                 = 0,
    object_MachO_Symbol_Type_ABSOLUTE                  = 1 << 1,
    object_MachO_Symbol_Type_INDIRECT                  = 5 << 1,
    object_MachO_Symbol_Type_PREBOUND_UNDEFINED        = 6 << 1,
    object_MachO_Symbol_Type_DEFINED_IN_SECTION_NUMBER = 7 << 1,

    object_MachO_Symbol_Type_PRIVATE  = 1 <<  4,
    object_MachO_Symbol_Type_EXTERNAL = 1 <<  0,
};

typedef unsigned char object_MachO_Symbol_Dynamic_Loader_Flags_And_Address_Type;
enum {
    object_MachO_Symbol_Dynamic_Loader_Flag_SYMBOL_DEFINED_AND_REFERENCED     = 1 <<  4,
    object_MachO_Symbol_Dynamic_Loader_Flag_USED_BY_DYNAMIC_LINKER_AT_RUNTIME = 1 <<  5,
    object_MachO_Symbol_Dynamic_Loader_Flag_ADDRESS_0_IF_UNDEFINED            = 1 <<  6,
    object_MachO_Symbol_Dynamic_Loader_Flag_IGNORE_DEFINITION_IF_REPEATED     = 1 <<  7,

    object_MachO_Symbol_Address_Type_NON_LAZY_METHOD_CALL             = 0,
    object_MachO_Symbol_Address_Type_LAZY_METHOD_CALL                 = 1 << 0,
    object_MachO_Symbol_Address_Type_METHOD_CALL_DEFINED_HERE         = 2 << 0,
    object_MachO_Symbol_Address_Type_PRIVATE_METHOD_CALL_DEFINED_HERE = 3 << 0,
    object_MachO_Symbol_Address_Type_PRIVATE_NON_LAZY_METHOD_CALL     = 4 << 0,
    object_MachO_Symbol_Address_Type_PRIVATE_LAZY_METHOD_CALL         = 5 << 0,
};

typedef struct {
    unsigned char library_ordinal_number;
    object_MachO_Symbol_Dynamic_Loader_Flags_And_Address_Type dynamic_loader_flags_and_address_type;
} object_MachO_Symbol_Data_Info;
OBJECT_STATIC_ASSERT(sizeof(object_MachO_Symbol_Data_Info) == 2, "code assumes no added padding");

typedef struct {
    unsigned name_offset;
    object_MachO_Symbol_Type type;
    unsigned char section_number;
    object_MachO_Symbol_Data_Info data_info;
    unsigned long long address;
} object_MachO_Symbol_64_Bit;
OBJECT_STATIC_ASSERT(sizeof(object_MachO_Symbol_64_Bit) == 16, "code assumes no added padding");

OBJECT_FUNCTION unsigned long long object_coff_resources_write(const object_COFF_Resource *resources, unsigned resource_count, object_COFF_Machine machine, void *buffer, unsigned long long buffer_size);
OBJECT_FUNCTION object_Layout      object_file_write(const object_File *file, void *buffer, unsigned long long buffer_size);


#endif // OBJECT_H


#if defined(OBJECT_IMPLEMENTATION)


#if !defined(OBJECT_ASSERT)
    #include <assert.h>
    #define OBJECT_ASSERT assert
#endif

#if !defined(OBJECT_MEMCPY)
    #define OBJECT_MEMCPY object__memcpy
    static inline void *object__memcpy(void *destination, const void *source, unsigned long long count) {
        for (unsigned long long i = 0; i < count; i += 1) ((char *)destination)[i] = ((const char *)source)[i];
        return destination;
    }
#endif

static inline void object__write(unsigned char *buffer, unsigned long long *written, const void *data, unsigned long long size) {
    OBJECT_MEMCPY(buffer + *written, data, size);
    *written += size;
}

#define OBJECT__WASM_PADDED_LEB128_SIZE 5

static inline void object__write_wasm_padded_u32(unsigned char *buffer, unsigned long long *written, unsigned value) {
    for (int i = 0; i < OBJECT__WASM_PADDED_LEB128_SIZE; i += 1) {
        _Bool is_last_byte = i == OBJECT__WASM_PADDED_LEB128_SIZE - 1;
        unsigned char continuation = is_last_byte ? 0 : 0x80;
        buffer[*written] = (unsigned char)((value & 0x7f) | continuation);
        *written += 1;
        value >>= 7;
    }
}

static inline void object__write_wasm_name(unsigned char *buffer, unsigned long long *written, const char *name, unsigned name_length) {
    object__write_wasm_padded_u32(buffer, written, name_length);
    object__write(buffer, written, name, name_length);
}

static object_Layout object__coff_write(
    object_COFF_File_Header file_header,
    object_COFF_Section_Header section_header,
    object_COFF_Symbol symbol_template,
    const object_Symbol *symbols, unsigned symbol_count,
    unsigned char *buffer, unsigned long long buffer_size
) {
    unsigned long long string_table_size = sizeof(unsigned);
    for (unsigned i = 0; i < symbol_count; i += 1) {
        _Bool name_is_in_string_table = symbols[i].name_length > sizeof symbol_template.name.short_name;
        if (name_is_in_string_table) string_table_size += (unsigned long long)symbols[i].name_length + 1;
    }

    unsigned long long size_of_headers = sizeof file_header + sizeof section_header;
    // docs: "For object files, the value should be aligned on a 4-byte boundary for best performance."
    unsigned long long align_padding = (4 - (size_of_headers & 3)) & 3;
    object_Layout layout = { .data_offset = size_of_headers + align_padding };
    unsigned long long relocations_offset = layout.data_offset + section_header.size_of_raw_data;
    unsigned long long symbols_offset = relocations_offset + (unsigned long long)section_header.number_of_relocations * OBJECT_COFF_RELOCATION_SIZE;
    unsigned long long string_table_offset = symbols_offset + (unsigned long long)symbol_count * OBJECT_COFF_SYMBOL_SIZE;
    layout.size = string_table_offset + string_table_size;
    OBJECT_ASSERT(layout.size <= 0xffffffff && "COFF file offsets are 32-bit");

    _Bool buffer_is_big_enough = buffer != 0 && buffer_size >= layout.size;
    if (buffer_is_big_enough) {
        file_header.number_of_sections = 1;
        file_header.number_of_symbols = symbol_count;
        file_header.pointer_to_symbol_table = (unsigned)symbols_offset;
        section_header.pointer_to_raw_data = (unsigned)layout.data_offset;
        section_header.pointer_to_relocations = section_header.number_of_relocations > 0 ? (unsigned)relocations_offset : 0;

        unsigned long long written = 0;
        object__write(buffer, &written, &file_header, sizeof file_header);
        object__write(buffer, &written, &section_header, sizeof section_header);
        object__write(buffer, &written, "\0\0\0", align_padding);
        OBJECT_ASSERT(written == layout.data_offset);

        written = symbols_offset;
        unsigned long long strings_written = string_table_offset;
        unsigned string_table_size_u32 = (unsigned)string_table_size;
        object__write(buffer, &strings_written, &string_table_size_u32, sizeof string_table_size_u32);

        for (unsigned i = 0; i < symbol_count; i += 1) {
            object_COFF_Symbol symbol = symbol_template;
            symbol.section_number = (object_COFF_Symbol_Section_Number)1; // one-based index
            symbol.value = symbols[i].offset;

            _Bool name_is_in_string_table = symbols[i].name_length > sizeof symbol.name.short_name;
            if (name_is_in_string_table) {
                symbol.name.string_table.offset = (unsigned)(strings_written - string_table_offset);
                object__write(buffer, &strings_written, symbols[i].name, symbols[i].name_length);
                object__write(buffer, &strings_written, "", 1);
            } else OBJECT_MEMCPY(symbol.name.short_name, symbols[i].name, symbols[i].name_length);

            object__write(buffer, &written, &symbol, OBJECT_COFF_SYMBOL_SIZE);
        }
        OBJECT_ASSERT(written == string_table_offset);
        OBJECT_ASSERT(strings_written == layout.size);
    }

    return layout;
}

OBJECT_FUNCTION unsigned long long object_coff_resources_write(const object_COFF_Resource *resources, unsigned resource_count, object_COFF_Machine machine, void *buffer, unsigned long long buffer_size) {
    enum { DATA_ALIGNMENT = 4, ID_MAX = 0xffff, LANGUAGE_NEUTRAL = 0 };
    OBJECT_ASSERT(resource_count > 0 && resource_count <= 0xffff && "COFF relocation counts are 16-bit");
    OBJECT_ASSERT(machine == object_COFF_Machine_AMD64 || machine == object_COFF_Machine_ARM64);

    unsigned type_count = 0;
    unsigned long long data_size = 0;
    for (unsigned i = 0; i < resource_count; i += 1) {
        _Bool starts_type = i == 0 || resources[i].type != resources[i - 1].type;
        _Bool has_larger_id = !starts_type && resources[i].id > resources[i - 1].id;
        _Bool is_sorted = i == 0 || resources[i].type > resources[i - 1].type || has_larger_id;
        OBJECT_ASSERT(is_sorted && "Windows searches resources by type, then ID");
        OBJECT_ASSERT(resources[i].id <= ID_MAX);
        type_count += starts_type;
        data_size += ((unsigned long long)resources[i].data_size + DATA_ALIGNMENT - 1) / DATA_ALIGNMENT * DATA_ALIGNMENT;
    }

    unsigned data_entry_size = sizeof(object_COFF_Resource_Data_Entry);
    unsigned directory_size = sizeof(object_COFF_Resource_Directory);
    unsigned entry_size = sizeof(object_COFF_Resource_Directory_Entry);
    unsigned ids_offset = directory_size + type_count * entry_size;
    unsigned languages_offset = ids_offset + type_count * directory_size + resource_count * entry_size;
    unsigned data_entries_offset = languages_offset + resource_count * (directory_size + entry_size);
    unsigned data_offset = data_entries_offset + resource_count * data_entry_size;
    OBJECT_ASSERT(data_offset + data_size <= 0xffffffff && "COFF section sizes are 32-bit");

    object_COFF_File_Header file_header = { .machine = machine };
    object_COFF_Section_Header section_header = {
        .name = ".rsrc",
        .size_of_raw_data = data_offset + (unsigned)data_size,
        .number_of_relocations = (unsigned short)resource_count,
        .flags = object_COFF_Section_Header_CNT_INITIALIZED_DATA | object_COFF_Section_Header_ALIGN_8BYTES | object_COFF_Section_Header_MEM_READ,
    };
    object_COFF_Symbol symbol = { .storage_class = object_COFF_Symbol_Storage_Class_STATIC };
    object_Symbol section_symbol = { .name = ".rsrc", .name_length = sizeof ".rsrc" - 1 };
    object_Layout layout = object__coff_write(file_header, section_header, symbol, &section_symbol, 1, buffer, buffer_size);
    _Bool buffer_is_big_enough = buffer != 0 && buffer_size >= layout.size;
    if (buffer_is_big_enough) {
        object_COFF_Resource_Directory types = { .number_of_id_entries = (unsigned short)type_count };
        unsigned char *section = (unsigned char *)buffer + layout.data_offset;
        unsigned long long types_written = 0;
        object__write(section, &types_written, &types, sizeof types);

        unsigned long long ids_written = ids_offset;
        unsigned long long languages_written = languages_offset;
        unsigned long long data_entries_written = data_entries_offset;
        unsigned long long data_written = data_offset;
        unsigned long long relocations_written = section_header.size_of_raw_data;
        for (unsigned i = 0; i < resource_count; i += 1) {
            const object_COFF_Resource *resource = &resources[i];

            _Bool starts_type = i == 0 || resource->type != resources[i - 1].type;
            if (starts_type) {
                unsigned id_count = 1;
                while (i + id_count < resource_count && resources[i + id_count].type == resource->type) id_count += 1;

                object_COFF_Resource_Directory_Entry type = {
                    .id = (unsigned)resource->type,
                    .offset = OBJECT_COFF_RESOURCE_DIRECTORY_ENTRY_OFFSET_IS_SUBDIRECTORY | (unsigned)ids_written,
                };
                object__write(section, &types_written, &type, sizeof type);
                object_COFF_Resource_Directory ids = { .number_of_id_entries = (unsigned short)id_count };
                object__write(section, &ids_written, &ids, sizeof ids);
            }

            object_COFF_Resource_Directory_Entry id = {
                .id = resource->id,
                .offset = OBJECT_COFF_RESOURCE_DIRECTORY_ENTRY_OFFSET_IS_SUBDIRECTORY | (unsigned)languages_written,
            };
            object__write(section, &ids_written, &id, sizeof id);

            object_COFF_Resource_Directory languages = { .number_of_id_entries = 1 };
            object__write(section, &languages_written, &languages, sizeof languages);
            object_COFF_Resource_Directory_Entry language = { .id = LANGUAGE_NEUTRAL, .offset = (unsigned)data_entries_written };
            object__write(section, &languages_written, &language, sizeof language);

            object_COFF_Relocation relocation = {
                .virtual_address = (unsigned)data_entries_written,
                .symbol_table_index = 0,
                .type = machine == object_COFF_Machine_AMD64 ? object_COFF_Relocation_Type_AMD64_ADDR32NB : object_COFF_Relocation_Type_ARM64_ADDR32NB,
            };
            object__write(section, &relocations_written, &relocation, OBJECT_COFF_RELOCATION_SIZE);

            object_COFF_Resource_Data_Entry data_entry = { .data_rva = (unsigned)data_written, .size = resource->data_size };
            object__write(section, &data_entries_written, &data_entry, sizeof data_entry);

            object__write(section, &data_written, resource->data, resource->data_size);
            unsigned long long align_padding = (DATA_ALIGNMENT - resource->data_size % DATA_ALIGNMENT) % DATA_ALIGNMENT;
            object__write(section, &data_written, "\0\0\0", align_padding);
        }

        OBJECT_ASSERT(types_written == ids_offset);
        OBJECT_ASSERT(ids_written == languages_offset);
        OBJECT_ASSERT(languages_written == data_entries_offset);
        OBJECT_ASSERT(data_entries_written == data_offset);
        OBJECT_ASSERT(data_written == section_header.size_of_raw_data);
    }

    return layout.size;
}

OBJECT_FUNCTION object_Layout object_file_write(const object_File *file, void *buffer, unsigned long long buffer_size) {
    OBJECT_ASSERT(file->symbol_count > 0);

    unsigned data_size = file->data_size;
    unsigned long long names_length = 0;
    unsigned symbol_count = file->symbol_count;
    for (unsigned i = 0; i < symbol_count; i += 1) {
        object_Symbol symbol = file->symbols[i];
        OBJECT_ASSERT(symbol.offset <= data_size && symbol.size <= data_size - symbol.offset);
        names_length += symbol.name_length;
    }

    object_Layout layout = {0};
    unsigned char *bytes = buffer;
    unsigned long long written = 0;

    switch (file->format) {
        case object_Format_COFF: {
            object_COFF_Section_Header section_header = {
                .size_of_raw_data = data_size,
                .flags = object_COFF_Section_Header_CNT_INITIALIZED_DATA | object_COFF_Section_Header_ALIGN_8BYTES,
            };
            section_header.flags |= object_COFF_Section_Header_MEM_READ;
            section_header.flags |= file->data_is_writable ? object_COFF_Section_Header_MEM_WRITE : 0;
            if (file->data_is_writable) OBJECT_MEMCPY(section_header.name, ".data", sizeof ".data" - 1);
            else OBJECT_MEMCPY(section_header.name, ".rdata", sizeof ".rdata" - 1);

            object_COFF_Symbol symbol = {
                .type = {
                    .complex = object_COFF_Symbol_Complex_Type_ARRAY,
                    .base = object_COFF_Symbol_Base_Type_CHAR,
                },
                .storage_class = object_COFF_Symbol_Storage_Class_EXTERNAL,
            };

            object_COFF_File_Header file_header = {
                .machine = object_COFF_Machine_UNKNOWN,
                .flags = object_COFF_File_Header_LARGE_ADDRESS_AWARE | object_COFF_File_Header_DEBUG_STRIPPED,
            };
            layout = object__coff_write(file_header, section_header, symbol, file->symbols, file->symbol_count, bytes, buffer_size);
        } break;
        case object_Format_ELF_X86_64: {
            enum { SECTION_NONE, SECTION_DATA, SECTION_SYMBOLS, SECTION_SYMBOL_NAMES, SECTION_SECTION_NAMES, SECTION_STACK_NOTE, SECTION_COUNT };
            enum { NAME_DATA = 1, NAME_RODATA = 7, NAME_SYMTAB = 15, NAME_STRTAB = 23, NAME_SHSTRTAB = 31, NAME_STACK_NOTE = 41 };
            enum { ALIGNMENT = 8, FIRST_GLOBAL_SYMBOL_INDEX = 1 };

            layout.data_offset = sizeof(object_ELF_File_Header);
            OBJECT_STATIC_ASSERT(sizeof(object_ELF_File_Header) % ALIGNMENT == 0, "data must be aligned");
            unsigned long long data_end = layout.data_offset + data_size;
            unsigned long long data_padding = (ALIGNMENT - data_end % ALIGNMENT) % ALIGNMENT;
            unsigned long long symbols_offset = data_end + data_padding;
            unsigned long long symbols_size = (FIRST_GLOBAL_SYMBOL_INDEX + (unsigned long long)symbol_count) * sizeof(object_ELF_Symbol);
            unsigned long long symbol_names_offset = symbols_offset + symbols_size;
            unsigned long long symbol_names_size = 1 + names_length + symbol_count;
            unsigned long long section_names_offset = symbol_names_offset + symbol_names_size;
            static const char section_names[] = "\0.data\0.rodata\0.symtab\0.strtab\0.shstrtab\0.note.GNU-stack";
            unsigned long long section_names_end = section_names_offset + sizeof section_names;
            unsigned long long section_names_padding = (ALIGNMENT - section_names_end % ALIGNMENT) % ALIGNMENT;
            unsigned long long section_headers_offset = section_names_end + section_names_padding;
            layout.size = section_headers_offset + SECTION_COUNT * sizeof(object_ELF_Section_Header);
            OBJECT_ASSERT(symbol_names_size <= 0xffffffff && "ELF name offsets are 32-bit");

            _Bool buffer_is_big_enough = bytes != 0 && buffer_size >= layout.size;
            if (buffer_is_big_enough) {
                enum { CLASS_64_BIT = 2, LITTLE_ENDIAN_DATA = 1, VERSION_CURRENT = 1, TYPE_RELOCATABLE = 1, MACHINE_X86_64 = 62 };
                object_ELF_File_Header file_header = {
                    .magic = { 0x7f, 'E', 'L', 'F' },
                    .class_64_bit = CLASS_64_BIT,
                    .little_endian = LITTLE_ENDIAN_DATA,
                    .ident_version = VERSION_CURRENT,
                    .type = TYPE_RELOCATABLE,
                    .machine = MACHINE_X86_64,
                    .version = VERSION_CURRENT,
                    .section_headers_offset = section_headers_offset,
                    .file_header_size = sizeof(object_ELF_File_Header),
                    .section_header_size = sizeof(object_ELF_Section_Header),
                    .number_of_sections = SECTION_COUNT,
                    .section_names_section_index = SECTION_SECTION_NAMES,
                };
                object__write(bytes, &written, &file_header, sizeof file_header);
                OBJECT_ASSERT(written == layout.data_offset);

                written += data_size;
                object__write(bytes, &written, "\0\0\0\0\0\0\0", data_padding);
                OBJECT_ASSERT(written == symbols_offset);

                object_ELF_Symbol symbol_none = {0};
                object__write(bytes, &written, &symbol_none, sizeof symbol_none);
                unsigned name_offset = 1;
                for (unsigned i = 0; i < symbol_count; i += 1) {
                    enum { SYMBOL_TYPE_OBJECT = 1, SYMBOL_BINDING_GLOBAL = 1 };
                    object_ELF_Symbol symbol = {
                        .name_offset = name_offset,
                        .type_and_binding = SYMBOL_BINDING_GLOBAL << 4 | SYMBOL_TYPE_OBJECT,
                        .section_index = SECTION_DATA,
                        .offset_in_section = file->symbols[i].offset,
                        .size = file->symbols[i].size,
                    };
                    object__write(bytes, &written, &symbol, sizeof symbol);
                    name_offset += file->symbols[i].name_length + 1;
                }
                OBJECT_ASSERT(written == symbol_names_offset);

                bytes[written++] = 0;
                for (unsigned i = 0; i < symbol_count; i += 1) {
                    object__write(bytes, &written, file->symbols[i].name, file->symbols[i].name_length);
                    bytes[written++] = 0;
                }
                OBJECT_ASSERT(written == section_names_offset);

                object__write(bytes, &written, section_names, sizeof section_names);
                object__write(bytes, &written, "\0\0\0\0\0\0\0", section_names_padding);
                OBJECT_ASSERT(written == section_headers_offset);

                enum { SECTION_TYPE_PROGRAM_DATA = 1, SECTION_TYPE_SYMBOL_TABLE = 2, SECTION_TYPE_STRING_TABLE = 3 };
                enum { SECTION_FLAG_WRITE = 1 << 0, SECTION_FLAG_IN_MEMORY = 1 << 1 };
                object_ELF_Section_Header sections[SECTION_COUNT] = {
                    [SECTION_DATA] = {
                        .name_offset = file->data_is_writable ? NAME_DATA : NAME_RODATA,
                        .type = SECTION_TYPE_PROGRAM_DATA,
                        .flags = SECTION_FLAG_IN_MEMORY | (file->data_is_writable ? SECTION_FLAG_WRITE : 0),
                        .file_offset = layout.data_offset,
                        .size = data_size,
                        .alignment = ALIGNMENT,
                    },
                    [SECTION_SYMBOLS] = {
                        .name_offset = NAME_SYMTAB,
                        .type = SECTION_TYPE_SYMBOL_TABLE,
                        .file_offset = symbols_offset,
                        .size = symbols_size,
                        .linked_section_index = SECTION_SYMBOL_NAMES,
                        .info = FIRST_GLOBAL_SYMBOL_INDEX,
                        .alignment = ALIGNMENT,
                        .entry_size = sizeof(object_ELF_Symbol),
                    },
                    [SECTION_SYMBOL_NAMES] = {
                        .name_offset = NAME_STRTAB,
                        .type = SECTION_TYPE_STRING_TABLE,
                        .file_offset = symbol_names_offset,
                        .size = symbol_names_size,
                        .alignment = 1,
                    },
                    [SECTION_SECTION_NAMES] = {
                        .name_offset = NAME_SHSTRTAB,
                        .type = SECTION_TYPE_STRING_TABLE,
                        .file_offset = section_names_offset,
                        .size = sizeof section_names,
                        .alignment = 1,
                    },
                    [SECTION_STACK_NOTE] = {
                        .name_offset = NAME_STACK_NOTE,
                        .type = SECTION_TYPE_PROGRAM_DATA,
                        .file_offset = section_headers_offset,
                        .alignment = 1,
                    },
                };
                object__write(bytes, &written, sections, sizeof sections);
                OBJECT_ASSERT(written == layout.size);
            }
        } break;
        case object_Format_MACHO_IOS:
        case object_Format_MACHO_IOS_SIMULATOR:
        case object_Format_MACHO_MACOS: {
            unsigned long long bytes_needed = 0;

            bytes_needed += sizeof(object_MachO_File_Header);

            unsigned size_of_load_commands = 0;
            size_of_load_commands += sizeof(object_MachO_Load_Command_Segment_64_Bit) + sizeof(object_MachO_Segment_Section_64_Bit);
            size_of_load_commands += sizeof(object_MachO_Load_Command_Symbol_Table);
            size_of_load_commands += sizeof(object_MachO_Load_Command_Symbol_Table_Info);
            size_of_load_commands += sizeof(object_MachO_Load_Command_Min_OS_Version);
            bytes_needed += size_of_load_commands;

            unsigned alignment_power_of_2 = 3;
            unsigned long long align = (unsigned long long)(1 << alignment_power_of_2);
            unsigned long long align_padding = (align - (bytes_needed & (align - 1))) & (align - 1);
            bytes_needed += align_padding;
            layout.data_offset = bytes_needed;

            bytes_needed += data_size;
            unsigned symbol_table_offset = (unsigned)bytes_needed;

            bytes_needed += (unsigned long long)file->symbol_count * sizeof(object_MachO_Symbol_64_Bit);
            unsigned strings_offset = (unsigned)bytes_needed;

            // add leading underscore and trailing nil byte to each symbol name
            unsigned long long string_table_size = 1 + names_length + 2 * (unsigned long long)file->symbol_count;
            bytes_needed += string_table_size;

            OBJECT_ASSERT(bytes_needed <= 0xffffffff && "Mach-O file offsets are 32-bit");

            layout.size = bytes_needed;
            _Bool buffer_is_big_enough = bytes != 0 && buffer_size >= bytes_needed;
            if (buffer_is_big_enough) {
                object_MachO_File_Header file_header = {
                    // TODO(felix): make endianness and architecture configurable via flags
                    .magic = object_MachO_File_Header_Magic_LITTLE_ENDIAN_64_BIT,
                    .cpu_type = object_MachO_CPU_Type_ARM64,
                    .cpu_subtype = object_MachO_CPU_Subtype_ARM_ALL,
                    .file_type = object_MachO_File_Type_RELOCATABLE_OBJECT,
                    .number_of_load_commands = 4,
                    .size_of_load_commands = size_of_load_commands,
                    .flags = object_MachO_File_HAS_NO_UNDEFINED_REFERENCES,
                };
                object__write(bytes, &written, &file_header, sizeof file_header);

                const char *segment_name = 0;
                unsigned long long segment_name_length = 0;
                {
                    if (file->data_is_writable) {
                        static const char segment_name_read_write[] = "__DATA";
                        segment_name = segment_name_read_write;
                        segment_name_length = sizeof(segment_name_read_write) - 1;
                    } else {
                        static const char segment_name_read_only[] = "__TEXT";
                        segment_name = segment_name_read_only;
                        segment_name_length = sizeof(segment_name_read_only) - 1;
                    }
                }

                object_MachO_Load_Command_Segment_64_Bit segment_command = {
                    .type = object_MachO_Load_Command_Type_SEGMENT_64_BIT,
                    .command_size = sizeof segment_command + sizeof(object_MachO_Segment_Section_64_Bit),
                    .address = 0, // placeholder, linker will assign real value
                    .address_size = data_size,
                    .file_offset = (unsigned)layout.data_offset,
                    .size = data_size,
                    .max_memory_protections =
                        object_MachO_Memory_Permission_READ |
                        object_MachO_Memory_Permission_WRITE,
                    .initial_virtual_memory_protections =
                        object_MachO_Memory_Permission_READ |
                        (file->data_is_writable ? object_MachO_Memory_Permission_WRITE : 0),
                    .number_of_sections = 1,
                    .flag32 = object_MachO_Segment_Flag_NO_RELOCATION |
                        (file->data_is_writable ? 0 : object_MachO_Segment_Flag_READ_ONLY_AFTER_RELOCATIONS),
                };
                OBJECT_MEMCPY(segment_command.segment_name, segment_name, segment_name_length);
                unsigned long long file_header_end_offset = written;
                object__write(bytes, &written, &segment_command, sizeof segment_command);

                object_MachO_Segment_Section_64_Bit segment_section = {
                    .address = 0, // placeholder, linker will assign real value
                    .size = segment_command.size,
                    .file_offset = (unsigned)segment_command.file_offset,
                    .alignment_power_of_2 = alignment_power_of_2,
                    .flag_or_type = 0,
                };
                if (file->data_is_writable) OBJECT_MEMCPY(segment_section.name, "__data", 6);
                else OBJECT_MEMCPY(segment_section.name, "__const", 7);
                OBJECT_MEMCPY(segment_section.segment_name, segment_name, segment_name_length);
                object__write(bytes, &written, &segment_section, sizeof segment_section);

                object_MachO_Load_Command_Symbol_Table symbol_table_command = {
                    .type = object_MachO_Load_Command_Type_SYMBOL_TABLE,
                    .command_size = sizeof symbol_table_command,
                    .symbols_file_offset = symbol_table_offset,
                    .number_of_symbols = file->symbol_count,
                    .string_table_file_offset = strings_offset,
                    .string_table_size = (unsigned)string_table_size,
                };
                object__write(bytes, &written, &symbol_table_command, sizeof symbol_table_command);

                object_MachO_Load_Command_Symbol_Table_Info symbol_table_info_command = {
                    .type = object_MachO_Load_Command_Type_SYMBOL_TABLE_INFO,
                    .command_size = sizeof symbol_table_info_command,
                    .external_symbols_index = 0,
                    .number_of_external_symbols = file->symbol_count,
                    .undefined_symbols_index = file->symbol_count,
                };
                object__write(bytes, &written, &symbol_table_info_command, sizeof symbol_table_info_command);

                enum { MIN_OS_VERSION_MAJOR = 10, MIN_OS_VERSION_MINOR = 6 };
                object_MachO_Load_Command_Min_OS_Version min_os_version_command = {
                    .type = object_MachO_Load_Command_Type_MIN_OS_VERSION,
                    .command_size = sizeof min_os_version_command,
                    .min_os_version = MIN_OS_VERSION_MAJOR << 16 | MIN_OS_VERSION_MINOR << 8, // seems reasonable to say 10.6 given this is when Mach-O apparently had breaking changes (see Wikipedia)
                    .sdk_version = 0,
                    .number_of_tools_used = 0, // haven't found a reason yet for the object file to pretend it was generated by Clang/Swift/LD
                };
                switch (file->format) {
                    case object_Format_MACHO_IOS: min_os_version_command.platform_type = object_MachO_Platform_IOS; break;
                    case object_Format_MACHO_IOS_SIMULATOR: min_os_version_command.platform_type = object_MachO_Platform_IOS_SIMULATOR; break;
                    default: min_os_version_command.platform_type = object_MachO_Platform_MACOS; break;
                }
                object__write(bytes, &written, &min_os_version_command, sizeof min_os_version_command);

                unsigned long long load_commands_end_offset = written;
                OBJECT_ASSERT(load_commands_end_offset - file_header_end_offset == file_header.size_of_load_commands);

                unsigned long long align_padding_recalculation = (align - (written & (align - 1))) & (align - 1);
                OBJECT_ASSERT(align_padding_recalculation == align_padding);
                object__write(bytes, &written, "\0\0\0\0\0\0\0", align_padding);
                OBJECT_ASSERT(written == layout.data_offset);

                written += data_size;
                OBJECT_ASSERT(written == (unsigned long long)symbol_table_command.symbols_file_offset);

                unsigned name_offset = 1;
                for (unsigned i = 0; i < symbol_count; i += 1) {
                    object_MachO_Symbol_64_Bit symbol = {
                        .name_offset = name_offset,
                        .type =
                            object_MachO_Symbol_Type_DEFINED_IN_SECTION_NUMBER |
                            object_MachO_Symbol_Type_EXTERNAL,
                        .section_number = 1,
                        .data_info = {0},
                        .address = file->symbols[i].offset,
                    };
                    object__write(bytes, &written, &symbol, sizeof symbol);
                    name_offset += 1 + file->symbols[i].name_length + 1;
                }

                OBJECT_ASSERT(written == (unsigned long long)symbol_table_command.string_table_file_offset);
                bytes[written++] = 0; // string table has leading nil by convention
                for (unsigned i = 0; i < symbol_count; i += 1) {
                    bytes[written++] = '_';
                    object__write(bytes, &written, file->symbols[i].name, file->symbols[i].name_length);
                    bytes[written++] = 0;
                }
                OBJECT_ASSERT(written == layout.size);
            }
        } break;
        case object_Format_WASM: {
            enum {
                WASM_SECTION_CUSTOM = 0,
                WASM_SECTION_IMPORT = 2,
                WASM_SECTION_DATA = 11,
                WASM_EXTERNAL_KIND_MEMORY = 2,
                WASM_LIMITS_MINIMUM_ONLY = 0,
                WASM_DATA_SEGMENT_ACTIVE = 0,
                WASM_OPCODE_I32_CONST = 0x41,
                WASM_OPCODE_END = 0x0b,
                WASM_LINKING_VERSION = 2,
                WASM_LINKING_SEGMENT_INFO = 5,
                WASM_LINKING_SYMBOL_TABLE = 8,
                WASM_SYMBOL_KIND_DATA = 1,
                WASM_SYMBOL_FLAGS_GLOBAL_DEFAULT_VISIBILITY = 0,
                WASM_PAGE_SIZE = 65536,
                DATA_ALIGNMENT_EXPONENT = 3,
            };

            const char header[] = { 0, 'a', 's', 'm', 1, 0, 0, 0 };
            unsigned long long bytes_needed = sizeof header;
            const char memory_module[] = "env";
            const char memory_field[] = "__linear_memory";
            unsigned long long leb = OBJECT__WASM_PADDED_LEB128_SIZE;
            unsigned long long import_body_size = leb + (leb + sizeof memory_module - 1) + (leb + sizeof memory_field - 1) + 1 + 1 + leb;
            bytes_needed += 1 + leb + import_body_size;
            unsigned long long data_body_size = leb + leb + 3 + leb + (unsigned long long)data_size;
            bytes_needed += 1 + leb + data_body_size;
            layout.data_offset = bytes_needed - data_size;
            const char linking_name[] = "linking";
            unsigned long long symbol_fixed_size = 1 + leb + leb + leb + leb + leb;
            unsigned long long symbol_table_body_size = leb + file->symbol_count * symbol_fixed_size + names_length;
            unsigned segment_prefix_length = file->data_is_writable ? sizeof ".data." - 1 : sizeof ".rodata." - 1;
            unsigned segment_name_length = segment_prefix_length + file->symbols[0].name_length;
            unsigned long long segment_info_body_size = leb + (leb + segment_name_length) + leb + leb;
            unsigned long long linking_body_size = (leb + sizeof linking_name - 1) + leb + (1 + leb + symbol_table_body_size) + (1 + leb + segment_info_body_size);
            bytes_needed += 1 + leb + linking_body_size;
            OBJECT_ASSERT(bytes_needed <= 0xffffffff && "wasm section sizes are 32-bit");

            layout.size = bytes_needed;
            _Bool buffer_is_big_enough = bytes != 0 && buffer_size >= bytes_needed;
            if (buffer_is_big_enough) {
                const char *segment_prefix = file->data_is_writable ? ".data." : ".rodata.";
                object__write(bytes, &written, header, sizeof header);

                bytes[written++] = WASM_SECTION_IMPORT;
                object__write_wasm_padded_u32(bytes, &written, (unsigned)import_body_size);
                object__write_wasm_padded_u32(bytes, &written, 1);
                object__write_wasm_name(bytes, &written, memory_module, sizeof memory_module - 1);
                object__write_wasm_name(bytes, &written, memory_field, sizeof memory_field - 1);
                bytes[written++] = WASM_EXTERNAL_KIND_MEMORY;
                bytes[written++] = WASM_LIMITS_MINIMUM_ONLY;
                unsigned memory_page_count = (unsigned)(((unsigned long long)data_size + WASM_PAGE_SIZE - 1) / WASM_PAGE_SIZE);
                object__write_wasm_padded_u32(bytes, &written, memory_page_count);

                bytes[written++] = WASM_SECTION_DATA;
                object__write_wasm_padded_u32(bytes, &written, (unsigned)data_body_size);
                object__write_wasm_padded_u32(bytes, &written, 1);
                object__write_wasm_padded_u32(bytes, &written, WASM_DATA_SEGMENT_ACTIVE);
                bytes[written++] = WASM_OPCODE_I32_CONST;
                bytes[written++] = 0;
                bytes[written++] = WASM_OPCODE_END;
                object__write_wasm_padded_u32(bytes, &written, data_size);
                OBJECT_ASSERT(written == layout.data_offset);
                written += data_size;

                bytes[written++] = WASM_SECTION_CUSTOM;
                object__write_wasm_padded_u32(bytes, &written, (unsigned)linking_body_size);
                object__write_wasm_name(bytes, &written, linking_name, sizeof linking_name - 1);
                object__write_wasm_padded_u32(bytes, &written, WASM_LINKING_VERSION);

                bytes[written++] = WASM_LINKING_SYMBOL_TABLE;
                object__write_wasm_padded_u32(bytes, &written, (unsigned)symbol_table_body_size);
                object__write_wasm_padded_u32(bytes, &written, file->symbol_count);
                for (unsigned i = 0; i < symbol_count; i += 1) {
                    enum { SEGMENT_INDEX = 0 };
                    bytes[written++] = WASM_SYMBOL_KIND_DATA;
                    object__write_wasm_padded_u32(bytes, &written, WASM_SYMBOL_FLAGS_GLOBAL_DEFAULT_VISIBILITY);
                    object__write_wasm_name(bytes, &written, file->symbols[i].name, file->symbols[i].name_length);
                    object__write_wasm_padded_u32(bytes, &written, SEGMENT_INDEX);
                    object__write_wasm_padded_u32(bytes, &written, file->symbols[i].offset);
                    object__write_wasm_padded_u32(bytes, &written, file->symbols[i].size);
                }

                bytes[written++] = WASM_LINKING_SEGMENT_INFO;
                object__write_wasm_padded_u32(bytes, &written, (unsigned)segment_info_body_size);
                object__write_wasm_padded_u32(bytes, &written, 1);
                object__write_wasm_padded_u32(bytes, &written, segment_name_length);
                object__write(bytes, &written, segment_prefix, segment_prefix_length);
                object__write(bytes, &written, file->symbols[0].name, file->symbols[0].name_length);
                object__write_wasm_padded_u32(bytes, &written, DATA_ALIGNMENT_EXPONENT);
                object__write_wasm_padded_u32(bytes, &written, 0);

                OBJECT_ASSERT(written == bytes_needed);
            }
        } break;
        default: OBJECT_ASSERT(0 && "unreachable"); break;
    }

    _Bool copies_data = file->data != 0 && bytes != 0 && buffer_size >= layout.size;
    if (copies_data) OBJECT_MEMCPY(bytes + layout.data_offset, file->data, data_size);
    return layout;
}

#endif // OBJECT_IMPLEMENTATION
