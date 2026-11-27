#if !defined(BASE_H)
#define BASE_H


#include "base/base_context.h"

#define META(...)

#if COMPILER_CLANG || COMPILER_GCC
    typedef __builtin_va_list va_list;
    #define va_start(arguments, last_parameter)  __builtin_va_start(arguments, last_parameter)
    #define va_arg(arguments, T)                 __builtin_va_arg(arguments, T)
    #define va_end(arguments)                    __builtin_va_end(arguments)
    #define va_copy(destination, source)         __builtin_va_copy(destination, source)
#elif COMPILER_MSVC && BASE_ARCH == BASE_ARCH_X86_64
    typedef char *va_list;
    void __va_start(va_list *arguments, ...);
    #define va_start(arguments, last_parameter) ((void)__va_start(&(arguments), last_parameter))
    #define va_arg(arguments, T) \
        ((sizeof(T) > 8 || (sizeof(T) & (sizeof(T) - 1)) != 0) \
            ? **(T **)(((arguments) += 8) - 8) \
            :  *(T * )(((arguments) += 8) - 8))
    #define va_end(arguments) ((void)((arguments) = (va_list)0))
    #define va_copy(destination, source) ((destination) = (source))
#else
    #error "UNIMPLEMENTED"
#endif

#if !defined(__bool_true_false_are_defined)
    #if defined(bool)
        #undef bool
    #endif
    #if BASE_C_VERSION < 2023
        typedef _Bool bool;
    #endif
    #if !defined(true)
        #define true 1
    #endif
    #if !defined(false)
        #define false 0
    #endif
    #define __bool_true_false_are_defined 1
#endif

#define BASE__GLUE(a, b) a##b
#define BASE__GLUE_GLUE(a, b) BASE__GLUE(a, b)

#if BASE_C_VERSION < 2011
    #define _Static_assert(expression, message) typedef char BASE__GLUE_GLUE(BASE__STATIC_ASSERT_LINE_, __LINE__)[(expression) ? 1 : -1]
#endif

typedef unsigned char       u8;
typedef unsigned short     u16;
typedef unsigned           u32;
typedef unsigned long long u64;
typedef signed char         i8;
typedef short              i16;
typedef int                i32;
typedef long long          i64;
typedef float              f32;
typedef double             f64;
_Static_assert(sizeof( u8) == 1, "");
_Static_assert(sizeof(u16) == 2, "");
_Static_assert(sizeof(u32) == 4, "");
_Static_assert(sizeof(u64) == 8, "");
_Static_assert(sizeof( i8) == 1, "");
_Static_assert(sizeof(i16) == 2, "");
_Static_assert(sizeof(i32) == 4, "");
_Static_assert(sizeof(i64) == 8, "");
_Static_assert(sizeof(f32) == 4, "");
_Static_assert(sizeof(f64) == 8, "");
#define UINT32_MAX ((u32)-1)
#define UINT64_MAX ((u64)-1)
#define INT64_MIN ((i64)0x8000000000000000)
#define INT64_MAX ((i64)0x7fffffffffffffff)
#define INT32_MAX ((i32)0x7fffffff)


#if !defined(LINK_CRT)
    #define LINK_CRT 0
#endif

#if !defined(BASE_APP_NAME)
    #define BASE_APP_NAME "App"
#endif

#if BASE_OS == BASE_OS_LINUX
    #error "TODO(felix)"
#elif BASE_OS & BASE_OS_ANY_APPLE
    #define _WSTATUS(x)    ((x) & 0177)
    #define	_WSTOPPED      0177
    #define WEXITSTATUS(x) (int)(((unsigned)(x) >> 8) & 0xff)
    #define WIFEXITED(x)   (_WSTATUS(x) == 0)
    #define WIFSIGNALED(x) (_WSTATUS(x) != _WSTOPPED && _WSTATUS(x) != 0)
    #define WTERMSIG(x)	   (_WSTATUS(x))

    extern int errno;

    typedef unsigned long uintptr_t;

    typedef i64 __darwin_blkcnt_t;
    typedef i32 __darwin_blksize_t;
    typedef i32 __darwin_dev_t;
    typedef u32 __darwin_gid_t;
    typedef u64 __darwin_ino_t; // assumes __DARWIN_64_BIT_INO_T
    typedef u16 __darwin_mode_t;
    typedef i64 __darwin_off_t;
    typedef i32 __darwin_pid_t;
    #define __PTHREAD_ATTR_SIZE__ 56 // assumes __LP64__, meaning we're building for 64-bit
    typedef struct {
        long sig;
        char opaque[__PTHREAD_ATTR_SIZE__];
    } __darwin_pthread_attr_t;
    typedef struct __darwin_pthread_handler_rec {
        void (*routine)(void *);
        void *arg;
        struct __darwin_pthread_handler_rec *next;
    } __darwin_pthread_handler_rec;
    #define __PTHREAD_SIZE__ 8176 // assumes __LP64__, meaning we're building for 64-bit
    typedef struct {
        long sig;
        struct __darwin_pthread_handler_rec *cleanup_stack;
        char opaque[__PTHREAD_SIZE__];
    } __darwin_pthread_t;
    typedef unsigned long __darwin_size_t; _Static_assert(sizeof(__darwin_size_t) == 8, "assumes 64-bit");
    typedef long __darwin_ssize_t; _Static_assert(sizeof(__darwin_ssize_t) == 8, "assumes 64-bit");
    typedef u32 __darwin_uid_t;
    typedef long __darwin_time_t;

    typedef void                    FILE;
    typedef __darwin_blkcnt_t       blkcnt_t;
    typedef __darwin_blksize_t      blksize_t;
    typedef int                     clockid_t; // system enum
    typedef __darwin_dev_t          dev_t;
    typedef __darwin_gid_t          gid_t;
    typedef __darwin_ino_t          ino_t;
    typedef __darwin_mode_t         mode_t;
    typedef u16                     nlink_t;
    typedef __darwin_off_t          off_t;
    typedef __darwin_pid_t          pid_t;
    typedef __darwin_pthread_attr_t pthread_attr_t;
    typedef __darwin_pthread_t      pthread_t;
    typedef __darwin_size_t         size_t;
    typedef __darwin_ssize_t        ssize_t;
    typedef __darwin_uid_t          uid_t;
    struct timespec {
        __darwin_time_t tv_sec;
        long tv_nsec;
    };
    struct stat { // assume _DARWIN_FEATURE_64_BIT_INODE
        dev_t           st_dev;           /* ID of device containing file */
        mode_t          st_mode;          /* Mode of file (see below) */
        nlink_t         st_nlink;         /* Number of hard links */
        ino_t           st_ino;           /* File serial number */
        uid_t           st_uid;           /* User ID of the file */
        gid_t           st_gid;           /* Group ID of the file */
        dev_t           st_rdev;          /* Device ID */
        struct timespec st_atimespec;     /* time of last access */
        struct timespec st_mtimespec;     /* time of last data modification */
        struct timespec st_ctimespec;     /* time of last status change */
        struct timespec st_birthtimespec; /* time of file creation(birth) */
        off_t           st_size;          /* file size, in bytes */
        blkcnt_t        st_blocks;        /* blocks allocated for file */
        blksize_t       st_blksize;       /* optimal blocksize for I/O */
        u32             st_flags;         /* user defined flags for file */
        u32             st_gen;           /* file generation number */
        i32             st_lspare;        /* RESERVED: DO NOT USE! */
        i64             st_qspare[2];     /* RESERVED: DO NOT USE! */
    };

    void    abort(void);
    int     chdir(const char *path);
    int     clock_gettime(clockid_t, struct timespec *);
    int     execvp(const char *file, char *const argv[]);
    void    exit(int);
    int     fclose(FILE *file);
    FILE   *fopen(const char *path, const char *mode);
    pid_t   fork(void);
    size_t  fread(void *pointer, size_t size, size_t number_of_items, FILE *file);
    int     fseek(FILE *file, long offset, int whence);
    size_t  fwrite(const void *pointer, size_t size, size_t number_of_items, FILE *file);
    int     lstat(const char *path, struct stat *buffer);
    int     mkdir(const char *path, mode_t mode);
    int     pthread_create(pthread_t *, const pthread_attr_t *, void *(*start_routine)(void *), void *argument);
    char   *realpath(const char *file_name, char *resolved_name); //  __DARWIN_EXTSN(realpath); // NOTE(felix): `__DARWIN_EXTSN` needed to silence "error: cannot apply asm label to function after its first use"
    int     close(int descriptor);
    int     dup2(int descriptor, int new_descriptor);
    int     pipe(int descriptors[2]);
    ssize_t read(int descriptor, void *buffer, size_t number_of_bytes);
    int     remove(const char *path);
    int     stat(const char *path, struct stat *buf);
    void    rewind(FILE *file);
    pid_t   waitpid(pid_t, int *status, int options);
    ssize_t write(int descriptor, const void *buffer, size_t number_of_bytes);

    void *memcpy(void *destination, const void *source, size_t number_of_bytes);
    void *memset(void *destination, int byte, size_t length);
    int   memcmp(const void *s1, const void *s2, size_t number_of_bytes);

    #define os_abort() abort()
    #define os_exit(code) exit(code)
#elif BASE_OS == BASE_OS_WINDOWS
    #if BASE_ARCH_BITS == 64
        typedef u64 size_t;
    #else
        #error "UNIMPLEMENTED"
    #endif

    #define os_abort() NtTerminateProcess((void *)-1, 1)
    #define os_exit(code) RtlExitUserProcess((int)(code))

    META(link "Kernel32")

    #if LINK_CRT
        void *memcpy(void *destination, const void *source, size_t number_of_bytes);
        void *memset(void *destination, int byte, size_t length);
        int   memcmp(const void *s1, const void *s2, size_t number_of_bytes);
    #endif

    struct _SECURITY_ATTRIBUTES { // https://learn.microsoft.com/en-us/windows/win32/api/wtypesbase/ns-wtypesbase-security_attributes
        unsigned long nLength;
        void *lpSecurityDescriptor;
        int bInheritHandle;
    };
    typedef struct { // https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/ns-processthreadsapi-startupinfow
        unsigned long cb;
        unsigned short *lpReserved;
        unsigned short *lpDesktop;
        unsigned short *lpTitle;
        unsigned long dwX;
        unsigned long dwY;
        unsigned long dwXSize;
        unsigned long dwYSize;
        unsigned long dwXCountChars;
        unsigned long dwYCountChars;
        unsigned long dwFillAttribute;
        unsigned long dwFlags;
        unsigned short wShowWindow;
        unsigned short cbReserved2;
        unsigned char *lpReserved2;
        void *hStdInput;
        void *hStdOutput;
        void *hStdError;
    } STARTUPINFOW;
    typedef struct { // https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/ns-processthreadsapi-process_information
        void *hProcess;
        void *hThread;
        unsigned long dwProcessId;
        unsigned long dwThreadId;
    } PROCESS_INFORMATION;
    int  CreatePipe(void **read_pipe, void **write_pipe, struct _SECURITY_ATTRIBUTES *pipe_attributes, unsigned long size);
    int  CreateProcessW(const unsigned short *application_name, unsigned short *command_line, struct _SECURITY_ATTRIBUTES *process_attributes, struct _SECURITY_ATTRIBUTES *thread_attributes, int should_inherit_handles, unsigned long creation_flags, void *environment, const unsigned short *current_directory, STARTUPINFOW *, PROCESS_INFORMATION *);
    int  SetHandleInformation(void *object, unsigned long mask, unsigned long flags);
    void OutputDebugStringW(const unsigned short *output_string);
    int  WriteConsoleW(void *console_output, const void *buffer, unsigned long number_of_characters_to_write, unsigned long *number_of_characters_written, void *reserved);

    META(link "User32")
    int MessageBoxW(void *window, const unsigned short *text, const unsigned short *caption, unsigned type);

    META(link "Ntdll")
    typedef struct {
        unsigned short Length;
        unsigned short MaximumLength;
        unsigned short *Buffer;
    } UNICODE_STRING;
    typedef struct {
        unsigned long Length;
        void *RootDirectory;
        UNICODE_STRING *ObjectName;
        unsigned long Attributes;
        void *SecurityDescriptor;
        void *SecurityQualityOfService;
    } OBJECT_ATTRIBUTES;
    typedef struct {
        union {
            long Status;
            void *Pointer;
        };
        unsigned long long Information;
    } IO_STATUS_BLOCK;
    long NtClose(void *Handle);
    long NtCreateFile(void **FileHandle, unsigned long DesiredAccess, OBJECT_ATTRIBUTES *ObjectAttributes, IO_STATUS_BLOCK *IoStatusBlock, long long *AllocationSize, unsigned long FileAttributes, unsigned long ShareAccess, unsigned long CreateDisposition, unsigned long CreateOptions, void *EaBuffer, unsigned long EaLength);
    long NtQueryObject(void *Handle, int ObjectInformationClass, void *ObjectInformation, unsigned long ObjectInformationLength, unsigned long *ReturnLength);

    typedef struct {
        UNICODE_STRING DosPath;
        void *Handle;
    } CURDIR;
    typedef struct {
        unsigned long  MaximumLength;
        unsigned long  Length;
        unsigned long  Flags;
        unsigned long  DebugFlags;
        void          *ConsoleHandle;
        unsigned long  ConsoleFlags;
        void          *StandardInput;
        void          *StandardOutput;
        void          *StandardError;
        CURDIR         CurrentDirectory;
        UNICODE_STRING DllPath;
        UNICODE_STRING ImagePathName;
        UNICODE_STRING CommandLine;
    } RTL_USER_PROCESS_PARAMETERS;
    typedef struct {
        unsigned char  InheritedAddressSpace;
        unsigned char  ReadImageFileExecOptions;
        unsigned char  BeingDebugged;
        unsigned char  BitField;
        void          *Mutant;
        void          *ImageBaseAddress;
        void          *Ldr;
        RTL_USER_PROCESS_PARAMETERS *ProcessParameters;
    } PEB;
    typedef struct {
        long               ExitStatus;
        PEB               *PebBaseAddress;
        unsigned long long AffinityMask;
        long               BasePriority;
        unsigned long long UniqueProcessId;
        unsigned long long InheritedFromUniqueProcessId;
    } PROCESS_BASIC_INFORMATION;
    typedef struct {
        unsigned long DeviceType;
        unsigned long Characteristics;
    } FILE_FS_DEVICE_INFORMATION;
    long          NtQueryInformationProcess(void *ProcessHandle, int ProcessInformationClass, void *ProcessInformation, unsigned long ProcessInformationLength, unsigned long *ReturnLength);
    long          NtQueryVolumeInformationFile(void *FileHandle, IO_STATUS_BLOCK *IoStatusBlock, void *FsInformation, unsigned long Length, int FsInformationClass);
    long          NtReadFile(void *FileHandle, void *Event, void *ApcRoutine, void *ApcContext, IO_STATUS_BLOCK *, void *Buffer, unsigned long Length, long long *ByteOffset, unsigned long *Key);
    long          NtTerminateProcess(void *ProcessHandle, long ExitStatus);
    long          NtWaitForSingleObject(void *Handle, unsigned char Alertable, long long *Timeout);
    long          NtWriteFile(void *FileHandle, void *Event, void *ApcRoutine, void *ApcContext, IO_STATUS_BLOCK *IoStatusBlock, const void *Buffer, unsigned long Length, long long *ByteOffset, unsigned long *Key);
    void          RtlExitUserProcess(long ExitStatus);
    PEB          *RtlGetCurrentPeb(void);
    unsigned long RtlGetLastWin32Error(void);
#elif BASE_OS == BASE_OS_WASM
    typedef __SIZE_TYPE__ size_t; _Static_assert(sizeof(size_t) == 4, "Assumes wasm32");
    #define os_abort() __builtin_trap()
    _Noreturn void os_exit_js(int code);
    #define os_exit(code) os_exit_js((int)(code))
#endif // BASE_OS

#if COMPILER_CLANG || COMPILER_GCC // they share some builtins
    #define builtin_unreachable __builtin_unreachable()
#endif

#if COMPILER_CLANG
    #define builtin_assume(expr) __builtin_assume(expr)
    #define breakpoint __builtin_debugtrap()

#elif COMPILER_GCC
    #define builtin_assume(expr) { if (!(expr)) unreachable; }
    #define breakpoint __builtin_trap()

#elif COMPILER_MSVC
    #define builtin_assume(expr) __assume(expr)
    #define breakpoint __debugbreak()
    #define builtin_unreachable assert(false)

#elif COMPILER_STANDARD
    // NOTE(felix): Not tested at all.
    #include <assert.h>
    #define builtin_assume(expr) assert(expr)
    #define breakpoint builtin_assume(false)
    #define builtin_unreachable assert(false)

#endif // COMPILER

#if defined(unreachable)
    #undef unreachable
#endif

#if BUILD_DEBUG
    #define assert(expr) do { if((expr) == 0) panic("failed assertion `%s`", #expr); } while (0)
    #define ensure(expression) assert(expression)
    #define unreachable panic("reached unreachable code")
#else
    #define assert(expr) builtin_assume(expr)
    #define ensure(expression) { if (!(expression)) panic("fatal condition"); }
    #define unreachable builtin_unreachable
#endif // BUILD_DEBUG

#define STR_FUNCTION static
#include "base/str.h"
#define S STRING_LITERAL
#define Sc STRING_LITERAL_CONSTANT

#define SMALL_SNPRINTF_FUNCTION static
#define SMALL_SNPRINTF_NO_STD_INCLUDE
#include "base/small_snprintf.h"

#define UTF_FUNCTION static
#define UTF_NO_SYSTEM_INCLUDE
#include "base/utf.h"

#define BASE_UTF8_CHAR_COMMAND "\xe2\x8c\x98"
#define BASE_UTF8_CHAR_CONTROL "\xe2\x8c\x83"
#define BASE_UTF8_CHAR_ELLIPSES "\xe2\x80\xa6"
#define BASE_UTF8_CHAR_OPTION "\xe2\x8c\xa5"
#define BASE_UTF8_CHAR_SHIFT "\xe2\x87\xa7"

#define TIME_FUNCTION static
#define TIME_NO_SYSTEM_INCLUDE
#include "base/time.h"

#define PRNG_FUNCTION static
#include "base/prng.h"

#define ANIMATE_FUNCTION static
#include "base/animate.h"

#define ARENA_FUNCTION static
#define ARENA_NO_SYSTEM_INCLUDE
#include "base/arena.h"
typedef arena_Scratch Scratch;

#define DS_FUNCTION static
#define ds_u32 u32
#define ds_u64 u64
#define ds_size_t size_t
#include "base/data_structures.h"

#define log_error(...) log_internal("error: " __VA_ARGS__)
#define log_info(...) log_internal("info: " __VA_ARGS__)
#define log_internal(...) log_internal_with_location(__FILE__, __LINE__, __func__, __VA_ARGS__)
#define log_internal_v(format, arguments) log_internal_with_location_v(__FILE__, __LINE__, __func__, format, arguments)
static void log_internal_with_location(const char *file, u64 line, const char *func, const char *format, ...);
static void log_internal_with_location_v(const char *file, u64 line, const char *func, const char *format, va_list arguments);
static void os_show_fatal_error(const char *file, u64 line, const char *function, const char *format, ...);

#define panic(...) panic_(__FILE__, __LINE__, __func__, __VA_ARGS__)
#define panic_(file, line, function, ...) do { \
    log_internal_with_location((file), (line), (function), "panic: " __VA_ARGS__); \
    os_show_fatal_error((file), (line), (function), "panic: " __VA_ARGS__); \
    breakpoint; os_abort(); \
} while (0)

static inline size_t size_t_from_u64(u64 value) {
    assert(value <= (size_t)-1);
    return (size_t)value;
}

#define arena_array_reserve(arena, data, count, capacity, min) arena_array_reserve_((arena), (data), sizeof *(data), (count), (capacity), (min))
static void *arena_array_reserve_(Arena *arena, void *data, size_t item_size, u64 count, u64 *capacity, u64 min);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP_LOW MAX
#define CLAMP_HIGH MIN
#define CLAMP(value, low, high) CLAMP_HIGH(CLAMP_LOW((value), (low)), (high))
#define COUNT_OF(array) (sizeof (array) / sizeof (array)[0])
#if COMPILER_CLANG || COMPILER_GCC
    #define OFFSET_OF(type, member) __builtin_offsetof(type, member)
#else
    #define OFFSET_OF(type, member) ((u64)&(((type *)0)->member))
#endif

static inline int memcmp_(const void *a_, const void *b_, u64 byte_count) {
    const u8 *a = a_, *b = b_;
    for (u64 i = 0; i < byte_count; i += 1) {
        if (a[i] != b[i]) return a[i] - b[i];
    }
    return 0;
}

#if !LINK_CRT && BASE_OS != BASE_OS_WASM
    #pragma function(memcmp)
    #pragma function(memcpy)
    #pragma function(memset)

    int memcmp(const void *a, const void *b, u64 byte_count) {
        return memcmp_(a, b, byte_count);
    }

    // NOTE(felix): Optimising compilers turn a copy or fill loop into a call to memcpy or memset, so this loop turns into stack-overflowing recursion.
    //              MSVC does this to memcpy and clang to memset. The volatile pointer stops the loop from being recognised for the non-intrinsic fallback case.
    // TODO(felix): Use metaprogram inline assembly once it exists.
    #if COMPILER_MSVC && BASE_ARCH == BASE_ARCH_X86_64
        void __movsb(unsigned char *destination, const unsigned char *source, size_t byte_count);
        void __stosb(unsigned char *destination, unsigned char byte, size_t byte_count);
        #pragma intrinsic(__movsb, __stosb)
    #endif

    void *memcpy(void *destination, const void *source, u64 byte_count) {
        assert(byte_count == 0 || (destination != 0 && source != 0));

        #if COMPILER_MSVC && BASE_ARCH == BASE_ARCH_X86_64
            __movsb(destination, source, size_t_from_u64(byte_count));
        #elif (COMPILER_CLANG || COMPILER_GCC) && BASE_ARCH == BASE_ARCH_X86_64
            void *destination_cursor = destination;
            __asm__ volatile("rep movsb" : "+D"(destination_cursor), "+S"(source), "+c"(byte_count) : : "memory");
        #else
            volatile u8 *destination_bytes = destination;
            const u8 *source_bytes = source;
            for (u64 i = 0; i < byte_count; i += 1) destination_bytes[i] = source_bytes[i];
        #endif

        return destination;
    }

    void *memset(void *destination, int byte, u64 byte_count) {
        assert(byte_count == 0 || destination != 0);

        #if COMPILER_MSVC && BASE_ARCH == BASE_ARCH_X86_64
            __stosb(destination, (u8)byte, size_t_from_u64(byte_count));
        #elif (COMPILER_CLANG || COMPILER_GCC) && BASE_ARCH == BASE_ARCH_X86_64
            void *destination_cursor = destination;
            __asm__ volatile("rep stosb" : "+D"(destination_cursor), "+c"(byte_count) : "a"(byte) : "memory");
        #else
            volatile u8 *destination_bytes = destination;
            for (u64 i = 0; i < byte_count; i += 1) destination_bytes[i] = (u8)byte;
        #endif

        return destination;
    }
#endif

#if BASE_OS == BASE_OS_WASM
    // NOTE(felix): We build without compiler-rt, which defines the 128-bit multiply that ubsan needs for wasm32 signed 64-bit multiply overflow checks.
    __extension__ typedef __int128 i128;
    __extension__ typedef unsigned __int128 u128;

    i128 __multi3(i128 a, i128 b) {
        u64 a_low = (u64)a;
        u64 a_high = (u64)((u128)a >> 64);
        u64 b_low = (u64)b;
        u64 b_high = (u64)((u128)b >> 64);

        u64 half_mask = 0xffffffff;
        u64 low_times_low = (a_low & half_mask) * (b_low & half_mask);
        u64 high_times_low = (a_low >> 32) * (b_low & half_mask);
        u64 low_times_high = (a_low & half_mask) * (b_low >> 32);
        u64 high_times_high = (a_low >> 32) * (b_low >> 32);

        u64 middle = (low_times_low >> 32) + (high_times_low & half_mask) + (low_times_high & half_mask);
        u64 result_low = (low_times_low & half_mask) | (middle << 32);
        u64 result_high = high_times_high + (high_times_low >> 32) + (low_times_high >> 32) + (middle >> 32);
        result_high += a_high * b_low + a_low * b_high;

        u128 result = ((u128)result_high << 64) | result_low;
        return (i128)result;
    }
#endif

#define CALC_FUNCTION static inline
#include "base/calc.h"

#if !LINK_CRT
    #if COMPILER_CLANG
        #if BASE_OS == BASE_OS_WASM // TODO(felix): is this the right solution?
            // #define memcmp(a, b, c) __builtin_memcmp((a), (b), (size_t)(c))
            #define memcmp(a, b, c) memcmp_wasm((a), (b), (size_t)(c))
            static int memcmp_wasm(const void *a_, const void *b_, size_t c) {
                const unsigned char *a = a_, *b = b_;
                for (size_t i = 0; i < c; i += 1) {
                    if (a[i] != b[i]) return a[i] - b[i];
                }
                return 0;
            }
            #define memcpy(d, s, c) __builtin_memcpy((d), (s), (size_t)(c))
            #define memset(m, b, c) __builtin_memset((m), (b), (size_t)(c))
        #else
            #define memcmp __builtin_memcmp
            #define memcpy __builtin_memcpy
        #endif
    #endif
#endif

static const char **os_get_arguments(Arena *, u64 *out_count);

typedef struct { calc_V2 size; f32 ascent; } Text_Measurement;

#if COMPILER_CLANG
    #if LINK_CRT
        #define frexpf __builtin_frexpf
        #define sinf  __builtin_sinf
        #define tanf  __builtin_tanf
        #define acos  __builtin_acos
        #define cos   __builtin_cos
        #define cosf  __builtin_cosf
        #define expf  __builtin_expf
        #define fmod  __builtin_fmod
        #define fmodf __builtin_fmodf
        #define logf  __builtin_logf
        #define tanhf __builtin_tanhf
    #endif
#endif

#if !LINK_CRT
    #if !COMPILER_CLANG
        #define floor  calc_floor
    #endif
    #define frexpf calc_frexpf
    #define sinf   calc_sinf
    #define tanf   calc_tanf
    #define acos   calc_acos
    #define ceil   calc_ceil
    #define ceilf  calc_ceilf
    #define expf   calc_expf
    #define floorf calc_floorf
    #define fmod   calc_fmod
    #define fmodf  calc_fmodf
    #define cos    calc_cos
    #define cosf   calc_cosf
    #define logf   calc_logf
    #define sqrt   calc_sqrt
    #define sqrtf  calc_sqrtf
    #define tanhf  calc_tanhf
#endif

// TODO(felix): clean these up

#if COMPILER_MSVC
    #pragma intrinsic(abs, _abs64, fabs)
    #define llabs _abs64
    // NOTE(felix): because I got `warning C4163: 'fabsf': not available as an intrinsic function`
    // NOTE(felix): corecrt_math.h defines fabsf as an inline function casting fabs to f32. Might be good to benchmark that approach versus what I'm doing here
    static inline f32 fabsf(f32 x) { return x < 0 ? -x : x; }
    #define roundf calc_roundf
    #if !LINK_CRT
        #define atanf  calc_atanf
        #define atan2f calc_atan2f
    #endif
#elif COMPILER_CLANG || COMPILER_GCC
    #define INFINITY __builtin_inff()
    #if LINK_CRT
        #define ceil   __builtin_ceil
        #define ceilf  __builtin_ceilf
        #define floorf __builtin_floorf
        #define sqrt   __builtin_sqrt
        #define sqrtf  __builtin_sqrtf
    #else
        #define ceil   calc_ceil
        #define ceilf  calc_ceilf
        #define floor  calc_floor
        #define floorf calc_floorf
        #define sqrt   calc_sqrt
        #define sqrtf  calc_sqrtf
    #endif
    #define abs(x)   __builtin_abs(x)
    #define fabs(x)  __builtin_fabs(x)
    #define fabsf(x) __builtin_fabsf(x)
    #define isnan(x) __builtin_isnan(x)
    #define llabs(x) __builtin_llabs(x)
    #if BASE_OS == BASE_OS_WASM
        #define atanf  calc_atanf
        #define atan2f calc_atan2f
        #define pow calc_pow
        #define powf(x, e) ((f32)calc_pow((f64)(x), (f64)(e)))
        #define roundf calc_roundf
    #else
        #if LINK_CRT
            #define atanf(x)     __builtin_atanf(x)
            #define atan2f(y, x) __builtin_atan2f((y), (x))
            #define roundf(x)    __builtin_roundf(x)
        #else
            #define atanf  calc_atanf
            #define atan2f calc_atan2f
            #define roundf calc_roundf
        #endif
        #define pow(x, e)    __builtin_pow((x), (e))
        #define powf(x, e)   __builtin_powf((x), (e))
    #endif
#endif

#define COLOUR_FUNCTION static
#define COLOUR_SINF sinf
#define COLOUR_COSF cosf
#define COLOUR_SQRTF sqrtf
#define COLOUR_ATAN2F atan2f
#define COLOUR_EXPF expf
#define COLOUR_LOGF logf
#include "base/colour.h"

#define TEXT_INPUT_FUNCTION static
#include "base/text_input.h"

#define CPU_DRAW_FUNCTION static
#include "base/cpu_draw.h"
static cpu_draw_Font cpu_draw_font_from_bdf(const void *bdf, u64 bdf_size);
static Text_Measurement cpu_draw_platform_measure_text(const cpu_draw_Font *font, String text, f32 font_size);

// TODO(felix): Move to cpu-rendered platform (or maybe it should always be manually included, and removed from base).
#define BDF_FUNCTION static
#define BDF_GLYPH_MAX_HEIGHT CPU_DRAW_GLYPH_MAX_HEIGHT
#define BDF_GLYPH_MAX_WIDTH_OVER_8 CPU_DRAW_GLYPH_MAX_WIDTH_OVER_8
#include "base/bdf.h"

static f64 f64_from_string(String s);
static i64 int_from_string_base(String s, u64 base);

static u64         cstring_copy(char *buffer, const char *cstring);
static const char *cstring_from_string(Arena *arena, String string);
static u64         cstring_length(const char *cstring);
static const char *cstring_print(Arena *arena, const char *format, ...);

static String string_from_int_base(Arena *arena, i64 _num, u8 base);
static String string_print_(Arena *arena, const char *fmt, va_list arguments);
static String string_print(Arena *arena, const char *fmt, ...);

typedef struct {
    char *data;
    u64 count, capacity;
} String_Builder;
static   void string_builder_push(String_Builder *builder, String string);
static   void string_builder_null_terminate(Arena *arena, String_Builder *builder);
static   void string_builder_print(Arena *arena, String_Builder *builder, const char* format, ...);
static   void string_builder_print_(Arena *arena, String_Builder *builder, const char *fmt, va_list arguments);
static   void string_builder_reserve_unused(Arena *arena, String_Builder *builder, u64 unused_count);
static String string_builder_string(String_Builder builder);

#define FS_FUNCTION static
#define FS_NO_SYSTEM_INCLUDE
#include "base/filesystem.h"
static String os_read_entire_file(Arena *arena, const char *path, bool *ok);
static   bool os_write_entire_file(const char *path, const void *data, u64 count);

typedef struct {
    u64 name_offset;
    u64 data_offset;
    u64 data_size;
} Embedded_File_Entry;
static String base_embedded_files_get(String name);

typedef enum {
    Os_Process_Flag_PRINT_COMMAND_BEFORE_RUNNING = 1 << 0,
    Os_Process_Flag_PRINT_EXECUTION_TIME = 1 << 1,
    Os_Process_Flag_PRINT_EXIT_CODE = 1 << 2,
    Os_Process_Flag_CAPTURE_OUTPUT = 1 << 3,
} Os_Process_Flags;

typedef struct {
    u32 exit_code;
    String output;
} Os_Process_Result;

static Os_Process_Result os_process_run(Arena *arena, const char **arguments, const char *directory, Os_Process_Flags flags);
static void  os_write_console(const char *bytes, u64 count);

static void print(const char *format, ...);
static void print_(const char *format, va_list arguments);

#define CLEX_FUNCTION static
#include "base/clex.h"

#define SVG_FUNCTION static
#include "base/svg.h"

// TODO(felix): Make this growable.
#define BUILD_MACROS_EXPONENT 12
#define BUILD_MACROS_CAPACITY (1 << BUILD_MACROS_EXPONENT)

typedef u8 Build_Macro_State;
enum {
    Build_Macro_State_UNDEFINED = 0,
    Build_Macro_State_DEFINED,
    Build_Macro_State_DEFINED_VALUE_UNKNOWN,
    Build_Macro_State_UNKNOWN,
};

typedef u32 Build_Unknown_Reason_Id;

typedef struct {
    const char *description;
    Build_Unknown_Reason_Id cause;
} Build_Unknown_Reason;

typedef struct {
    Build_Unknown_Reason *items;
    u64 count;
    u64 capacity;
} Build_Unknown_Reasons;

typedef struct {
    Build_Macro_State state;
    String definition;
    Build_Unknown_Reason_Id unknown_reason;
} Build_Macro;

typedef struct {
    String name;
    Build_Macro macro;
    bool is_defined_by_source;
} Build_Macro_Slot;

typedef struct {
    Build_Macro_Slot slots[BUILD_MACROS_CAPACITY];
    u32 used;
    bool collect_unknown_reasons;
    Build_Unknown_Reasons reasons;
} Build_Macros;

static String base_string_from_clex_data(clex_Data data);

#define OBJECT_FUNCTION static
#include "base/object_files.h"

#define SERIAL_FUNCTION static
#include "base/serial.h"

typedef enum {
    Build_Compiler_MSVC,
    Build_Compiler_CLANG,
    Build_Compiler_COUNT,
} Build_Compiler;

typedef enum {
    Build_Linker_MSVC,
    Build_Linker_CLANG,
    Build_Linker_COUNT,
} Build_Linker;

typedef enum {
    Build_Mode_DEBUG,
    Build_Mode_RELEASE,
    Build_Mode_COUNT,
} Build_Mode;

typedef struct {
    u8 target_os;
    const char *apple_provision_path;
} Build_Options;

static u32 build_default_everything(Arena *scratch_arena, const char *program_name, const Build_Options *build_options);

// NOTE(felix): synced with ui_Key
typedef enum {
    App_Key_NIL = 0,

    // 32 -> 96 use ASCII values
    App_Key__ASCII_DELIMITER = 128,

    App_Key_SHIFT,
    App_Key_CONTROL,
    App_Key_ALT,
    App_Key_SUPER,
    App_Key_RETURN,
    App_Key_ESCAPE,
    App_Key_TAB,
    App_Key_LEFT,
    App_Key_DOWN,
    App_Key_UP,
    App_Key_RIGHT,
    App_Key_HOME,
    App_Key_END,
    App_Key_PAGE_UP,
    App_Key_PAGE_DOWN,
    App_Key_BACKSPACE,
    App_Key_DELETE,
    App_Key_INSERT,

    App_Key_F1, App_Key_F2, App_Key_F3, App_Key_F4, App_Key_F5,
    App_Key_F6, App_Key_F7, App_Key_F8, App_Key_F9, App_Key_F10,
    App_Key_F11, App_Key_F12, App_Key_F13, App_Key_F14, App_Key_F15,
    App_Key_F16, App_Key_F17, App_Key_F18, App_Key_F19, App_Key_F20,
    App_Key_F21, App_Key_F22, App_Key_F23, App_Key_F24,

    App_Key_MAX_VALUE,
} App_Key;

// NOTE(felix): synced with ui_Mouse_Button
typedef enum {
    App_Mouse_Button_LEFT,
    App_Mouse_Button_MIDDLE,
    App_Mouse_Button_RIGHT,
    App_Mouse_Button_MAX_VALUE,
} App_Mouse_Button;

typedef u8 App_Modifiers;
enum {
    App_Modifier_CONTROL = 1 << 0,
    App_Modifier_SHIFT   = 1 << 1,
    App_Modifier_ALT     = 1 << 2,
    App_Modifier_SUPER   = 1 << 3,
};

typedef struct {
    App_Key key;
    App_Modifiers modifiers;
    u16 text_count;
    u32 text_offset;
} App_Input_Event;

enum { APP_INPUT_EVENT_CAPACITY = 256, APP_INPUT_TEXT_CAPACITY = 1 << 16, APP_COMPOSITION_TEXT_CAPACITY = 1024 };

typedef u8 App_Preferences;
enum {
    App_Preference_DARK                 = 1 << 0,
    App_Preference_HIGH_CONTRAST        = 1 << 1,
    App_Preference_REDUCED_MOTION       = 1 << 2,
    App_Preference_REDUCED_TRANSPARENCY = 1 << 3,
};

typedef struct {
    u64 id;
    calc_V2 window_size;
    f32 dpi_scale;
    f32 seconds_since_last_frame;
    calc_V2 mouse_position;
    f32 scroll;
    bool mouse_clicked[App_Mouse_Button_MAX_VALUE];
    bool mouse_down[App_Mouse_Button_MAX_VALUE];
    bool key_down[App_Key_MAX_VALUE];
    bool key_pressed[App_Key_MAX_VALUE];
    App_Input_Event input_events[APP_INPUT_EVENT_CAPACITY];
    u32 input_event_count;
    u32 input_text_count;
    char input_text[APP_INPUT_TEXT_CAPACITY];
    f32 safe_area_inset_left;
    f32 safe_area_inset_top;
    f32 safe_area_inset_right;
    f32 safe_area_inset_bottom;
    App_Preferences preferences;
    bool window_is_focused;
    bool window_is_maximised;
    f32 caret_blink_seconds;
    f32 double_click_seconds;
    char composition_text[APP_COMPOSITION_TEXT_CAPACITY];
    u16 composition_text_count;
    u16 composition_caret;
} App_Frame_Info;

typedef u8 App_Text_Input_Flags;
enum {
    App_Text_Input_Flag_MULTI_LINE = 1 << 0,
    App_Text_Input_Flag_SEARCH     = 1 << 1,
};

// TODO(felix): Text input on macOS and iOS.
// TODO(felix): Consider TSF (ITextStoreACP) on Windows instead of IMM32, once App_Text_Input has the text around the selection for macOS and iOS.
typedef struct {
    u32 field_id;
    App_Text_Input_Flags flags;
    calc_V4 caret_rectangle;
} App_Text_Input;

static void          app_frame_info_reset_end_of_frame(App_Frame_Info *);
static void          app_input_event_push(App_Frame_Info *frame, App_Key key, const char *text, u32 text_count);
static App_Modifiers app_modifiers_down(const App_Frame_Info *frame);

#define BYTE_FROM_BITS(_0, _1, _2, _3, _4, _5, _6, _7) \
    ( ((_0) << 7) | ((_1) << 6) | ((_2) << 5) | ((_3) << 4) | \
      ((_4) << 3) | ((_5) << 2) | ((_6) << 1) | ((_7) << 0) )

typedef u32 GPU_Mesh_Id;
typedef u32 GPU_Shader_Id;
typedef u32 GPU_Texture_Id;

typedef struct {
    const void *data;
    u64 size;
} GPU_Bytes;

// TODO(felix): Check the full std140 layout once the metaprogram can use the parser to do that.
#define gpu_arguments(value) ((GPU_Bytes){ \
    .data = &(value), \
    .size = sizeof(value) + 0 * sizeof(char[sizeof(value) % 16 == 0 ? 1 : -1]), /*NOTE(felix): This acts as a static assert.*/\
})

typedef u8 GPU_Blend_Mode;
enum {
    GPU_Blend_Mode_ALPHA = 0,
    GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
    GPU_Blend_Mode_ADDITIVE,
    GPU_Blend_Mode_NONE,

    GPU_Blend_Mode_COUNT,
};

typedef u8 GPU_Cull_Mode;
enum {
    GPU_Cull_Mode_NONE = 0,
    GPU_Cull_Mode_BACK,
    GPU_Cull_Mode_FRONT,

    GPU_Cull_Mode_COUNT,
};

typedef u8 GPU_Depth_Test;
enum {
    GPU_Depth_Test_NONE = 0,
    GPU_Depth_Test_LESS,
    GPU_Depth_Test_LESS_OR_EQUAL,

    GPU_Depth_Test_COUNT,
};

typedef u8 GPU_Index_Format;
enum {
    GPU_Index_Format_NONE = 0,
    GPU_Index_Format_U16,
    GPU_Index_Format_U32,

    GPU_Index_Format_COUNT,
};

typedef u8 GPU_Texture_Filter;
enum {
    GPU_Texture_Filter_LINEAR = 0,
    GPU_Texture_Filter_NEAREST,

    GPU_Texture_Filter_COUNT,
};

typedef u8 GPU_Texture_Flags;
enum {
    GPU_Texture_Flag_RENDER_TARGET = 1 << 0,
    GPU_Texture_Flag_DEPTH_BUFFER  = 1 << 1,
    GPU_Texture_Flag_MIPMAPS       = 1 << 2,
};

typedef u8 GPU_Texture_Format;
enum {
    GPU_Texture_Format_RGBA8 = 0,
    GPU_Texture_Format_R8,
    GPU_Texture_Format_RGBA16F,
    GPU_Texture_Format_RG16UI,

    GPU_Texture_Format_COUNT,
};

typedef u8 GPU_Texture_Wrap;
enum {
    GPU_Texture_Wrap_CLAMP_TO_EDGE = 0,
    GPU_Texture_Wrap_REPEAT,
    GPU_Texture_Wrap_MIRRORED_REPEAT,

    GPU_Texture_Wrap_COUNT,
};

typedef u8 GPU_Topology;
enum {
    GPU_Topology_TRIANGLES = 0,
    GPU_Topology_TRIANGLE_STRIP,
    GPU_Topology_LINES,
    GPU_Topology_POINTS,

    GPU_Topology_COUNT,
};

// TODO(felix): Vertex pulling (texelFetch from an RGBA32F/RGBA32UI data texture with gl_VertexID) would remove GPU_Vertex_Format and the per-mesh vertex array state.
typedef u8 GPU_Vertex_Format;
enum {
    GPU_Vertex_Format_NONE = 0,
    GPU_Vertex_Format_F32X1,
    GPU_Vertex_Format_F32X2,
    GPU_Vertex_Format_F32X3,
    GPU_Vertex_Format_F32X4,
    GPU_Vertex_Format_U8X4_NORMALISED,
    GPU_Vertex_Format_U32X1,

    GPU_Vertex_Format_COUNT,
};

typedef struct {
    String vertex_source;
    String fragment_source;
    // TODO(felix): Find which texture slots the shader samples as unsigned integers by parsing its source once we have the shader parser. Then this shouldn't be exposed to callers.
    u8 unsigned_integer_texture_slots;
} GPU_Shader;

#define GPU_MAX_VERTEX_ATTRIBUTES 8
typedef struct {
    GPU_Bytes vertices;
    GPU_Vertex_Format vertex_attributes[GPU_MAX_VERTEX_ATTRIBUTES];
    GPU_Bytes indices;
    GPU_Index_Format index_format;
} GPU_Mesh;

// NOTE(felix): The GPU layer creates the texture, with the pixels if given, only when the key isn't cached or the size, format or flags differ from the cached ones. Otherwise it ignores the pixels, so change the key to change the pixels. Omit size to just get what the key references.
typedef struct {
    u64 key; // never 0
    u32 width;
    u32 height;
    u32 pixels_per_row;
    GPU_Texture_Format format;
    GPU_Texture_Flags flags;
    GPU_Texture_Filter filter;
    GPU_Texture_Wrap wrap;
    GPU_Bytes pixels;
} GPU_Texture;

#define GPU_MAX_TEXTURES_PER_DRAW 4
#define GPU_MAX_INSTANCE_ATTRIBUTES 8
_Static_assert(GPU_MAX_VERTEX_ATTRIBUTES + GPU_MAX_INSTANCE_ATTRIBUTES <= 16, "GLES 3.0 and WebGL2 guarantee 16 vertex attributes");
typedef struct {
    GPU_Texture_Id target;
    calc_V4 clip;
    // TODO(felix): The transform maps vertices into pixels, with zero meaning identity. The backend applies its own pixel-to-clip projection. Reconsider this for 3D, where we may want to write clip-space projections directly.
    calc_M4 transform;

    GPU_Shader_Id shader;
    GPU_Mesh_Id mesh;
    calc_V4 rectangle;
    GPU_Texture_Id textures[GPU_MAX_TEXTURES_PER_DRAW];
    GPU_Bytes arguments;

    GPU_Bytes instances;
    GPU_Vertex_Format instance_attributes[GPU_MAX_INSTANCE_ATTRIBUTES];
    u32 instance_count;

    GPU_Topology topology;
    GPU_Blend_Mode blend_mode;
    GPU_Depth_Test depth_test;
    bool depth_write;
    GPU_Cull_Mode cull_mode;
} GPU_Draw;

typedef struct {
    u32 commands;
    u32 draw_calls;
    u32 program_changes;
    u32 shader_compiles;
    u32 cache_hits;
    u32 cache_misses;
    u32 promotions;
    u32 evictions;
    u32 failed_draws;
    u64 bytes_uploaded;
    u64 cached_bytes;
} GPU_Frame_Stats;

static const u32 gpu_vertex_format_size[GPU_Vertex_Format_COUNT] = {
    [GPU_Vertex_Format_F32X1] = 4,
    [GPU_Vertex_Format_F32X2] = 8,
    [GPU_Vertex_Format_F32X3] = 12,
    [GPU_Vertex_Format_F32X4] = 16,
    [GPU_Vertex_Format_U8X4_NORMALISED] = 4,
    [GPU_Vertex_Format_U32X1] = 4,
};

static const u32 gpu_index_format_size[GPU_Index_Format_COUNT] = {
    [GPU_Index_Format_U16] = 2,
    [GPU_Index_Format_U32] = 4,
};

static const u32 gpu_texture_bytes_per_pixel[GPU_Texture_Format_COUNT] = {
    [GPU_Texture_Format_RGBA8]   = 4,
    [GPU_Texture_Format_R8]      = 1,
    [GPU_Texture_Format_RGBA16F] = 8,
    [GPU_Texture_Format_RG16UI]  = 4,
};

typedef enum {
    Cursor_Shape_POINTER,
    Cursor_Shape_HIDDEN,
    Cursor_Shape_RESIZE_X,
    Cursor_Shape_RESIZE_Y,
    Cursor_Shape_RESIZE_DIAGONAL_DOWN,
    Cursor_Shape_RESIZE_DIAGONAL_UP,
    Cursor_Shape_TEXT,

    Cursor_Shape_COUNT,
} Cursor_Shape;

typedef u8 Window_Button;
enum {
    Window_Button_NONE,
    Window_Button_CLOSE,
    Window_Button_MAXIMISE,
    Window_Button_MINIMISE,
};

enum { WINDOW_TITLE_BAR_CLIENT_RECTANGLE_CAPACITY = 32 };
typedef struct {
    calc_V4 rectangle;
    calc_V4 button_close;
    calc_V4 button_maximise;
    calc_V4 button_minimise;
    calc_V4 client_rectangles[WINDOW_TITLE_BAR_CLIENT_RECTANGLE_CAPACITY];
    u8 client_rectangle_count;
} Window_Title_Bar;

typedef struct {
    App_Frame_Info frame;
    Arena *persistent_arena;
    Arena *frame_arena;
    u64 frame_arena_startup_reservation_in_bytes;
    GPU_Frame_Stats gpu_stats_of_last_frame;

    Cursor_Shape cursor_shape;
    App_Text_Input text_input;
    bool should_quit;
    const char *window_name;
    calc_V2 window_min_size_logical;
    bool window_title_bar_is_drawn_by_app;
    Window_Title_Bar window_title_bar;
    Window_Button window_button_clicked;
    u32 clear_color;
    String font_file; // TODO(felix): Support multiple fonts.
    String font_file_italic;
    GPU_Texture_Id gpu_draw_target; // what base_gpu_draw_rectangle and base_gpu_draw_or_measure_text draw into, 0 for the window
} Platform;

#if PLATFORM_NONE
    typedef Platform Platform_Implementation;
#else
    struct Platform_Implementation;
    typedef struct Platform_Implementation Platform_Implementation;

    static void app_start(Platform *);
    static void app_update_and_render(Platform *);
#endif

static void base_platform_reserve_frame_arena(Platform *platform);

static String platform_clipboard_text(Platform *platform, Arena *arena);
static void   platform_clipboard_text_set(Platform *platform, String text);
static void   platform_window_dark_set(Platform *platform, bool is_dark);


// TODO(felix): Reorder neighbouring draws by state when their blend mode does not depend on order.
static void           gpu_clear(Platform *platform, GPU_Texture_Id target, u32 color);
static void           gpu_copy(Platform *platform, GPU_Texture_Id source, GPU_Texture_Id destination, calc_V4 rectangle);
static void           gpu_draw(Platform *platform, const GPU_Draw *draw);
static GPU_Mesh_Id    gpu_mesh_id(Platform *platform, const GPU_Mesh *mesh);
// TODO(felix): Method for shader precompilation using metaprogram?
static GPU_Shader_Id  gpu_shader_id(Platform *platform, const GPU_Shader *shader, bool *ok);
static GPU_Texture_Id gpu_texture_id(Platform *platform, const GPU_Texture *texture);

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
} Rectangle_Draw;

static void base_gpu_draw_rectangle(Platform *platform, const Rectangle_Draw *rectangle);

#if PLATFORM_NONE
    static u32 gpu__panic_stub(Platform *platform, ...) { (void)platform; panic("PLATFORM=NONE"); return 0; }
    #define gpu_function_stub(...) gpu__panic_stub(__VA_ARGS__)
    #define gpu_clear      gpu_function_stub
    #define gpu_copy       gpu_function_stub
    #define gpu_draw       gpu_function_stub
    #define gpu_mesh_id    gpu_function_stub
    #define gpu_shader_id  gpu_function_stub
    #define gpu_texture_id gpu_function_stub

    static String platform_clipboard_text(Platform *platform, Arena *arena) { (void)platform; (void)arena; panic("PLATFORM=NONE"); return (String){0}; }
    static void platform_clipboard_text_set(Platform *platform, String text) { (void)platform; (void)text; panic("PLATFORM=NONE"); }
    static void platform_window_dark_set(Platform *platform, bool is_dark) { (void)platform; (void)is_dark; panic("PLATFORM=NONE"); }
#endif

#define UI_FUNCTION static
#define UI_DISPLAY_STRING_BUFFER_SIZE 32768
#define UI_TEXT_ELLIPSIS BASE_UTF8_CHAR_ELLIPSES
#define ui_va_list va_list
#define ui_va_start va_start
#define ui_va_end va_end
#include "base/ui.h"
_Static_assert(ui_Corner_Flag_TOP_LEFT == 1 << Corner_TOP_LEFT && ui_Corner_Flag_TOP_RIGHT == 1 << Corner_TOP_RIGHT && ui_Corner_Flag_BOTTOM_LEFT == 1 << Corner_BOTTOM_LEFT && ui_Corner_Flag_BOTTOM_RIGHT == 1 << Corner_BOTTOM_RIGHT, "square corner flags index the Corner enum");

typedef u8 Base_UI_Draw;
enum {
    Base_UI_Draw_NONE = 0,
    Base_UI_Draw_GRADIENT,
    Base_UI_Draw_SEPARATOR_ETCHED,
    Base_UI_Draw_SEGMENT,
    Base_UI_Draw_CHECKBOX,
    Base_UI_Draw_POPUP_BUTTON,
    Base_UI_Draw_STEPPER,
    Base_UI_Draw_SLIDER,
    Base_UI_Draw_RADIO_BUTTON,
    Base_UI_Draw_TAB_VIEW,
    Base_UI_Draw_LIST_ROWS_STRIPED,
    Base_UI_Draw_ICON,
    Base_UI_Draw_PROGRESS_BAR,
    Base_UI_Draw_SPINNER,
    Base_UI_Draw_SWITCH,
    Base_UI_Draw_CUSTOM,
};

typedef void (Base_UI_Custom_Draw_Function)(Platform *platform, ui_Box *box, calc_V4 rectangle, Rectangle_Clip clip);
static Base_UI_Custom_Draw_Function *base_ui_custom_draw_function;

typedef u8 Base_UI_Button_Role;
enum {
    Base_UI_Button_Role_NONE,
    Base_UI_Button_Role_DEFAULT, // linked to return
    Base_UI_Button_Role_CANCEL, // linked to escape
};

typedef u8 Base_UI_Push_Button_Look;
enum {
    Base_UI_Push_Button_Look_PLAIN,
    Base_UI_Push_Button_Look_DEFAULT,
    Base_UI_Push_Button_Look_INSET,

    Base_UI_Push_Button_Look_COUNT,
};

typedef struct {
    f32 font_size;
    f32 small_font_size;
    f32 menu_font_size;
    f32 focus_ring_width;
    f32 push_button_minimum_width;
    f32 bezel_gradient_padding;
    f32 bezel_none_popup_padding_left;
    f32 bezel_none_popup_padding_right;
    f32 bezel_textured_radius;
    f32 checkbox_size;
    f32 checkbox_radius;
    f32 checkbox_label_gap;
    f32 checkbox_padding_vertical;
    f32 checkbox_padding_right;
    f32 radio_button_size;
    f32 radio_button_inset;
    f32 radio_button_dot_size;
    f32 radio_button_label_gap;
    f32 radio_button_label_gap_below;
    f32 radio_button_padding_horizontal;
    f32 radio_button_padding_vertical;
    f32 radio_button_stack_gap;
    f32 column_header_padding_left;
    f32 column_header_gap;
    f32 column_header_sort_arrow_width;
    f32 column_header_sort_arrow_height;
    f32 column_header_sort_arrow_padding;
    f32 column_headers_height;
    f32 column_minimum_width;
    f32 column_resize_handle_width;
    f32 list_row_padding_horizontal;
    f32 source_list_header_font_size;
    f32 source_list_header_padding_left;
    f32 source_list_header_padding_top;
    f32 source_list_header_padding_bottom;
    f32 list_row_padding_vertical;
    f32 list_row_gap;
    f32 list_stripe_height;
    f32 disclosure_padding_left;
    f32 disclosure_padding_right;
    f32 disclosure_padding_vertical;
    f32 disclosure_gap;
    f32 disclosure_radius;
    f32 disclosure_triangle_breadth;
    f32 disclosure_triangle_length;
    f32 disclosure_triangle_room;
    f32 document_tab_padding;
    f32 document_tab_close_size;
    f32 document_tab_close_offset;
    f32 document_tab_cross_size;
    f32 document_tabs_height;
    f32 document_tabs_add_width;
    f32 document_tabs_plus_size;
    f32 popup_row_gap;
    f32 popup_row_padding_along;
    f32 popup_row_padding_across;
    f32 popup_button_padding_left;
    f32 popup_button_padding_right;
    f32 popup_button_gap;
    f32 popup_cap_width;
    f32 popup_cap_inset;
    f32 popup_arrow_width;
    f32 popup_arrow_height;
    f32 pull_down_arrow_width;
    f32 pull_down_arrow_height;
    f32 popup_arrow_gap;
    f32 popup_arrow_area_width;
    f32 popup_arrow_inset_when_left;
    f32 combo_box_button_padding_right;
    f32 combo_box_field_padding_left;
    f32 combo_box_field_gap;
    f32 text_field_padding_horizontal;
    f32 text_field_padding_vertical;
    f32 menu_padding_vertical;
    f32 menu_radius;
    f32 menu_shadow_offset;
    f32 menu_shadow_blur;
    f32 menu_scroll_arrow_length;
    f32 menu_scroll_arrow_breadth;
    f32 menu_bar_height;
    f32 menu_bar_title_inset;
    f32 menu_bar_title_padding;
    f32 menu_row_padding_left;
    f32 menu_row_padding_right;
    f32 menu_row_padding_vertical;
    f32 menu_check_column_width;
    f32 menu_check_mark_width;
    f32 menu_check_mark_height;
    f32 menu_shortcut_gap;
    f32 menu_separator_padding;
    f32 menu_submenu_overlap;
    f32 menu_submenu_arrow_size;
    f32 tab_toolbar_padding_horizontal;
    f32 tab_toolbar_padding_top;
    f32 tab_toolbar_padding_bottom;
    f32 tab_toolbar_gap;
    f32 tab_toolbar_radius;
    f32 tab_view_padding_top;
    f32 tab_view_radius;
    f32 tab_view_content_padding;
    f32 group_box_padding;
    f32 form_label_gap;
    f32 form_label_gap_above;
    f32 segment_padding_horizontal;
    f32 help_tag_offset_below_mouse;
    f32 slider_readout_offset_above;
    f32 slider_width;
    f32 slider_knob_size;
    f32 slider_track_height;
    f32 slider_track_border_width;
    f32 slider_tick_area_height;
    f32 slider_tick_gap;
    f32 slider_tick_length;
    f32 slider_pointed_knob_width;
    f32 slider_pointed_knob_height;
    f32 slider_pointed_knob_rise;
    f32 split_divider_handle_size;
    f32 scroll_bar_thickness;
    f32 scroll_thumb_inset_along;
    f32 scroll_thumb_inset_across;
    f32 scroll_thumb_minimum_length;
    f32 scroll_arrow_icon_length;
    f32 scroll_arrow_icon_breadth;
    f32 stepper_width;
    f32 stepper_height;
    f32 stepper_arrow_width;
    f32 stepper_arrow_height;
    f32 spinner_size;
    f32 switch_width;
    f32 switch_height;
    f32 switch_knob_inset;
    f32 progress_bar_height;
    f32 progress_bar_radius;
    f32 window_radius;
    f32 window_shadow_offset;
    f32 window_shadow_blur;
    f32 window_shadow_spread;
    f32 window_resize_grab_outside;
    f32 window_resize_grab_inside;
    f32 window_title_bar_padding_horizontal;
    f32 window_title_bar_padding_vertical;
    f32 window_close_button_size;
    f32 window_close_glyph_size;
    f32 title_bar_height;
    f32 title_bar_button_width;
    f32 title_bar_glyph_size;
    f32 toolbar_padding_horizontal;
    f32 toolbar_padding_top;
    f32 toolbar_padding_bottom;
    f32 toolbar_gap;
    f32 toolbar_pull_down_padding_left;
    f32 toolbar_pull_down_padding_right;
    f32 window_content_padding_horizontal;
    f32 window_content_padding_top;
    f32 window_content_padding_bottom;
    f32 window_content_gap;
} Base_UI_Metrics;

typedef u8 Base_UI_Popup_Cap;
enum {
    Base_UI_Popup_Cap_NONE,
    Base_UI_Popup_Cap_ACCENT_FLUSH,
    Base_UI_Popup_Cap_ACCENT_INSET,
};

typedef struct {
    u32 accent_color;
    u32 neutral_color;
    u32 neutral_border_top_color;
    u32 neutral_border_bottom_color;
    u32 accent_border_top_color;
    u32 accent_border_bottom_color;
} Base_UI_Material_Colors;

typedef struct {
    f32 corner_radius;

    f32 opacity;
    f32 refraction;
    f32 blur;
    f32 frost;
    f32 tint;
    f32 reflectivity;
    f32 translucent_edge;

    f32 gloss;
    f32 gloss_at_middle;
    f32 gloss_softness;
    f32 gloss_inset;
    f32 gloss_height;
    f32 accent_gloss_scale;
    f32 body_darkening;
    f32 edge_depth;
    f32 caustic;
    f32 caustic_start;
    f32 accent_caustic;
    f32 accent_caustic_start;
    f32 top_down_rim;
    f32 inner_shadow;
    f32 inner_shadow_from_sides;
    f32 inner_shadow_size;
    f32 bottom_light;
    f32 bottom_light_size;

    f32 border;
    f32 border_width;
    f32 shadow;
    f32 coloured_shadow;

    f32 press_turns_accent;
    f32 default_pulse;
    f32 checked_lightening;
    Base_UI_Popup_Cap popup_cap;
    bool popup_triangles;
    bool slider_fills_with_accent;

    f32 divider_inset;

    f32 hover_lightening;
    f32 selection_margin;
    bool border_is_horizontal_only;
    bool border_sides_are_constant;
    f32 border_side_blend;
} Base_UI_Material;

typedef u8 Base_UI_Material_Part;
enum {
    Base_UI_Material_Part_NONE,
    Base_UI_Material_Part_NEUTRAL,
    Base_UI_Material_Part_ACCENT,
    Base_UI_Material_Part_ACCENT_PULSING,
    Base_UI_Material_Part_BOX_COLOR,
    Base_UI_Material_Part_SCROLL_THUMB,
    Base_UI_Material_Part_INSET,
    Base_UI_Material_Part_INSET_TEXTURED,
    Base_UI_Material_Part_SELECTION,
    Base_UI_Material_Part_PANEL,
    Base_UI_Material_Part_MENU,
    Base_UI_Material_Part_SCROLL_TROUGH,
    Base_UI_Material_Part_SCROLL_ARROW,
};

typedef struct {
    calc_V4 rectangle;
    Rectangle_Clip clip;
    f32 corner_radii[Corner_COUNT];
    u32 base_color;
    u32 border_top_color;
    u32 border_bottom_color;
    f32 border_strength;
    f32 hover;
    f32 press;
    f32 bottom_point_height;
    bool is_lit_from_left;
    bool is_accent;
    const Base_UI_Material *material;
} Base_UI_Material_Draw;

typedef struct {
    Base_UI_Material control;
    Base_UI_Material scroll_bar;
    Base_UI_Material inset;
    Base_UI_Material textured_inset;
    Base_UI_Material selection;
    Base_UI_Material panel;
    Base_UI_Material menu;
    Base_UI_Material scroll_trough;
    Base_UI_Material scroll_arrow;
} Base_UI_Theme_Materials;

typedef struct {
    Base_UI_Material_Colors control;
    Base_UI_Material_Colors scroll_bar;
    Base_UI_Material_Colors inset;
    Base_UI_Material_Colors textured_inset;
    Base_UI_Material_Colors selection;
    Base_UI_Material_Colors panel;
    Base_UI_Material_Colors menu;
    Base_UI_Material_Colors scroll_trough;
    Base_UI_Material_Colors scroll_arrow;
} Base_UI_Theme_Material_Colors;

typedef struct {
    u32 accent_text_color;
    u32 bezel_gradient_border_color;
    u32 bezel_gradient_color;
    u32 bezel_gradient_pressed_color;
    u32 bezel_textured_border_color;
    u32 bezel_textured_color;
    u32 bezel_textured_disabled_color;
    u32 bezel_textured_pressed_color;
    u32 check_mark_color;
    u32 column_header_bottom_color;
    u32 column_header_separator_color;
    u32 column_header_separator_sorted_color;
    u32 column_header_top_color;
    u32 column_header_top_pressed_color;
    u32 column_headers_bottom_color;
    u32 column_headers_line_color;
    u32 column_headers_top_color;
    u32 combo_box_divider_color;
    u32 combo_box_field_color;
    u32 control_border_color;
    u32 control_color;
    u32 control_disabled_border_color;
    u32 control_disabled_color;
    u32 control_pressed_color;
    u32 disabled_text_color;
    u32 disclosure_triangle_color;
    u32 disclosure_triangle_pressed_color;
    u32 document_tab_close_hovered_color;
    u32 document_tab_close_text_color;
    u32 document_tab_selected_bottom_color;
    u32 document_tab_selected_text_color;
    u32 document_tab_selected_top_color;
    u32 document_tab_separator_color;
    u32 document_tab_text_color;
    u32 document_tabs_add_text_color;
    u32 document_tabs_add_text_pressed_color;
    u32 document_tabs_bottom_color;
    u32 document_tabs_top_color;
    u32 emboss_highlight_color;
    u32 emboss_shadow_color;
    u32 focus_ring_color;
    u32 indicator_border_bottom_color;
    u32 indicator_border_color;
    u32 indicator_border_top_color;
    u32 indicator_checked_border_bottom_color;
    u32 indicator_checked_border_color;
    u32 indicator_checked_border_top_color;
    u32 indicator_checked_bottom_color;
    u32 indicator_checked_color;
    u32 indicator_checked_pressed_bottom_color;
    u32 indicator_checked_pressed_top_color;
    u32 indicator_checked_top_color;
    u32 indicator_unchecked_bottom_color;
    u32 list_background_color;
    u32 list_border_color;
    u32 list_insertion_circle_color;
    u32 list_insertion_color;
    u32 list_selection_bottom_color;
    u32 list_selection_top_color;
    u32 list_stripe_color;
    u32 material_highlight_top_color;
    u32 menu_bar_bottom_color;
    u32 menu_bar_color;
    u32 menu_bar_line_color;
    u32 menu_border_color;
    u32 menu_color;
    u32 menu_highlight_color;
    u32 menu_separator_color;
    u32 menu_shadow_color;
    u32 progress_stripe_dark_color;
    u32 progress_stripe_light_color;
    u32 progress_track_border_color;
    u32 progress_track_bottom_color;
    u32 progress_track_top_color;
    u32 radio_button_dot_color;
    u32 scroll_bar_arrow_border_color;
    u32 scroll_bar_arrow_color;
    u32 scroll_bar_arrow_icon_color;
    u32 scroll_bar_arrow_pressed_color;
    u32 scroll_bar_thumb_border_color;
    u32 scroll_bar_thumb_color;
    u32 scroll_bar_track_border_color;
    u32 scroll_bar_track_bottom_color;
    u32 scroll_bar_track_top_color;
    u32 search_field_color;
    u32 secondary_text_color;
    u32 segment_divider_color;
    u32 segment_selected_border_color;
    u32 segment_selected_text_color;
    u32 segment_selected_textured_text_color;
    u32 selection_disabled_border_color;
    u32 selection_disabled_color;
    u32 selection_text_color;
    u32 separator_dark_color;
    u32 separator_light_color;
    u32 slider_tick_color;
    u32 slider_tick_disabled_color;
    u32 slider_track_border_color;
    u32 slider_track_border_disabled_color;
    u32 slider_track_bottom_color;
    u32 slider_track_disabled_bottom_color;
    u32 slider_track_disabled_top_color;
    u32 slider_track_shadow_color;
    u32 slider_track_top_color;
    u32 split_divider_color;
    u32 tab_toolbar_border_color;
    u32 tab_toolbar_color;
    u32 tab_toolbar_pressed_color;
    u32 tab_view_border_color;
    u32 tab_view_color;
    u32 text_color;
    u32 text_selection_color;
    u32 textured_bottom_color;
    u32 textured_border_color;
    u32 textured_highlight_below_color;
    u32 textured_highlight_top_color;
    u32 textured_top_color;
    u32 title_bar_close_button_hovered_color;
    u32 window_border_color;
    u32 window_color;
    u32 window_shadow_color;
    u32 window_title_bar_line_color;
    u32 window_title_color;
    u32 window_title_inactive_color;
    u32 list_selection_flat_colors[2];
    u32 list_selection_separator_colors[2];
    u32 push_button_border_color;
    u32 push_button_pressed_text_color;
    u32 unified_toolbar_top_color;
    u32 unified_toolbar_bottom_color;
    u32 unified_toolbar_line_color;
    u32 toolbar_line_color;
    u32 source_list_top_color;
    u32 source_list_bottom_color;
    u32 help_tag_background_color;
    u32 help_tag_text_color;
    u32 help_tag_border_color;
    u32 help_tag_shadow_color;
    Base_UI_Theme_Material_Colors materials;
} Base_UI_Theme_Colors;

typedef struct {
    f32 default_button_pulse_seconds;
    f32 progress_stripe_period_seconds;
    f32 spinner_period_seconds;
    animate_Curve disclosure_triangle_curve;
    animate_Curve switch_knob_curve;
    animate_Curve reorder_curve;
    ui_Style help_tag_style;
    ui_Style push_button_style;
    Base_UI_Theme_Colors colors;
    Base_UI_Theme_Materials materials;
    Base_UI_Metrics metrics;
    bool is_dark;
} Base_UI_Theme;

typedef u8 Base_UI_Tint;
enum {
    Base_UI_Tint_ACCENT,
    Base_UI_Tint_SIGNAL,

    Base_UI_Tint_COUNT,
};

typedef u8 Base_UI_Ink;
enum {
    Base_UI_Ink_FOREGROUND,
    Base_UI_Ink_WHITE,
    Base_UI_Ink_BLACK,
    Base_UI_Ink_CONTENT,
    Base_UI_Ink_CONTROL,
    Base_UI_Ink_ACCENT,
    Base_UI_Ink_BACKGROUND,

    Base_UI_Ink_COUNT,
};

typedef u8 Base_UI_Surface;
enum {
    Base_UI_Surface_BACKGROUND,
    Base_UI_Surface_CONTENT,
    Base_UI_Surface_CONTROL,
    Base_UI_Surface_ACCENT,
    Base_UI_Surface_BLACK,

    Base_UI_Surface_COUNT,
};

typedef struct {
    f32 position;
    f32 chroma;
    f32 transparency;
    Base_UI_Tint tint;
    Base_UI_Surface surface;
    Base_UI_Ink ink;
    bool is_chrome;
} Base_UI_Tone;

typedef struct {
    u32 background_color;
    u32 foreground_color;
    u32 accent_color;
    u32 content_color;
    u32 control_color;
    u32 textured_highlight_below_color;
    u32 textured_highlight_top_color;
    u32 material_highlight_top_color;
    f32 chrome_lightness_offset;
    f32 contrast;
} Base_UI_Theme_Preset_Colors;

enum { BASE_UI_COLOR_COUNT = sizeof(Base_UI_Theme_Colors) / sizeof(u32) };
#define BASE_UI_COLOR_INDEX(field) (OFFSET_OF(Base_UI_Theme_Colors, field) / sizeof(u32))

typedef struct {
    Base_UI_Tone tones[BASE_UI_COLOR_COUNT];
    Base_UI_Theme_Materials materials;
    Base_UI_Metrics metrics;
} Base_UI_Theme_Preset_Style;

typedef struct {
    Base_UI_Theme_Preset_Colors colors[2];
    Base_UI_Theme_Preset_Style style;
} Base_UI_Theme_Preset;

typedef u8 Base_UI_Appearance;
enum {
    Base_UI_Appearance_SYSTEM,
    Base_UI_Appearance_LIGHT,
    Base_UI_Appearance_DARK,
};


typedef struct {
    ui_Box *button;
    u32 item;
    u32 chosen_item;
    u32 item_count;
    int axis;
    i32 next_row;
    ui_Box *previous_row;
    ui_Box *parent_after_rows;
    ui_Box *button_content_parent;
    bool is_button_content;
} Base_UI_Popup;

typedef u8 Base_UI_Menu_Item_Flags;
enum {
    Base_UI_Menu_Item_Flag_DISABLED = 1 << 0,
    Base_UI_Menu_Item_Flag_CHECKED  = 1 << 1,
};

typedef struct {
    App_Key key;
    App_Modifiers modifiers;
} Base_UI_Shortcut;

typedef u8 Base_Text_Shortcut_Action;
enum {
    Base_Text_Shortcut_Action_COMMAND = 0,
    Base_Text_Shortcut_Action_PASTE,
    Base_Text_Shortcut_Action_UNDO,
    Base_Text_Shortcut_Action_REDO,
};

typedef struct {
    App_Key key;
    App_Modifiers modifiers;
    text_input_Command command;
    Base_Text_Shortcut_Action action;
    i8 line_step;
    bool steps_page;
    bool is_multi_line_only;
} Base_Text_Shortcut;

typedef u8 Base_UI_Text_Edit_Kind;
enum {
    Base_UI_Text_Edit_Kind_OTHER = 0,
    Base_UI_Text_Edit_Kind_TYPING,
    Base_UI_Text_Edit_Kind_DELETE_BACKWARD,
    Base_UI_Text_Edit_Kind_DELETE_FORWARD,
};

typedef struct {
    u32 start;
    u32 removed_count;
    u32 inserted_count;
    u64 bytes_offset;
    text_input_State before;
    text_input_State after;
    Base_UI_Text_Edit_Kind kind;
} Base_UI_Text_Edit;

// TODO(felix): Reuse history memory.
typedef struct {
    Base_UI_Text_Edit *edits;
    u64 edit_count;
    u64 edit_capacity;
    u64 applied_count;
    char *bytes;
    u64 byte_count;
    u64 byte_capacity;
    u32 text_count_after_last_edit;
    f64 seconds_of_last_edit;
    bool extends_last_edit;
} Base_UI_Text_History;

typedef u8 Base_UI_Text_Field_Flags;
enum {
    Base_UI_Text_Field_Flag_MULTI_LINE = 1 << 0,
    Base_UI_Text_Field_Flag_SEARCH     = 1 << 1,
    Base_UI_Text_Field_Flag_BORDERLESS = 1 << 2,
};

typedef struct {
    f32 first_line_head_indent;
    f32 head_indent;
    f32 tail_indent;
    ui_Align alignment; // TODO(felix): justification
    f32 default_tab_interval;
    const f32 *tab_stops;
    u32 tab_stop_count;
} Base_UI_Paragraph_Style;

typedef struct {
    char *buffer;
    u32 capacity;
    u32 count;
    Base_UI_Text_Field_Flags flags;
    text_input_Flags text_input_flags;
    const char *placeholder;
    ui_Style text_style;
    Base_UI_Paragraph_Style paragraph;
    text_input_State state;
    Base_UI_Text_History history;
    f32 scroll[ui_Axis_COUNT];
    u8 press_count;
    f64 last_press_seconds;
    f64 caret_shown_since_seconds;
    bool context_menu_is_open;
} Base_UI_Text_Field;

typedef struct {
    ui_Box *box;
    bool changed;
    bool submitted;
    bool is_focused;
} Base_UI_Text_Field_Result;

enum { BASE_UI_TOKEN_ENTRY_CAPACITY = 128 };

typedef struct {
    char *tokens;
    u32 tokens_capacity;
    u32 tokens_count;
    const char *placeholder;
    ui_Style text_style;
    bool has_selected_token;
    u32 selected_token;
    char entry_buffer[BASE_UI_TOKEN_ENTRY_CAPACITY];
    Base_UI_Text_Field entry;
} Base_UI_Token_Field;

typedef struct {
    Base_UI_Popup popup;
    u32 next_item;
    u32 level;
    u64 chain_id;
    bool is_open;
} Base_UI_Menu;

typedef struct {
    ui_Box *box;
    Base_UI_Menu menu;
} Base_UI_Menu_Submenu_Row;

typedef struct {
    ui_Box *box;
    bool is_chosen;
} Base_UI_Menu_Row;

typedef struct {
    ui_Box *frame;
    ui_Box *content;
} Base_UI_Scroll_View;

typedef u8 Base_UI_Window_Flags;
enum {
    Base_UI_Window_Flag_MODAL = 1 << 0,
};

typedef struct {
    f32 position[ui_Axis_COUNT];
    f32 size[ui_Axis_COUNT];
    f32 minimum_size[ui_Axis_COUNT];
    f32 grab_offset[ui_Axis_COUNT];
    f32 position_at_press[ui_Axis_COUNT];
    f32 size_at_press[ui_Axis_COUNT];
    i32 resize_sides[ui_Axis_COUNT];
    bool is_open;
} Base_UI_Window;

#define BASE_UI_INDEX_NONE (-1)
#define BASE_UI_PROGRESS_INDETERMINATE -1.f

// TODO(felix): Use the Command key for these on the Mac.
typedef u8 Base_UI_List_Flags;
enum {
    Base_UI_List_Flag_FOCUS_RING       = 1 << 0,
    Base_UI_List_Flag_ROWS_REORDERABLE = 1 << 1,
    Base_UI_List_Flag_ROWS_STRIPED     = 1 << 2,
    Base_UI_List_Flag_SELECTION_FLAT   = 1 << 3,
    Base_UI_List_Flag_SELECTION_MULTIPLE = 1 << 4,

    BASE_UI_LIST_FLAGS_SOURCE = 0,
    BASE_UI_LIST_FLAGS_TABLE  = Base_UI_List_Flag_FOCUS_RING | Base_UI_List_Flag_ROWS_STRIPED | Base_UI_List_Flag_SELECTION_FLAT,
};

typedef u8 Base_UI_List_Row_Flags;
enum {
    Base_UI_List_Row_Flag_SELECTED   = 1 << 0,
    Base_UI_List_Row_Flag_EXPANDABLE = 1 << 1,
    Base_UI_List_Row_Flag_EXPANDED   = 1 << 2,
};

typedef struct {
    ui_Box *box;
    bool toggles_expansion;
} Base_UI_List_Row;

typedef struct {
    u32 cleared_first_row;
    u32 cleared_row_count;
    u32 first_row;
    u32 last_row;
    bool is_set;
    bool toggles;
} Base_UI_List_Selection_Change;

enum { BASE_UI_MAX_ROWS_IN_VIEW = 512, BASE_UI_MAX_LISTS = 16 };

typedef struct {
    unsigned rows_key_hash;
    u64 frame_id_of_last_use;
    u32 row_count;
    u32 cursor_row;
    u32 anchor_row;
    u32 first_row;
    u32 recorded_row_count;
    f32 recorded_row_heights[BASE_UI_MAX_ROWS_IN_VIEW];
    f32 average_row_height;
    f32 view_height;
    f32 content_height;
    f32 scroll_offset;
    ui_Capacity capacity_per_row;
    i32 keyboard_row_built;
    i32 keyboard_row_parent;
    Base_UI_List_Row_Flags keyboard_row_flags;
    i32 first_selected_row_built;
    bool has_type_selected_row;
    u32 type_selected_row;
} Base_UI_List_State;

typedef struct {
    ui_Box *view;
    u32 virtual_row_count;
    const Base_UI_List_State *list_state;
} Base_UI_Scroll_Source;

typedef struct {
    ui_Box *thumb;
    ui_Box *track;
    int axis;
    Base_UI_Scroll_Source source;
} Base_UI_Thumb_To_Place;

enum { BASE_UI_MAX_THUMBS_TO_PLACE = 16 };
static Base_UI_Thumb_To_Place base_ui__thumbs_to_place[BASE_UI_MAX_THUMBS_TO_PLACE];
static u32 base_ui__thumb_to_place_count;

typedef struct {
    ui_Box *frame;
    ui_Box *box;
    Base_UI_List_State *state;
    u32 *selected_row;
    Base_UI_List_Selection_Change selection_change;
    Base_UI_List_Selection_Change selection_change_from_keyboard;
    ui_Capacity capacity_used_before_row;
    i32 arrow_step;
    i32 row_moved_from;
    i32 row_moved_to;
    i32 row_to_reveal;
    i32 row_toggling_expansion;
    u32 first_row_to_build;
    u32 end_row_to_build;
    u32 row_count;
    Base_UI_List_Flags flags;
    bool is_focused;
    bool is_virtual;
    bool previous_row_is_selected;
} Base_UI_List;

typedef struct {
    ui_Box *box;
    i32 tab_moved_from;
    i32 tab_moved_to;
    i32 closed_tab;
    u32 tab_count;
    bool add_clicked;
    ui_Box *pressed_tab;
} Base_UI_Document_Tabs;

typedef u8 Base_UI_Sort;
enum {
    Base_UI_Sort_NONE,
    Base_UI_Sort_ASCENDING,
    Base_UI_Sort_DESCENDING,
};

// NOTE(felix): Consider removing these if unused in a production-sized app:
//              - Textured bezels: base_ui_bezel_textured, the textured_* colours, Base_UI_Material_Part_INSET_TEXTURED, textured_highlight_below_color and textured_highlight_top_color, segment_selected_textured_text_color.
//              - Gradient bezel: base_ui_bezel_gradient.
//              - Preference-pane tab toolbar: base_ui_tab_toolbar.
//              - Unified toolbar colours: unified_toolbar_*.
//              - Scroll bar arrows and trough: Base_UI_Material_Part_SCROLL_ARROW, Base_UI_Material_Part_SCROLL_TROUGH.
//              - Pulsing default button: Base_UI_Material_Part_ACCENT_PULSING.
//              - Pointed slider knob: slider_knob_pointed.
//              - In-app menu bar: base_ui_menu_bar.
//              - Document tabs: base_ui_document_tabs_begin, base_ui_document_tab.
//              - Token field: base_ui_token_field.
//              - Emboss: emboss_highlight_color, emboss_shadow_color.
//              - Theme presets the app does not use.
static Base_UI_Popup        base_ui_combo_box_begin(ui_State *ui, u32 item_count, int axis, const char *format, ...);
static Base_UI_List         base_ui_list_begin(ui_State *ui, Base_UI_List_Flags flags, u32 *selected_row, u32 virtual_row_count, i32 row_to_reveal, const char *format, ...);
static Base_UI_List_Row     base_ui_list_row(ui_State *ui, Base_UI_List *list, Base_UI_List_Row_Flags flags, i32 parent_row, const char *format, ...);

static Base_UI_Popup        base_ui_popup_begin(ui_State *ui, u32 *selected_item, u32 item_count, int axis, const char *format, ...);
static bool                 base_ui_popup_row(ui_State *ui, Base_UI_Popup *popup);
static i32                  base_ui_stepper(ui_State *ui, const char *format, ...);
static void                 base_text_history_record(Arena *arena, Base_UI_Text_History *history, text_input_Result result, const char *removed, text_input_State before, Base_UI_Text_Edit_Kind kind, f64 seconds);
static text_input_Result    base_text_history_redo(Base_UI_Text_History *history, text_input_State current);
static text_input_Result    base_text_history_undo(Base_UI_Text_History *history, text_input_State current);
static Base_UI_Text_Field_Result base_ui_text_field(ui_State *ui, Base_UI_Text_Field *field, const char *format, ...);
static Base_UI_Text_Field_Result base_ui_token_field(ui_State *ui, Base_UI_Token_Field *field, const char *format, ...);

static ui_Box              *base_ui_begin(ui_State *ui, App_Frame_Info *frame, f32 scale, const Base_UI_Theme_Preset *theme_preset, Base_UI_Appearance appearance);
static void                 base_ui_bezel_gradient(ui_Box *control);
static void                 base_ui_bezel_none(ui_Box *control);
static void                 base_ui_bezel_textured(ui_Box *control);
static ui_Box              *base_ui_button(ui_State *ui, Base_UI_Button_Role role, const char *format, ...);
static ui_Box              *base_ui_checkbox(ui_State *ui, bool *checked, const char *format, ...);
static ui_Box              *base_ui_column_header(ui_State *ui, f32 *width, Base_UI_Sort sort, const char *format, ...);
static ui_Box              *base_ui_column_headers(ui_State *ui);
static ui_Box              *base_ui_content_view(ui_State *ui);
static ui_Box              *base_ui_control_column(ui_State *ui);
static ui_Box              *base_ui_control_columns(ui_State *ui);
static ui_Box              *base_ui_disclosure(ui_State *ui, bool *is_open, const char *format, ...);
static ui_Box              *base_ui_form_label_above(ui_State *ui, const char *format, ...);
static f32                  base_ui_form_label_width(ui_State *ui, const char *const *labels, u32 label_count);
static ui_Box              *base_ui_form_row(ui_State *ui, f32 label_width, ui_Align alignment, const char *format, ...);
static ui_Box              *base_ui_group_box(ui_State *ui);
static void                 base_ui_help_tag(ui_State *ui, ui_Box *box, const char *format, ...);
static ui_Box              *base_ui_menu_bar(ui_State *ui);
static Base_UI_Menu         base_ui_menu_begin(ui_State *ui, const char *format, ...);
// TODO(felix): Choose a row by releasing the right button over it, as on macOS?
static Base_UI_Menu         base_ui_menu_context_begin(ui_State *ui, bool opens, const char *format, ...);
static bool                 base_ui_menu_item(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, ...);
static Base_UI_Menu         base_ui_menu_pull_down_begin(ui_State *ui, const char *format, ...);
static Base_UI_Menu_Row     base_ui_menu_row(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, ...);
static Base_UI_Menu         base_ui_menu_submenu_begin(ui_State *ui, Base_UI_Menu *parent, Base_UI_Menu_Item_Flags flags, const char *format, ...);
static Base_UI_Menu_Submenu_Row base_ui_menu_submenu_row(ui_State *ui, Base_UI_Menu *parent, Base_UI_Menu_Item_Flags flags, const char *format, ...);
static void                 base_ui_menu_separator(ui_State *ui, Base_UI_Menu *menu);
static Base_UI_Shortcut     base_ui_shortcut(App_Modifiers modifiers, App_Key key);
static ui_Box              *base_ui_document_tab(ui_State *ui, Base_UI_Document_Tabs *tabs, bool selected, const char *format, ...);
static Base_UI_Document_Tabs base_ui_document_tabs_begin(ui_State *ui, const char *format, ...);
static f32                  base_ui_drag_position(ui_State *ui, ui_Box *box, int axis, f32 position);
static ui_Box              *base_ui_progress_bar(ui_State *ui, f32 fraction, const char *format, ...);
static ui_Box              *base_ui_radio_button(ui_State *ui, u32 *selection, u32 value, bool label_below, const char *format, ...);
static ui_Box              *base_ui_radio_group(ui_State *ui);
static ui_Box              *base_ui_scroll_bar(ui_State *ui, f32 *offset, f32 view_size, f32 content_size, Base_UI_Scroll_Source source, int axis, const char *format, ...);
static Base_UI_Scroll_View  base_ui_scroll_view(ui_State *ui, ui_Flags scroll_axes, const char *format, ...);
static ui_Box              *base_ui_segment(ui_State *ui, bool selected, const char *format, ...);
static ui_Box              *base_ui_segment_inset(ui_State *ui, bool selected, const char *format, ...);
static ui_Box              *base_ui_segmented_control(ui_State *ui);
static ui_Box              *base_ui_separator(ui_State *ui);
static ui_Box              *base_ui_separator_line(ui_State *ui, u32 color);
static ui_Box              *base_ui_slider(ui_State *ui, f32 *value, f32 min, f32 max, u32 tick_count, const char *format, ...);
static ui_Box              *base_ui_source_list_header(ui_State *ui, const char *format, ...);
static ui_Box              *base_ui_spinner(ui_State *ui, const char *format, ...);
static ui_Box              *base_ui_split_divider(ui_State *ui, f32 *size, f32 min, f32 max, int axis, const char *format, ...);
static ui_Box              *base_ui_switch(ui_State *ui, bool *on, const char *format, ...);
static ui_Box              *base_ui_tab_toolbar(ui_State *ui, bool selected, const char *format, ...);
static ui_Box              *base_ui_tab_view(ui_State *ui);
static ui_Box              *base_ui_title_bar(ui_State *ui);
static ui_Box              *base_ui_toolbar(ui_State *ui);
static ui_Box              *base_ui_window(ui_State *ui, Base_UI_Window *window, Base_UI_Window_Flags flags, const char *title, const char *format, ...);
// TODO(felix): Progress indicators: a determinate progress bar, an indeterminate barber pole, and a busy state.
static void                 base_ui_create(ui_State *ui, Platform *platform);
static u64                  base_ui_gradient_user_data(int axis, u32 end_color);
static ui_Box              *base_ui_icon(ui_State *ui, Icon_Id icon, f32 turns, f32 width, f32 height, bool embossed);
static u64                  base_ui_icon_user_data(Icon_Id icon, f32 turns, bool embossed);
static ui_Text_Measurement  base_ui_measure_text(ui_State *ui, const char *string, ui_Style style, f32 wrap_width);
static void                 base_ui_render(ui_State *ui);


#endif // !defined(BASE_H)


#if defined(BASE_IMPLEMENTATION)


static inline bool assert_expression(bool value) {
    assert(value);
    return true;
}

#if BUILD_DEBUG && COMPILER_MSVC
    #pragma section(".raddbg", read, write)
    #define raddbg_exe_data __declspec(allocate(".raddbg"))
    raddbg_exe_data unsigned char raddbg_is_attached_byte_marker[1];
    #define raddbg_glue_(a, b) a##b
    #define raddbg_glue(a, b) raddbg_glue_(a, b)
    #define raddbg_gen_data_id() raddbg_glue(raddbg_data__, __COUNTER__)

    #define raddbg_type_view(type, ...) raddbg_exe_data char raddbg_gen_data_id()[] = ("type_view: {type: ```" #type "```, expr: ```" #__VA_ARGS__ "```}");
    #define raddbg_entry_point(...) raddbg_exe_data char raddbg_gen_data_id()[] = ("entry_point: \"" #__VA_ARGS__ "\"");
#else
    #define raddbg_type_view(...)
    #define raddbg_entry_point(...)
#endif

raddbg_entry_point(program)
raddbg_type_view(String, view:text($.data, size=count))

static void program(void);

#if LINK_CRT || (BASE_OS & BASE_OS_ANY_POSIX)
    static int main_argc__;
    static char **main_argv__;

    static int main_return_value__;

    int main(int argc, char **argv) {
        main_argc__ = argc;
        main_argv__ = argv;
        program();
        os_exit(main_return_value__);
    }
#elif BASE_OS == BASE_OS_WINDOWS || BASE_OS == BASE_OS_WASM
    void entrypoint(void) {
        program();
        os_exit(0);
    }
#endif

#if BASE_OS == BASE_OS_WINDOWS
    static bool os_windows_is_argument_separator(char c) {
        return c == ' ' || c == '\t';
    }
#endif

static const char **os_get_arguments(Arena *arena, u64 *out_count) {
    const char **arguments = 0;

    #if BASE_OS == BASE_OS_WINDOWS
    {
        UNICODE_STRING command_line_utf16 = RtlGetCurrentPeb()->ProcessParameters->CommandLine;
        u64 unit_count = command_line_utf16.Length / sizeof(u16);
        u64 count = utf8_from_utf16(0, 0, command_line_utf16.Buffer, unit_count).destination_units_written;

        char *command_line = arena_make(arena, count + 1, char);
        utf8_from_utf16(command_line, count, command_line_utf16.Buffer, unit_count);

        // NOTE(felix): Follows the splitting rules of the Microsoft C runtime since 2008.
        u64 read = 0;
        u64 written = 0;
        u64 argument_count = 0;
        bool program_name_is_quoted = count > 0 && command_line[0] == '"';
        read += program_name_is_quoted;
        while (read < count && (program_name_is_quoted ? command_line[read] != '"' : !os_windows_is_argument_separator(command_line[read]))) {
            command_line[written++] = command_line[read++];
        }

        read += program_name_is_quoted && read < count;
        while (read < count && os_windows_is_argument_separator(command_line[read])) read += 1;
        command_line[written++] = 0;
        argument_count += 1;

        while (read < count) {
            bool in_quotes = false;
            while (read < count && (in_quotes || !os_windows_is_argument_separator(command_line[read]))) {
                u64 backslash_count = 0;
                while (read < count && command_line[read] == '\\') {
                    backslash_count += 1;
                    read += 1;
                }

                bool quote_follows = read < count && command_line[read] == '"';
                u64 literal_backslash_count = quote_follows ? backslash_count / 2 : backslash_count;
                for (u64 i = 0; i < literal_backslash_count; i += 1) command_line[written++] = '\\';

                if (quote_follows) {
                    bool is_escaped_quote = backslash_count % 2 == 1;
                    bool is_doubled_quote = !is_escaped_quote && in_quotes && read + 1 < count && command_line[read + 1] == '"';
                    if (is_escaped_quote || is_doubled_quote) command_line[written++] = '"';
                    else in_quotes = !in_quotes;
                    read += 1 + is_doubled_quote;
                } else if (backslash_count == 0) command_line[written++] = command_line[read++];
            }

            while (read < count && os_windows_is_argument_separator(command_line[read])) read += 1;
            command_line[written++] = 0;
            argument_count += 1;
        }

        arguments = arena_make(arena, argument_count + 1, const char *);
        const char *argument = command_line;
        for (u64 i = 0; i < argument_count; i += 1) {
            arguments[i] = argument;
            argument += cstring_length(argument) + 1;
        }
        *out_count = argument_count;
    }
    #elif BASE_OS & BASE_OS_ANY_POSIX
    {
        (void)arena;
        *out_count = (u64)main_argc__;
        arguments = (const char **)main_argv__;
    }
    #elif BASE_OS == BASE_OS_WASM
    {
        (void)arena;
        *out_count = 0;
    }
    #endif

    return arguments;
}

#define STRINGIFY(...) #__VA_ARGS__

static inline bool ascii_is_alpha(char c) { return ('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z'); }

static inline bool ascii_is_decimal(char c) { return '0' <= c && c <= '9'; }

static inline bool ascii_is_hexadecimal(char c) { return ('0' <= c && c <= '9') || ('A' <= c && c <= 'F') || ('a' <= c && c <= 'f'); }

static inline bool ascii_is_whitespace(char c) { return c == ' ' || c == '\n' || c == '\r' || c == '\t'; }

#if BUILD_ASAN
    void __asan_poison_memory_region(void const volatile *address, size_t byte_count);
    void __asan_unpoison_memory_region(void const volatile *address, size_t byte_count);
    #define asan_poison_memory_region(address, byte_count)   __asan_poison_memory_region((address), (byte_count))
    #define asan_unpoison_memory_region(address, byte_count) __asan_unpoison_memory_region((address), (byte_count))
#else
    #define asan_poison_memory_region(address, byte_count)   ((void)(address), (void)(byte_count))
    #define asan_unpoison_memory_region(address, byte_count) ((void)(address), (void)(byte_count))
#endif

#define POISON_BYTE 0xcd

#define ARENA_IMPLEMENTATION
#define ARENA_ASSERT assert
#define ARENA_PANIC(message) panic(message)
#define ARENA_MEMCPY memcpy
#define ARENA_MEMSET memset
#define ARENA_ASAN_POISON(address, byte_count)   asan_poison_memory_region((address), (byte_count))
#define ARENA_ASAN_UNPOISON(address, byte_count) asan_unpoison_memory_region((address), (byte_count))
#define ARENA_ASAN BUILD_ASAN
#if BUILD_DEBUG
    #define ARENA_POISON_BYTE POISON_BYTE
#endif
#include "base/arena.h"

static void *base_allocate_from_arena_wrapper(void *context, void *pointer, size_t old_size, size_t new_size) {
    Arena *arena = context;
    void *result = 0;
    if (new_size != 0) {
        result = arena_make_(arena, new_size, 1, true);
        if (pointer != 0) memcpy(result, pointer, MIN(old_size, new_size));
    }
    return result;
}

#define DS_IMPLEMENTATION
#define DS_ALLOCATE(context, pointer, old_size, new_size) base_allocate_from_arena_wrapper((context), (pointer), (old_size), (new_size))
#include "base/data_structures.h"

static void *arena_array_reserve_(Arena *arena, void *data, size_t item_size, u64 count, u64 *capacity, u64 min) {
    void *result = data;
    if (*capacity < min) {
        assert(item_size > 0);
        assert(count <= *capacity);

        if (data != 0) {
            u64 arena_end = (u64)arena->memory + arena->offset;
            u64 data_end = (u64)data + *capacity * item_size;
            bool is_array_on_this_arena = (u64)arena->memory <= (u64)data && data_end <= arena_end;
            assert(is_array_on_this_arena);
        }

        u64 new_capacity = ds_array_grow_capacity(*capacity, min);
        result = ds_array_resize(arena, 0, item_size, 0, new_capacity);
        if (result == 0) panic("unable to reserve %llu items of %llu bytes", new_capacity, (u64)item_size);

        size_t used_size = size_t_from_u64(count) * item_size;
        if (data != 0) memcpy(result, data, used_size);
        *capacity = new_capacity;
    }
    return result;
}


#define CALC_ASSERT assert
#define CALC_COSF cosf
#define CALC_EXPF expf
#define CALC_FABSF fabsf
#define CALC_ROUNDF roundf
#define CALC_SINF sinf
#define CALC_SQRTF sqrtf
#define CALC_TANF tanf
#define CALC_IMPLEMENTATION
#include "base/calc.h"

#define COLOUR_IMPLEMENTATION
#include "base/colour.h"

#define TEXT_INPUT_IMPLEMENTATION
#include "base/text_input.h"

#define CPU_DRAW_IMPLEMENTATION
#define CPU_DRAW_ASSERT assert
#define CPU_DRAW_SINF sinf
#define CPU_DRAW_COSF cosf
#define CPU_DRAW_ROUNDF roundf
#define CPU_DRAW_SQRTF sqrtf
#include "base/cpu_draw.h"

static cpu_draw_Font cpu_draw_font_from_bdf(const void *bdf, u64 bdf_size) {
    cpu_draw_Font font = {0};

    bdf_Font bdf_font = {0};
    ensure(bdf_parse(&bdf_font, bdf, bdf_size));
    font.height = bdf_font.size;
    font.ascent = bdf_font.ascent;
    font.descent = bdf_font.descent;
    for (u8 c = ' '; c < 128; c += 1) {
        cpu_draw_Glyph *platform_glyph = &font.glyphs[c - 32];
        bdf_Glyph *bdf_glyph = &bdf_font.glyphs[c - 32];

        platform_glyph->width = bdf_glyph->width;
        platform_glyph->bound_width = bdf_glyph->bound.width;
        platform_glyph->bound_height = bdf_glyph->bound.height;
        platform_glyph->bound_left = bdf_glyph->bound.left;
        platform_glyph->bound_bottom = bdf_glyph->bound.bottom;

        _Static_assert((sizeof platform_glyph->bytes == sizeof bdf_glyph->bytes), "");
        memcpy(platform_glyph->bytes, bdf_glyph->bytes, sizeof bdf_glyph->bytes);
    }

    cpu_draw_Glyph *unknown_codepoint_glyph = &font.glyphs[127 - 32];
    *unknown_codepoint_glyph = font.glyphs['?' - 32];
    for (u64 byte = 0; byte < CPU_DRAW_GLYPH_MAX_WIDTH_OVER_8; byte += 1) {
        unknown_codepoint_glyph->bytes[byte] = 0xff;
    }
    for (u64 byte = 0; byte < CPU_DRAW_GLYPH_MAX_WIDTH_OVER_8; byte += 1) {
        unknown_codepoint_glyph->bytes[(u64)(unknown_codepoint_glyph->bound_height - 1) * CPU_DRAW_GLYPH_MAX_WIDTH_OVER_8 + byte] = 0xff;
    }
    for (u64 row = 0; row < (u64)unknown_codepoint_glyph->bound_height; row += 1) {
        unknown_codepoint_glyph->bytes[row * CPU_DRAW_GLYPH_MAX_WIDTH_OVER_8] |= 0x80;
    }
    for (u64 row = 0; row < (u64)unknown_codepoint_glyph->bound_height; row += 1) {
        u64 last_pixel = (u64)unknown_codepoint_glyph->bound_width - 1;
        u8 *bits = &unknown_codepoint_glyph->bytes[row * CPU_DRAW_GLYPH_MAX_WIDTH_OVER_8 + last_pixel / 8];
        *bits |= 1 << (7 - (last_pixel & 7));
    }

    return font;
}

static Text_Measurement cpu_draw_platform_measure_text(const cpu_draw_Font *font, String text, f32 font_size) {
    assert(font->height > 0);
    // TODO(felix)
    assert(font->height == (int)roundf(font_size));

    int width = 0;
    cpu_draw_text((cpu_draw_Surface){0}, font, 0, 0, 0, text.data, (int)text.count, &width);
    Text_Measurement result = {
        .size = { .x = (f32)width, .y = (f32)font->ascent },
        .ascent = (f32)font->ascent,
    };
    return result;
}

static u32 pixel_from_rgba(u32 rgba) {
    u32 pixel = 0;
    switch (BASE_OS) {
        case BASE_OS_WINDOWS: pixel = colour_argb_from_rgba(rgba); break;
        case BASE_OS_WASM: pixel = colour_abgr_from_rgba(rgba); break;
        default: unreachable;
    }
    return pixel;
}

#define BDF_ASSERT assert
#define BDF_IMPLEMENTATION
#include "base/bdf.h"

static f64 f64_from_string(String s) {
    f64 result = 0;
    if (s.count == 0) return result;

    bool is_negative = s.data[0] == '-';
    s.data += is_negative;
    s.count -= is_negative;

    u64 decimal_index = 0;
    while (decimal_index < s.count && s.data[decimal_index] != '.') decimal_index += 1;
    String int_string = string_range(s, 0, decimal_index);
    f64 int_part = (f64)int_from_string_base(int_string, 10);

    f64 decimal_part = 0;
    if (decimal_index != s.count) {
        String decimal_string = string_range(s, decimal_index + 1, s.count);
        u64 digit_count = decimal_string.count;
        for (i64 i = (i64)decimal_string.count; i >= 0; i -= 1) {
            bool trailing_zero = decimal_string.data[i] == 0;
            digit_count -= trailing_zero;
            if (!trailing_zero) break;
        }
        decimal_part = (f64)int_from_string_base(decimal_string, 10);
        for (u64 i = 0; i < digit_count; i += 1) decimal_part *= 0.1;
    }

    result = int_part + decimal_part;
    result *= (f64)is_negative * -2.0 + 1.0;
    return result;
}

static i64 int_from_string_base(String s, u64 base) {
    static const u8 decimal_from_hex_digit_table[128] = {
        ['0'] = 0x0, ['1'] = 0x1, ['2'] = 0x2, ['3'] = 0x3,
        ['4'] = 0x4, ['5'] = 0x5, ['6'] = 0x6, ['7'] = 0x7,
        ['8'] = 0x8, ['9'] = 0x9, ['A'] = 0xa, ['B'] = 0xb,
        ['C'] = 0xc, ['D'] = 0xd, ['E'] = 0xe, ['F'] = 0xf,
        ['a'] = 0xa, ['b'] = 0xb, ['c'] = 0xc, ['d'] = 0xd,
        ['e'] = 0xe, ['f'] = 0xf,
    };

    i64 sign = 1;
    if (s.data[0] == '-') {
        sign = -1;
        s.data += 1;
        s.count -= 1;
    }

    i64 result = 0, magnitude = (i64)s.count;
    for (u64 i = 0; i < s.count; i += 1, magnitude -= 1) {
        result *= (i64)base;
        u64 digit = decimal_from_hex_digit_table[(u8)s.data[i]];
        if (digit >= base) {
            log_error("digit '%c' is invalid in base %llu", s.data[i], base);
            return 0;
        }
        result += digit;
    }

    result *= sign;
    return result;
}

#define STR_IMPLEMENTATION
#define STR_ASSERT assert
#include "base/str.h"

#define UTF_IMPLEMENTATION
#include "base/utf.h"

#define SMALL_SNPRINTF_IMPLEMENTATION
#define SMALL_SNPRINTF_ASSERT assert
#define SMALL_SNPRINTF_UNKNOWN_FORMAT_HANDLER small_snprintf_unknown_format_handler
static int small_snprintf_unknown_format_handler(char *buffer, size_t buffer_size, const char *format, size_t *format_index, va_list *arguments) {
    int written = 0;

    char type = format[*format_index];
    switch (type) {
        case 'S': {
            String s = va_arg(*arguments, String);
            for (size_t i = 0; (size_t)written + i + 1 < buffer_size && i < s.count; i += 1) {
                buffer[written + (int)i] = s.data[i];
            }
            written += (int)s.count;
        } break;
        default: panic("invalid format specifier '%c'", type);
    }

    return written;
}
#include "base/small_snprintf.h"

#if BASE_OS == BASE_OS_WASM
    extern double js_performance_now(void);
    #define TIME_JS_PERFORMANCE_NOW js_performance_now
#endif
#define TIME_IMPLEMENTATION
#include "base/time.h"

#define PRNG_IMPLEMENTATION
#define PRNG_ASSERT assert
#include "base/prng.h"

#define ANIMATE_IMPLEMENTATION
#define ANIMATE_ASSERT assert
#define ANIMATE_EXPF expf
#define ANIMATE_COSF cosf
#define ANIMATE_SINF sinf
#define ANIMATE_SQRTF sqrtf
#include "base/animate.h"

static u64 cstring_copy(char *buffer, const char *cstring) {
    u64 length = cstring_length(cstring);
    memcpy(buffer, cstring, length);
    return length;
}

static const char *cstring_from_string(Arena *arena, String string) {
    char *cstring = arena_make(arena, size_t_from_u64(string.count + 1), char);
    for (u64 i = 0; i < string.count; i += 1) cstring[i] = (char)string.data[i];
    cstring[string.count] = '\0';
    return cstring;
}

static const char *cstring_print(Arena *arena, const char *format, ...) {
    String_Builder builder = {0};
    string_builder_reserve_unused(arena, &builder, cstring_length(format));

    va_list arguments;
    va_start(arguments, format);
    string_builder_print_(arena, &builder, format, arguments);
    va_end(arguments);

    string_builder_null_terminate(arena, &builder);
    return builder.data;
}

static String string_from_int_base(Arena *arena, i64 _num, u8 base) {
    assert(base <= 10);
    i64 num = _num;

    u64 count = num < 0 ? 1 : 0;
    do {
        num /= base;
        count += 1;
    } while (num > 0);

    char *string = arena_make(arena, size_t_from_u64(count), char);

    i64 first_digit_index = 0;
    if (num < 0) {
        string[0] = '-';
        first_digit_index = 1;
    }

    num = _num;
    for (i64 i = (i64)count - 1; i >= first_digit_index; i -= 1) {
        string[i] = (char)((num % base) + '0');
        num /= base;
    }

    String result = { .data = string, .count = count };
    return result;
}

static String string_print(Arena *arena, const char *fmt, ...) {
    va_list arguments;
    va_start(arguments, fmt);
    String result = string_print_(arena, fmt, arguments);
    va_end(arguments);
    return result;
}

static String string_print_(Arena *arena, const char *fmt, va_list arguments) {
    String_Builder builder = {0};
    string_builder_print_(arena, &builder, fmt, arguments);
    return string_builder_string(builder);
}

static void string_builder_print(Arena *arena, String_Builder *builder, const char *fmt_c, ...) {
    va_list arguments;
    va_start(arguments, fmt_c);
    string_builder_print_(arena, builder, fmt_c, arguments);
    va_end(arguments);
}

static void string_builder_reserve_unused(Arena *arena, String_Builder *builder, u64 unused_count) {
    builder->data = arena_array_reserve(arena, builder->data, builder->count, &builder->capacity, builder->count + unused_count);
}

static void string_builder_push(String_Builder *builder, String string) {
    assert(builder->count + string.count <= builder->capacity);
    memcpy(&builder->data[builder->count], string.data, string.count);
    builder->count += string.count;
}

static void string_builder_print_(Arena *arena, String_Builder *builder, const char *fmt_c, va_list arguments) {
    u64 size_guess = cstring_length(fmt_c) * 8;
    string_builder_reserve_unused(arena, builder, size_guess);

    char *buffer = &builder->data[builder->count];
    u64 buffer_size = builder->capacity - builder->count;
    if (BUILD_DEBUG) memset(buffer, POISON_BYTE, buffer_size);

    va_list arguments_1;
    va_copy(arguments_1, arguments);
    int bytes_printed = small_vsnprintf(buffer, size_t_from_u64(buffer_size), fmt_c, arguments_1);
    va_end(arguments_1);

    if ((u64)bytes_printed >= buffer_size) {
        u64 needed_unused = (u64)bytes_printed + sizeof((char)'\0');
        string_builder_reserve_unused(arena, builder, needed_unused);

        buffer = &builder->data[builder->count];
        buffer_size = builder->capacity - builder->count;

        assert(buffer_size >= needed_unused);
        if (BUILD_DEBUG) memset(buffer, POISON_BYTE, buffer_size);

        va_list arguments_2;
        va_copy(arguments_2, arguments);
        bytes_printed = small_vsnprintf(buffer, size_t_from_u64(buffer_size), fmt_c, arguments_2);
        va_end(arguments_2);

        assert((u64)bytes_printed < buffer_size);
    }

    builder->count += (u64)bytes_printed;
}

static String string_builder_string(String_Builder builder) {
    String result = { .data = builder.data, .count = builder.count };
    return result;
}

static inline void string_builder_null_terminate(Arena *arena, String_Builder *builder) {
    // Avoid push(0) because we don't want to increase the string length
    string_builder_reserve_unused(arena, builder, 1);
    builder->data[builder->count] = 0;
}

#if BASE_OS == BASE_OS_WASM
    static fs_File fs_file_open_and_get_size(const char *path, fs_File_Flags flags, unsigned long long *size) {
        (void)path;
        (void)flags;
        (void)size;
        panic("unimplemented for WASM");
        return (fs_File){0};
    }
    static unsigned long long fs_read_entire_file(fs_File file, char *buffer, unsigned long long size) {
        (void)file;
        (void)buffer;
        (void)size;
        panic("unimplemented for WASM");
        return 0;
    }
    static _Bool fs_close(fs_File file) {
        (void)file;
        panic("unimplemented for WASM");
        return 0;
    }
    static fs_File fs_open(const char *path, fs_File_Flags flags) {
        (void)path;
        (void)flags;
        panic("unimplemented for WASM");
        return (fs_File){0};
    }
    static _Bool fs_file_write(fs_File file, const void *bytes, unsigned long long size) {
        (void)file;
        (void)bytes;
        (void)size;
        panic("unimplemented for WASM");
        return 0;
    }
    static _Bool fs_exists(const char *path) {
        (void)path;
        panic("unimplemented for WASM");
        return 0;
    }
    static _Bool fs_make_folder(const char *relative_path) {
        (void)relative_path;
        panic("unimplemented for WASM");
        return 0;
    }
    static _Bool fs_remove_file(const char *relative_path) {
        (void)relative_path;
        panic("unimplemented for WASM");
        return 0;
    }
    static _Bool fs_absolute_path(const char *path, char *buffer, unsigned long long buffer_size) {
        (void)path;
        (void)buffer;
        (void)buffer_size;
        panic("unimplemented for WASM");
        return 0;
    }
#else
    #define FS_IMPLEMENTATION
    #define FS_ASSERT assert
    #include "base/filesystem.h"
#endif

extern const char embedded_files[];

static String base_embedded_files_get(String name) {
    String result = {0};

    u64 file_count;
    memcpy(&file_count, embedded_files, sizeof file_count);

    for (u64 i = 0; i < file_count && result.data == 0; i += 1) {
        Embedded_File_Entry entry;
        memcpy(&entry, embedded_files + sizeof file_count + i * sizeof entry, sizeof entry);

        String entry_name = string_from_cstring(embedded_files + entry.name_offset);
        if (string_equals(entry_name, name)) result = (String){ .data = embedded_files + entry.data_offset, .count = entry.data_size };
    }

    return result;
}

static String os_read_entire_file(Arena *arena, const char *path, bool *ok) {
    String result = {0};
    u64 size = 0;
    fs_File file = fs_file_open_and_get_size(path, fs_File_Flag_READ, &size);
    bool read_ok = file.handle != 0;

    if (read_ok && size > 0) {
        char *data = arena_make(arena, size_t_from_u64(size + 1), char);
        read_ok = fs_read_entire_file(file, data, size) == size;
        data[size] = 0;
        if (read_ok) result = (String){ .data = data, .count = size };
    }

    fs_close(file);
    *ok = read_ok;
    return result;
}

static bool os_write_entire_file(const char *path, const void *data, u64 count) {
    bool ok = false;

    #if BASE_OS == BASE_OS_WASM
    {
        void js_file_write(const char *name, const void *bytes, u32 count);
        assert(count <= UINT32_MAX);
        js_file_write(path, data, (u32)count);
        ok = true;
    }
    #else
    {
        fs_File file = fs_open(path, fs_File_Flag_WRITE);
        ok = fs_file_write(file, data, count);
        fs_close(file);
    }
    #endif

    assert(ok);
    if (!ok) log_error("unable to write %llu bytes to path '%s'", count, path);
    return ok;
}

static void log_internal_with_location(const char *file, u64 line, const char *func, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    log_internal_with_location_v(file, line, func, format, arguments);
    va_end(arguments);
    print("\n");
}

static void log_internal_with_location_v(const char *file, u64 line, const char *func, const char *format, va_list arguments) {
    print_(format, arguments);
    print("\n");

    #if BUILD_DEBUG
    {
        #if BASE_OS == BASE_OS_WINDOWS
        {
            print("%s(%llu,1): note: in %s()", file, line, func);
        }
        #else
        {
            print("%s:%llu: in %s()", file, line, func);
        }
        #endif
    }
    #else
    {
        (void)(file); (void)(line); (void)(func);
    }
    #endif
}

static u16 *os_utf16_from_utf8(Arena *arena, const char *utf8, u64 count) {
    size_t source_count = size_t_from_u64(count);
    size_t unit_count = utf16_from_utf8(0, 0, utf8, source_count).destination_units_written;
    u16 *utf16 = arena_make(arena, unit_count + 1, u16);
    utf16_from_utf8(utf16, unit_count, utf8, source_count);
    utf16[unit_count] = 0;
    return utf16;
}

static Os_Process_Result os_process_run(Arena *arena, const char **arguments, const char *directory, Os_Process_Flags flags) {
    u32 exit_code = 1;

    bool capture_output = !!(flags & Os_Process_Flag_CAPTURE_OUTPUT);
    u64 output_capacity = 0;
    char *output_data = 0;
    u64 output_count = 0;
    u64 output_read_size = 4096;

    if (flags & Os_Process_Flag_PRINT_COMMAND_BEFORE_RUNNING) {
        if (directory != 0) print("[./%s] ", directory);
        for (const char **a = arguments; *a != 0; a += 1) print("%s ", *a);
        print("\n");
    }

    f64 start_time = 0;
    if (flags & Os_Process_Flag_PRINT_EXECUTION_TIME) {
        start_time = time_relative_timestamp();
    }

    #if BASE_OS == BASE_OS_WINDOWS
    {
        Scratch scratch = scratch_begin(arena);
        const u16 *application_name = 0;

        u64 capacity = 0;
        for (const char **a = arguments; *a != 0; a += 1) {
            u64 escaped_length_at_most = 2 * cstring_length(*a);
            u64 enclosing_quote_count = 2;
            u64 separator_count = 1;
            capacity += escaped_length_at_most + enclosing_quote_count + separator_count;
        }

        char *command_line = arena_make(scratch.arena, capacity, char);
        u64 command_length = 0;

        for (const char **a = arguments; *a != 0; a += 1) {
            const char *argument = *a;
            if (a > arguments) command_line[command_length++] = ' ';

            bool needs_quotes = argument[0] == 0;
            for (const char *c = argument; *c != 0; c += 1) needs_quotes |= *c == ' ' || *c == '\t' || *c == '\n' || *c == '\v' || *c == '"';

            if (!needs_quotes) command_length += cstring_copy(command_line + command_length, argument);
            else {
                command_line[command_length++] = '"';
                const char *c = argument;
                bool at_end = false;
                while (!at_end) {
                    u64 backslash_count = 0;
                    while (*c == '\\') {
                        backslash_count += 1;
                        c += 1;
                    }

                    at_end = *c == 0;
                    bool quote_follows = *c == '"';
                    u64 written_backslashes = (at_end || quote_follows) ? 2 * backslash_count + quote_follows : backslash_count;
                    for (u64 i = 0; i < written_backslashes; i += 1) command_line[command_length++] = '\\';

                    if (!at_end) {
                        command_line[command_length++] = *c;
                        c += 1;
                    }
                }
                command_line[command_length++] = '"';
            }
        }

        u16 *command_line_utf16 = os_utf16_from_utf8(scratch.arena, command_line, command_length);
        u16 *directory_utf16 = directory == 0 ? 0 : os_utf16_from_utf8(scratch.arena, directory, cstring_length(directory));

        void *output_read_pipe = 0;
        void *output_write_pipe = 0;
        bool pipe_ok = true;
        if (capture_output) {
            enum { HANDLE_FLAG_INHERIT = 0x1 };
            struct _SECURITY_ATTRIBUTES pipe_attributes = { .nLength = sizeof pipe_attributes, .bInheritHandle = true };
            pipe_ok = CreatePipe(&output_read_pipe, &output_write_pipe, &pipe_attributes, 0);
            pipe_ok = pipe_ok && SetHandleInformation(output_read_pipe, HANDLE_FLAG_INHERIT, 0);
            if (!pipe_ok) log_error("unable to create an output pipe for '%s' (error %u)", arguments[0], RtlGetLastWin32Error());
        }

        struct _SECURITY_ATTRIBUTES *process_attributes = 0;
        struct _SECURITY_ATTRIBUTES *thread_attributes = 0;
        int inherit_handles = capture_output;
        u32 creation_flags = 0;
        void *environment = 0;
        STARTUPINFOW startup_info = { .cb = sizeof startup_info };
        PROCESS_INFORMATION process_info = {0};

        if (capture_output) {
            enum { STARTF_USESTDHANDLES = 0x100 };
            RTL_USER_PROCESS_PARAMETERS *parameters = RtlGetCurrentPeb()->ProcessParameters;
            startup_info.dwFlags = STARTF_USESTDHANDLES;
            startup_info.hStdInput = parameters->StandardInput;
            startup_info.hStdOutput = output_write_pipe;
            startup_info.hStdError = parameters->StandardError;
        }

        int ok = pipe_ok && CreateProcessW(
            application_name,
            command_line_utf16,
            process_attributes,
            thread_attributes,
            inherit_handles,
            creation_flags,
            environment,
            directory_utf16,
            &startup_info,
            &process_info
        );
        scratch_end(scratch);
        if (output_write_pipe != 0) NtClose(output_write_pipe);

        if (pipe_ok && !ok) {
            log_error("unable to start process '%s'; CreateProcessW() failed with error %u", arguments[0], RtlGetLastWin32Error());
        } else if (ok) {
            for (bool reading = capture_output; reading;) {
                output_data = arena_array_reserve(arena, output_data, output_count, &output_capacity, output_count + output_read_size);
                IO_STATUS_BLOCK status_block = {0};
                unsigned long unused_capacity = (unsigned long)MIN(output_capacity - output_count, UINT32_MAX);
                long read_status = NtReadFile(output_read_pipe, 0, 0, 0, &status_block, output_data + output_count, unused_capacity, 0, 0);
                reading = read_status >= 0 && status_block.Information > 0;
                if (reading) output_count += status_block.Information;
            }

            int wait_status = NtWaitForSingleObject(process_info.hProcess, false, 0);

            PROCESS_BASIC_INFORMATION information = {0};
            enum { ProcessBasicInformation = 0 };
            int query_status = wait_status >= 0 ? NtQueryInformationProcess(process_info.hProcess, ProcessBasicInformation, &information, sizeof information, 0) : wait_status;
            if (query_status >= 0) exit_code = (u32)information.ExitStatus;
            else log_error("unable to get the exit code of '%s' (status 0x%x)", arguments[0], (u32)query_status);

            NtClose(process_info.hProcess);
            NtClose(process_info.hThread);
        }
        if (output_read_pipe != 0) NtClose(output_read_pipe);
    }
    #elif BASE_OS & BASE_OS_ANY_POSIX
    {
        int output_pipe[2] = { -1, -1 };
        enum { PIPE_READ_END = 0, PIPE_WRITE_END = 1, STANDARD_OUTPUT = 1 };
        bool pipe_ok = !capture_output || pipe(output_pipe) == 0;
        if (!pipe_ok) log_error("unable to create an output pipe for '%s' (errno=%d)", arguments[0], errno);

        pid_t pid = pipe_ok ? fork() : -1;
        if (pipe_ok && pid < 0) {
            log_error("unable to fork() to start process '%s' (errno=%d)", arguments[0], errno);
        } else if (pid == 0) {
            if (capture_output) {
                dup2(output_pipe[PIPE_WRITE_END], STANDARD_OUTPUT);
                close(output_pipe[PIPE_READ_END]);
                close(output_pipe[PIPE_WRITE_END]);
            }

            bool directory_ok = directory == 0;
            if (directory != 0) {
                int result = chdir(directory);
                directory_ok = result == 0;
                if (result != 0) log_error("unable to chdir('%s') (errno=%d)", directory, errno);
            }

            if (directory_ok) {
                execvp(arguments[0], (char *const *)arguments);
                log_error("unable to execvp '%s' (errno=%d)", arguments[0], errno);
            }

            os_exit(1);
        } else if (pid > 0) { // parent
            if (capture_output) close(output_pipe[PIPE_WRITE_END]);
            for (bool reading = capture_output; reading;) {
                output_data = arena_array_reserve(arena, output_data, output_count, &output_capacity, output_count + output_read_size);
                ssize_t read_count = read(output_pipe[PIPE_READ_END], output_data + output_count, output_capacity - output_count);
                reading = read_count > 0;
                if (reading) output_count += (u64)read_count;
            }
            if (capture_output) close(output_pipe[PIPE_READ_END]);

            int status = 0;
            pid_t result = waitpid(pid, &status, 0);
            bool wait_ok = result != -1;
            if (result == -1) log_error("unable to wait on '%s' (errno=%d)", arguments[0], errno);

            if (wait_ok) {
                if (WIFEXITED(status)) exit_code = (u32)WEXITSTATUS(status);
                else if (WIFSIGNALED(status)) exit_code = 128 + WTERMSIG(status);
            }
        }
    }
    #else
    {
        (void)arena;
        (void)capture_output;
        (void)output_capacity;
        (void)output_read_size;
        panic("unimplemented");
    }
    #endif

    if (flags & (Os_Process_Flag_PRINT_EXECUTION_TIME | Os_Process_Flag_PRINT_EXIT_CODE)) {
        print("'%s' exited", arguments[0]);

        if (flags & Os_Process_Flag_PRINT_EXECUTION_TIME) {
            f64 end_time = time_relative_timestamp();
            f64 seconds = time_seconds_between_relative_timestamps(start_time, end_time);
            print(" after %.2lf seconds", seconds);
        }

        if (flags & Os_Process_Flag_PRINT_EXIT_CODE) print(": %u", exit_code);

        print("\n");
    }

    Os_Process_Result result = { .exit_code = exit_code, .output = { .data = output_data, .count = output_count } };
    return result;
}

static void os_write_console(const char *bytes, u64 count) {
    // TODO(felix): stderr support
    // NOTE(felix): can't use assert in this function because panic() will call os_write_console, so we'll end up with a recursively failing assert and stack overflow. Instead, use `if (!condition) { breakpoint; abort(); }`
    #if BASE_OS == BASE_OS_WINDOWS
    {
        #if WINDOWS_SUBSYSTEM == WINDOWS_SUBSYSTEM_WINDOWS
        {
            // TODO(felix): Make this arena thread-safe once base supports multiple threads.
            static Arena debug_output_arena = {0};
            Scratch scratch = scratch_begin(&debug_output_arena);
            OutputDebugStringW(os_utf16_from_utf8(scratch.arena, bytes, count));
            scratch_end(scratch);
        }
        #else
        {
            void *output_handle = RtlGetCurrentPeb()->ProcessParameters->StandardOutput;
            void *invalid_handle_value = (void *)(long long)-1;
            if (output_handle == 0 || output_handle == invalid_handle_value) { breakpoint; os_abort(); }

            IO_STATUS_BLOCK device_status_block = {0};
            FILE_FS_DEVICE_INFORMATION device = {0};
            enum { FileFsDeviceInformation = 4, FILE_DEVICE_CONSOLE = 0x50 };
            int device_status = NtQueryVolumeInformationFile(output_handle, &device_status_block, &device, sizeof device, FileFsDeviceInformation);
            bool is_console = device_status >= 0 && device.DeviceType == FILE_DEVICE_CONSOLE;

            if (count > UINT32_MAX) { breakpoint; os_abort(); }

            if (is_console) {
                // TODO(felix): Make this arena thread-safe once base supports multiple threads.
                static Arena console_arena = {0};
                Scratch scratch = scratch_begin(&console_arena);
                {
                    u64 unit_count = utf16_from_utf8(0, 0, bytes, count).destination_units_written;
                    u16 *units = arena_make(scratch.arena, size_t_from_u64(unit_count), u16);
                    utf16_from_utf8(units, unit_count, bytes, count);

                    unsigned long console_units_written = 0;
                    int ok = WriteConsoleW(output_handle, units, (unsigned)unit_count, &console_units_written, 0);
                    if (!ok || console_units_written != unit_count) { breakpoint; os_abort(); }
                }
                scratch_end(scratch);
            } else {
                IO_STATUS_BLOCK status_block = {0};
                int status = NtWriteFile(output_handle, 0, 0, 0, &status_block, bytes, (unsigned)count, 0, 0);

                enum { STATUS_PENDING = 0x103 };
                if (status == STATUS_PENDING) {
                    status = NtWaitForSingleObject(output_handle, false, 0);
                    if (status >= 0) status = status_block.Status;
                }
                if (status < 0 || status_block.Information != count) { breakpoint; os_abort(); }
            }
        }
        #endif
    }
    #elif BASE_OS & BASE_OS_ANY_POSIX
    {
        int stdout_handle = 1;
        for (u64 total_written = 0; total_written < count;) {
            i64 bytes_written = write(stdout_handle, bytes + total_written, count - total_written);

            enum { os_write_console__EINTR = 4 };
            bool interrupted = bytes_written < 0 && errno == os_write_console__EINTR;
            if (bytes_written <= 0 && !interrupted) { breakpoint; os_abort(); }
            if (bytes_written > 0) total_written += (u64)bytes_written;
        }
    }
    #elif BASE_OS == BASE_OS_WASM
    {
        if (count > UINT32_MAX) { breakpoint; os_abort(); }
        extern void os_write_console_js(const char *bytes, u32 count);
        os_write_console_js(bytes, (u32)count);
    }
    #else
        #error "unimplemented"
    #endif
}

static void print(const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    print_(format, arguments);
    va_end(arguments);
}

static void print_(const char *format, va_list arguments) {
    static Arena print_arena;
    Scratch scratch = scratch_begin(&print_arena);

    String_Builder output = {0};
    string_builder_reserve_unused(scratch.arena, &output, cstring_length(format));
    string_builder_print_(scratch.arena, &output, format, arguments);
    string_builder_null_terminate(scratch.arena, &output);

    #if (BASE_OS == BASE_OS_WINDOWS) && WINDOWS_SUBSYSTEM == WINDOWS_SUBSYSTEM_CONSOLE && BUILD_DEBUG
        OutputDebugStringW(os_utf16_from_utf8(scratch.arena, (const char *)output.data, output.count));
    #endif

    os_write_console(output.data, output.count);
    scratch_end(scratch);
}

static void os_show_fatal_error(const char *file, u64 line, const char *function, const char *format, ...) {
    #if (BASE_OS == BASE_OS_WINDOWS) && WINDOWS_SUBSYSTEM == WINDOWS_SUBSYSTEM_WINDOWS
    {
        static Arena fatal_error_arena = {0};
        Scratch scratch = scratch_begin(&fatal_error_arena);

        String_Builder message = {0};
        va_list arguments;
        va_start(arguments, format);
        string_builder_print_(scratch.arena, &message, format, arguments);
        va_end(arguments);
        string_builder_print(scratch.arena, &message, "\n\n%s(%llu) in %s()", file, line, function);

        const char caption[] = "panic";
        u16 *caption_utf16 = os_utf16_from_utf8(scratch.arena, caption, sizeof caption - 1);
        u16 *message_utf16 = os_utf16_from_utf8(scratch.arena, (const char *)message.data, message.count);

        enum { MB_ICONERROR = 0x10, MB_TASKMODAL = 0x2000, MB_SETFOREGROUND = 0x10000 };
        MessageBoxW(0, message_utf16, caption_utf16, MB_ICONERROR | MB_TASKMODAL | MB_SETFOREGROUND);

        scratch_end(scratch);
    }
    #else
    {
        (void)file;
        (void)line;
        (void)function;
        (void)format;
    }
    #endif
}

#define CLEX_IMPLEMENTATION
#define CLEX_ASSERT assert
#include "base/clex.h"

static u32 build_macros_find(const Build_Macros *macros, String name) {
    u32 hash = ds_hash_fnv1a(name.data, size_t_from_u64(name.count));
    u32 slot = hash;

    for (bool searching = true; searching;) {
        slot = ds_hash_step_index(hash, BUILD_MACROS_EXPONENT, slot);
        String slot_name = macros->slots[slot].name;
        searching = slot_name.data != 0 && !string_equals(slot_name, name);
    }

    return slot;
}

static u32 build_macros_insert(Build_Macros *macros, String name, bool *ok) {
    enum { MAXIMUM_LOAD_PERCENT = 70 };
    u32 slot = build_macros_find(macros, name);
    bool is_new = macros->slots[slot].name.data == 0;
    bool has_space = !is_new || (macros->used + 1) * 100 <= BUILD_MACROS_CAPACITY * MAXIMUM_LOAD_PERCENT;

    if (has_space && is_new) {
        macros->slots[slot].name = name;
        macros->used += 1;
    }
    if (!has_space) log_error("more than %d macros; the metaprogram's table is full", BUILD_MACROS_CAPACITY * MAXIMUM_LOAD_PERCENT / 100);

    *ok = has_space;
    return slot;
}

#define build_unknown_reason(arena, macros, description, cause) ((macros)->collect_unknown_reasons ? build_unknown_reason_((arena), (macros), (description), (cause)) : BUILD_UNKNOWN_REASON_NOT_COLLECTED)
enum { BUILD_UNKNOWN_REASON_NOT_COLLECTED = 1 };
static Build_Unknown_Reason_Id build_unknown_reason_(Arena *arena, Build_Macros *macros, const char *description, Build_Unknown_Reason_Id cause) {
    Build_Unknown_Reasons *reasons = &macros->reasons;
    reasons->items = arena_array_reserve(arena, reasons->items, reasons->count, &reasons->capacity, reasons->count + 2);

    bool id_zero_is_reserved = reasons->count == 0;
    reasons->count += id_zero_is_reserved;

    Build_Unknown_Reason_Id id = (Build_Unknown_Reason_Id)reasons->count;
    reasons->items[id] = (Build_Unknown_Reason){ .description = description, .cause = cause };
    reasons->count += 1;
    return id;
}

static Build_Macro build_macros_get(Arena *arena, Build_Macros *macros, String name) {
    u32 slot = build_macros_find(macros, name);
    bool starts_with_underscore_and_uppercase = name.count >= 2 && name.data[0] == '_' && 'A' <= name.data[1] && name.data[1] <= 'Z';
    bool is_reserved_name = string_starts_with(name, S("__")) || starts_with_underscore_and_uppercase;
    bool is_unlisted_reserved_name = macros->slots[slot].name.data == 0 && is_reserved_name;

    Build_Macro macro = macros->slots[slot].macro;

    if (is_unlisted_reserved_name) {
        macro.state = Build_Macro_State_UNKNOWN;
        macro.unknown_reason = build_unknown_reason(arena, macros, cstring_print(arena, "`%S` is a reserved identifier", name), 0);
    }

    return macro;
}

static String base_string_from_clex_data(clex_Data data) {
    return string_from_pointers(data.start, data.end);
}

#define OBJECT_IMPLEMENTATION
#define OBJECT_ASSERT assert
#include "base/object_files.h"

#define SERIAL_IMPLEMENTATION
#define SERIAL_ASSERT assert
#include "base/serial.h"

#define BUILD_FLAGS_MAX 32

#define BUILD_ARGUMENTS_MAX 256
typedef struct {
    const char *items[BUILD_ARGUMENTS_MAX];
    u32 count;
} Build_Arguments;

static void build_push_argument(Build_Arguments *arguments, const char *argument) {
    assert(arguments->count + 1 < BUILD_ARGUMENTS_MAX);
    arguments->items[arguments->count] = argument;
    arguments->count += 1;
}

static void build_push_arguments(Build_Arguments *arguments, const char **list) {
    if (list == 0) return;
    for (const char **a = list; *a != 0; a += 1) build_push_argument(arguments, *a);
}

typedef struct {
    const char *code_path, *object_path;
    const char **extra_flags;
    bool no_extra_errors;
} Build_Object;

#define BUILD_OBJECTS_MAX 64
typedef struct {
    Build_Object items[BUILD_OBJECTS_MAX];
    u32 count;
} Build_Objects;

static void build_objects_push(Build_Objects *objects, Build_Object object) {
    assert(objects->count < BUILD_OBJECTS_MAX);
    objects->items[objects->count] = object;
    objects->count += 1;
}

enum { BUILD_LOCATION_CAPACITY = 4128 };

static void build_format_location(char *buffer, u64 buffer_size, const clex_Lexer *lexer) {
    int column = 0;
    const char *path = 0;
    const char *path_end = 0;
    int line = clex_get_current_location(lexer, &column, &path, &path_end);

    enum { PATH_CAPACITY = 4096 };
    char path_as_given[PATH_CAPACITY] = {0};
    u64 path_count = MIN((u64)(path_end - path), PATH_CAPACITY - 1);
    if (path_count > 0) memcpy(path_as_given, path, size_t_from_u64(path_count));
    char absolute_path[PATH_CAPACITY] = {0};
    bool has_absolute_path = path_count > 0 && fs_absolute_path(path_as_given, absolute_path, sizeof absolute_path);

    const char *shown_path = path_count > 0 ? path_as_given : "<MACRO>";
    if (has_absolute_path) shown_path = absolute_path;
    small_snprintf(buffer, size_t_from_u64(buffer_size), "%s(%d,%d)", shown_path, line, column);
}

static bool build_eat_token(clex_Lexer *lexer, clex_Token_Kind expected, const char *format, ...) {
    clex_lex(lexer);
    bool ok = lexer->token.kind == expected;

    va_list arguments;
    va_start(arguments, format);
    if (!ok) {
        char location[BUILD_LOCATION_CAPACITY] = {0};
        build_format_location(location, sizeof location, lexer);

        print("%s: error: ", location);
        print_(format, arguments);
        print("; got '%S'\n", base_string_from_clex_data(lexer->token.data));
    }
    va_end(arguments);

    return ok;
}

static const char *base_clex_current_location_get_as_string(Arena *arena, const clex_Lexer *lexer) {
    char location[BUILD_LOCATION_CAPACITY] = {0};
    build_format_location(location, sizeof location, lexer);
    return cstring_print(arena, "%s", location);
}

static void build_log_error(const clex_Lexer *lexer, const char *format, ...) {
    char location[BUILD_LOCATION_CAPACITY] = {0};
    build_format_location(location, sizeof location, lexer);

    print("%s: error: ", location);
    va_list arguments;
    va_start(arguments, format);
    print_(format, arguments);
    va_end(arguments);
    print("\n");
}

typedef struct {
    clex_Condition_Value value;
    Build_Unknown_Reason_Id unknown_reason;
} Build_Condition;

static Build_Condition build_evaluate_macro_is_defined(Arena *arena, Build_Macros *macros, String name, bool expect_defined) {
    Build_Macro macro = build_macros_get(arena, macros, name);

    bool is_defined = macro.state == Build_Macro_State_DEFINED || macro.state == Build_Macro_State_DEFINED_VALUE_UNKNOWN;
    Build_Condition condition = { .value = is_defined == expect_defined ? clex_Condition_Value_TRUE : clex_Condition_Value_FALSE };
    if (macro.state == Build_Macro_State_UNKNOWN) condition = (Build_Condition){ .value = clex_Condition_Value_UNKNOWN, .unknown_reason = macro.unknown_reason };

    return condition;
}

static Build_Condition build_evaluate_preprocessor_condition(Arena *arena, const clex_Lexer *file, Build_Macros *macros, clex_Data condition_text, bool *ok) {
    clex_Condition line = clex_condition_init(condition_text);
    Build_Unknown_Reason_Id first_unknown_reason = 0;

    while (clex_condition_step(&line)) {
        String name = base_string_from_clex_data(line.name);

        switch (line.request) {
            case clex_Condition_Request_TOKEN_MEMORY: {
                line.tokens = arena_array_reserve(arena, line.tokens, line.token_count, &line.token_capacity, (u64)line.token_count + 1);
            } break;
            case clex_Condition_Request_DEFINED: {
                Build_Condition definedness = build_evaluate_macro_is_defined(arena, macros, name, true);
                if (first_unknown_reason == 0) first_unknown_reason = definedness.unknown_reason;
                clex_condition_answer_value(&line, definedness.value);
            } break;
            case clex_Condition_Request_BUILTIN: {
                // TODO(felix): Support compiler builtins like `__has_builtin(...)` and `__has_feature(...)`.
                if (first_unknown_reason == 0) first_unknown_reason = build_unknown_reason(arena, macros, cstring_print(arena, "`%S(...)` is a compiler builtin, which the metaprogram does not evaluate", name), 0);
                clex_condition_answer_value(&line, clex_Condition_Value_UNKNOWN);
            } break;
            case clex_Condition_Request_NAME: {
                Build_Macro macro = build_macros_get(arena, macros, name);
                switch (macro.state) {
                    case Build_Macro_State_UNDEFINED: clex_condition_answer_value(&line, clex_Condition_Value_FALSE); break;
                    case Build_Macro_State_DEFINED: {
                        clex_Data definition = { .start = macro.definition.data, .end = macro.definition.data + macro.definition.count };
                        clex_condition_answer_definition(&line, definition);
                    } break;
                    case Build_Macro_State_DEFINED_VALUE_UNKNOWN: case Build_Macro_State_UNKNOWN: {
                        if (first_unknown_reason == 0) first_unknown_reason = macro.unknown_reason;
                        clex_condition_answer_value(&line, clex_Condition_Value_UNKNOWN);
                    } break;
                    default: unreachable;
                }
            } break;
            default: unreachable;
        }
    }

    clex_Node *nodes = arena_make(arena, size_t_from_u64((u64)line.token_count + 1), clex_Node);
    clex_Condition_Value value = clex_condition_evaluate(&line, nodes);

    String condition_string = base_string_from_clex_data(condition_text);
    String error_text = line.error_text.start != 0 ? base_string_from_clex_data(line.error_text) : S("end of line");

    const char *message = 0;
    switch (line.error) {
        case clex_Condition_Error_NONE: break;
        case clex_Condition_Error_EXPANSION_DEPTH: message = cstring_print(arena, "macro expansion is nested too deeply in condition `%S`", condition_string); break;
        case clex_Condition_Error_DEFINED_OPERAND: message = cstring_print(arena, "expected `defined NAME` or `defined(NAME)` in condition `%S`", condition_string); break;
        case clex_Condition_Error_BUILTIN_OPERAND: message = cstring_print(arena, "expected `(...)` after compiler builtin in condition `%S`", condition_string); break;
        case clex_Condition_Error_FUNCTION_LIKE_MACRO: message = cstring_print(arena, "function-like macro `%S` is not supported in condition `%S`", error_text, condition_string); break;
        case clex_Condition_Error_INVALID_TOKEN: message = cstring_print(arena, "invalid token in condition `%S`", condition_string); break;
        case clex_Condition_Error_INVALID_EXPRESSION: message = cstring_print(arena, "invalid expression at `%S` in condition `%S`", error_text, condition_string); break;
        case clex_Condition_Error_EVALUATION: message = cstring_print(arena, "cannot evaluate `%S` in condition `%S`", error_text, condition_string); break;
        default: unreachable;
    }
    if (message != 0) build_log_error(file, "%s", message);

    Build_Condition condition = { .value = value };
    if (value == clex_Condition_Value_UNKNOWN) {
        assert(first_unknown_reason != 0);
        condition.unknown_reason = build_unknown_reason(arena, macros, cstring_print(arena, "%s: condition `%S` is unknown", base_clex_current_location_get_as_string(arena, file), condition_string), first_unknown_reason);
    }

    *ok = message == 0;
    return condition;
}

typedef struct {
    clex_Conditional chain;
    Build_Unknown_Reason_Id group_unknown_reason;
} Build_Conditional;

static bool build_enter_conditional_group(Build_Conditional *conditionals, u32 conditional_depth, Build_Condition condition, bool is_else) {
    Build_Conditional *conditional = &conditionals[conditional_depth - 1];
    bool earlier_group_maybe_taken = conditional->chain.state == clex_Conditional_State_MAYBE_TAKEN;
    bool read_group = clex_conditional_enter(&conditional->chain, condition.value, is_else);

    if (read_group && condition.value == clex_Condition_Value_UNKNOWN) conditional->group_unknown_reason = condition.unknown_reason;
    if (read_group && condition.value == clex_Condition_Value_TRUE && !earlier_group_maybe_taken) {
        conditional->group_unknown_reason = conditional_depth >= 2 ? conditionals[conditional_depth - 2].group_unknown_reason : 0;
    }

    return read_group;
}

static void build_macros_predefine(Build_Macros *macros, const char *name, Build_Macro_State state, const char *definition, Build_Unknown_Reason_Id unknown_reason) {
    bool ok = false;
    u32 slot = build_macros_insert(macros, string_from_cstring(name), &ok);
    assert(ok);

    bool is_known = state == Build_Macro_State_DEFINED || state == Build_Macro_State_UNDEFINED;
    assert(is_known == (unknown_reason == 0));
    assert((state == Build_Macro_State_DEFINED) == (definition != 0));

    macros->slots[slot].macro = (Build_Macro){
        .state = state,
        .definition = definition != 0 ? string_from_cstring(definition) : (String){0},
        .unknown_reason = unknown_reason,
    };
}

static Build_Unknown_Reason_Id build_unknown_reason_for_unset_setting(Arena *arena, Build_Macros *macros, const char *setting, const char *directive, const char *meta_location) {
    return build_unknown_reason(arena, macros, meta_location != 0
        ? cstring_print(arena, "%s is set only by `META(%s)` at %s, which is itself in an unknown group", setting, directive, meta_location)
        : cstring_print(arena, "%s is set by `META(%s = ...)`, and the program has none in a known group", setting, directive), 0);
}

static void build_set_macro_from_meta(const clex_Lexer *lexer, Build_Macros *macros, const char *directive, const char *name, bool is_defined, const char *definition, bool *ok) {
    bool insert_ok = false;
    u32 slot = build_macros_insert(macros, string_from_cstring(name), &insert_ok);

    bool is_defined_by_source = insert_ok && macros->slots[slot].is_defined_by_source;
    if (is_defined_by_source) build_log_error(lexer, "`META(%s)` sets `%s`, but the source defines or undefines `%s` before it", directive, name, name);

    bool set_ok = insert_ok && !is_defined_by_source;
    if (set_ok) {
        Build_Macro *macro = &macros->slots[slot].macro;
        *macro = (Build_Macro){0};
        if (is_defined) {
            macro->state = Build_Macro_State_DEFINED;
            macro->definition = string_from_cstring(definition);
        }
    }

    *ok = set_ok;
}

typedef struct {
    u8 os_mask;
    u8 compiler_mask;
    u8 arch_mask;
    Build_Macro_State state;
    const char *name;
    const char *definition;
} Build_Platform_Macro;

enum {
    Build_Platform_ANY_OS = BASE_OS_COUNT - 1,
    Build_Platform_ANY_ARCH = BASE_ARCH_COUNT - 1,
    Build_Platform_MSVC = 1 << Build_Compiler_MSVC,
    Build_Platform_CLANG = 1 << Build_Compiler_CLANG,
    Build_Platform_ANY_COMPILER = Build_Platform_MSVC | Build_Platform_CLANG,
};

typedef enum {
    Build_Meta_Setting_UNSET = 0,
    Build_Meta_Setting_FALSE,
    Build_Meta_Setting_TRUE,
} Build_Meta_Setting;

typedef struct {
    Build_Meta_Setting link_crt;
    Build_Meta_Setting subsystem_windows;
} Build_Meta_Settings;

typedef struct {
    const char *location;
    String directive;
    Build_Unknown_Reason_Id unknown_reason;
} Build_Meta_In_Unknown_Group;

static bool build_flag_changes_preprocessor(String flag) {
    bool defines = string_starts_with(flag, S("-D")) || string_starts_with(flag, S("/D"));
    defines = defines || string_starts_with(flag, S("-U")) || string_starts_with(flag, S("/U"));
    defines = defines || string_starts_with(flag, S("-std")) || string_starts_with(flag, S("/std"));
    return defines;
}

static void build_rebuild_and_rerun_self_if_out_of_date(Arena *scratch_arena, const char **arguments, u64 argument_count) {
    #if BASE_OS == BASE_OS_WINDOWS
    {
        Scratch scratch = scratch_begin(scratch_arena);

        char executable_path[4096] = {0};
        bool executable_path_ok = fs_executable_path(executable_path, sizeof executable_path);
        String_Cut executable_path_parts = string_cut_last(string_from_cstring(executable_path), '\\');
        String executable_folder = executable_path_parts.head;
        String executable_name = executable_path_parts.tail;

        const char *build_source_path = cstring_print(scratch.arena, "%S\\build.c", executable_folder);
        const char *base_folder_path = cstring_print(scratch.arena, "%S\\src\\base", executable_folder);

        fs_File_Info executable_info = {0};
        bool executable_info_ok = executable_path_ok && fs_file_info(executable_path, &executable_info);

        // TODO(felix): Check the timestamps of only the files that build.c recursively depends on, once the parser supports this.
        fs_File_Info build_source_info = {0};
        bool build_source_ok = executable_info_ok && fs_file_info(build_source_path, &build_source_info);
        u64 newest_source_time = build_source_info.modification_time;
        const char *newest_source_path = build_source_path;

        bool base_folder_ok = false;
        if (build_source_ok) {
            fs_Folder_Iterator it = fs_folder_iterator(base_folder_path, fs_Folder_Iterator_Flag_RECURSIVE);
            while (fs_folder_iterate(&it)) {
                bool is_newer_file = !it.info.is_folder && it.info.modification_time > newest_source_time;
                if (is_newer_file) {
                    newest_source_time = it.info.modification_time;
                    newest_source_path = cstring_print(scratch.arena, "%s", it.info.path);
                }
            }
            base_folder_ok = !it.had_error;
            fs_folder_iterator_end(&it);
        }

        bool sources_ok = build_source_ok && base_folder_ok;
        if (!sources_ok) log_error("can't check if '%s' is out of date against '%s' and '%s'", executable_path, build_source_path, base_folder_path);

        bool out_of_date = sources_ok && newest_source_time > executable_info.modification_time;
        if (!out_of_date){
            print("info: reusing '%s'\n", executable_path);
        } else {
            print("info: rebuilding '%s' because '%s' is newer\n", executable_path, newest_source_path);

            String executable_stem = string_cut_last(executable_name, '.').head;
            const char *executable_folder_cstring = cstring_from_string(scratch.arena, executable_folder);
            const char *old_executable_path = cstring_print(scratch.arena, "%S\\%S.old.exe", executable_folder, executable_stem);
            const char *output_flag = cstring_print(scratch.arena, "-Fe:%S", executable_name);

            bool renamed = fs_rename(executable_path, old_executable_path);
            if (!renamed) log_error("can't rename '%s' to '%s'", executable_path, old_executable_path);

            const char *compile[] = {
                "cl", "-nologo", "-FC", "-diagnostics:column", "-std:c11", "-Oi", "build.c", "-Z7", "-MTd", "-DBUILD_DEBUG", "-DWINDOWS_SUBSYSTEM=WINDOWS_SUBSYSTEM_CONSOLE", "-Isrc",
                "-link", "-subsystem:console", "-incremental:no", "-entry:entrypoint", "Kernel32.lib", "Ntdll.lib", output_flag,
                0,
            };
            Os_Process_Flags compile_flags = Os_Process_Flag_PRINT_COMMAND_BEFORE_RUNNING | Os_Process_Flag_PRINT_EXIT_CODE | Os_Process_Flag_PRINT_EXECUTION_TIME;
            u32 rebuild_exit_code = renamed ? os_process_run(scratch.arena, compile, executable_folder_cstring, compile_flags).exit_code : 1;
            bool compiled = renamed && rebuild_exit_code == 0;

            if (renamed && !compiled) {
                bool restored = fs_rename(old_executable_path, executable_path);
                if (restored) log_error("rebuilding '%s' failed; restored the previous executable", executable_path);
                else log_error("rebuilding '%s' failed, and restoring it from '%s' also failed", executable_path, old_executable_path);
            }

            fs_File_Info rebuilt_info = {0};
            bool rebuilt_info_ok = compiled && fs_file_info(executable_path, &rebuilt_info);
            bool rebuilt_is_current = rebuilt_info_ok && rebuilt_info.modification_time >= newest_source_time;
            if (compiled && !rebuilt_is_current) {
                log_error("rebuilt '%s' is still older than '%s', which may have a timestamp in the future", executable_path, newest_source_path);
                rebuild_exit_code = 1;
            }

            if (rebuilt_is_current) {
                const char **rerun_arguments = arena_make(scratch.arena, argument_count + 1, const char *);
                rerun_arguments[0] = executable_path;
                for (u64 i = 1; i < argument_count; i += 1) rerun_arguments[i] = arguments[i];
                rebuild_exit_code = os_process_run(scratch.arena, rerun_arguments, 0, 0).exit_code;
            }

            os_exit(rebuild_exit_code);
        }

        scratch_end(scratch);
    }
    #else
    {
        (void)scratch_arena;
        (void)arguments;
        (void)argument_count;
    }
    #endif
}

static u32 build_default_everything(Arena *scratch_arena, const char *program_name, const Build_Options *options) {
    static const char *const build_os_macro_names[BASE_OS_COUNT] = {
        [BASE_OS_WINDOWS]       = "BASE_OS_WINDOWS",
        [BASE_OS_MACOS]         = "BASE_OS_MACOS",
        [BASE_OS_IOS_DEVICE]    = "BASE_OS_IOS_DEVICE",
        [BASE_OS_IOS_SIMULATOR] = "BASE_OS_IOS_SIMULATOR",
        [BASE_OS_LINUX]         = "BASE_OS_LINUX",
        [BASE_OS_WASM]          = "BASE_OS_WASM",
    };
    static const Build_Platform_Macro build_platform_macros[] = {
        { BASE_OS_WINDOWS, Build_Platform_ANY_COMPILER, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED, "_WIN32", "1" },
        { BASE_OS_WINDOWS, Build_Platform_ANY_COMPILER, BASE_ARCH_X86_64 | BASE_ARCH_ARM64, Build_Macro_State_DEFINED, "_WIN64", "1" },
        { BASE_OS_WINDOWS, Build_Platform_ANY_COMPILER, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED_VALUE_UNKNOWN, "_MSC_VER", 0 },
        { BASE_OS_WINDOWS, Build_Platform_ANY_COMPILER, BASE_ARCH_X86_64, Build_Macro_State_DEFINED, "_M_X64", "100" },
        { BASE_OS_WINDOWS, Build_Platform_ANY_COMPILER, BASE_ARCH_X86_64, Build_Macro_State_DEFINED, "_M_AMD64", "100" },
        { BASE_OS_WINDOWS, Build_Platform_ANY_COMPILER, BASE_ARCH_ARM64, Build_Macro_State_DEFINED, "_M_ARM64", "1" },
        { BASE_OS_WINDOWS, Build_Platform_ANY_COMPILER, BASE_ARCH_ARM64, Build_Macro_State_UNKNOWN, "_M_ARM64EC", 0 },
        { BASE_OS_WINDOWS, Build_Platform_ANY_COMPILER, Build_Platform_ANY_ARCH, Build_Macro_State_UNKNOWN, "__STDC__", 0 },
        { Build_Platform_ANY_OS & ~BASE_OS_WINDOWS, Build_Platform_CLANG, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED, "__STDC__", "1" },
        { Build_Platform_ANY_OS, Build_Platform_ANY_COMPILER, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED, "__STDC_VERSION__", "201112L" },
        { Build_Platform_ANY_OS, Build_Platform_CLANG, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED, "__clang__", "1" },
        { Build_Platform_ANY_OS & ~BASE_OS_WINDOWS, Build_Platform_CLANG, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED, "__GNUC__", "4" },
        { Build_Platform_ANY_OS, Build_Platform_CLANG, BASE_ARCH_X86_64, Build_Macro_State_DEFINED, "__x86_64__", "1" },
        { Build_Platform_ANY_OS, Build_Platform_CLANG, BASE_ARCH_ARM64, Build_Macro_State_DEFINED, "__aarch64__", "1" },
        { BASE_OS_WASM, Build_Platform_CLANG, BASE_ARCH_WASM32, Build_Macro_State_DEFINED, "__wasm__", "1" },
        { BASE_OS_WASM, Build_Platform_CLANG, BASE_ARCH_WASM32, Build_Macro_State_DEFINED, "__wasm32__", "1" },
        { BASE_OS_ANY_APPLE, Build_Platform_CLANG, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED, "__APPLE__", "1" },
        { BASE_OS_ANY_APPLE, Build_Platform_CLANG, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED, "__MACH__", "1" },
        { BASE_OS_LINUX, Build_Platform_CLANG, Build_Platform_ANY_ARCH, Build_Macro_State_DEFINED, "__linux__", "1" },
        { BASE_OS_LINUX, Build_Platform_CLANG, Build_Platform_ANY_ARCH, Build_Macro_State_UNKNOWN, "__gnu_linux__", 0 },
    };
    static const char *build_binary_extension[BASE_OS_COUNT] = {
        [BASE_OS_WINDOWS]       = "exe",
        [BASE_OS_MACOS]         = "bin",
        [BASE_OS_IOS_DEVICE]    = "bin",
        [BASE_OS_IOS_SIMULATOR] = "bin",
        [BASE_OS_WASM]          = "wasm",
    };
    static const char *build_object_extension[BASE_OS_COUNT] = {
        [BASE_OS_WINDOWS]       = "obj",
        [BASE_OS_MACOS]         = "o",
        [BASE_OS_IOS_DEVICE]    = "o",
        [BASE_OS_IOS_SIMULATOR] = "o",
        [BASE_OS_WASM]          = "o",
    };
    static const char *build_compiler_out[Build_Compiler_COUNT] = {
        [Build_Compiler_MSVC] = "-Fo:",
        [Build_Compiler_CLANG] = "-o",
    };
    static const char *build_compiler_disabled_errors[Build_Compiler_COUNT][BUILD_FLAGS_MAX] = {
        [Build_Compiler_MSVC] = {
            "-wd4127", // conditional expression is constant
        },
        [Build_Compiler_CLANG] = {
            "-Wno-dollar-in-identifier-extension", // for raddbg_type_view
            "-Wno-unused-function",
            "-Wno-assume",
            "-Wno-deprecated-declarations",
            "-Wno-overlength-strings",
        },
    };
    static const char *build_compiler_extra_errors[Build_Compiler_COUNT][BUILD_FLAGS_MAX] = {
        [Build_Compiler_MSVC] = { "-W4", "-WX", 0 },
        [Build_Compiler_CLANG] = {
            // https://clang.llvm.org/docs/DiagnosticsReference.html
            "-Wall",
            "-Werror",
            "-Wextra",
            "-Wshadow",
            "-Wconversion",
            "-Wfloat-equal",
            "-Wswitch-default",
            "-Wundef",
            "-Wshift-overflow",
            0,
        },
    };
    static const char *build_compiler_mode_flags[Build_Mode_COUNT][Build_Compiler_COUNT][BUILD_FLAGS_MAX] = {
        [Build_Mode_DEBUG] = {
            [Build_Compiler_MSVC] = { "-MTd", "-Z7", 0 },
            // NOTE(felix): With clang for wasm, ubsan traps with no stack trace, which at the stage in WASM platform development I'm at while writing this, gets in the way of the stack traces for my `panic()`s in C code.
            // TODO(felix): Make this configurable - the sanitisers are helpful too.
            [Build_Compiler_CLANG] = {
                "-g3",
                "-fsanitize=undefined",
                "-fsanitize-trap",
                "-O0",
                0,
            },
        },
        [Build_Mode_RELEASE] = {
            [Build_Compiler_MSVC]  = { "-MT", "-O2", 0 },
            [Build_Compiler_CLANG] = { "-O3", 0 },
        },
    };
    static const char *build_linker_initial_command[Build_Linker_COUNT][BASE_OS_COUNT][BUILD_FLAGS_MAX] = {
        [Build_Linker_MSVC][BASE_OS_WINDOWS] = {
            "link",
            "-nologo",
            "-machine:X64",
            "-incremental:no",
            "-fixed",
            0,
        },
        [Build_Linker_CLANG][BASE_OS_WINDOWS] = {
            "clang",
            "-Xlinker", "-machine:X64",
            "-Xlinker", "-incremental:no", // incremental PDBs are buggy
            0,
        },
        [Build_Linker_CLANG][BASE_OS_MACOS] = {
            "clang",
            // TODO(felix): Move to META(framework "") directive (see what the Odin syntax is).
            0,
        },
        [Build_Linker_CLANG][BASE_OS_IOS_DEVICE] = {
            "clang",
            0,
        },
        [Build_Linker_CLANG][BASE_OS_IOS_SIMULATOR] = {
            "clang",
            0,
        },
        [Build_Linker_CLANG][BASE_OS_WASM] = {
            "clang",
            "--target=wasm32",
            "-nostdlib",
            "-Wl,--no-entry",
            "-Wl,--allow-undefined", // TODO(felix): Consider --allow-undefined-file for an explicit list.
            "-Wl,--stack-first",
            "-Wl,-z,stack-size=1048576", // NOTE(felix): 1mb matches windows. I ran into stack overflow on macOS but not on Windows for some reason--on the same project, in the same browser
            0,
        },
    };
    static const char *build_compiler_initial_command[Build_Compiler_COUNT][BUILD_FLAGS_MAX] = {
        [Build_Compiler_MSVC] = {
            "cl",
            "-c",
            "-nologo",
            "-FC",
            "-diagnostics:column",
            "-std:c11",
            "-Oi",
            0,
        },
        [Build_Compiler_CLANG] = {
            "clang",
            "-c",
            "-std=c11",
            "-fdiagnostics-absolute-paths",
            "-ferror-limit=1",
            "-pedantic",
            "-fno-strict-aliasing",
            0,
        },
    };
    Scratch scratch = scratch_begin(scratch_arena);

    u32 exit_code = 1;

    u64 argument_count = 0;
    const char **arguments = os_get_arguments(scratch.arena, &argument_count);
    build_rebuild_and_rerun_self_if_out_of_date(scratch.arena, arguments, argument_count);

    if (program_name == 0 || program_name[0] == 0) {
        log_error("build_default_everything needs a program name");
        os_exit(1);
    }

    u8 target_os = BASE_OS;
    if (options != 0 && options->target_os != 0) target_os = options->target_os;
    for (u64 i = 0; i < argument_count; i += 1) {
        if (cstring_equals(arguments[i], "web")) target_os = BASE_OS_WASM;
    }

    char path_separator = (BASE_OS & BASE_OS_ANY_POSIX) ? '/' : '\\';

    const char *source_folder = cstring_print(scratch.arena, "..%csrc%c", path_separator, path_separator);
    const char *dependency_folder = cstring_print(scratch.arena, "..%cdeps%c", path_separator, path_separator);
    const char *c_file_path = cstring_print(scratch.arena, "%smain.c", source_folder);

    static const Build_Compiler build_default_compiler[BASE_OS_COUNT] = {
        [BASE_OS_WINDOWS]       = Build_Compiler_MSVC,
        [BASE_OS_MACOS]         = Build_Compiler_CLANG,
        [BASE_OS_IOS_DEVICE]    = Build_Compiler_CLANG,
        [BASE_OS_IOS_SIMULATOR] = Build_Compiler_CLANG,
        [BASE_OS_WASM]          = Build_Compiler_CLANG,
    };
    Build_Compiler compiler = build_default_compiler[target_os];

    Build_Mode build_mode = Build_Mode_DEBUG;
    for (u64 i = 0; i < argument_count; i += 1) {
        if (cstring_equals(arguments[i], "clang")) compiler = Build_Compiler_CLANG;
        if (cstring_equals(arguments[i], "msvc")) compiler = Build_Compiler_MSVC;
        if (cstring_equals(arguments[i], "release")) build_mode = Build_Mode_RELEASE;
    }
    bool compiler_supports_target = compiler != Build_Compiler_MSVC || target_os == BASE_OS_WINDOWS;
    if (!compiler_supports_target) {
        log_error("msvc can only build for windows; use clang");
        os_exit(1);
    }

    Build_Objects objects = {0};

    Build_Arguments compiler_extra_flags = {0};
    Build_Arguments linker_extra_flags = {0};
    Build_Arguments link_libraries = {0};

    const char *object_extension = build_object_extension[target_os];

    const char *build_folder = "build";
    bool build_folder_ok = fs_exists(build_folder);
    if (!build_folder_ok) {
        build_folder_ok = fs_make_folder(build_folder);
        if (!build_folder_ok) log_error("failure creating folder '%s'", build_folder);
    }

    bool ok = false;
    String code = os_read_entire_file(scratch.arena, &c_file_path[3], &ok);
    assert(ok);

    String_Builder metaprogram_code = {0};
    String metaprogram_output_file = {0};

    String generate_here_directive = S("generate_here");

    typedef struct {
        String name;
        String contents;
    } Build_Embedded_File;

    Build_Embedded_File *files_to_embed = 0;
    u64 files_to_embed_count = 0;
    u64 files_to_embed_capacity = 0;

    enum { BUILD_CONDITIONAL_DEPTH_MAX = 64, BUILD_PASS_COUNT_MAX = 8 };
    Build_Conditional conditionals[BUILD_CONDITIONAL_DEPTH_MAX] = {0};
    u32 conditional_depth = 0;
    Build_Macros *macros = 0;
    clex_Lexer lexer = {0};

    Build_Meta_Settings settings_from_earlier_passes = {0};
    bool collect_unknown_reasons = false;
    const char *link_libc_meta_location = 0;
    const char *subsystem_meta_location = 0;
    u32 pass_count = 0;
    f64 time_at_parse_start = time_relative_timestamp();
    bool parse_ok = build_folder_ok;

    for (bool parsing = parse_ok; parsing;) {
        pass_count += 1;
        assert(pass_count <= BUILD_PASS_COUNT_MAX);

        compiler_extra_flags = (Build_Arguments){0};
        linker_extra_flags = (Build_Arguments){0};
        link_libraries = (Build_Arguments){0};
        metaprogram_output_file = (String){0};
        files_to_embed_count = 0;
        conditional_depth = 0;

        Build_Meta_Settings settings_this_pass = {0};
        Build_Meta_In_Unknown_Group *metas_in_unknown_groups = 0;
        u64 meta_in_unknown_group_count = 0;
        u64 meta_in_unknown_group_capacity = 0;
        Build_Unknown_Reason_Id link_crt_unset_reason = 0;
        Build_Unknown_Reason_Id address_sanitiser_unset_reason = 0;
        Build_Unknown_Reason_Id subsystem_unset_reason = 0;

        macros = arena_make(scratch.arena, 1, Build_Macros);
        macros->collect_unknown_reasons = collect_unknown_reasons;
        {
            u8 target_arch = BASE_ARCH;
            if (target_os == BASE_OS_WASM) target_arch = BASE_ARCH_WASM32;
            if (target_os == BASE_OS_IOS_DEVICE) target_arch = BASE_ARCH_ARM64;
            u8 compiler_bit = (u8)(1 << compiler);

            u64 platform_macro_count = COUNT_OF(build_platform_macros);
            for (u64 i = 0; i < platform_macro_count; i += 1) {
                Build_Platform_Macro macro = build_platform_macros[i];
                bool applies = (macro.os_mask & target_os) && (macro.compiler_mask & compiler_bit) && (macro.arch_mask & target_arch);
                if (applies) {
                    Build_Unknown_Reason_Id unknown_reason = 0;
                    if (macro.state == Build_Macro_State_DEFINED_VALUE_UNKNOWN) unknown_reason = build_unknown_reason(scratch.arena, macros, cstring_print(scratch.arena, "`%s` is defined, but the metaprogram does not know its value", macro.name), 0);
                    if (macro.state == Build_Macro_State_UNKNOWN) unknown_reason = build_unknown_reason(scratch.arena, macros, cstring_print(scratch.arena, "the metaprogram does not know if the compiler defines `%s`", macro.name), 0);
                    build_macros_predefine(macros, macro.name, macro.state, macro.definition, unknown_reason);
                }
            }

            for (u64 i = 0; i < platform_macro_count; i += 1) {
                const char *name = build_platform_macros[i].name;
                bool is_listed_for_target = macros->slots[build_macros_find(macros, string_from_cstring(name))].name.data != 0;
                if (!is_listed_for_target) build_macros_predefine(macros, name, Build_Macro_State_UNDEFINED, 0, 0);
            }

            build_macros_predefine(macros, "BASE_OS", Build_Macro_State_DEFINED, build_os_macro_names[target_os], 0);
            build_macros_predefine(macros, "BUILD_DEBUG", Build_Macro_State_DEFINED, build_mode == Build_Mode_DEBUG ? "1" : "0", 0);
            if (settings_from_earlier_passes.link_crt != Build_Meta_Setting_UNSET) {
                build_macros_predefine(macros, "LINK_CRT", Build_Macro_State_DEFINED, settings_from_earlier_passes.link_crt == Build_Meta_Setting_TRUE ? "1" : "0", 0);
            } else {
                link_crt_unset_reason = build_unknown_reason_for_unset_setting(scratch.arena, macros, "`LINK_CRT`", "link_libc", link_libc_meta_location);
                build_macros_predefine(macros, "LINK_CRT", Build_Macro_State_DEFINED_VALUE_UNKNOWN, 0, link_crt_unset_reason);
            }

            if (target_os == BASE_OS_WINDOWS) {
                if (settings_from_earlier_passes.subsystem_windows != Build_Meta_Setting_UNSET) {
                    bool subsystem_is_windows_so_far = settings_from_earlier_passes.subsystem_windows == Build_Meta_Setting_TRUE;
                    build_macros_predefine(macros, "WINDOWS_SUBSYSTEM", Build_Macro_State_DEFINED, subsystem_is_windows_so_far ? "WINDOWS_SUBSYSTEM_WINDOWS" : "WINDOWS_SUBSYSTEM_CONSOLE", 0);
                } else {
                    subsystem_unset_reason = build_unknown_reason_for_unset_setting(scratch.arena, macros, "the Windows subsystem", "subsystem", subsystem_meta_location);
                    build_macros_predefine(macros, "WINDOWS_SUBSYSTEM", Build_Macro_State_DEFINED_VALUE_UNKNOWN, 0, subsystem_unset_reason);
                }
            }

            if (compiler == Build_Compiler_MSVC) {
                bool address_sanitiser_is_known = build_mode == Build_Mode_RELEASE || settings_from_earlier_passes.link_crt != Build_Meta_Setting_UNSET;
                bool uses_address_sanitiser = build_mode == Build_Mode_DEBUG && settings_from_earlier_passes.link_crt == Build_Meta_Setting_TRUE;
                if (address_sanitiser_is_known) {
                    build_macros_predefine(macros, "__SANITIZE_ADDRESS__", uses_address_sanitiser ? Build_Macro_State_DEFINED : Build_Macro_State_UNDEFINED, uses_address_sanitiser ? "1" : 0, 0);
                } else {
                    address_sanitiser_unset_reason = build_unknown_reason_for_unset_setting(scratch.arena, macros, "the address sanitiser", "link_libc", link_libc_meta_location);
                    build_macros_predefine(macros, "__SANITIZE_ADDRESS__", Build_Macro_State_UNKNOWN, 0, address_sanitiser_unset_reason);
                }
            }
        }

        lexer = clex_init(&c_file_path[3], &c_file_path[cstring_length(c_file_path)], code.data, &code.data[code.count], 0);
        while (parse_ok && clex_lex(&lexer)) {
            String preprocess_data2 = base_string_from_clex_data(lexer.token.data2);
            bool skip_group = false;
            Build_Unknown_Reason_Id group_unknown_reason = conditional_depth > 0 ? conditionals[conditional_depth - 1].group_unknown_reason : 0;
            bool group_is_unknown = group_unknown_reason != 0;

            switch (lexer.token.kind) {
                case clex_Token_DEFINE: case clex_Token_UNDEF: {
                    bool is_define = lexer.token.kind == clex_Token_DEFINE;
                    clex_Data name = is_define ? lexer.token.data : clex_directive_name(lexer.token.data2);
                    parse_ok = name.start != name.end;
                    if (!parse_ok) build_log_error(&lexer, "expected a name after `#undef`");

                    String name_string = base_string_from_clex_data(name);
                    u32 slot = 0;
                    if (parse_ok) slot = build_macros_insert(macros, name_string, &parse_ok);
                    if (parse_ok) macros->slots[slot].is_defined_by_source = true;

                    if (parse_ok && group_is_unknown) {
                        macros->slots[slot].macro = (Build_Macro){ .state = Build_Macro_State_UNKNOWN, .unknown_reason = build_unknown_reason(scratch.arena, macros, cstring_print(scratch.arena, "%s: `#%s %S` is in an unknown group", base_clex_current_location_get_as_string(scratch.arena, &lexer), is_define ? "define" : "undef", name_string), group_unknown_reason) };
                    } else if (parse_ok) {
                        macros->slots[slot].macro = is_define ? (Build_Macro){ .state = Build_Macro_State_DEFINED, .definition = preprocess_data2 } : (Build_Macro){ .state = Build_Macro_State_UNDEFINED };
                    }
                } break;
                case clex_Token_INCLUDE: {
                    bool include_ok = false;
                    clex_Include include = clex_include_operand(lexer.token.data2, &include_ok);
                    parse_ok = include_ok;
                    if (!parse_ok) build_log_error(&lexer, "expected `\"path\"` or `<path>` after `#include`; got `%S`", preprocess_data2);

                    if (parse_ok && !include.is_system) {
                        String path = base_string_from_clex_data(include.path);
                        const char *read_path = cstring_print(scratch.arena, "%s%S", &source_folder[3], path);
                        String file = os_read_entire_file(scratch.arena, read_path, &parse_ok);
                        if (!parse_ok) build_log_error(&lexer, "failed reading '%s'", read_path);

                        if (parse_ok) {
                            ok = clex_push_file(&lexer, path.data, &path.data[path.count], file.data, &file.data[file.count]);
                            assert(ok);
                        }
                    }
                } break;
                case clex_Token_IF: case clex_Token_IFDEF: case clex_Token_IFNDEF: {
                    Build_Condition condition = { .value = clex_Condition_Value_FALSE };
                    if (lexer.token.kind == clex_Token_IF) {
                        condition = build_evaluate_preprocessor_condition(scratch.arena, &lexer, macros, lexer.token.data2, &parse_ok);
                    } else {
                        clex_Data name = clex_directive_name(lexer.token.data2);
                        if (name.start == name.end) {
                            build_log_error(&lexer, "expected a name after `#ifdef` or `#ifndef`");
                            parse_ok = false;
                        }
                        String name_string = base_string_from_clex_data(name);
                        if (parse_ok) condition = build_evaluate_macro_is_defined(scratch.arena, macros, name_string, lexer.token.kind == clex_Token_IFDEF);
                        if (condition.value == clex_Condition_Value_UNKNOWN) {
                            const char *directive = lexer.token.kind == clex_Token_IFDEF ? "ifdef" : "ifndef";
                            condition.unknown_reason = build_unknown_reason(scratch.arena, macros, cstring_print(scratch.arena, "%s: `#%s %S` is unknown", base_clex_current_location_get_as_string(scratch.arena, &lexer), directive, name_string), condition.unknown_reason);
                        }
                    }

                    if (conditional_depth == BUILD_CONDITIONAL_DEPTH_MAX) {
                        build_log_error(&lexer, "conditionals are nested too deeply");
                        parse_ok = false;
                    }

                    if (parse_ok) {
                        Build_Conditional *conditional = &conditionals[conditional_depth];
                        conditional_depth += 1;
                        *conditional = (Build_Conditional){0};
                        skip_group = !build_enter_conditional_group(conditionals, conditional_depth, condition, false);
                    }
                } break;
                case clex_Token_ELIF: case clex_Token_ELSE: {
                    bool is_else = lexer.token.kind == clex_Token_ELSE;
                    Build_Conditional *conditional = conditional_depth > 0 ? &conditionals[conditional_depth - 1] : 0;

                    if (conditional == 0) {
                        build_log_error(&lexer, is_else ? "`#else` without `#if`" : "`#elif` without `#if`");
                        parse_ok = false;
                    } else if (conditional->chain.saw_else) {
                        build_log_error(&lexer, is_else ? "`#else` after `#else`" : "`#elif` after `#else`");
                        parse_ok = false;
                    }

                    bool chain_has_taken_group = parse_ok && conditional->chain.state == clex_Conditional_State_TAKEN;
                    Build_Condition condition = { .value = clex_Condition_Value_TRUE };
                    if (parse_ok && !chain_has_taken_group && !is_else) {
                        condition = build_evaluate_preprocessor_condition(scratch.arena, &lexer, macros, lexer.token.data2, &parse_ok);
                    }

                    if (parse_ok) skip_group = !build_enter_conditional_group(conditionals, conditional_depth, condition, is_else);
                } break;
                case clex_Token_ENDIF: {
                    if (conditional_depth == 0) {
                        build_log_error(&lexer, "`#endif` without `#if`");
                        parse_ok = false;
                    } else conditional_depth -= 1;
                } break;
                case clex_Token_ERROR_DIRECTIVE: {
                    if (!group_is_unknown) {
                        build_log_error(&lexer, "#error %S", preprocess_data2);
                        parse_ok = false;
                    }
                } break;
                default: break;
            }

            if (skip_group && !clex_skip_conditional_group(&lexer)) {
                build_log_error(&lexer, "missing `#endif`");
                parse_ok = false;
            }

            bool token_is_meta = parse_ok && lexer.token.kind == clex_Token_IDENTIFIER && string_equals(base_string_from_clex_data(lexer.token.data), S("META"));

            if (token_is_meta && group_is_unknown) {
                clex_Lexer directive_lexer = lexer;
                String directive = {0};
                bool has_directive = clex_lex(&directive_lexer) && directive_lexer.token.kind == '(' && clex_lex(&directive_lexer) && directive_lexer.token.kind == clex_Token_IDENTIFIER;
                if (has_directive) directive = base_string_from_clex_data(directive_lexer.token.data);

                metas_in_unknown_groups = arena_array_reserve(scratch.arena, metas_in_unknown_groups, meta_in_unknown_group_count, &meta_in_unknown_group_capacity, meta_in_unknown_group_count + 1);
                metas_in_unknown_groups[meta_in_unknown_group_count] = (Build_Meta_In_Unknown_Group){ .location = base_clex_current_location_get_as_string(scratch.arena, &lexer), .directive = directive, .unknown_reason = group_unknown_reason };
                meta_in_unknown_group_count += 1;
            }

            bool meta_has_arguments = token_is_meta && !group_is_unknown && clex_lex(&lexer) && lexer.token.kind == '(';
            if (meta_has_arguments) parse_ok = build_eat_token(&lexer, clex_Token_IDENTIFIER, "expected directive at start of `META(...)`");

            if (meta_has_arguments && parse_ok) {
                String token_data = base_string_from_clex_data(lexer.token.data);

                if (string_equals(token_data, generate_here_directive)) {
                    parse_ok = metaprogram_output_file.count == 0;
                    if (!parse_ok) build_log_error(&lexer, "directive `META(%S)` can only be used once", generate_here_directive);
                    parse_ok = parse_ok && build_eat_token(&lexer, ')', "expected ')' closing META(...) block");

                    if (parse_ok) {
                        clex_lex(&lexer);
                        parse_ok = lexer.token.kind == clex_Token_INCLUDE && string_equals(base_string_from_clex_data(lexer.token.data), S("include"));
                        if (!parse_ok) build_log_error(&lexer, "expected `#include`");
                    }

                    if (parse_ok) {
                        bool include_ok = false;
                        clex_Include include = clex_include_operand(lexer.token.data2, &include_ok);
                        parse_ok = include_ok && !include.is_system;
                        if (parse_ok) metaprogram_output_file = base_string_from_clex_data(include.path);
                        else build_log_error(&lexer, "expected string after `#include`");
                    }
                } else if (string_equals(token_data, S("embed"))) {
                    parse_ok = build_eat_token(&lexer, clex_Token_STRING, "expected path, like this: `META(embed \"path/to/file\")`");
                    String input_file = base_string_from_clex_data(lexer.token.data);
                    parse_ok = parse_ok && build_eat_token(&lexer, ')', "expected ')' closing META(...) block");

                    if (parse_ok) {
                        const char *input_path = cstring_from_string(scratch.arena, input_file);
                        String contents = os_read_entire_file(scratch.arena, input_path, &parse_ok);
                        if (!parse_ok) build_log_error(&lexer, "failed reading `META(embed)` input '%s'", input_path);

                        if (parse_ok) {
                            files_to_embed = arena_array_reserve(scratch.arena, files_to_embed, files_to_embed_count, &files_to_embed_capacity, files_to_embed_count + 1);
                            files_to_embed[files_to_embed_count] = (Build_Embedded_File){ .name = input_file, .contents = contents };
                            files_to_embed_count += 1;
                        }
                    }
                } else if (string_equals(token_data, S("subsystem"))) {
                    parse_ok = settings_this_pass.subsystem_windows == Build_Meta_Setting_UNSET;
                    if (!parse_ok) build_log_error(&lexer, "you can't specify `subsystem` multiple times");

                    const char *error = "expected `subsystem = console/windows`";
                    parse_ok = parse_ok && build_eat_token(&lexer, '=', error);
                    parse_ok = parse_ok && build_eat_token(&lexer, clex_Token_IDENTIFIER, error);

                    if (parse_ok) {
                        token_data = base_string_from_clex_data(lexer.token.data);
                        if (string_equals(token_data, S("console"))) {
                            settings_this_pass.subsystem_windows = Build_Meta_Setting_FALSE;
                        } else if (string_equals(token_data, S("windows"))) {
                            settings_this_pass.subsystem_windows = Build_Meta_Setting_TRUE;
                        } else {
                            build_log_error(&lexer, "expected `console` or `windows` in `META(subsystem = console/windows)`, got `%S`", token_data);
                            parse_ok = false;
                        }
                    }

                    parse_ok = parse_ok && build_eat_token(&lexer, ')', "expected `)` to close `META(...)` directive");

                    if (parse_ok && target_os == BASE_OS_WINDOWS) {
                        bool is_windows = settings_this_pass.subsystem_windows == Build_Meta_Setting_TRUE;
                        build_set_macro_from_meta(&lexer, macros, "subsystem", "WINDOWS_SUBSYSTEM", true, is_windows ? "WINDOWS_SUBSYSTEM_WINDOWS" : "WINDOWS_SUBSYSTEM_CONSOLE", &parse_ok);
                    }
                } else if (string_equals(token_data, S("link_libc"))) {
                    parse_ok = settings_this_pass.link_crt == Build_Meta_Setting_UNSET;
                    if (!parse_ok) build_log_error(&lexer, "you can't specify `link_libc` multiple times");

                    const char *error = "expected `link_libc = true/false`";
                    parse_ok = parse_ok && build_eat_token(&lexer, '=', error);
                    parse_ok = parse_ok && build_eat_token(&lexer, clex_Token_IDENTIFIER, error);

                    if (parse_ok) {
                        token_data = base_string_from_clex_data(lexer.token.data);
                        if (string_equals(token_data, S("true"))) {
                            settings_this_pass.link_crt = Build_Meta_Setting_TRUE;
                        } else if (string_equals(token_data, S("false"))) {
                            settings_this_pass.link_crt = Build_Meta_Setting_FALSE;
                        } else {
                            build_log_error(&lexer, "expected `true` or `false` in `META(link_libc = true/false)`, got `%S`", token_data);
                            parse_ok = false;
                        }
                    }

                    parse_ok = parse_ok && build_eat_token(&lexer, ')', "expected `)` to close `META(...)` directive");

                    bool links_crt = settings_this_pass.link_crt == Build_Meta_Setting_TRUE;
                    if (parse_ok && links_crt && target_os == BASE_OS_WASM) {
                        build_log_error(&lexer, "`META(link_libc = true)` is not possible on wasm, which has no libc");
                        parse_ok = false;
                    }

                    if (parse_ok) build_set_macro_from_meta(&lexer, macros, "link_libc", "LINK_CRT", true, links_crt ? "1" : "0", &parse_ok);
                    if (parse_ok && compiler == Build_Compiler_MSVC) {
                        bool uses_address_sanitiser = links_crt && build_mode == Build_Mode_DEBUG;
                        build_set_macro_from_meta(&lexer, macros, "link_libc", "__SANITIZE_ADDRESS__", uses_address_sanitiser, "1", &parse_ok);
                    }
                } else if (string_equals(token_data, S("link"))) {
                    parse_ok = build_eat_token(&lexer, clex_Token_STRING, "expected `META(link \"Library\")`");
                    String library = base_string_from_clex_data(lexer.token.data);

                    if (parse_ok && library.count == 0) {
                        build_log_error(&lexer, "link library name is empty");
                        parse_ok = false;
                    }

                    if (parse_ok) {
                        const char *library_cstring = cstring_from_string(scratch.arena, library);
                        bool is_already_linked = false;
                        for (u64 i = 0; i < link_libraries.count && !is_already_linked; i += 1) {
                            is_already_linked = cstring_equals_case_insensitive(link_libraries.items[i], library_cstring);
                        }
                        if (!is_already_linked) build_push_argument(&link_libraries, library_cstring);
                    }
                } else if (string_equals(token_data, S("compile_flag"))) {
                    parse_ok = build_eat_token(&lexer, clex_Token_STRING, "expected `META(compile_flag \"...\")`");
                    String flag = base_string_from_clex_data(lexer.token.data);

                    if (parse_ok && flag.count == 0) {
                        build_log_error(&lexer, "extra compile flag is empty string");
                        parse_ok = false;
                    }

                    if (parse_ok && build_flag_changes_preprocessor(flag)) {
                        // TODO(felix): Let compile flags define macros.
                        build_log_error(&lexer, "compile flag `%S` defines macros or sets the C standard, which `META(...)` does not support yet", flag);
                        parse_ok = false;
                    }

                    if (parse_ok) build_push_argument(&compiler_extra_flags, cstring_from_string(scratch.arena, flag));
                } else if (string_equals(token_data, S("link_flag"))) {
                    parse_ok = build_eat_token(&lexer, clex_Token_STRING, "expected `META(link_flag \"...\")`");
                    String flag = base_string_from_clex_data(lexer.token.data);

                    if (parse_ok && flag.count == 0) {
                        build_log_error(&lexer, "extra linker flag is empty string");
                        parse_ok = false;
                    }

                    if (parse_ok) build_push_argument(&linker_extra_flags, cstring_from_string(scratch.arena, flag));
                } else if (string_equals(token_data, S("compile_and_link_flag"))) {
                    parse_ok = build_eat_token(&lexer, clex_Token_STRING, "expected `META(compile_and_link_flag \"...\")`");
                    String flag = base_string_from_clex_data(lexer.token.data);

                    if (parse_ok && flag.count == 0) {
                        build_log_error(&lexer, "extra compile and link flag is empty string");
                        parse_ok = false;
                    }

                    if (parse_ok && build_flag_changes_preprocessor(flag)) {
                        // TODO(felix): Let compile flags define macros.
                        build_log_error(&lexer, "compile flag `%S` defines macros or sets the C standard, which `META(...)` does not support yet", flag);
                        parse_ok = false;
                    }

                    if (parse_ok) {
                        const char *as_cstring = cstring_from_string(scratch.arena, flag);
                        build_push_argument(&linker_extra_flags, as_cstring);
                        build_push_argument(&compiler_extra_flags, as_cstring);
                    }
                } else {
                    build_log_error(&lexer, "unsupported metaprogram directive '%S'", token_data);
                    parse_ok = false;
                }
            }
        }
        bool lexing_failed = parse_ok && lexer.token.kind != clex_Token_END_OK;
        if (lexing_failed) {
            const clex_Cursor *cursor = &lexer.stack[lexer.depth];
            const char *text_end = cursor->c;
            while (text_end < cursor->end && text_end - cursor->c < 40 && *text_end != '\n' && *text_end != '\r') text_end += 1;
            String text = string_from_pointers(cursor->c, text_end);
            build_log_error(&lexer, "%s: `%S`", lexer.error_message, text);
            parse_ok = false;
        }

        if (parse_ok && conditional_depth != 0) {
            build_log_error(&lexer, "%u `#if`s are missing their `#endif`", conditional_depth);
            parse_ok = false;
        }

        if (parse_ok) {
            assert(settings_from_earlier_passes.link_crt == Build_Meta_Setting_UNSET || settings_this_pass.link_crt == settings_from_earlier_passes.link_crt);
            assert(settings_from_earlier_passes.subsystem_windows == Build_Meta_Setting_UNSET || settings_this_pass.subsystem_windows == settings_from_earlier_passes.subsystem_windows);
        }

        bool link_crt_was_set_this_pass = settings_this_pass.link_crt != settings_from_earlier_passes.link_crt;
        bool subsystem_was_set_this_pass = settings_this_pass.subsystem_windows != settings_from_earlier_passes.subsystem_windows;
        bool another_pass_can_fix_errors = meta_in_unknown_group_count != 0 && (link_crt_was_set_this_pass || subsystem_was_set_this_pass);
        parsing = parse_ok && another_pass_can_fix_errors;

        bool has_final_errors = parse_ok && !parsing && meta_in_unknown_group_count != 0;
        if (has_final_errors && !collect_unknown_reasons) {
            for (u64 i = 0; i < meta_in_unknown_group_count; i += 1) {
                const Build_Meta_In_Unknown_Group *meta = &metas_in_unknown_groups[i];
                if (link_libc_meta_location == 0 && string_equals(meta->directive, S("link_libc"))) link_libc_meta_location = meta->location;
                if (subsystem_meta_location == 0 && string_equals(meta->directive, S("subsystem"))) subsystem_meta_location = meta->location;
            }
            collect_unknown_reasons = true;
            parsing = true;
        } else if (has_final_errors) {
            for (u64 i = 0; i < meta_in_unknown_group_count; i += 1) {
                const Build_Meta_In_Unknown_Group *meta = &metas_in_unknown_groups[i];
                bool sets_link_crt = string_equals(meta->directive, S("link_libc"));
                bool sets_subsystem = string_equals(meta->directive, S("subsystem"));

                bool sets_own_condition = false;
                for (Build_Unknown_Reason_Id reason = meta->unknown_reason; reason != 0; reason = macros->reasons.items[reason].cause) {
                    bool reason_is_link_crt = reason == link_crt_unset_reason || reason == address_sanitiser_unset_reason;
                    bool reason_is_subsystem = reason == subsystem_unset_reason;
                    sets_own_condition = sets_own_condition || (sets_link_crt && reason_is_link_crt) || (sets_subsystem && reason_is_subsystem);
                }

                const char *message = "`META(...)` is in an unknown group, so the metaprogram doesn't know if the compiler builds it";
                if (sets_own_condition) message = cstring_print(scratch.arena, "`META(%S)` sets the condition of its own group; this is an unrecoverable cycle", meta->directive);
                print("%s: error: %s\n", meta->location, message);
                for (Build_Unknown_Reason_Id reason = meta->unknown_reason; reason != 0; reason = macros->reasons.items[reason].cause) {
                    print("    because %s\n", macros->reasons.items[reason].description);
                }
            }
            parse_ok = false;
        }

        settings_from_earlier_passes = settings_this_pass;
    }

    if (parse_ok) {
        f64 parse_seconds = time_seconds_between_relative_timestamps(time_at_parse_start, time_relative_timestamp());
        print("Parsing took %.2lf seconds in %u pass%s.\n", parse_seconds, pass_count, pass_count > 1 ? "es" : "");
    }

    if (parse_ok && files_to_embed_count > 0) {
        object_Bundle_Flags flags = object_Bundle_READ;
        switch (target_os) {
            case BASE_OS_WINDOWS: flags |= object_Bundle_COFF; break;
            // TODO(felix): Handle iOS separately from iOS-simulator.
            case BASE_OS_IOS_DEVICE: flags |= object_Bundle_MACHO_IOS; break;
            case BASE_OS_IOS_SIMULATOR: flags |= object_Bundle_MACHO_IOS_SIMULATOR; break;
            case BASE_OS_MACOS: flags |= object_Bundle_MACHO_MACOS; break;
            case BASE_OS_WASM: flags |= object_Bundle_WASM; break;
            default: {
                log_error("`META(embed)` is not supported for this target");
                parse_ok = false;
            } break;
        }

        u64 entries_offset = sizeof(u64);
        u64 names_offset = entries_offset + files_to_embed_count * sizeof(Embedded_File_Entry);
        u64 table_size = names_offset;
        u64 terminator_size = 1;
        for (u64 i = 0; i < files_to_embed_count; i += 1) table_size += files_to_embed[i].name.count + terminator_size + files_to_embed[i].contents.count + terminator_size;
        if (table_size > UINT32_MAX) {
            log_error("embedded files total %llu bytes, but object files support at most %u", table_size, UINT32_MAX);
            parse_ok = false;
        }

        if (parse_ok) {
            u8 *table = arena_make(scratch.arena, size_t_from_u64(table_size), u8);
            memcpy(table, &files_to_embed_count, sizeof files_to_embed_count);

            u64 cursor = names_offset;
            for (u64 i = 0; i < files_to_embed_count; i += 1) {
                Build_Embedded_File *file = &files_to_embed[i];
                Embedded_File_Entry entry = { .name_offset = cursor };
                memcpy(table + cursor, file->name.data, file->name.count);
                cursor += file->name.count;
                table[cursor] = 0;
                cursor += terminator_size;

                entry.data_offset = cursor;
                entry.data_size = file->contents.count;
                memcpy(table + cursor, file->contents.data, file->contents.count);
                cursor += file->contents.count;
                table[cursor] = 0;
                cursor += terminator_size;

                memcpy(table + entries_offset + i * sizeof entry, &entry, sizeof entry);
            }
            assert(cursor == table_size);

            const char array_name[] = "embedded_files";
            u64 byte_count = 0;
            u8 *to_write = object_bundle(array_name, sizeof array_name - 1, table, (u32)table_size, 0, &byte_count, flags);
            assert(to_write == 0 && byte_count > 0);

            u8 *bytes = arena_make(scratch.arena, size_t_from_u64(byte_count), u8);
            to_write = object_bundle(array_name, sizeof array_name - 1, table, (u32)table_size, bytes, &byte_count, flags);

            const char *output_name = cstring_print(scratch.arena, "meta.generated.%s", object_extension);
            const char *output_in_build_folder = cstring_print(scratch.arena, "%s/%s", build_folder, output_name);
            parse_ok = to_write != 0 && os_write_entire_file(output_in_build_folder, bytes, byte_count);
            if (!parse_ok) log_error("failure writing the object file for embedded files to '%s'", output_in_build_folder);

            build_objects_push(&objects, (Build_Object){ .object_path = output_name });
        }
    }

    bool metaprogram_output_ok = parse_ok;
    if (metaprogram_output_ok && metaprogram_code.count > 0) {
        if (metaprogram_output_file.count == 0) {
            log_error("missing `META(%S)` followed by #include to designate codegen destination", generate_here_directive);
            metaprogram_output_ok = false;
        } else {
            const char *file = cstring_from_string(scratch.arena, metaprogram_output_file);
            metaprogram_output_ok = os_write_entire_file(file, metaprogram_code.data, metaprogram_code.count);
        }
    }

    build_objects_push(&objects, (Build_Object){ .code_path = c_file_path });

    bool link_crt = settings_from_earlier_passes.link_crt == Build_Meta_Setting_TRUE;
    if (settings_from_earlier_passes.link_crt == Build_Meta_Setting_UNSET) link_crt = !!(target_os & BASE_OS_ANY_APPLE);
    bool subsystem_is_windows = settings_from_earlier_passes.subsystem_windows != Build_Meta_Setting_FALSE;

    // TODO(felix): should be handled by metaprogram
    const char *include_paths[] = {
        cstring_print(scratch.arena, "-I%s", dependency_folder),
        cstring_print(scratch.arena, "-I%s", source_folder),
        cstring_print(scratch.arena, "-I..%c", path_separator),
        0,
    };

    Build_Linker linker = compiler == Build_Compiler_CLANG ? Build_Linker_CLANG : Build_Linker_MSVC;
    bool use_asan = link_crt && build_mode == Build_Mode_DEBUG;

    // NOTE(felix): MSVC and LLVM ship incompatible clang_rt.asan_dynamic-x86_64.dll, so the executable must find the one from its own compiler before any on PATH.
    if (use_asan && target_os == BASE_OS_WINDOWS) {
        String runtime_folder = {0};
        u32 query_exit_code = 1;
        switch (compiler) {
            case Build_Compiler_CLANG: {
                const char *query[] = { "clang", "-print-resource-dir", 0 };
                Os_Process_Result result = os_process_run(scratch.arena, query, 0, Os_Process_Flag_CAPTURE_OUTPUT);
                query_exit_code = result.exit_code;
                String resource_folder = result.output;
                while (resource_folder.count > 0 && ascii_is_whitespace(resource_folder.data[resource_folder.count - 1])) resource_folder.count -= 1;
                runtime_folder = string_print(scratch.arena, "%S\\lib\\windows", resource_folder);
            } break;
            case Build_Compiler_MSVC: {
                const char *query[] = { "where", "cl", 0 };
                Os_Process_Result result = os_process_run(scratch.arena, query, 0, Os_Process_Flag_CAPTURE_OUTPUT);
                query_exit_code = result.exit_code;
                String compiler_paths = result.output;
                u64 first_path_length = 0;
                while (first_path_length < compiler_paths.count && compiler_paths.data[first_path_length] != '\r' && compiler_paths.data[first_path_length] != '\n') first_path_length += 1;
                String first_compiler_path = string_range(compiler_paths, 0, first_path_length);
                runtime_folder = string_cut_last(first_compiler_path, '\\').head;
            } break;
            default: unreachable;
        }

        const char *runtime_name = "clang_rt.asan_dynamic-x86_64.dll";
        const char *runtime_source = cstring_print(scratch.arena, "%S\\%s", runtime_folder, runtime_name);
        const char *runtime_destination = cstring_print(scratch.arena, "%s\\%s", build_folder, runtime_name);

        bool read_ok = false;
        String runtime = query_exit_code == 0 ? os_read_entire_file(scratch.arena, runtime_source, &read_ok) : (String){0};
        bool copy_ok = read_ok && os_write_entire_file(runtime_destination, runtime.data, runtime.count);
        if (!copy_ok) log_error("unable to copy the address sanitiser runtime from '%s' to '%s'", runtime_source, runtime_destination);
    }

    Os_Process_Flags process_flags =
        Os_Process_Flag_PRINT_COMMAND_BEFORE_RUNNING |
        Os_Process_Flag_PRINT_EXIT_CODE |
        Os_Process_Flag_PRINT_EXECUTION_TIME;

    bool compile_ok = metaprogram_output_ok;
    for (u64 i = 0; compile_ok && i < objects.count; i += 1) {
        Build_Object *object = &objects.items[i];

        bool should_compile = object->code_path != 0;

        if (should_compile) {
            bool no_custom_object_path = object->object_path == 0;
            if (no_custom_object_path) {
                String code_path = string_from_cstring(object->code_path);
                String basename_with_path = string_cut_last(code_path, '.').head;
                String basename_no_path = string_cut_last(basename_with_path, path_separator).tail;

                object->object_path = cstring_print(scratch.arena, "%S.%s", basename_no_path, object_extension);
            }

            Build_Arguments compile = {0};

            build_push_arguments(&compile, build_compiler_initial_command[compiler]);

            build_push_arguments(&compile, compiler_extra_flags.items);

            // TODO(felix): should be handled by reading META() annotations
            if (target_os == BASE_OS_WASM) {
                assert(compiler == Build_Compiler_CLANG);

                const char *clang_wasm_flags[BUILD_FLAGS_MAX] = {
                    "--target=wasm32",
                    0,
                };

                build_push_arguments(&compile, clang_wasm_flags);
            }

            build_push_arguments(&compile, include_paths);
            build_push_argument(&compile, link_crt ? "-DLINK_CRT=1" : "-DLINK_CRT=0");
            build_push_argument(&compile, cstring_print(scratch.arena, "-DBASE_APP_NAME=\"%s\"", program_name));
            if (target_os == BASE_OS_WINDOWS) {
                build_push_argument(&compile, subsystem_is_windows ? "-DWINDOWS_SUBSYSTEM=WINDOWS_SUBSYSTEM_WINDOWS" : "-DWINDOWS_SUBSYSTEM=WINDOWS_SUBSYSTEM_CONSOLE");
            }

            if (!object->no_extra_errors) build_push_arguments(&compile, build_compiler_extra_errors[compiler]);
            build_push_arguments(&compile, build_compiler_disabled_errors[compiler]);

            build_push_arguments(&compile, build_compiler_mode_flags[build_mode][compiler]);
            build_push_argument(&compile, build_mode == Build_Mode_DEBUG ? "-DBUILD_DEBUG=1" : "-DBUILD_DEBUG=0");
            if (use_asan) build_push_argument(&compile, "-fsanitize=address");

            build_push_arguments(&compile, object->extra_flags);

            bool delete_pdb_first_because_msvc_incremental_is_broken = (target_os == BASE_OS_WINDOWS && compiler == Build_Compiler_MSVC);
            if (delete_pdb_first_because_msvc_incremental_is_broken) {
                String object_path = string_from_cstring(object->object_path);
                String object_basename = string_cut_last(object_path, '.').head;
                object_basename = string_cut_last(object_basename, path_separator).tail;

                const char *pdb_file = cstring_print(scratch.arena, "%S.pdb", object_basename);
                if (fs_exists(pdb_file)) {
                    ok = fs_remove_file(pdb_file);
                    if (!ok) log_internal("warning: failure removing old PDB '%s'", pdb_file);
                }
            }

            build_push_argument(&compile, object->code_path);

            const char *output = cstring_print(scratch.arena, "%s%s", build_compiler_out[compiler], object->object_path);
            build_push_argument(&compile, output);

            exit_code = os_process_run(scratch.arena, compile.items, build_folder, process_flags).exit_code;
            compile_ok = exit_code == 0;
        }
    }

    bool link_attempted = false;
    if (compile_ok) {
        Build_Arguments link = {0};

        build_push_arguments(&link, build_linker_initial_command[linker][target_os]);

        if (target_os == BASE_OS_WINDOWS) {
            const char *subsystem = subsystem_is_windows ? "windows" : "console";
            const char *entry = link_crt ? "mainCRTStartup" : "entrypoint";

            if (linker == Build_Linker_MSVC) {
                build_push_argument(&link, cstring_print(scratch.arena, "-subsystem:%s", subsystem));
                build_push_argument(&link, cstring_print(scratch.arena, "-entry:%s", entry));
                if (build_mode == Build_Mode_DEBUG) {
                    build_push_argument(&link, "-debug");
                    if (link_crt) build_push_argument(&link, "libucrtd.lib");
                } else {
                    build_push_argument(&link, "-opt:ref");
                    build_push_argument(&link, "-opt:icf");
                    if (link_crt) build_push_argument(&link, "libucrt.lib");
                }
            } else {
                build_push_argument(&link, cstring_print(scratch.arena, "-Wl,-subsystem:%s", subsystem));
                build_push_argument(&link, cstring_print(scratch.arena, "-Wl,-entry:%s", entry));
                if (build_mode == Build_Mode_DEBUG) build_push_argument(&link, "-g");
            }
        }

        if (linker == Build_Linker_CLANG && use_asan) build_push_argument(&link, "-fsanitize=address");
        if (target_os == BASE_OS_WASM && build_mode == Build_Mode_RELEASE) build_push_argument(&link, "-Wl,--strip-all");

        for (u64 i = 0; i < objects.count; i += 1) build_push_argument(&link, objects.items[i].object_path);

        const char *link_prefix = "";
        const char *link_suffix = "";
        switch (linker) {
            case Build_Linker_MSVC: link_suffix = ".lib"; break;
            case Build_Linker_CLANG: link_prefix = "-l"; break;
            default: unreachable;
        }
        for (u64 i = 0; i < link_libraries.count; i += 1) {
            const char *library = link_libraries.items[i];
            const char *to_push = cstring_print(scratch.arena, "%s%s%s", link_prefix, library, link_suffix);
            build_push_argument(&link, to_push);
        }

        build_push_arguments(&link, linker_extra_flags.items);

        const char *syntax = target_os == BASE_OS_WINDOWS && (linker == Build_Linker_MSVC) ? "-out:" : "-o";
        const char *extension = build_binary_extension[target_os];

        const char *output = 0;
        bool app_folder_ok = true;
        if (target_os & BASE_OS_ANY_APPLE) {
            const char *app_folder = cstring_print(scratch.arena, "%s%c%s.app", build_folder, path_separator, program_name);
            if (!fs_exists(app_folder)) {
                app_folder_ok = fs_make_folder(app_folder);
                if (!app_folder_ok) log_error("failure making folder '%s'", app_folder);
            }
            output = cstring_print(scratch.arena, "%s%s.app%c%s", syntax, program_name, path_separator, program_name);
        }
        else output = cstring_print(scratch.arena, "%s%s.%s", syntax, program_name, extension);
        build_push_argument(&link, output);

        if (app_folder_ok) {
            exit_code = os_process_run(scratch.arena, link.items, build_folder, process_flags).exit_code;
            link_attempted = true;
        } else exit_code = 1;

        if (target_os == BASE_OS_WASM && exit_code == 0) {
            const char *glue_path = cstring_print(scratch.arena, "%sbase%cbase_platform_wasm.js", &source_folder[3], path_separator);
            bool glue_ok = false;
            String glue = os_read_entire_file(scratch.arena, glue_path, &glue_ok);
            if (!glue_ok) log_error("failed reading '%s'", glue_path);

            bool glue_written = false;
            const char *glue_output_path = cstring_print(scratch.arena, "%s%c%s.js", build_folder, path_separator, program_name);
            if (glue_ok) {
                fs_remove_file(glue_output_path);
                glue_written = os_write_entire_file(glue_output_path, glue.data, glue.count);

                if (glue_written) print("wrote '%s'\n", glue_output_path);
                else print("unable to write '%s'\n", glue_output_path);
            }

            const char *page_path = cstring_print(scratch.arena, "%sbase%cbase_platform_wasm.html", &source_folder[3], path_separator);
            bool page_ok = false;
            String page = {0};
            if (glue_written) {
                page = os_read_entire_file(scratch.arena, page_path, &page_ok);
                if (!page_ok) log_error("failed reading '%s'", page_path);
            }

            bool html_ok = false;
            const char *html_output_path = cstring_print(scratch.arena, "%s%c%s.html", build_folder, path_separator, program_name);
            if (page_ok) {
                fs_remove_file(html_output_path);
                html_ok = os_write_entire_file(html_output_path, page.data, page.count);

                if (html_ok) print("wrote '%s'\n", html_output_path);
                else print("unable to write '%s'\n", html_output_path);
            }
            exit_code = !html_ok;
        }
    }

    if (link_attempted && (target_os & BASE_OS_ANY_IOS)) {
        ok = false;
        const char *bundle_identifier = 0;
        if (exit_code == 0) {
            const char *plist_format = STRINGIFY(
                <?xml version="1.0" encoding="UTF-8"?>
                <!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN"
                  "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
                <plist version="1.0">
                <dict>
                    <key>CFBundleName</key>               <string>%s</string>
                    <key>CFBundleDisplayName</key>        <string>%s</string>
                    <key>CFBundleExecutable</key>         <string>%s</string>
                    <key>CFBundleIdentifier</key>         <string>%s</string>
                    <key>CFBundleVersion</key>            <string>1</string>
                    <key>CFBundleShortVersionString</key> <string>1.0</string>
                    <key>CFBundlePackageType</key>        <string>APPL</string>
                    <key>MinimumOSVersion</key>           <string>16.0</string>
                    <key>UIDeviceFamily</key>             <array><integer>1</integer></array>
                    <key>UILaunchScreen</key>             <dict/>
                    <key>UISupportedInterfaceOrientations</key>
                    <array><string>UIInterfaceOrientationPortrait</string></array>
                    <key>CFBundleSupportedPlatforms</key>
                    <array><string>iPhoneSimulator</string></array>
                </dict>
                </plist>
            );

            // TODO(felix): Programmatically get user instead of hardcoding to "felix".
            bundle_identifier = cstring_print(scratch.arena, "com.felix.%c%s", program_name[0] | 0x20, &program_name[1]);
            String plist = string_print(scratch.arena, plist_format, program_name, program_name, program_name, bundle_identifier);

            const char *path = cstring_print(scratch.arena, "%s%c%s.app%cInfo.plist", build_folder, path_separator, program_name, path_separator);

            ok = os_write_entire_file(path, plist.data, plist.count);
            if (!ok) {
                log_error("failure writing '%s' (%llu bytes)", path, plist.count);
            } else print("Wrote %llu bytes to '%s'.\n", plist.count, path);
        }

        if (ok) {

        }

        if (ok) {
            if (target_os == BASE_OS_IOS_SIMULATOR) {
                print("You can run: xcrun simctl install booted %s%c%s.app && "
                    "xcrun simctl launch --terminate-running-process --console booted %s\n",
                    build_folder, path_separator, program_name, bundle_identifier
                );
            } else {
                assert(target_os == BASE_OS_IOS_DEVICE);
                print("You can run: UDID=<UDID>; xcrun devicectl device install app -d $UDID %s%c%s.app && "
                    "xcrun devicectl device process launch --terminate-existing --console -d $UDID %s",
                    build_folder, path_separator, program_name, bundle_identifier
                );
            }
        }

        exit_code = ok ? 0 : 1;
    }

    scratch_end(scratch);
    return exit_code;
}

static void app_frame_info_reset_end_of_frame(App_Frame_Info *frame) {
    frame->scroll = 0;
    memset(frame->mouse_clicked, 0, sizeof frame->mouse_clicked);
    memset(frame->key_pressed, 0, sizeof frame->key_pressed);
    frame->input_event_count = 0;
    frame->input_text_count = 0;
}

static void app_input_event_push(App_Frame_Info *frame, App_Key key, const char *text, u32 text_count) {
    enum { EVENT_TEXT_COUNT_MAX = 0xffff };
    u32 text_room = APP_INPUT_TEXT_CAPACITY - frame->input_text_count;
    u32 kept_text_count = MIN(text_count, MIN(text_room, (u32)EVENT_TEXT_COUNT_MAX));
    bool splits_codepoint = kept_text_count < text_count;
    while (splits_codepoint && kept_text_count > 0 && ((u8)text[kept_text_count] & 0xc0) == 0x80) kept_text_count -= 1;
    bool has_room = frame->input_event_count < APP_INPUT_EVENT_CAPACITY;
    bool is_empty_text = key == App_Key_NIL && kept_text_count == 0;
    if (has_room && !is_empty_text) {
        frame->input_events[frame->input_event_count] = (App_Input_Event){
            .key = key,
            .modifiers = app_modifiers_down(frame),
            .text_count = (u16)kept_text_count,
            .text_offset = frame->input_text_count,
        };
        frame->input_event_count += 1;
        if (kept_text_count > 0) memcpy(frame->input_text + frame->input_text_count, text, kept_text_count);
        frame->input_text_count += kept_text_count;
    }
}

static App_Modifiers app_modifiers_down(const App_Frame_Info *frame) {
    App_Modifiers modifiers = 0;
    if (frame->key_down[App_Key_CONTROL]) modifiers |= App_Modifier_CONTROL;
    if (frame->key_down[App_Key_SHIFT]) modifiers |= App_Modifier_SHIFT;
    if (frame->key_down[App_Key_ALT]) modifiers |= App_Modifier_ALT;
    if (frame->key_down[App_Key_SUPER]) modifiers |= App_Modifier_SUPER;
    return modifiers;
}

static void base_platform_reserve_frame_arena(Platform *platform) {
    bool app_start_didnt_allocate_from_platform_arenas = platform->persistent_arena->memory == 0 && platform->frame_arena->memory == 0;
    assert(app_start_didnt_allocate_from_platform_arenas);

    u64 frame_arena_reservation = platform->frame_arena_startup_reservation_in_bytes;
    if (frame_arena_reservation == 0) frame_arena_reservation = ARENA_DEFAULT_RESERVE_SIZE;
    *platform->frame_arena = arena_reserve(size_t_from_u64(frame_arena_reservation));
}

typedef struct {
    u64 key;
    u64 last_used_frame;
    u32 generation;
    u32 next_in_bucket;
    u32 older_slot;
    u32 newer_slot;
    bool is_used;
    bool is_keyed_by_content;
    bool must_not_be_evicted;
} GPU_Cache_Entry;

typedef struct {
    GPU_Cache_Entry *entries;
    u32 *first_slot_from_bucket;
    u32 exponent;
    u32 oldest_slot;
    u32 newest_slot;
} GPU_Cache;

static u32 gpu__cache_bucket(const GPU_Cache *cache, u64 key) {
    return (u32)(key ^ (key >> 32)) & ((1u << cache->exponent) - 1);
}

static u32 gpu__cache_find(const GPU_Cache *cache, u64 key, bool is_keyed_by_content) {
    u32 found_slot = 0;
    u32 slot = cache->first_slot_from_bucket[gpu__cache_bucket(cache, key)];
    while (slot != 0 && found_slot == 0) {
        const GPU_Cache_Entry *entry = &cache->entries[slot];
        if (entry->key == key && entry->is_keyed_by_content == is_keyed_by_content) found_slot = slot;
        slot = entry->next_in_bucket;
    }
    return found_slot;
}

static void gpu__cache_link_as_newest(GPU_Cache *cache, u32 slot) {
    GPU_Cache_Entry *entry = &cache->entries[slot];
    entry->older_slot = cache->newest_slot;
    entry->newer_slot = 0;
    if (cache->newest_slot != 0) cache->entries[cache->newest_slot].newer_slot = slot;
    else cache->oldest_slot = slot;
    cache->newest_slot = slot;
}

static void gpu__cache_unlink(GPU_Cache *cache, u32 slot) {
    GPU_Cache_Entry *entry = &cache->entries[slot];
    if (entry->older_slot != 0) cache->entries[entry->older_slot].newer_slot = entry->newer_slot;
    else cache->oldest_slot = entry->newer_slot;
    if (entry->newer_slot != 0) cache->entries[entry->newer_slot].older_slot = entry->older_slot;
    else cache->newest_slot = entry->older_slot;
}

static u32 gpu__cache_insert(GPU_Cache *cache, u64 key, bool is_keyed_by_content, u64 frame_index) {
    u32 slot = cache->oldest_slot;
    GPU_Cache_Entry *entry = &cache->entries[slot];
    assert(!entry->is_used);

    u32 bucket = gpu__cache_bucket(cache, key);
    entry->key = key;
    entry->last_used_frame = frame_index;
    entry->is_used = true;
    entry->is_keyed_by_content = is_keyed_by_content;
    entry->next_in_bucket = cache->first_slot_from_bucket[bucket];
    cache->first_slot_from_bucket[bucket] = slot;
    gpu__cache_unlink(cache, slot);
    gpu__cache_link_as_newest(cache, slot);
    return slot;
}

static GPU_Cache gpu__cache_make(Arena *persistent_arena, u32 exponent) {
    u32 capacity = 1u << exponent;
    GPU_Cache cache = {
        .entries = arena_make(persistent_arena, capacity + 1, GPU_Cache_Entry),
        .first_slot_from_bucket = arena_make(persistent_arena, capacity, u32),
        .exponent = exponent,
    };
    for (u32 slot = 1; slot <= capacity; slot += 1) gpu__cache_link_as_newest(&cache, slot);
    return cache;
}

static void gpu__cache_mark_used(GPU_Cache *cache, u32 slot, u64 frame_index) {
    GPU_Cache_Entry *entry = &cache->entries[slot];
    if (entry->last_used_frame != frame_index) {
        gpu__cache_unlink(cache, slot);
        gpu__cache_link_as_newest(cache, slot);
        entry->last_used_frame = frame_index;
    }
}

static u32 gpu__cache_oldest_evictable_slot(const GPU_Cache *cache) {
    u32 slot = cache->oldest_slot;
    while (slot != 0 && (!cache->entries[slot].is_used || cache->entries[slot].must_not_be_evicted)) slot = cache->entries[slot].newer_slot;
    return slot;
}

#define GPU_MAX_MESHES_EXPONENT 12
#define GPU_MAX_SHADERS_EXPONENT 8
#define GPU_MAX_TEXTURES_EXPONENT 10
#define GPU_ID_SLOT_BITS 20
#define GPU_ID_GENERATION_MASK ((1u << (32 - GPU_ID_SLOT_BITS)) - 1)
_Static_assert(GPU_MAX_MESHES_EXPONENT < GPU_ID_SLOT_BITS && GPU_MAX_SHADERS_EXPONENT < GPU_ID_SLOT_BITS && GPU_MAX_TEXTURES_EXPONENT < GPU_ID_SLOT_BITS, "every cache slot fits in an Id");
static void gpu__cache_remove(GPU_Cache *cache, u32 slot) {
    GPU_Cache_Entry *entry = &cache->entries[slot];

    u32 *link = &cache->first_slot_from_bucket[gpu__cache_bucket(cache, entry->key)];
    while (*link != slot) link = &cache->entries[*link].next_in_bucket;
    *link = entry->next_in_bucket;

    gpu__cache_unlink(cache, slot);
    entry->older_slot = 0;
    entry->newer_slot = cache->oldest_slot;
    if (cache->oldest_slot != 0) cache->entries[cache->oldest_slot].older_slot = slot;
    else cache->newest_slot = slot;
    cache->oldest_slot = slot;
    entry->is_used = false;
    entry->generation = (entry->generation + 1) & GPU_ID_GENERATION_MASK;
}

static u32 gpu__id_from_slot(const GPU_Cache *cache, u32 slot) {
    return (cache->entries[slot].generation << GPU_ID_SLOT_BITS) | slot;
}

static u32 gpu__slot_from_id(const GPU_Cache *cache, u32 id, bool *ok) {
    u32 slot = id & ((1u << GPU_ID_SLOT_BITS) - 1);
    u32 generation = id >> GPU_ID_SLOT_BITS;
    u32 capacity = 1u << cache->exponent;

    bool slot_is_in_range = slot != 0 && slot <= capacity;
    u32 checked_slot = slot_is_in_range ? slot : 0;
    const GPU_Cache_Entry *entry = &cache->entries[checked_slot];
    bool is_valid = slot_is_in_range && entry->is_used && entry->generation == generation;

    *ok = is_valid;
    return is_valid ? slot : 0;
}

#define UI_ASSERT assert
#define UI_VSNPRINTF small_vsnprintf
#define ui_size_t size_t
#define UI_IMPLEMENTATION
#include "base/ui.h"

static struct {
    Icon_Id check_mark;
    Icon_Id cross;
    Icon_Id gear;
    Icon_Id magnifier;
    Icon_Id minus;
    Icon_Id plus;
    Icon_Id slider_knob_pointed;
    Icon_Id slider_knob_pointed_outline;
    Icon_Id spinner_spoke;
    Icon_Id title_bar_close;
    Icon_Id title_bar_maximise;
    Icon_Id title_bar_minimise;
    Icon_Id title_bar_restore;
    Icon_Id triangle;
} base_ui_icons;

#define BASE_UI_THEME_PRESET_2013 \
    .colors[0] = { \
        .background_color = 0xecececff, \
        .foreground_color = 0x000000ff, \
        .accent_color = 0x3d8ef0ff, \
        .content_color = 0xffffffff, \
        .control_color = 0xffffffff, \
        .chrome_lightness_offset = 0, \
        .contrast = 1.f, \
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0, \
    }, \
    .colors[1] = { \
        .background_color = 0x353535ff, \
        .foreground_color = 0xe2e2e2ff, \
        .accent_color = 0x3a7bd8ff, \
        .content_color = 0x262626ff, \
        .control_color = 0x4a4a4aff, \
        .chrome_lightness_offset = 0.09f, \
        .contrast = 1.f, \
        .textured_highlight_below_color = 0xffffff1f, .textured_highlight_top_color = 0, .material_highlight_top_color = 0, \
    }, \
    .style.tones[BASE_UI_COLOR_INDEX(accent_text_color)] = { .position = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_border_color)] = { .position = 0.2345f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_color)] = { .position = 0.4228f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_pressed_color)] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_border_color)] = { .position = 0.4274f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_color)] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_disabled_color)] = { .position = 0.0257f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_pressed_color)] = { .position = 0.1836f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(check_mark_color)] = { .position = 0.7804f, .chroma = 0.364f }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_bottom_color)] = { .position = 0.0992f, .chroma = 0.386f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_separator_color)] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_separator_sorted_color)] = { .position = -0.0783f, .chroma = 0.548f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_top_color)] = { .position = 0.0104f, .chroma = 0.167f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_top_pressed_color)] = { .position = 0.0688f, .chroma = 0.253f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_bottom_color)] = {0}, \
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_line_color)] = { .position = 0.1802f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_top_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(combo_box_divider_color)] = { .position = 0.3283f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(combo_box_field_color)] = { .position = 0.5f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(search_field_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_border_color)] = { .position = 0.3283f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_disabled_border_color)] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_disabled_color)] = { .position = 0.5281f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_pressed_color)] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(disabled_text_color)] = { .position = 0.2517f }, \
    .style.tones[BASE_UI_COLOR_INDEX(disclosure_triangle_color)] = { .position = 0.4293f }, \
    .style.tones[BASE_UI_COLOR_INDEX(disclosure_triangle_pressed_color)] = { .position = 0.7328f }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_close_hovered_color)] = { .position = 1.f, .transparency = 0.851f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_close_text_color)] = { .position = 0.59f }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_bottom_color)] = { .position = 0.1468f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_text_color)] = { .position = 0.6595f }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_top_color)] = { .position = 0.1038f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_separator_color)] = { .position = 0.3178f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_text_color)] = { .position = 0.5233f }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_add_text_color)] = { .position = 0.5233f }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_add_text_pressed_color)] = { .position = 0.7328f }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_bottom_color)] = { .position = 0.2482f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_top_color)] = { .position = 0.1668f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(emboss_highlight_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT, .transparency = 0.298f }, \
    .style.tones[BASE_UI_COLOR_INDEX(emboss_shadow_color)] = { .position = 1.f, .transparency = 0.722f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(focus_ring_color)] = { .position = 0.3164f, .chroma = 1.004f }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_color)] = { .position = 0.2414f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_color)] = { .position = 0.26f, .chroma = 0.156f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_bottom_color)] = { .position = -0.2416f, .chroma = 0.557f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_pressed_bottom_color)] = { .position = -0.1102f, .chroma = 0.762f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_pressed_top_color)] = { .position = -0.3154f, .chroma = 0.397f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_top_color)] = { .position = 0.03f, .chroma = 0.228f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_unchecked_bottom_color)] = {0}, \
    .style.tones[BASE_UI_COLOR_INDEX(list_background_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_border_color)] = { .position = 0.1702f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_insertion_circle_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_insertion_color)] = { .position = 0.1108f, .chroma = 0.981f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_bottom_color)] = { .position = 0.0467f, .chroma = 0.791f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_top_color)] = { .position = -0.1420f, .chroma = 0.6f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(text_selection_color)] = { .position = 0.3f, .chroma = 0.45f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_stripe_color)] = { .position = 0.5081f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.037f }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_bottom_color)] = { .position = 0.0321f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_color)] = { .position = 0.5807f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_line_color)] = { .position = 0.1937f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_border_color)] = { .position = 0.1836f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_color)] = { .position = 0.7383f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_highlight_color)] = { .position = 0.0000f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_separator_color)] = { .position = 0.0289f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_shadow_color)] = { .position = 1.f, .transparency = 0.651f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_stripe_dark_color)] = { .position = -0.1821f, .chroma = 0.616f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_stripe_light_color)] = { .position = 0.0095f, .chroma = 0.184f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_border_color)] = { .position = 0.262f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_bottom_color)] = { .position = 0.3701f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_top_color)] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(radio_button_dot_color)] = { .position = 0.7463f }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_border_color)] = { .position = 0.1635f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_color)] = { .position = 0.016f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_icon_color)] = { .position = 0.5233f }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_pressed_color)] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_border_color)] = { .position = 0.1802f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_bottom_color)] = { .position = 0.7907f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_top_color)] = { .position = 0.1269f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(secondary_text_color)] = { .position = 0.37f }, \
    .style.tones[BASE_UI_COLOR_INDEX(selection_disabled_border_color)] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(selection_disabled_color)] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(selection_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(separator_dark_color)] = { .position = 0.1534f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(separator_light_color)] = { .position = 0.6858f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_tick_color)] = { .position = 0.3964f }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_tick_disabled_color)] = { .position = 0.1435f }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_border_color)] = { .position = 0.2089f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_border_disabled_color)] = { .position = 0.0906f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_bottom_color)] = { .position = 0.0456f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_disabled_bottom_color)] = { .position = 0.0128f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_disabled_top_color)] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_shadow_color)] = { .position = 0.4218f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_top_color)] = { .position = 0.3378f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(split_divider_color)] = { .position = 0.1971f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_border_color)] = { .position = 0.187f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_color)] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_pressed_color)] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_border_color)] = { .position = 0.1368f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_color)] = { .position = 0.0289f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(text_color)] = { .position = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_border_color)] = { .position = 0.3142f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_color)] = {0}, \
    .style.tones[BASE_UI_COLOR_INDEX(window_shadow_color)] = { .position = 1.f, .transparency = 0.471f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_title_bar_line_color)] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_title_color)] = { .position = 0.5544f }, \
    .style.tones[BASE_UI_COLOR_INDEX(title_bar_close_button_hovered_color)] = { .position = 0.09f, .chroma = 1.f, .tint = Base_UI_Tint_SIGNAL, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 0] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 1] = { .position = 0.1108f, .chroma = 0.981f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 0] = { .position = 0.0192f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 1] = { .position = -0.2550f, .chroma = 0.577f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(push_button_border_color)] = { .position = 0.2724f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(push_button_pressed_text_color)] = { .position = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_textured_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_border_color)] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_top_color)] = { .position = 0.0096f, .is_chrome = true, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_bottom_color)] = { .position = 0.1802f, .is_chrome = true, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_line_color)] = { .position = 0.4478f, .is_chrome = true, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_title_inactive_color)] = { .position = 0.2967f }, \
    .style.tones[BASE_UI_COLOR_INDEX(toolbar_line_color)] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(source_list_top_color)] = { .position = 0.0364f, .chroma = 0.063f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(source_list_bottom_color)] = { .position = 0.0637f, .chroma = 0.077f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_background_color)] = { .position = 0.7907f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_text_color)] = { .position = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_border_color)] = { .position = 0.1668f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_shadow_color)] = { .position = 1.f, .transparency = 0.8f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_color)] = { .position = -0.1464f, .chroma = 0.607f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_color)] = { .position = 0.0539f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_top_color)] = { .position = 0.2932f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_bottom_color)] = { .position = 0.3711f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_top_color)] = { .position = 0.1934f, .chroma = 0.293f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_bottom_color)] = { .position = 0.2505f, .chroma = 0.317f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_top_color)] = { .position = 0.2482f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_bottom_color)] = { .position = 0.3248f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_top_color)] = { .position = 0.3726f, .chroma = 0.164f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_bottom_color)] = { .position = 0.4185f, .chroma = 0.176f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(textured_top_color)] = { .position = 0.0298f, .is_chrome = true, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(textured_bottom_color)] = { .position = 0.2016f, .is_chrome = true, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(textured_border_color)] = { .position = 0.4376f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(segment_divider_color)] = { .position = 0.2311f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_color)] = { .position = -0.1802f, .chroma = 0.586f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.neutral_color)] = { .position = 0.2118f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.neutral_border_top_color)] = { .position = 0.4966f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.neutral_border_bottom_color)] = { .position = 0.4739f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_border_top_color)] = { .position = 0.4749f, .chroma = 1.09f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_border_bottom_color)] = { .position = 0.4777f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_thumb_color)] = { .position = -0.0925f, .chroma = 1.014f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_thumb_border_color)] = { .position = 0.2890f, .chroma = 1.122f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_color)] = { .position = 0.2932f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_top_color)] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_bottom_color)] = { .position = 0.3178f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_color)] = { .position = 0.3783f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_border_top_color)] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_border_bottom_color)] = { .position = 0.3928f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_color)] = { .position = 0.1490f, .chroma = 1.399f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.neutral_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.neutral_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.neutral_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_top_color)] = { .position = 0.0334f, .chroma = 1.034f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_bottom_color)] = { .position = 0.2093f, .chroma = 1.43f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.accent_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_color)] = { .position = 0.016f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_top_color)] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_bottom_color)] = { .position = 0.0515f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.accent_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.accent_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.menu.accent_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.menu.neutral_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.menu.neutral_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.menu.neutral_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.menu.accent_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.menu.accent_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.accent_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.neutral_color)] = { .position = 0.7383f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.neutral_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.neutral_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.accent_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.accent_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.accent_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_color)] = { .position = 0.0874f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_border_top_color)] = { .position = 0.1501f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_border_bottom_color)] = { .position = 0.0321f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.accent_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.accent_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK }, \
    .style.materials.control = { \
        .corner_radius = 4.f, \
        .opacity = 1.f, \
        .gloss = 1.57f, \
        .gloss_at_middle = 0.29f, \
        .gloss_height = 0.5f, \
        .accent_gloss_scale = 0.36f, \
        .caustic = 1.f, \
        .caustic_start = 0.88f, \
        .accent_caustic = 0.58f, \
        .accent_caustic_start = 0.55f, \
        .border = 1.f, \
        .border_width = 0.56f, \
        .shadow = 1.55f, \
        .default_pulse = 1.f, \
        .checked_lightening = 0.18f, \
        .popup_triangles = true, \
        .divider_inset = 3.f, \
    }, \
    .style.materials.scroll_bar = { \
        .opacity = 1.f, \
        .gloss = 0.41f, \
        .gloss_at_middle = 0.55f, \
        .gloss_inset = 1.f, \
        .gloss_height = 0.37f, \
        .accent_gloss_scale = 1.f, \
        .body_darkening = 0.16f, \
        .caustic = 0.59f, \
        .accent_caustic = 0.59f, \
        .border = 1.f, \
        .border_width = 0.97f, \
        .shadow = 1.4f, \
        .press_turns_accent = 1.f, \
        .default_pulse = 1.f, \
        .checked_lightening = 0.2f, \
        .popup_cap = Base_UI_Popup_Cap_ACCENT_FLUSH, \
        .popup_triangles = true, \
    }, \
    .style.materials.inset = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
        .caustic = 0.03f, \
        .accent_caustic = 0.03f, \
        .inner_shadow = 0.34f, \
        .inner_shadow_from_sides = 0.27f, \
        .inner_shadow_size = 2.26f, \
        .bottom_light = 0.37f, \
        .bottom_light_size = 1.76f, \
        .border = 1.f, \
        .border_width = 0.51f, \
    }, \
    .style.materials.textured_inset = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
        .caustic = 0.11f, \
        .accent_caustic = 0.11f, \
        .inner_shadow = 0.21f, \
        .inner_shadow_from_sides = 0.59f, \
        .inner_shadow_size = 2.23f, \
        .bottom_light = 0.5f, \
        .bottom_light_size = 0.9f, \
        .border = 1.f, \
        .border_width = 0.8f, \
    }, \
    .style.materials.selection = { \
        .opacity = 1.f, \
        .gloss = 0.27f, \
        .gloss_height = 1.f, \
        .accent_gloss_scale = 1.f, \
        .border = 1.f, \
        .border_width = 1.f, \
        .border_is_horizontal_only = true, \
    }, \
    .style.materials.panel = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
        .inner_shadow = 0.27f, \
        .inner_shadow_from_sides = 0.08f, \
        .inner_shadow_size = 1.45f, \
        .border = 1.f, \
        .border_width = 0.67f, \
        .border_sides_are_constant = true, \
        .border_side_blend = 0.5f, \
    }, \
    .style.materials.menu = { \
        .opacity = 1.f, \
    }, \
    .style.materials.scroll_trough = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
        .caustic = 0.15f, \
        .accent_caustic = 0.15f, \
        .inner_shadow = 0.23f, \
        .inner_shadow_from_sides = 1.f, \
        .inner_shadow_size = 3.4f, \
        .bottom_light = -0.11f, \
        .bottom_light_size = 0.56f, \
    }, \
    .style.materials.scroll_arrow = { \
        .opacity = 1.f, \
        .gloss = 0.41f, \
        .gloss_at_middle = 1.2f, \
        .gloss_height = 0.45f, \
        .accent_gloss_scale = 1.f, \
        .edge_depth = 0.2f, \
        .caustic = 1.f, \
        .accent_caustic = 1.f, \
        .border = 1.f, \
        .border_width = 1.f, \
        .border_is_horizontal_only = true, \
    }, \
    .style.metrics = { \
        .font_size = 13.f, \
        .small_font_size = 12.f, \
        .menu_font_size = 14.f, \
        .focus_ring_width = 2.f, \
        .push_button_minimum_width = 68.f, \
        .bezel_gradient_padding = 6.f, \
        .bezel_none_popup_padding_left = 14.f, \
        .bezel_none_popup_padding_right = 2.f, \
        .bezel_textured_radius = 3.f, \
        .checkbox_size = 14.f, \
        .checkbox_radius = 3.f, \
        .checkbox_label_gap = 6.f, \
        .checkbox_padding_vertical = 2.f, \
        .checkbox_padding_right = 4.f, \
        .radio_button_size = 16.f, \
        .radio_button_inset = 2.f, \
        .radio_button_dot_size = 6.f, \
        .radio_button_label_gap = 6.f, \
        .radio_button_label_gap_below = 4.f, \
        .radio_button_padding_horizontal = 2.f, \
        .radio_button_padding_vertical = 1.f, \
        .radio_button_stack_gap = 4.f, \
        .column_header_padding_left = 5.f, \
        .column_header_gap = 2.f, \
        .column_header_sort_arrow_width = 7.f, \
        .column_header_sort_arrow_height = 6.f, \
        .column_header_sort_arrow_padding = 4.f, \
        .column_headers_height = 16.f, \
        .column_minimum_width = 16.f, \
        .column_resize_handle_width = 6.f, \
        .list_row_padding_horizontal = 8.f, \
        .source_list_header_font_size = 11.f, \
        .source_list_header_padding_left = 9.f, \
        .source_list_header_padding_top = 9.f, \
        .source_list_header_padding_bottom = 3.f, \
        .list_row_padding_vertical = 3.f, \
        .list_row_gap = 6.f, \
        .list_stripe_height = 18.f, \
        .disclosure_padding_left = 2.f, \
        .disclosure_padding_right = 4.f, \
        .disclosure_padding_vertical = 1.f, \
        .disclosure_gap = 5.f, \
        .disclosure_radius = 3.f, \
        .disclosure_triangle_breadth = 7.f, \
        .disclosure_triangle_length = 5.f, \
        .disclosure_triangle_room = 10.f, \
        .document_tab_padding = 20.f, \
        .document_tab_close_size = 14.f, \
        .document_tab_close_offset = 5.f, \
        .document_tab_cross_size = 7.f, \
        .document_tabs_height = 20.f, \
        .document_tabs_add_width = 24.f, \
        .document_tabs_plus_size = 9.f, \
        .popup_row_gap = 6.f, \
        .popup_row_padding_along = 1.f, \
        .popup_row_padding_across = 20.f, \
        .popup_button_padding_left = 10.f, \
        .popup_button_padding_right = 26.f, \
        .popup_button_gap = 6.f, \
        .popup_cap_width = 19.f, \
        .popup_cap_inset = 2.5f, \
        .popup_arrow_width = 4.5f, \
        .popup_arrow_height = 3.5f, \
        .pull_down_arrow_width = 5.f, \
        .pull_down_arrow_height = 4.f, \
        .popup_arrow_gap = 2.f, \
        .popup_arrow_area_width = 18.f, \
        .popup_arrow_inset_when_left = 3.f, \
        .combo_box_button_padding_right = 18.f, \
        .combo_box_field_padding_left = 3.f, \
        .combo_box_field_gap = 4.f, \
        .text_field_padding_horizontal = 3.f, \
        .text_field_padding_vertical = 2.f, \
        .menu_padding_vertical = 4.f, \
        .menu_radius = 5.f, \
        .menu_shadow_offset = 4.f, \
        .menu_shadow_blur = 16.f, \
        .menu_scroll_arrow_length = 6.f, \
        .menu_scroll_arrow_breadth = 7.f, \
        .menu_bar_height = 22.f, \
        .menu_bar_title_inset = 10.f, \
        .menu_bar_title_padding = 9.f, \
        .menu_row_padding_left = 6.f, \
        .menu_row_padding_right = 14.f, \
        .menu_row_padding_vertical = 1.f, \
        .menu_check_column_width = 14.f, \
        .menu_check_mark_width = 9.f, \
        .menu_check_mark_height = 10.f, \
        .menu_shortcut_gap = 28.f, \
        .menu_separator_padding = 5.f, \
        .menu_submenu_overlap = 4.f, \
        .menu_submenu_arrow_size = 8.f, \
        .tab_toolbar_padding_horizontal = 8.f, \
        .tab_toolbar_padding_top = 4.f, \
        .tab_toolbar_padding_bottom = 3.f, \
        .tab_toolbar_gap = 2.f, \
        .tab_toolbar_radius = 4.f, \
        .tab_view_padding_top = 1.f, \
        .tab_view_radius = 4.f, \
        .tab_view_content_padding = 20.f, \
        .group_box_padding = 20.f, \
        .form_label_gap = 8.f, \
        .form_label_gap_above = 8.f, \
        .segment_padding_horizontal = 10.f, \
        .help_tag_offset_below_mouse = 20.f, \
        .slider_readout_offset_above = 22.f, \
        .slider_width = 200.f, \
        .slider_knob_size = 20.f, \
        .slider_track_height = 5.f, \
        .slider_track_border_width = 0.5f, \
        .slider_tick_area_height = 8.f, \
        .slider_tick_gap = 2.f, \
        .slider_tick_length = 5.f, \
        .slider_pointed_knob_width = 15.f, \
        .slider_pointed_knob_height = 17.f, \
        .slider_pointed_knob_rise = 5.f, \
        .split_divider_handle_size = 7.f, \
        .scroll_bar_thickness = 15.f, \
        .scroll_thumb_inset_along = 1.f, \
        .scroll_thumb_inset_across = 1.f, \
        .scroll_thumb_minimum_length = 18.f, \
        .scroll_arrow_icon_length = 5.5f, \
        .scroll_arrow_icon_breadth = 7.f, \
        .stepper_width = 15.f, \
        .stepper_height = 24.f, \
        .stepper_arrow_width = 5.f, \
        .stepper_arrow_height = 3.5f, \
        .spinner_size = 16.f, \
        .switch_width = 38.f, \
        .switch_height = 22.f, \
        .switch_knob_inset = 1.5f, \
        .progress_bar_height = 12.f, \
        .progress_bar_radius = 4.f, \
        .window_radius = 5.f, \
        .window_shadow_offset = 11.f, \
        .window_shadow_blur = 24.f, \
        .window_shadow_spread = 5.5f, \
        .window_resize_grab_outside = 7.f, \
        .window_resize_grab_inside = 4.f, \
        .window_title_bar_padding_horizontal = 8.f, \
        .window_title_bar_padding_vertical = 5.f, \
        .window_close_button_size = 16.f, \
        .window_close_glyph_size = 7.f, \
        .title_bar_height = 22.f, \
        .title_bar_button_width = 32.f, \
        .title_bar_glyph_size = 10.f, \
        .toolbar_padding_horizontal = 8.f, \
        .toolbar_padding_top = 2.f, \
        .toolbar_padding_bottom = 9.f, \
        .toolbar_gap = 8.f, \
        .toolbar_pull_down_padding_left = 8.f, \
        .toolbar_pull_down_padding_right = 16.f, \
        .window_content_padding_horizontal = 20.f, \
        .window_content_padding_top = 16.f, \
        .window_content_padding_bottom = 20.f, \
        .window_content_gap = 16.f, \
    },

#if COMPILER_CLANG
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Winitializer-overrides"
#endif
static const Base_UI_Theme_Preset base_ui_theme_preset_2013 = {
    BASE_UI_THEME_PRESET_2013
};

static const Base_UI_Theme_Preset base_ui_theme_preset_2009 = {
    BASE_UI_THEME_PRESET_2013
    .colors[0] = {
        .background_color = 0xecececff,
        .foreground_color = 0x000000ff,
        .accent_color = 0x3d8ef0ff,
        .content_color = 0xffffffff,
        .control_color = 0xffffffff,
        .chrome_lightness_offset = -0.068f,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .colors[1] = {
        .background_color = 0x3c3c3cff,
        .foreground_color = 0xe0e0e0ff,
        .accent_color = 0x3a7fd8ff,
        .content_color = 0x2a2a2aff,
        .control_color = 0x6a6a6aff,
        .chrome_lightness_offset = -0.068f,
        .contrast = 1.f,
        .textured_highlight_below_color = 0, .textured_highlight_top_color = 0xffffff45, .material_highlight_top_color = 0,
    },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_bottom_color)] = { .position = 0.1861f, .chroma = 0.856f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_top_color)] = { .position = -0.0862f, .chroma = 0.609f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_border_color)] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 1] = { .position = -0.0051f, .chroma = 0.678f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_text_color)] = { .position = 1.f },
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_textured_text_color)] = { .position = 1.f },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_top_color)] = { .position = 0.0185f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_bottom_color)] = { .position = 0.1522f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_line_color)] = { .position = 0.4667f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(source_list_top_color)] = { .position = 0.0287f, .chroma = 0.063f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(source_list_bottom_color)] = { .position = 0.0287f, .chroma = 0.063f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_color)] = { .position = -0.3104f, .chroma = 0.551f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_color)] = { .position = 0.0149f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_top_color)] = { .position = 0.4966f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_bottom_color)] = { .position = 0.4966f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_top_color)] = { .position = 0.4921f, .chroma = 1.097f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_bottom_color)] = { .position = 0.4777f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_top_color)] = { .position = 0.3532f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_bottom_color)] = { .position = 0.4739f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_top_color)] = { .position = 0.3935f, .chroma = 0.891f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_bottom_color)] = { .position = 0.4739f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_top_color)] = { .position = 0.0030f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_bottom_color)] = { .position = 0.2174f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_border_color)] = { .position = 0.5614f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(segment_divider_color)] = { .position = 0.5349f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_color)] = { .position = -0.3104f, .chroma = 0.551f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_color)] = { .position = -0.3104f, .chroma = 0.551f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_top_color)] = { .position = 0.4921f, .chroma = 1.097f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_bottom_color)] = { .position = 0.4777f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_top_color)] = { .position = 0.4921f, .chroma = 1.097f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_bottom_color)] = { .position = 0.4777f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_color)] = { .position = 0.1703f, .chroma = 1.408f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_top_color)] = { .position = 0.0443f, .chroma = 1.018f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_bottom_color)] = { .position = 0.2273f, .chroma = 1.432f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_top_color)] = { .position = 0.214f, .ink = Base_UI_Ink_BLACK },
    .style.materials.control = {
        .opacity = 1.f,
        .gloss = 1.1f,
        .gloss_at_middle = 0.52f,
        .gloss_inset = 1.f,
        .gloss_height = 0.37f,
        .accent_gloss_scale = 0.5f,
        .body_darkening = 0.11f,
        .caustic = 1.f,
        .accent_caustic = 0.5f,
        .accent_caustic_start = 0.41f,
        .border = 1.f,
        .border_width = 0.6f,
        .shadow = 2.45f,
        .press_turns_accent = 1.f,
        .default_pulse = 1.f,
        .checked_lightening = 0.1f,
        .popup_cap = Base_UI_Popup_Cap_ACCENT_FLUSH,
        .popup_triangles = true,
    },
    .style.materials.inset = {
        .opacity = 1.f,
        .gloss = 0.55f,
        .gloss_at_middle = 0.26f,
        .gloss_inset = 1.f,
        .gloss_height = 0.37f,
        .accent_gloss_scale = 0.5f,
        .body_darkening = 0.11f,
        .caustic = 0.5f,
        .accent_caustic = 0.5f,
        .accent_caustic_start = 0.41f,
        .border = 1.f,
        .border_width = 0.6f,
        .shadow = 0,
        .press_turns_accent = 1.f,
        .default_pulse = 1.f,
        .checked_lightening = 0.1f,
        .popup_cap = Base_UI_Popup_Cap_ACCENT_FLUSH,
        .popup_triangles = true,
        .caustic_start = 0.41f,
        .coloured_shadow = 0,
        .hover_lightening = 0,
    },
    .style.materials.selection = {
        .opacity = 1.f,
        .gloss = 0.28f,
        .gloss_height = 1.f,
        .accent_gloss_scale = 1.f,
        .border = 1.f,
        .border_width = 1.f,
        .border_is_horizontal_only = true,
    },
    .style.materials.panel = {
        .opacity = 1.f,
        .accent_gloss_scale = 1.f,
        .inner_shadow = 0.67f,
        .inner_shadow_from_sides = 0.1f,
        .inner_shadow_size = 0.83f,
        .border = 1.f,
        .border_width = 1.f,
        .border_sides_are_constant = true,
        .border_side_blend = 0.6f,
    },
};

static const Base_UI_Theme_Preset base_ui_theme_preset_glassy_glossy = {
    BASE_UI_THEME_PRESET_2013
    .colors[0] = {
        .background_color = 0xf2f2f5ff,
        .foreground_color = 0x000000ff,
        .accent_color = 0x3682f3ff,
        .content_color = 0xffffffff,
        .control_color = 0xffffffff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .colors[1] = {
        .background_color = 0x2a2a2dff,
        .foreground_color = 0xebebefff,
        .accent_color = 0x3a8cf6ff,
        .content_color = 0x1c1c1fff,
        .control_color = 0x56565cff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0, .textured_highlight_top_color = 0xffffff45, .material_highlight_top_color = 0,
    },
    .style.tones[BASE_UI_COLOR_INDEX(accent_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_border_color)] = { .position = 0.2495f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_color)] = { .position = 0.1356f, .ink = Base_UI_Ink_CONTROL },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_pressed_color)] = { .position = 0.0957f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_border_color)] = { .position = 0.4273f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_color)] = { .position = 0.0957f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_disabled_color)] = { .position = 0.0448f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_pressed_color)] = { .position = 0.1997f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(check_mark_color)] = { .position = 0.7847f, .chroma = 0.327f },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_bottom_color)] = { .position = 0.0193f, .chroma = 0.115f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_separator_color)] = { .position = 0.0687f, .chroma = 0.036f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_separator_sorted_color)] = { .position = 0.1433f, .chroma = 0.28f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_top_color)] = { .position = 0.3452f, .ink = Base_UI_Ink_CONTROL, .chroma = 0.055f },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_top_pressed_color)] = { .position = 0.0415f, .chroma = 0.147f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_line_color)] = { .position = 0.0875f, .chroma = 0.044f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(combo_box_divider_color)] = { .position = 0.3415f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(control_border_color)] = { .position = 0.3415f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(control_disabled_border_color)] = { .position = 0.1473f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(control_disabled_color)] = { .position = 0.2933f, .ink = Base_UI_Ink_CONTROL },
    .style.tones[BASE_UI_COLOR_INDEX(control_pressed_color)] = { .position = 0.0957f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(disabled_text_color)] = { .position = 0.2664f },
    .style.tones[BASE_UI_COLOR_INDEX(disclosure_triangle_color)] = { .position = 0.4405f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_close_text_color)] = { .position = 0.5981f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_bottom_color)] = { .position = 0.0153f, .chroma = 0.029f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_text_color)] = { .position = 0.6945f, .chroma = 0.019f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_top_color)] = { .position = 0.079f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.021f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_separator_color)] = { .position = 0.1325f, .chroma = 0.045f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_text_color)] = { .position = 0.5118f, .chroma = 0.052f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_add_text_color)] = { .position = 0.5327f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_bottom_color)] = { .position = 0.075f, .chroma = 0.037f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_top_color)] = { .position = 0.0433f, .chroma = 0.036f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(focus_ring_color)] = { .position = 0.356f, .chroma = 1.f },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_color)] = { .position = 0.2563f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_color)] = { .position = 0.2746f, .chroma = 0.14f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_bottom_color)] = { .position = -0.2932f, .chroma = 0.5f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_pressed_bottom_color)] = { .position = -0.1564f, .chroma = 0.684f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_pressed_top_color)] = { .position = -0.3701f, .chroma = 0.356f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_top_color)] = { .position = 0.049f, .chroma = 0.204f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_unchecked_bottom_color)] = { .position = 0.0197f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_border_color)] = { .position = 0.1865f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_insertion_color)] = { .position = 0.0737f, .chroma = 0.881f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_bottom_color)] = { .position = 0.0414f, .chroma = 1.017f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_top_color)] = { .position = -0.0251f, .chroma = 0.96f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_stripe_color)] = { .position = 0.2956f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.022f },
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_bottom_color)] = { .position = 0.0219f, .chroma = 0.022f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_color)] = { .position = 0.3081f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.014f },
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_line_color)] = { .position = 0.2096f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_border_color)] = { .position = 0.1292f, .chroma = 0.045f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_color)] = { .position = 0.6228f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.014f },
    .style.tones[BASE_UI_COLOR_INDEX(menu_highlight_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_separator_color)] = { .position = 0.0433f, .chroma = 0.036f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_stripe_dark_color)] = { .position = -0.2313f, .chroma = 0.553f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_stripe_light_color)] = { .position = 0.0289f, .chroma = 0.166f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_border_color)] = { .position = 0.2765f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_bottom_color)] = { .position = 0.0567f, .ink = Base_UI_Ink_CONTENT },
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_top_color)] = { .position = 0.0893f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_border_color)] = { .position = 0.0811f, .chroma = 0.044f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_color)] = { .chroma = 0.021f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_icon_color)] = { .position = 0.4384f, .chroma = 0.05f },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_pressed_color)] = { .position = 0.0544f, .chroma = 0.038f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_border_color)] = { .position = 0.1964f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_bottom_color)] = { .position = 0.4656f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.014f },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_top_color)] = { .position = 0.0122f, .chroma = 0.029f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(selection_disabled_border_color)] = { .position = 0.2395f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(selection_disabled_color)] = { .position = 0.1473f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(separator_dark_color)] = { .position = 0.1701f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_tick_color)] = { .position = 0.4083f },
    .style.tones[BASE_UI_COLOR_INDEX(slider_tick_disabled_color)] = { .position = 0.1603f },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_border_color)] = { .position = 0.2867f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_border_disabled_color)] = { .position = 0.1085f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_bottom_color)] = { .position = 0.1149f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_disabled_bottom_color)] = { .position = 0.0322f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_disabled_top_color)] = { .position = 0.0893f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_top_color)] = { .position = 0.3415f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(split_divider_color)] = { .position = 0.2129f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_border_color)] = { .position = 0.203f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_color)] = { .position = 0.0893f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_pressed_color)] = { .position = 0.1343f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_border_color)] = { .position = 0.1099f, .chroma = 0.044f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_color)] = { .position = 0.0247f, .chroma = 0.029f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(window_border_color)] = { .position = 0.2339f, .chroma = 0.054f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(window_title_bar_line_color)] = { .position = 0.0878f, .chroma = 0.037f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(window_title_color)] = { .position = 0.6358f, .chroma = 0.046f },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 0] = { .position = 0.0957f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 1] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 0] = { .position = 0.0385f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 1] = { .position = 0.0414f, .chroma = 1.017f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(push_button_border_color)] = { .position = 0.2867f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_border_color)] = { .position = 0.499f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_top_color)] = { .position = 0.3869f, .ink = Base_UI_Ink_CONTROL, .chroma = 0.014f, .is_chrome = true },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_bottom_color)] = { .position = 0.031f, .chroma = 0.029f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_line_color)] = { .position = 0.1325f, .chroma = 0.045f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(toolbar_line_color)] = { .position = 0.0878f, .chroma = 0.037f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(source_list_top_color)] = { .position = 0.0198f, .chroma = 0.038f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(source_list_bottom_color)] = { .position = 0.036f, .chroma = 0.047f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_border_color)] = { .position = 0.1832f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_color)] = { .position = 0.0239f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_top_color)] = { .position = 0.181f, .chroma = 0.053f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_bottom_color)] = { .position = 0.2236f, .chroma = 0.061f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_top_color)] = { .position = 0.1496f, .chroma = 0.888f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_bottom_color)] = { .position = 0.2268f, .chroma = 0.847f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_top_color)] = { .position = 0.181f, .chroma = 0.053f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_bottom_color)] = { .position = 0.2236f, .chroma = 0.061f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_top_color)] = { .position = 0.1496f, .chroma = 0.888f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_bottom_color)] = { .position = 0.2268f, .chroma = 0.847f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_border_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(segment_divider_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.neutral_border_top_color)] = { .position = 0.181f, .chroma = 0.053f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.neutral_border_bottom_color)] = { .position = 0.2236f, .chroma = 0.061f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_border_top_color)] = { .position = 0.1496f, .chroma = 0.888f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_border_bottom_color)] = { .position = 0.2268f, .chroma = 0.847f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_thumb_color)] = { .position = 0.1817f, .chroma = 0.084f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_thumb_border_color)] = { .position = 0.2649f, .chroma = 0.104f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_top_color)] = { .position = 0.1496f, .chroma = 0.888f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_bottom_color)] = { .position = 0.2268f, .chroma = 0.847f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_top_color)] = { .position = 0.1496f, .chroma = 0.888f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_bottom_color)] = { .position = 0.2268f, .chroma = 0.847f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_border_top_color)] = { .position = 0.1496f, .chroma = 0.888f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_border_bottom_color)] = { .position = 0.2268f, .chroma = 0.847f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_border_top_color)] = { .position = 0.1496f, .chroma = 0.888f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_border_bottom_color)] = { .position = 0.2268f, .chroma = 0.847f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_color)] = { .position = 0.0247f, .chroma = 0.029f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_top_color)] = { .position = 0.1099f, .chroma = 0.044f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_bottom_color)] = { .position = 0.0718f, .chroma = 0.037f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.neutral_color)] = { .position = 0.0031f, .chroma = 0.022f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_color)] = { .position = 0.1579f, .ink = Base_UI_Ink_CONTROL, .chroma = 0.021f },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_border_top_color)] = { .position = 0.0875f, .chroma = 0.044f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_border_bottom_color)] = { .position = 0.0875f, .chroma = 0.044f, .ink = Base_UI_Ink_BLACK },
    .style.materials.control = {
        .opacity = 1.f,
        .gloss = 0.12f,
        .gloss_at_middle = 0.34f,
        .gloss_softness = 1.f,
        .gloss_inset = 1.f,
        .gloss_height = 0.34f,
        .accent_gloss_scale = 1.f,
        .body_darkening = 0.046f,
        .caustic = 0.2f,
        .accent_caustic = 0.2f,
        .top_down_rim = 0.97f,
        .border = 1.f,
        .border_width = 0.5f,
        .shadow = 0.41f,
        .coloured_shadow = 1.19f,
        .default_pulse = 0.3f,
        .checked_lightening = 0.4f,
        .popup_cap = Base_UI_Popup_Cap_ACCENT_INSET,
        .hover_lightening = 0.6f,
    },
    .style.materials.scroll_bar = {
        .opacity = 1.f,
        .gloss = 0.12f,
        .gloss_at_middle = 0.34f,
        .gloss_softness = 1.f,
        .gloss_inset = 1.f,
        .gloss_height = 0.34f,
        .accent_gloss_scale = 1.f,
        .body_darkening = 0.046f,
        .caustic = 0.2f,
        .accent_caustic = 0.2f,
        .top_down_rim = 0.97f,
        .border = 1.f,
        .border_width = 0.5f,
        .shadow = 0.41f,
        .coloured_shadow = 0,
        .default_pulse = 0.3f,
        .checked_lightening = 0.4f,
        .popup_cap = Base_UI_Popup_Cap_ACCENT_INSET,
        .hover_lightening = 0.3f,
    },
    .style.materials.inset = {
        .opacity = 1.f,
        .gloss = 0.12f,
        .gloss_at_middle = 0.34f,
        .gloss_softness = 1.f,
        .gloss_inset = 1.f,
        .gloss_height = 0.34f,
        .accent_gloss_scale = 1.f,
        .body_darkening = 0.046f,
        .caustic = 0.2f,
        .accent_caustic = 0.2f,
        .top_down_rim = 0.97f,
        .border = 1.f,
        .border_width = 0.5f,
        .shadow = 0,
        .coloured_shadow = 0,
        .default_pulse = 0.3f,
        .checked_lightening = 0.4f,
        .popup_cap = Base_UI_Popup_Cap_ACCENT_INSET,
        .hover_lightening = 0,
    },
    .style.materials.textured_inset = {
        .opacity = 1.f,
        .gloss = 0.12f,
        .gloss_at_middle = 0.34f,
        .gloss_softness = 1.f,
        .gloss_inset = 1.f,
        .gloss_height = 0.34f,
        .accent_gloss_scale = 1.f,
        .body_darkening = 0.046f,
        .caustic = 0.2f,
        .accent_caustic = 0.2f,
        .top_down_rim = 0.97f,
        .border = 1.f,
        .border_width = 0.5f,
        .shadow = 0,
        .coloured_shadow = 0,
        .default_pulse = 0.3f,
        .checked_lightening = 0.4f,
        .popup_cap = Base_UI_Popup_Cap_ACCENT_INSET,
        .hover_lightening = 0,
    },
    .style.materials.selection = {
        .corner_radius = 4.f,
        .opacity = 1.f,
        .gloss = 0.14f,
        .gloss_softness = 1.f,
        .gloss_height = 0.6f,
        .accent_gloss_scale = 1.f,
        .selection_margin = 5.f,
    },
    .style.materials.panel = {
        .opacity = 1.f,
        .accent_gloss_scale = 1.f,
        .border = 1.f,
        .border_width = 0.5f,
    },
    .style.materials.scroll_trough = {
        .opacity = 1.f,
        .accent_gloss_scale = 1.f,
        .inner_shadow = 0.06f,
        .inner_shadow_size = 2.f,
    },
    .style.materials.scroll_arrow = {
        .opacity = 1.f,
        .accent_gloss_scale = 1.f,
        .border = 1.f,
        .border_width = 0.5f,
        .border_is_horizontal_only = true,
    },
    .style.metrics.menu_padding_vertical = 5.f,
    .style.metrics.menu_radius = 7.f,
    .style.metrics.menu_row_padding_left = 11.f,
    .style.metrics.menu_row_padding_right = 19.f,
    .style.metrics.tab_toolbar_radius = 6.f,
    .style.metrics.tab_view_radius = 6.f,
    .style.metrics.window_radius = 8.f,
};

static const Base_UI_Theme_Preset base_ui_theme_preset_glassy = {
    BASE_UI_THEME_PRESET_2013
    .colors[0] = {
        .background_color = 0xf4f4f7ff,
        .foreground_color = 0x000000ff,
        .accent_color = 0x2a78f5ff,
        .content_color = 0xffffffff,
        .control_color = 0xffffffff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .colors[1] = {
        .background_color = 0x252527ff,
        .foreground_color = 0xe5e5e7ff,
        .accent_color = 0x1f86ffff,
        .content_color = 0x1e1e1eff,
        .control_color = 0x48484cff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0, .textured_highlight_top_color = 0xffffff45, .material_highlight_top_color = 0,
    },
    .style.tones[BASE_UI_COLOR_INDEX(accent_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_border_color)] = { .position = 0.2542f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_color)] = { .position = 0.0009f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_pressed_color)] = { .position = 0.1013f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_border_color)] = { .position = 0.4273f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_color)] = { .position = 0.1013f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_disabled_color)] = { .position = 0.0508f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_pressed_color)] = { .position = 0.2046f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(check_mark_color)] = { .position = 0.786f, .chroma = 0.3f },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_bottom_color)] = { .position = 0.0254f, .chroma = 0.105f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_separator_color)] = { .position = 0.0744f, .chroma = 0.033f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_separator_sorted_color)] = { .position = 0.1486f, .chroma = 0.256f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_top_color)] = { .position = 0.2224f, .ink = Base_UI_Ink_CONTROL, .chroma = 0.051f },
    .style.tones[BASE_UI_COLOR_INDEX(column_header_top_pressed_color)] = { .position = 0.0475f, .chroma = 0.135f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_bottom_color)] = { .position = 0.0093f, .chroma = 0.02f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_line_color)] = { .position = 0.0931f, .chroma = 0.04f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(combo_box_divider_color)] = { .position = 0.3456f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(control_border_color)] = { .position = 0.3456f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(control_disabled_border_color)] = { .position = 0.1526f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(control_disabled_color)] = { .position = 0.1608f, .ink = Base_UI_Ink_CONTROL },
    .style.tones[BASE_UI_COLOR_INDEX(control_pressed_color)] = { .position = 0.1013f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(disabled_text_color)] = { .position = 0.2709f },
    .style.tones[BASE_UI_COLOR_INDEX(disclosure_triangle_color)] = { .position = 0.444f },
    .style.tones[BASE_UI_COLOR_INDEX(disclosure_triangle_pressed_color)] = { .position = 0.7397f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_close_text_color)] = { .position = 0.6006f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_bottom_color)] = { .position = 0.3653f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.013f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_text_color)] = { .position = 0.6964f, .chroma = 0.018f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_top_color)] = { .position = 0.3653f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.013f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_separator_color)] = { .position = 0.1378f, .chroma = 0.041f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_text_color)] = { .position = 0.5148f, .chroma = 0.047f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_add_text_color)] = { .position = 0.5356f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_add_text_pressed_color)] = { .position = 0.7397f },
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_bottom_color)] = { .position = 0.0246f, .chroma = 0.026f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_top_color)] = { .position = 0.0246f, .chroma = 0.026f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(focus_ring_color)] = { .position = 0.3833f, .chroma = 1.f },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_color)] = { .position = 0.2609f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_color)] = { .position = 0.2791f, .chroma = 0.128f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_bottom_color)] = { .position = -0.3422f, .chroma = 0.458f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_pressed_bottom_color)] = { .position = -0.2000f, .chroma = 0.627f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_pressed_top_color)] = { .position = -0.4219f, .chroma = 0.327f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_top_color)] = { .position = 0.0549f, .chroma = 0.187f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_unchecked_bottom_color)] = { .position = 0.0257f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_border_color)] = { .position = 0.1915f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_insertion_color)] = { .position = 0.0387f, .chroma = 0.807f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_bottom_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_top_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_stripe_color)] = { .position = 0.1872f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.02f },
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_bottom_color)] = { .chroma = 0.02f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_color)] = { .chroma = 0.02f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_line_color)] = { .position = 0.2145f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_border_color)] = { .position = 1.f, .transparency = 0.878f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT, .transparency = 0.2f },
    .style.tones[BASE_UI_COLOR_INDEX(menu_highlight_color)] = { .position = -0.0379f, .chroma = 0.917f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(menu_separator_color)] = { .position = 1.f, .transparency = 0.922f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_stripe_dark_color)] = { .position = -0.2777f, .chroma = 0.507f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_stripe_light_color)] = { .position = 0.0349f, .chroma = 0.152f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_border_color)] = { .position = 0.281f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_bottom_color)] = { .position = 0.004f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_top_color)] = { .position = 0.0949f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_border_color)] = { .position = 1.f, .transparency = 0.922f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_color)] = { .chroma = 0.02f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_icon_color)] = { .position = 0.4419f, .chroma = 0.046f },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_pressed_color)] = { .position = 0.0603f, .chroma = 0.035f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_border_color)] = { .position = 0.2013f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(selection_disabled_border_color)] = { .position = 0.2442f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(selection_disabled_color)] = { .position = 0.1526f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(separator_dark_color)] = { .position = 0.1752f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(separator_light_color)] = { .position = 0.4412f, .ink = Base_UI_Ink_CONTROL },
    .style.tones[BASE_UI_COLOR_INDEX(slider_tick_color)] = { .position = 0.4119f },
    .style.tones[BASE_UI_COLOR_INDEX(slider_tick_disabled_color)] = { .position = 0.1655f },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_border_color)] = { .position = 0.2911f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_border_disabled_color)] = { .position = 0.114f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_bottom_color)] = { .position = 0.1204f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_disabled_bottom_color)] = { .position = 0.0382f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_disabled_top_color)] = { .position = 0.0949f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_top_color)] = { .position = 0.3456f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(split_divider_color)] = { .position = 0.2178f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_border_color)] = { .position = 0.2079f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_color)] = { .position = 0.0949f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_pressed_color)] = { .position = 0.1397f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_border_color)] = { .position = 1.f, .transparency = 0.898f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT, .transparency = 0.498f },
    .style.tones[BASE_UI_COLOR_INDEX(window_border_color)] = { .position = 1.f, .transparency = 0.8f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(window_title_bar_line_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(window_title_color)] = { .position = 0.6381f, .chroma = 0.042f },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 0] = { .position = 0.1013f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 1] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 0] = { .position = 0.0445f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 1] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(push_button_border_color)] = { .position = 0.2911f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_border_color)] = { .position = 0.5021f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_top_color)] = { .chroma = 0.02f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_bottom_color)] = { .chroma = 0.02f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_line_color)] = { .position = 1.f, .transparency = 0.922f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(toolbar_line_color)] = { .position = 1.f, .transparency = 0.922f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(source_list_top_color)] = { .position = 0.0137f, .chroma = 0.029f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(source_list_bottom_color)] = { .position = 0.0137f, .chroma = 0.029f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_border_color)] = { .position = 0.1883f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(textured_border_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(segment_divider_color)] = { .position = 1.f, .transparency = 0.878f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.neutral_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.neutral_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.neutral_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_bar.accent_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_thumb_color)] = { .position = 0.2583f, .chroma = 0.057f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_thumb_border_color)] = { .position = 1.f, .transparency = 0.851f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_border_top_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_border_bottom_color)] = { .position = 1.f, .transparency = 0.741f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_color)] = { .position = -0.0001f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_top_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_bottom_color)] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_color)] = { .position = 0.5f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_CONTROL },
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_top_color)] = { .position = 1.f, .transparency = 0.898f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_bottom_color)] = { .position = 1.f, .transparency = 0.898f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.menu.neutral_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.neutral_color)] = { .position = 0.0093f, .chroma = 0.02f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_color)] = { .chroma = 0.02f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_border_top_color)] = { .position = 0.0931f, .chroma = 0.04f, .ink = Base_UI_Ink_BLACK },
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_border_bottom_color)] = { .position = 0.0931f, .chroma = 0.04f, .ink = Base_UI_Ink_BLACK },
    .style.materials.control = {
        .opacity = 0,
        .blur = 2.f,
        .frost = 0.42f,
        .tint = 0.68f,
        .top_down_rim = 0.6f,
        .accent_gloss_scale = 1.f,
        .gloss_height = 0.5f,
        .caustic_start = 0.5f,
        .accent_caustic_start = 0.5f,
        .border = 1.f,
        .border_width = 0.5f,
        .coloured_shadow = 0.5f,
        .shadow = 0.6f,
        .press_turns_accent = 0,
        .checked_lightening = 0,
        .popup_triangles = false,
        .divider_inset = 3.f,
        .hover_lightening = 0.6f,
    },
    .style.materials.scroll_bar = {
        .opacity = 1.f,
        .blur = 2.f,
        .frost = 0.42f,
        .tint = 0.68f,
        .top_down_rim = 0.3f,
        .accent_gloss_scale = 1.f,
        .gloss_height = 0.5f,
        .caustic_start = 0.5f,
        .accent_caustic_start = 0.5f,
        .border = 1.f,
        .border_width = 0.5f,
        .coloured_shadow = 0.5f,
        .shadow = 0.6f,
        .press_turns_accent = 0,
        .checked_lightening = 0,
        .popup_triangles = false,
        .divider_inset = 3.f,
        .hover_lightening = 0.6f,
    },
    .style.materials.inset = {
        .opacity = 1.f,
        .blur = 2.f,
        .frost = 0.42f,
        .tint = 0.68f,
        .top_down_rim = 0.5f,
        .accent_gloss_scale = 1.f,
        .gloss_height = 0.5f,
        .caustic_start = 0.5f,
        .accent_caustic_start = 0.5f,
        .border = 1.f,
        .border_width = 0.5f,
        .coloured_shadow = 0.5f,
        .shadow = 0,
        .press_turns_accent = 0,
        .checked_lightening = 0,
        .popup_triangles = false,
        .divider_inset = 3.f,
        .hover_lightening = 0,
    },
    .style.materials.textured_inset = {
        .opacity = 1.f,
        .blur = 2.f,
        .frost = 0.42f,
        .tint = 0.68f,
        .top_down_rim = 0.5f,
        .accent_gloss_scale = 1.f,
        .gloss_height = 0.5f,
        .caustic_start = 0.5f,
        .accent_caustic_start = 0.5f,
        .border = 1.f,
        .border_width = 0.5f,
        .coloured_shadow = 0.5f,
        .shadow = 0,
        .press_turns_accent = 0,
        .checked_lightening = 0,
        .popup_triangles = false,
        .divider_inset = 3.f,
        .hover_lightening = 0,
    },
    .style.materials.selection = {
        .corner_radius = 6.f,
        .opacity = 1.f,
        .accent_gloss_scale = 1.f,
        .top_down_rim = 0.35f,
        .selection_margin = 5.f,
    },
    .style.materials.panel = {
        .opacity = 0.35f,
        .blur = 6.f,
        .frost = 0.5f,
        .accent_gloss_scale = 1.f,
        .top_down_rim = 0.5f,
        .border = 1.f,
        .border_width = 0.5f,
    },
    .style.materials.menu = {
        .opacity = 0,
        .blur = 10.f,
        .frost = 0.72f,
        .accent_gloss_scale = 1.f,
        .top_down_rim = 0.6f,
        .border = 1.f,
        .border_width = 0.5f,
    },
    .style.materials.scroll_trough = {
        .opacity = 1.f,
        .accent_gloss_scale = 1.f,
        .inner_shadow = 0.06f,
        .inner_shadow_size = 2.f,
    },
    .style.materials.scroll_arrow = {
        .opacity = 1.f,
        .accent_gloss_scale = 1.f,
        .border = 1.f,
        .border_width = 0.5f,
        .border_is_horizontal_only = true,
    },
    .style.metrics.menu_padding_vertical = 5.f,
    .style.metrics.menu_radius = 9.f,
    .style.metrics.menu_row_padding_left = 11.f,
    .style.metrics.menu_row_padding_right = 19.f,
    .style.metrics.tab_toolbar_radius = 6.f,
    .style.metrics.tab_view_radius = 8.f,
    .style.metrics.window_radius = 10.f,
};

#define BASE_UI_THEME_PRESET_2019 \
    BASE_UI_THEME_PRESET_2013 \
    .style.metrics.slider_track_height = 4.5f, \
    .style.metrics.slider_track_border_width = 1.f, \
    .style.tones[BASE_UI_COLOR_INDEX(accent_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_border_color)] = { .position = 0.3146f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_color)] = { .position = -0.0414f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_gradient_pressed_color)] = { .position = 0.0933f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_border_color)] = { .position = 0.2684f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_color)] = { .position = 0.0601f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_disabled_color)] = { .position = 0.7907f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(bezel_textured_pressed_color)] = { .position = 0.1443f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(check_mark_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_bottom_color)] = { .position = -0.0134f }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_separator_color)] = { .position = -1.2312f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_separator_sorted_color)] = { .position = -1.2312f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_top_color)] = { .position = -0.0134f }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_header_top_pressed_color)] = { .position = 0.0721f }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_bottom_color)] = { .position = -0.0134f }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_line_color)] = { .position = 0.1656f, .chroma = 0.014f }, \
    .style.tones[BASE_UI_COLOR_INDEX(column_headers_top_color)] = { .position = -0.0134f }, \
    .style.tones[BASE_UI_COLOR_INDEX(combo_box_divider_color)] = { .position = -0.6884f, .surface = Base_UI_Surface_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(combo_box_field_color)] = { .position = 0.5f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(search_field_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_border_color)] = { .position = 0.2039f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_disabled_border_color)] = { .position = 0.0743f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_disabled_color)] = { .position = 0.5281f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_bottom_color)] = { .position = 0.0708f, .chroma = 1.039f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_border_top_color)] = { .position = 0.669f, .chroma = 0.713f, .surface = Base_UI_Surface_BLACK, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.accent_color)] = { .position = -0.0356f, .chroma = 0.958f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(segment_divider_color)] = { .position = 0.0789f, .chroma = 0.005f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_bottom_color)] = { .position = 0.1702f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_top_color)] = { .position = 0.2311f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_bottom_color)] = { .position = -0.0557f, .chroma = 0.851f, .surface = Base_UI_Surface_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_top_color)] = { .position = 0.5191f, .chroma = 0.86f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_bottom_color)] = { .position = 0.2039f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_border_top_color)] = { .position = -0.6884f, .surface = Base_UI_Surface_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.control.neutral_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(textured_border_color)] = { .position = 0.2684f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(textured_bottom_color)] = { .position = 0.0902f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(textured_top_color)] = { .position = 0.0122f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(control_pressed_color)] = { .position = 0.1443f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(disabled_text_color)] = { .position = 0.6032f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(disclosure_triangle_color)] = { .position = 0.5012f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(disclosure_triangle_pressed_color)] = { .position = 0.7927f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_close_hovered_color)] = { .position = 1.f, .transparency = 0.851f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_close_text_color)] = { .position = 0.5463f, .surface = Base_UI_Surface_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_bottom_color)] = { .position = 0.3662f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_text_color)] = { .position = 1.0518f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_selected_top_color)] = { .position = 0.3197f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_separator_color)] = { .position = 0.2652f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tab_text_color)] = { .position = 1.7246f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_add_text_color)] = { .position = 1.5363f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_add_text_pressed_color)] = { .position = 1.0518f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_bottom_color)] = { .position = 0.1635f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(document_tabs_top_color)] = { .position = 0.1534f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(emboss_highlight_color)] = { .transparency = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(emboss_shadow_color)] = { .transparency = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(focus_ring_color)] = { .position = -0.1509f, .chroma = 0.704f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_background_color)] = { .position = 0.4755f, .ink = Base_UI_Ink_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_border_color)] = { .position = -1.938f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_shadow_color)] = { .position = 1.f, .transparency = 0.8f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(help_tag_text_color)] = { .position = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_border_color)] = { .position = 0.2311f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_border_color)] = { .position = -0.0526f, .chroma = 0.86f, .surface = Base_UI_Surface_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_bottom_color)] = { .position = 0.8842f, .chroma = 0.793f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_pressed_bottom_color)] = { .position = -0.0821f, .chroma = 0.799f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_pressed_top_color)] = { .position = -0.0504f, .chroma = 0.797f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_checked_top_color)] = { .position = 0.8972f, .chroma = 0.796f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(indicator_unchecked_bottom_color)] = { .position = 0.0041f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_bottom_color)] = { .position = 0.0708f, .chroma = 1.039f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_border_top_color)] = { .position = 0.669f, .chroma = 0.713f, .surface = Base_UI_Surface_BLACK, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.accent_color)] = { .position = -0.0356f, .chroma = 0.958f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_bottom_color)] = { .position = 0.0708f, .chroma = 1.039f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_border_top_color)] = { .position = 0.669f, .chroma = 0.713f, .surface = Base_UI_Surface_BLACK, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.inset.neutral_color)] = { .position = -0.0356f, .chroma = 0.958f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_background_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_border_color)] = { .position = 0.3582f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_insertion_circle_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_insertion_color)] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_bottom_color)] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 0] = { .position = -0.8539f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 1] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 0] = { .position = -0.8539f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_separator_colors) + 1] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_selection_top_color)] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(list_stripe_color)] = { .position = -0.039f, .chroma = 0.005f }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_bottom_color)] = { .position = 0.0978f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_color)] = { .position = 0.0978f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_bar_line_color)] = { .position = -1.5021f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_border_color)] = { .position = 0.1672f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_color)] = { .position = -0.0531f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_highlight_color)] = { .position = 0.9975f, .chroma = 0.796f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.menu.neutral_color)] = { .position = -0.0531f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_separator_color)] = { .position = -1.1771f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(menu_shadow_color)] = { .position = 1.f, .transparency = 0.651f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_bottom_color)] = { .position = -1.0692f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_border_top_color)] = { .position = -1.8287f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.panel.neutral_color)] = { .position = 0.0766f }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_stripe_dark_color)] = { .position = 0.93f, .chroma = 0.847f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_stripe_light_color)] = { .position = 0.3727f, .chroma = 0.695f }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_border_color)] = { .position = 0.2603f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_bottom_color)] = { .position = -0.3189f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(progress_track_top_color)] = { .position = -0.693f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_border_color)] = { .position = 0.0708f, .chroma = 1.039f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(segment_selected_textured_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(push_button_border_color)] = { .position = 0.2039f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(push_button_pressed_text_color)] = { .position = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(radio_button_dot_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_border_bottom_color)] = { .position = -0.2124f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_border_top_color)] = { .position = -0.2124f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_arrow.neutral_color)] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_border_color)] = { .position = -0.2124f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_color)] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_icon_color)] = { .position = 0.5012f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_arrow_pressed_color)] = { .position = -0.6394f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_thumb_border_color)] = { .position = 0.4681f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_thumb_color)] = { .position = 0.4681f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_border_color)] = { .position = -0.2124f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_bottom_color)] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(scroll_bar_track_top_color)] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.scroll_trough.neutral_color)] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(secondary_text_color)] = { .position = 0.5936f, .surface = Base_UI_Surface_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(selection_disabled_border_color)] = { .position = -0.8539f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(selection_disabled_color)] = { .position = -0.8539f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_bottom_color)] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_border_top_color)] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.selection.accent_color)] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(selection_text_color)] = { .position = 1.f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(separator_dark_color)] = { .position = 0.1393f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(separator_light_color)] = { .position = -0.0382f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_tick_color)] = { .position = 0.4443f }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_tick_disabled_color)] = { .position = 0.1635f }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_border_color)] = { .position = 0.5712f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_shadow_color)] = { .position = 0.5712f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_border_disabled_color)] = { .position = 0.224f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_bottom_color)] = { .position = 0.4716f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_disabled_bottom_color)] = { .position = 0.0993f }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_disabled_top_color)] = { .position = 0.0993f }, \
    .style.tones[BASE_UI_COLOR_INDEX(slider_track_top_color)] = { .position = 0.4716f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(source_list_bottom_color)] = { .position = 0.0136f, .chroma = 0.005f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(source_list_top_color)] = { .position = 0.0136f, .chroma = 0.005f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(split_divider_color)] = { .position = -1.2312f, .ink = Base_UI_Ink_WHITE }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_border_color)] = { .position = 0.2876f, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_color)] = { .position = 0.1055f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_toolbar_pressed_color)] = { .position = 0.1424f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_border_color)] = { .position = 0.1362f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(tab_view_color)] = { .position = 0.0449f }, \
    .style.tones[BASE_UI_COLOR_INDEX(text_color)] = { .position = 1.f }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.accent_color)] = { .position = 0.6648f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_border_bottom_color)] = { .position = 0.723f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_border_top_color)] = { .position = 0.6744f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_color)] = { .position = 0.6648f, .surface = Base_UI_Surface_CONTROL }, \
    .style.tones[BASE_UI_COLOR_INDEX(toolbar_line_color)] = { .position = 0.2716f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_bottom_color)] = { .position = 0.3585f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_line_color)] = { .position = 0.2716f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(unified_toolbar_top_color)] = { .position = -0.3722f, .ink = Base_UI_Ink_CONTENT }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_border_color)] = { .position = 0.2756f }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_color)] = {0}, \
    .style.tones[BASE_UI_COLOR_INDEX(window_shadow_color)] = { .position = 1.f, .transparency = 0.471f, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_title_bar_line_color)] = { .position = 0.2716f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK }, \
    .style.tones[BASE_UI_COLOR_INDEX(window_title_color)] = { .position = 0.7978f, .surface = Base_UI_Surface_CONTROL }, \
    .style.materials.control = { \
        .corner_radius = 4.f, \
        .opacity = 1.f, \
        .gloss = 0.05f, \
        .gloss_softness = 1.f, \
        .gloss_height = 1.f, \
        .accent_gloss_scale = 5.f, \
        .border = 1.f, \
        .border_width = 0.5f, \
        .shadow = 0.3f, \
        .popup_cap = Base_UI_Popup_Cap_ACCENT_FLUSH, \
        .popup_triangles = true, \
        .slider_fills_with_accent = true, \
        .divider_inset = 4.f, \
    }, \
    .style.materials.scroll_bar = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
    }, \
    .style.materials.inset = { \
        .corner_radius = 4.f, \
        .opacity = 1.f, \
        .gloss = 0.25f, \
        .gloss_softness = 1.f, \
        .gloss_height = 1.f, \
        .accent_gloss_scale = 1.f, \
        .border = 1.f, \
        .border_width = 0.5f, \
    }, \
    .style.materials.textured_inset = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
        .border = 1.f, \
        .border_width = 0.5f, \
    }, \
    .style.materials.selection = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
    }, \
    .style.materials.panel = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
        .border = 1.f, \
        .border_width = 0.5f, \
    }, \
    .style.materials.menu = { \
        .opacity = 0.9f, \
        .blur = 10.f, \
        .frost = 0.5f, \
        .accent_gloss_scale = 1.f, \
        .border = 1.f, \
        .border_width = 0.5f, \
    }, \
    .style.materials.scroll_trough = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
    }, \
    .style.materials.scroll_arrow = { \
        .opacity = 1.f, \
        .accent_gloss_scale = 1.f, \
        .border = 1.f, \
        .border_width = 0.5f, \
        .border_is_horizontal_only = true, \
    },

static const Base_UI_Theme_Preset base_ui_theme_preset_2019 = {
    BASE_UI_THEME_PRESET_2019
    .colors[0] = {
        .background_color = 0xecececff,
        .foreground_color = 0x262626ff,
        .accent_color = 0x007affff,
        .content_color = 0xffffffff,
        .control_color = 0xffffffff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .colors[1] = {
        .background_color = 0x303031ff,
        .foreground_color = 0xe8e8e8ff,
        .accent_color = 0x2e6bdeff,
        .content_color = 0x1e1e1fff,
        .control_color = 0x656566ff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0, .textured_highlight_top_color = 0xffffff45, .material_highlight_top_color = 0xffffff45,
    },
};

#if COMPILER_CLANG
    #pragma clang diagnostic pop
#endif

static const f32 base_ui__default_button_pulse_lightening = 0.35f;
static const f32 base_ui__contrast_minimum = 4.5f;

enum {
    BASE_UI_COLOR_INDEX_CONTROL_ACCENT_PRESSED = BASE_UI_COLOR_COUNT,
    BASE_UI_COLOR_INDEX_CONTROL_ACCENT_PULSING,
};

typedef struct {
    u16 text;
    u16 backgrounds[32];
} Base_UI_Text_Backgrounds;

enum { BASE_UI_MATERIAL_COUNT = sizeof(Base_UI_Theme_Materials) / sizeof(Base_UI_Material) };
_Static_assert(sizeof(Base_UI_Theme_Material_Colors) / sizeof(Base_UI_Material_Colors) == BASE_UI_MATERIAL_COUNT, "material colours must list the same materials as Base_UI_Theme_Materials");

static u32 base_ui__material_number(u32 index) {
    u32 first_material_index = BASE_UI_COLOR_INDEX(materials);
    u32 colors_per_material = sizeof(Base_UI_Material_Colors) / sizeof(u32);
    bool is_material = index >= first_material_index && index < BASE_UI_COLOR_COUNT;
    bool is_control_accent_state = index >= BASE_UI_COLOR_COUNT;
    u32 number = BASE_UI_MATERIAL_COUNT;
    if (is_material) number = (index - first_material_index) / colors_per_material;
    if (is_control_accent_state) number = 0;
    return number;
}

static f32 base_ui__background_contrast(u32 text, u32 color, u32 index, f32 pulse_lightening, f32 opacity) {
    static const f32 base_ui__material_press_darkening = 0.17f;
    bool is_pressed = index == BASE_UI_COLOR_INDEX_CONTROL_ACCENT_PRESSED;
    bool is_pulsing = index == BASE_UI_COLOR_INDEX_CONTROL_ACCENT_PULSING;
    u32 seen = color;
    if (is_pressed) seen = colour_darkened(color, base_ui__material_press_darkening);
    if (is_pulsing) seen = colour_mixed(color, 0xffffffff, pulse_lightening);
    bool is_translucent = opacity < 1.f;
    calc_V4 seen_oklch = {0};
    colour_oklch_from_packed(seen, &seen_oklch.x);
    u32 backdrop = seen_oklch.x < 0.5f ? 0xffffffff : 0x000000ff;
    u32 seen_over_backdrop = is_translucent ? colour_mixed(seen, backdrop, 1.f - opacity) : seen;
    f32 contrast = MIN(colour_contrast_ratio(text, seen), colour_contrast_ratio(text, seen_over_backdrop));
    return contrast;
}

static f32 base_ui__contrast_worst(u32 text, const Base_UI_Text_Backgrounds *group, const u32 *colors, const Base_UI_Material *material_array, f32 pulse_lightening) {
    u32 control_accent_index = BASE_UI_COLOR_INDEX(materials.control.accent_color);
    f32 worst = 21.f;
    for (u32 background_index = 0; background_index < COUNT_OF(group->backgrounds) && group->backgrounds[background_index] != 0; background_index += 1) {
        u32 index = group->backgrounds[background_index];
        u32 slot = index < BASE_UI_COLOR_COUNT ? index : control_accent_index;
        bool is_visible = (colors[slot] & 0xff) != 0;
        u32 material_number = base_ui__material_number(index);
        f32 opacity = material_number < BASE_UI_MATERIAL_COUNT ? material_array[material_number].opacity : 1.f;
        if (is_visible) worst = MIN(worst, base_ui__background_contrast(text, colors[slot], index, pulse_lightening, opacity));
    }
    return worst;
}

static Base_UI_Theme base_ui_theme_derive(const Base_UI_Theme_Preset_Colors *colors_preset, const Base_UI_Theme_Preset_Style *style) {
    f32 signal_hue = 24.7f;
    // NOTE(felix): Shading toward black from a surface darker than this lightness grows by reference / surface lightness, so a dark theme keeps about 0.75 of the light theme's shading contrast instead of the 0.35 that plain scaling leaves. Every light window is lighter than this, so light themes are unchanged.
    f32 shading_lightness_reference = 0.71f;
    f32 hue_drift_toward_white = -21.f;
    f32 hue_drift_toward_black = 24.f;
    calc_V4 background = {0};
    colour_oklch_from_packed(colors_preset->background_color, &background.x);
    calc_V4 foreground = {0};
    colour_oklch_from_packed(colors_preset->foreground_color, &foreground.x);
    calc_V4 content = {0};
    colour_oklch_from_packed(colors_preset->content_color, &content.x);
    calc_V4 control = {0};
    colour_oklch_from_packed(colors_preset->control_color, &control.x);
    calc_V4 accent = {0};
    colour_oklch_from_packed(colors_preset->accent_color, &accent.x);
    f32 ink_lightness[Base_UI_Ink_COUNT] = {
        [Base_UI_Ink_FOREGROUND] = foreground.x,
        [Base_UI_Ink_WHITE] = 1.f,
        [Base_UI_Ink_BLACK] = 0,
        [Base_UI_Ink_CONTENT] = content.x,
        [Base_UI_Ink_CONTROL] = control.x,
        [Base_UI_Ink_ACCENT] = accent.x,
        [Base_UI_Ink_BACKGROUND] = background.x,
    };
    f32 surface_lightness[Base_UI_Surface_COUNT] = {
        [Base_UI_Surface_BACKGROUND] = background.x,
        [Base_UI_Surface_CONTENT] = content.x,
        [Base_UI_Surface_CONTROL] = control.x,
        [Base_UI_Surface_ACCENT] = accent.x,
        [Base_UI_Surface_BLACK] = 0,
    };
    calc_V4 tints[Base_UI_Tint_COUNT] = {
        [Base_UI_Tint_ACCENT] = accent,
        [Base_UI_Tint_SIGNAL] = { .x = accent.x, .y = accent.y, .z = signal_hue, .w = accent.w },
    };

    Base_UI_Theme theme = {
        .default_button_pulse_seconds = 1.5f,
        .progress_stripe_period_seconds = 0.55f,
        .spinner_period_seconds = 1.f,
        .disclosure_triangle_curve = { .spring_duration_seconds = 0.2f, .spring_bounce = 0, .settle_distance = 0.002f },
        .switch_knob_curve = { .spring_duration_seconds = 0.25f, .spring_bounce = 0, .settle_distance = 0.002f },
        .reorder_curve = { .spring_duration_seconds = 0.1f, .spring_bounce = 0.15f, .settle_distance = 0.25f },
        .help_tag_style = {
            .font_size = 11.f,
            .padding = { [ui_Side_LEFT] = 5.f, [ui_Side_TOP] = 2.f, [ui_Side_RIGHT] = 5.f, [ui_Side_BOTTOM] = 2.f },
            .border_width = 1.f,
            .shadow_offset = { [ui_X] = 0, [ui_Y] = 2.f },
            .shadow_blur_radius = 4.f,
            .border_radius = 4.f,
        },
        .push_button_style = {
            .font_size = 13.f,
            .padding = { [ui_Side_LEFT] = 14.f, [ui_Side_TOP] = 2.5f, [ui_Side_RIGHT] = 14.f, [ui_Side_BOTTOM] = 2.5f },
            .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
            .border_width = 1.f,
            .border_radius = 4.f,
        },
        .materials = style->materials,
        .metrics = style->metrics,
    };

    u32 colors[BASE_UI_COLOR_COUNT] = {0};
    for (u32 index = 0; index < BASE_UI_COLOR_COUNT; index += 1) {
        Base_UI_Tone tone = style->tones[index];
        f32 position = tone.position * colors_preset->contrast;
        bool starts_from_window_or_content = tone.surface == Base_UI_Surface_BACKGROUND || tone.surface == Base_UI_Surface_CONTENT;
        bool is_shading = tone.ink == Base_UI_Ink_BLACK && starts_from_window_or_content && tone.position > 0 && tone.position < 1.f;
        if (is_shading) position = MIN(position * MAX(1.f, shading_lightness_reference / surface_lightness[tone.surface]), 1.f);
        f32 end_lightness = ink_lightness[tone.ink];
        f32 chrome_offset = tone.is_chrome ? colors_preset->chrome_lightness_offset : 0;
        f32 start_lightness = surface_lightness[tone.surface];
        f32 lightness = start_lightness + (end_lightness - start_lightness) * position + chrome_offset;
        calc_V4 tint = tints[tone.tint];
        f32 toward_white = CLAMP((lightness - tint.x) / (1.f - tint.x), 0, 1.f);
        f32 toward_black = CLAMP((tint.x - lightness) / tint.x, 0, 1.f);
        f32 hue = tint.z + hue_drift_toward_white * toward_white + hue_drift_toward_black * toward_black;
        f32 oklch[4] = { lightness, tint.y * tone.chroma, hue, 1.f - tone.transparency };
        u32 color = colour_packed_from_oklch(oklch);
        bool is_unset = (color & 0xff) == 0;
        colors[index] = is_unset ? 0 : color;
    }
    colors[BASE_UI_COLOR_INDEX(textured_highlight_below_color)] = colors_preset->textured_highlight_below_color;
    colors[BASE_UI_COLOR_INDEX(textured_highlight_top_color)] = colors_preset->textured_highlight_top_color;
    colors[BASE_UI_COLOR_INDEX(material_highlight_top_color)] = colors_preset->material_highlight_top_color;

    static const Base_UI_Text_Backgrounds text_backgrounds[] = {
        { .text = BASE_UI_COLOR_INDEX(text_color), .backgrounds = { BASE_UI_COLOR_INDEX(window_color), BASE_UI_COLOR_INDEX(list_background_color), BASE_UI_COLOR_INDEX(list_stripe_color), BASE_UI_COLOR_INDEX(menu_color), BASE_UI_COLOR_INDEX(menu_bar_color), BASE_UI_COLOR_INDEX(menu_bar_bottom_color), BASE_UI_COLOR_INDEX(column_header_top_color), BASE_UI_COLOR_INDEX(column_header_bottom_color), BASE_UI_COLOR_INDEX(column_header_top_pressed_color), BASE_UI_COLOR_INDEX(column_headers_top_color), BASE_UI_COLOR_INDEX(column_headers_bottom_color), BASE_UI_COLOR_INDEX(control_color), BASE_UI_COLOR_INDEX(combo_box_field_color), BASE_UI_COLOR_INDEX(search_field_color), BASE_UI_COLOR_INDEX(tab_view_color), BASE_UI_COLOR_INDEX(tab_toolbar_color), BASE_UI_COLOR_INDEX(tab_toolbar_pressed_color), BASE_UI_COLOR_INDEX(source_list_top_color), BASE_UI_COLOR_INDEX(source_list_bottom_color), BASE_UI_COLOR_INDEX(unified_toolbar_top_color), BASE_UI_COLOR_INDEX(unified_toolbar_bottom_color), BASE_UI_COLOR_INDEX(materials.control.neutral_color), BASE_UI_COLOR_INDEX(materials.panel.neutral_color), BASE_UI_COLOR_INDEX(materials.menu.neutral_color), BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 0 } },
        { .text = BASE_UI_COLOR_INDEX(secondary_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(window_color), BASE_UI_COLOR_INDEX(list_background_color), BASE_UI_COLOR_INDEX(source_list_top_color), BASE_UI_COLOR_INDEX(source_list_bottom_color), BASE_UI_COLOR_INDEX(tab_view_color), BASE_UI_COLOR_INDEX(materials.panel.neutral_color), BASE_UI_COLOR_INDEX(control_pressed_color) } },
        { .text = BASE_UI_COLOR_INDEX(disabled_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(window_color), BASE_UI_COLOR_INDEX(list_background_color), BASE_UI_COLOR_INDEX(menu_color), BASE_UI_COLOR_INDEX(control_disabled_color), BASE_UI_COLOR_INDEX(materials.menu.neutral_color) } },
        { .text = BASE_UI_COLOR_INDEX(selection_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(list_selection_flat_colors) + 1, BASE_UI_COLOR_INDEX(list_selection_top_color), BASE_UI_COLOR_INDEX(list_selection_bottom_color), BASE_UI_COLOR_INDEX(menu_highlight_color), BASE_UI_COLOR_INDEX(materials.selection.accent_color) } },
        { .text = BASE_UI_COLOR_INDEX(accent_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(materials.control.accent_color), BASE_UI_COLOR_INDEX_CONTROL_ACCENT_PRESSED, BASE_UI_COLOR_INDEX_CONTROL_ACCENT_PULSING } },
        { .text = BASE_UI_COLOR_INDEX(window_title_color), .backgrounds = { BASE_UI_COLOR_INDEX(unified_toolbar_top_color), BASE_UI_COLOR_INDEX(unified_toolbar_bottom_color) } },
        { .text = BASE_UI_COLOR_INDEX(document_tab_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(document_tabs_top_color), BASE_UI_COLOR_INDEX(document_tabs_bottom_color) } },
        { .text = BASE_UI_COLOR_INDEX(document_tab_selected_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(document_tab_selected_top_color), BASE_UI_COLOR_INDEX(document_tab_selected_bottom_color) } },
        { .text = BASE_UI_COLOR_INDEX(document_tab_close_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(document_tabs_top_color), BASE_UI_COLOR_INDEX(document_tabs_bottom_color), BASE_UI_COLOR_INDEX(document_tab_selected_top_color), BASE_UI_COLOR_INDEX(document_tab_selected_bottom_color) } },
        { .text = BASE_UI_COLOR_INDEX(document_tabs_add_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(document_tabs_top_color), BASE_UI_COLOR_INDEX(document_tabs_bottom_color) } },
        { .text = BASE_UI_COLOR_INDEX(document_tabs_add_text_pressed_color), .backgrounds = { BASE_UI_COLOR_INDEX(document_tabs_top_color), BASE_UI_COLOR_INDEX(document_tabs_bottom_color) } },
        { .text = BASE_UI_COLOR_INDEX(help_tag_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(help_tag_background_color) } },
        { .text = BASE_UI_COLOR_INDEX(push_button_pressed_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(control_pressed_color) } },
        { .text = BASE_UI_COLOR_INDEX(segment_selected_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(materials.inset.neutral_color), BASE_UI_COLOR_INDEX(materials.inset.accent_color) } },
        { .text = BASE_UI_COLOR_INDEX(segment_selected_textured_text_color), .backgrounds = { BASE_UI_COLOR_INDEX(materials.textured_inset.neutral_color), BASE_UI_COLOR_INDEX(materials.textured_inset.accent_color) } },
    };
    enum { TEXT_SEARCH_STEP_COUNT = 16, BISECTION_STEP_COUNT = 10 };
    f32 text_search_step = 1.f / (f32)TEXT_SEARCH_STEP_COUNT;
    u32 black = 0x000000ff;
    u32 white = 0xffffffff;
    f32 pulse_lightening = base_ui__default_button_pulse_lightening * style->materials.control.default_pulse;
    u32 control_accent_index = BASE_UI_COLOR_INDEX(materials.control.accent_color);
    Base_UI_Material material_array[BASE_UI_MATERIAL_COUNT];
    memcpy(material_array, &style->materials, sizeof(material_array));
    Base_UI_Material opaque_material_array[BASE_UI_MATERIAL_COUNT];
    memcpy(opaque_material_array, &style->materials, sizeof(opaque_material_array));
    for (u32 material_number = 0; material_number < BASE_UI_MATERIAL_COUNT; material_number += 1) opaque_material_array[material_number].opacity = 1.f;
    for (u32 group_index = 0; group_index < COUNT_OF(text_backgrounds); group_index += 1) {
        const Base_UI_Text_Backgrounds *group = &text_backgrounds[group_index];
        f32 contrast_minimum = base_ui__contrast_minimum;
        u32 text = colors[group->text];
        u32 first_background_index = group->backgrounds[0];
        u32 first_background_slot = first_background_index < BASE_UI_COLOR_COUNT ? first_background_index : control_accent_index;
        calc_V4 text_oklch = {0};
        calc_V4 first_background_oklch = {0};
        colour_oklch_from_packed(text, &text_oklch.x);
        colour_oklch_from_packed(colors[first_background_slot], &first_background_oklch.x);
        bool text_is_lighter = text_oklch.x > first_background_oklch.x;
        u32 pole = text_is_lighter ? white : black;

        f32 first_passing_amount = 2.f;
        for (u32 step = 0; step <= TEXT_SEARCH_STEP_COUNT; step += 1) {
            f32 amount = (f32)step * text_search_step;
            u32 candidate = step == 0 ? text : colour_mixed(text, pole, amount);
            bool passes = base_ui__contrast_worst(candidate, group, colors, opaque_material_array, pulse_lightening) >= contrast_minimum;
            bool is_first_pass = passes && first_passing_amount > 1.f;
            if (is_first_pass) first_passing_amount = amount;
        }
        bool text_passes_alone = first_passing_amount <= 1.f;
        f32 failing_amount = MAX(first_passing_amount - text_search_step, 0);
        f32 passing_amount = first_passing_amount;
        for (u32 step = 0; step < BISECTION_STEP_COUNT && text_passes_alone && passing_amount > 0; step += 1) {
            f32 amount = 0.5f * (failing_amount + passing_amount);
            bool passes = base_ui__contrast_worst(colour_mixed(text, pole, amount), group, colors, opaque_material_array, pulse_lightening) >= contrast_minimum;
            if (passes) passing_amount = amount;
            else failing_amount = amount;
        }
        u32 text_pushed = passing_amount > 0 ? colour_mixed(text, pole, passing_amount) : text;
        colors[group->text] = text_passes_alone ? text_pushed : pole;
    }

    bool background_is_dark = background.x < 0.5f;
    for (u32 material_number = 0; material_number < BASE_UI_MATERIAL_COUNT && background_is_dark; material_number += 1) material_array[material_number].caustic = 0;

    if (background_is_dark) {
        u32 emboss_opacity = colors[BASE_UI_COLOR_INDEX(emboss_highlight_color)] & 0xff;
        colors[BASE_UI_COLOR_INDEX(emboss_highlight_color)] = emboss_opacity;
        colors[BASE_UI_COLOR_INDEX(radio_button_dot_color)] = colors[BASE_UI_COLOR_INDEX(accent_text_color)];
        colors[BASE_UI_COLOR_INDEX(check_mark_color)] = colors[BASE_UI_COLOR_INDEX(accent_text_color)];
    }

    // NOTE(felix): A checked radio button or checkbox shows its white mark on the accent, lightened by the material and by the gloss at the mark's top edge. On a dark window the accent's lightness is lowered until the mark reaches 3:1 there, the minimum for graphics that are not text.
    f32 mark_contrast_minimum = 3.f;
    u32 control_accent = colors[BASE_UI_COLOR_INDEX(materials.control.accent_color)];
    u32 mark = colors[BASE_UI_COLOR_INDEX(check_mark_color)];
    f32 checked_lightening = style->materials.control.checked_lightening;
    const Base_UI_Material *control_material = &style->materials.control;
    f32 mark_top_fraction = 0.5f * (style->metrics.radio_button_size - style->metrics.radio_button_dot_size) / style->metrics.radio_button_size;
    f32 gloss_fraction = MIN(mark_top_fraction / MAX(control_material->gloss_height, 0.001f), 1.f);
    f32 checked_gloss_top = control_material->gloss * control_material->accent_gloss_scale;
    f32 checked_gloss_middle = control_material->gloss_at_middle * control_material->accent_gloss_scale;
    f32 checked_gloss = MIN(checked_gloss_top + (checked_gloss_middle - checked_gloss_top) * gloss_fraction, 1.f);
    calc_V4 control_accent_oklch = {0};
    colour_oklch_from_packed(control_accent, &control_accent_oklch.x);
    f32 darkening_failing = 0;
    f32 darkening_passing = 1.f;
    for (u32 step = 0; step < BISECTION_STEP_COUNT && background_is_dark; step += 1) {
        f32 darkening = 0.5f * (darkening_failing + darkening_passing);
        calc_V4 seen_oklch = control_accent_oklch;
        seen_oklch.x *= 1.f - darkening;
        seen_oklch.x += checked_lightening * (1.f - seen_oklch.x);
        u32 seen_under_gloss = colour_mixed(colour_packed_from_oklch(&seen_oklch.x), white, checked_gloss);
        bool passes = colour_contrast_ratio(mark, seen_under_gloss) >= mark_contrast_minimum;
        if (passes) darkening_passing = darkening;
        else darkening_failing = darkening;
    }
    calc_V4 undarkened_oklch = control_accent_oklch;
    undarkened_oklch.x += checked_lightening * (1.f - undarkened_oklch.x);
    bool mark_passes_undarkened = colour_contrast_ratio(mark, colour_mixed(colour_packed_from_oklch(&undarkened_oklch.x), white, checked_gloss)) >= mark_contrast_minimum;
    bool darkens_indicator = background_is_dark && !mark_passes_undarkened;
    calc_V4 darkened_accent_oklch = control_accent_oklch;
    darkened_accent_oklch.x *= 1.f - darkening_passing;
    colors[BASE_UI_COLOR_INDEX(indicator_checked_color)] = darkens_indicator ? colour_packed_from_oklch(&darkened_accent_oklch.x) : control_accent;


    memcpy(&theme.colors, colors, sizeof(theme.colors));
    memcpy(&theme.materials, material_array, sizeof(theme.materials));

    theme.help_tag_style.bg_color = theme.colors.help_tag_background_color;
    theme.help_tag_style.fg_color = theme.colors.help_tag_text_color;
    theme.help_tag_style.border_color = theme.colors.help_tag_border_color;
    theme.help_tag_style.shadow_color = theme.colors.help_tag_shadow_color;
    return theme;
}

static const Base_UI_Theme *base_ui_theme;

static animate_State base_ui__animations;

#define BASE_TEXT_SHORTCUT(key_, modifiers_, kind_, movement_) { .key = key_, .modifiers = modifiers_, .command = { .kind = text_input_Command_Kind_##kind_, .movement = text_input_Movement_##movement_ } }
#define BASE_TEXT_SHORTCUT_VERTICAL(key_, modifiers_, kind_, line_step_, steps_page_) { .key = key_, .modifiers = modifiers_, .command = { .kind = text_input_Command_Kind_##kind_, .movement = text_input_Movement_OFFSET_VERTICAL }, .line_step = line_step_, .steps_page = steps_page_, .is_multi_line_only = true }
#define BASE_TEXT_SHORTCUT_PASTE(key_, modifiers_) { .key = key_, .modifiers = modifiers_, .command = { .kind = text_input_Command_Kind_INSERT }, .action = Base_Text_Shortcut_Action_PASTE }
#define BASE_TEXT_SHORTCUT_UNDO(key_, modifiers_) { .key = key_, .modifiers = modifiers_, .action = Base_Text_Shortcut_Action_UNDO }
#define BASE_TEXT_SHORTCUT_REDO(key_, modifiers_) { .key = key_, .modifiers = modifiers_, .action = Base_Text_Shortcut_Action_REDO }
#define BASE_TEXT_SHORTCUT_TAB { .key = App_Key_TAB, .command = { .kind = text_input_Command_Kind_INSERT, .insert = "	", .insert_count = 1 }, .is_multi_line_only = true }
#define BASE_TEXT_SHORTCUT_NEWLINE(modifiers_) { .key = App_Key_RETURN, .modifiers = modifiers_, .command = { .kind = text_input_Command_Kind_INSERT, .insert = "\n", .insert_count = 1 }, .is_multi_line_only = true }

enum {
    BASE_TEXT_CONTROL = App_Modifier_CONTROL,
    BASE_TEXT_SHIFT = App_Modifier_SHIFT,
    BASE_TEXT_ALT = App_Modifier_ALT,
    BASE_TEXT_SUPER = App_Modifier_SUPER,
};

static const Base_Text_Shortcut base_text_shortcuts_windows_linux[] = {
    BASE_TEXT_SHORTCUT(App_Key_LEFT, 0, MOVE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, 0, MOVE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_SHIFT, SELECT, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_SHIFT, SELECT, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_CONTROL, MOVE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_CONTROL, MOVE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, SELECT, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, SELECT, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_HOME, 0, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_END, 0, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, BASE_TEXT_SHIFT, SELECT, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_END, BASE_TEXT_SHIFT, SELECT, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, BASE_TEXT_CONTROL, MOVE, START),
    BASE_TEXT_SHORTCUT(App_Key_END, BASE_TEXT_CONTROL, MOVE, END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, SELECT, START),
    BASE_TEXT_SHORTCUT(App_Key_END, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, SELECT, END),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, 0, MOVE, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, 0, MOVE, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, BASE_TEXT_SHIFT, SELECT, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, BASE_TEXT_SHIFT, SELECT, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_UP, 0, MOVE, -1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_DOWN, 0, MOVE, 1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_UP, BASE_TEXT_SHIFT, SELECT, -1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_DOWN, BASE_TEXT_SHIFT, SELECT, 1, true),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, 0, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_SHIFT, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_CONTROL, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, 0, DELETE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, BASE_TEXT_CONTROL, DELETE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, BASE_TEXT_SHIFT, CUT, LEFT),
    BASE_TEXT_SHORTCUT('A', BASE_TEXT_CONTROL, SELECT_ALL, LEFT),
    BASE_TEXT_SHORTCUT('C', BASE_TEXT_CONTROL, COPY, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_INSERT, BASE_TEXT_CONTROL, COPY, LEFT),
    BASE_TEXT_SHORTCUT('X', BASE_TEXT_CONTROL, CUT, LEFT),
    BASE_TEXT_SHORTCUT_PASTE('V', BASE_TEXT_CONTROL),
    BASE_TEXT_SHORTCUT_PASTE(App_Key_INSERT, BASE_TEXT_SHIFT),
    BASE_TEXT_SHORTCUT_UNDO('Z', BASE_TEXT_CONTROL),
    BASE_TEXT_SHORTCUT_UNDO(App_Key_BACKSPACE, BASE_TEXT_ALT),
    BASE_TEXT_SHORTCUT_REDO('Y', BASE_TEXT_CONTROL),
    BASE_TEXT_SHORTCUT_REDO('Z', BASE_TEXT_CONTROL | BASE_TEXT_SHIFT),
    BASE_TEXT_SHORTCUT_NEWLINE(0),
    BASE_TEXT_SHORTCUT_NEWLINE(BASE_TEXT_SHIFT),
    BASE_TEXT_SHORTCUT_TAB,
};

static const Base_Text_Shortcut base_text_shortcuts_macos[] = {
    BASE_TEXT_SHORTCUT(App_Key_LEFT, 0, MOVE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, 0, MOVE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_SHIFT, SELECT, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_SHIFT, SELECT, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_ALT, MOVE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_ALT, MOVE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_ALT | BASE_TEXT_SHIFT, SELECT, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_ALT | BASE_TEXT_SHIFT, SELECT, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_SUPER, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_SUPER, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_SUPER | BASE_TEXT_SHIFT, SELECT, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_SUPER | BASE_TEXT_SHIFT, SELECT, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_UP, BASE_TEXT_SUPER, MOVE, START),
    BASE_TEXT_SHORTCUT(App_Key_DOWN, BASE_TEXT_SUPER, MOVE, END),
    BASE_TEXT_SHORTCUT(App_Key_UP, BASE_TEXT_SUPER | BASE_TEXT_SHIFT, SELECT, START),
    BASE_TEXT_SHORTCUT(App_Key_DOWN, BASE_TEXT_SUPER | BASE_TEXT_SHIFT, SELECT, END),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, 0, MOVE, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, 0, MOVE, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, BASE_TEXT_SHIFT, SELECT, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, BASE_TEXT_SHIFT, SELECT, 1, false),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, 0, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_SHIFT, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_ALT, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_SUPER, DELETE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, 0, DELETE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, BASE_TEXT_ALT, DELETE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT('A', BASE_TEXT_SUPER, SELECT_ALL, LEFT),
    BASE_TEXT_SHORTCUT('C', BASE_TEXT_SUPER, COPY, LEFT),
    BASE_TEXT_SHORTCUT('X', BASE_TEXT_SUPER, CUT, LEFT),
    BASE_TEXT_SHORTCUT_PASTE('V', BASE_TEXT_SUPER),
    BASE_TEXT_SHORTCUT_UNDO('Z', BASE_TEXT_SUPER),
    BASE_TEXT_SHORTCUT_REDO('Z', BASE_TEXT_SUPER | BASE_TEXT_SHIFT),
    BASE_TEXT_SHORTCUT('A', BASE_TEXT_CONTROL, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT('E', BASE_TEXT_CONTROL, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT('B', BASE_TEXT_CONTROL, MOVE, LEFT),
    BASE_TEXT_SHORTCUT('F', BASE_TEXT_CONTROL, MOVE, RIGHT),
    BASE_TEXT_SHORTCUT_VERTICAL('P', BASE_TEXT_CONTROL, MOVE, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL('N', BASE_TEXT_CONTROL, MOVE, 1, false),
    BASE_TEXT_SHORTCUT('D', BASE_TEXT_CONTROL, DELETE, RIGHT),
    BASE_TEXT_SHORTCUT('H', BASE_TEXT_CONTROL, DELETE, LEFT),
    BASE_TEXT_SHORTCUT('K', BASE_TEXT_CONTROL, DELETE, LINE_END),
    BASE_TEXT_SHORTCUT_NEWLINE(0),
    BASE_TEXT_SHORTCUT_NEWLINE(BASE_TEXT_SHIFT),
    BASE_TEXT_SHORTCUT_TAB,
};

static const Base_Text_Shortcut base_text_shortcuts_web[] = {
    BASE_TEXT_SHORTCUT(App_Key_LEFT, 0, MOVE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, 0, MOVE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_SHIFT, SELECT, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_SHIFT, SELECT, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_CONTROL, MOVE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_CONTROL, MOVE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, SELECT, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, SELECT, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_ALT, MOVE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_ALT, MOVE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_ALT | BASE_TEXT_SHIFT, SELECT, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_ALT | BASE_TEXT_SHIFT, SELECT, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_HOME, 0, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_END, 0, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, BASE_TEXT_SHIFT, SELECT, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_END, BASE_TEXT_SHIFT, SELECT, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_SUPER, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_SUPER, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, BASE_TEXT_SUPER | BASE_TEXT_SHIFT, SELECT, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, BASE_TEXT_SUPER | BASE_TEXT_SHIFT, SELECT, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, BASE_TEXT_CONTROL, MOVE, START),
    BASE_TEXT_SHORTCUT(App_Key_END, BASE_TEXT_CONTROL, MOVE, END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, SELECT, START),
    BASE_TEXT_SHORTCUT(App_Key_END, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, SELECT, END),
    BASE_TEXT_SHORTCUT(App_Key_UP, BASE_TEXT_SUPER, MOVE, START),
    BASE_TEXT_SHORTCUT(App_Key_DOWN, BASE_TEXT_SUPER, MOVE, END),
    BASE_TEXT_SHORTCUT(App_Key_UP, BASE_TEXT_SUPER | BASE_TEXT_SHIFT, SELECT, START),
    BASE_TEXT_SHORTCUT(App_Key_DOWN, BASE_TEXT_SUPER | BASE_TEXT_SHIFT, SELECT, END),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, 0, MOVE, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, 0, MOVE, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, BASE_TEXT_SHIFT, SELECT, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, BASE_TEXT_SHIFT, SELECT, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_UP, 0, MOVE, -1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_DOWN, 0, MOVE, 1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_UP, BASE_TEXT_SHIFT, SELECT, -1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_DOWN, BASE_TEXT_SHIFT, SELECT, 1, true),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, 0, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_SHIFT, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_CONTROL, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_CONTROL | BASE_TEXT_SHIFT, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_ALT, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, BASE_TEXT_SUPER, DELETE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, 0, DELETE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, BASE_TEXT_CONTROL, DELETE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, BASE_TEXT_ALT, DELETE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, BASE_TEXT_SHIFT, CUT, LEFT),
    BASE_TEXT_SHORTCUT('A', BASE_TEXT_CONTROL, SELECT_ALL, LEFT),
    BASE_TEXT_SHORTCUT('A', BASE_TEXT_SUPER, SELECT_ALL, LEFT),
    BASE_TEXT_SHORTCUT('C', BASE_TEXT_CONTROL, COPY, LEFT),
    BASE_TEXT_SHORTCUT('C', BASE_TEXT_SUPER, COPY, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_INSERT, BASE_TEXT_CONTROL, COPY, LEFT),
    BASE_TEXT_SHORTCUT('X', BASE_TEXT_CONTROL, CUT, LEFT),
    BASE_TEXT_SHORTCUT('X', BASE_TEXT_SUPER, CUT, LEFT),
    BASE_TEXT_SHORTCUT_PASTE('V', BASE_TEXT_CONTROL),
    BASE_TEXT_SHORTCUT_UNDO('Z', BASE_TEXT_CONTROL),
    BASE_TEXT_SHORTCUT_UNDO('Z', BASE_TEXT_SUPER),
    BASE_TEXT_SHORTCUT_REDO('Y', BASE_TEXT_CONTROL),
    BASE_TEXT_SHORTCUT_REDO('Z', BASE_TEXT_CONTROL | BASE_TEXT_SHIFT),
    BASE_TEXT_SHORTCUT_REDO('Z', BASE_TEXT_SUPER | BASE_TEXT_SHIFT),
    BASE_TEXT_SHORTCUT_NEWLINE(0),
    BASE_TEXT_SHORTCUT_NEWLINE(BASE_TEXT_SHIFT),
    BASE_TEXT_SHORTCUT_TAB,
};

typedef struct {
    const Base_Text_Shortcut *shortcuts;
    u32 count;
} Base_Text_Shortcuts;

#if BASE_OS == BASE_OS_WASM
    #define BASE_TEXT_SHORTCUTS_FOR_OS base_text_shortcuts_web
#elif BASE_OS & BASE_OS_ANY_APPLE
    #define BASE_TEXT_SHORTCUTS_FOR_OS base_text_shortcuts_macos
#else
    #define BASE_TEXT_SHORTCUTS_FOR_OS base_text_shortcuts_windows_linux
#endif
static const Base_Text_Shortcuts base_text_shortcuts = { BASE_TEXT_SHORTCUTS_FOR_OS, COUNT_OF(BASE_TEXT_SHORTCUTS_FOR_OS) };

static ui_Box *base_ui__text_focus_box;
static bool base_ui__text_focus_is_multi_line;

typedef struct {
    char text[64];
    u32 count;
    f32 seconds_since_input;
    u64 frame_id_of_input;
    bool is_matched;
} Base_UI_Type_Select;

static Base_UI_Type_Select base_ui__type_select;

typedef struct {
    Base_UI_List_State *state;
    ui_Box *rows;
    u32 first_row;
    u64 frame_id;
} Base_UI_Type_Select_List;

static Base_UI_Type_Select_List base_ui__type_select_list;

static bool base_ui__type_select_matches(u64 frame_id, const char *label) {
    Base_UI_Type_Select *type_select = &base_ui__type_select;
    bool matches = type_select->frame_id_of_input == frame_id && !type_select->is_matched && type_select->count > 0 && label != 0;
    for (u32 i = 0; matches && i < type_select->count; i += 1) {
        char typed = type_select->text[i];
        char labelled = label[i];
        if (typed >= 'A' && typed <= 'Z') typed = (char)(typed - 'A' + 'a');
        if (labelled >= 'A' && labelled <= 'Z') labelled = (char)(labelled - 'A' + 'a');
        matches = labelled != 0 && typed == labelled;
    }
    if (matches) type_select->is_matched = true;
    return matches;
}

static const char *base_ui__first_text(ui_Box *box) {
    const char *text = 0;
    if (box != 0 && (box->flags & ui_Flag_DRAW_TEXT) && box->display_string != 0) text = box->display_string;
    for (ui_Box *child = box != 0 ? box->first_child : 0; text == 0 && child != 0; child = child->next_sibling) text = base_ui__first_text(child);
    return text;
}
static bool base_ui__cursor_is_hidden_by_typing;
static calc_V2 base_ui__mouse_position_at_typing;

static f32 base_ui__default_button_pulse_phase;
static f32 base_ui__progress_stripe_phase;
static f32 base_ui__spinner_phase;
enum { BASE_UI_SPINNER_SPOKE_COUNT = 12 };

static ui_Box *base_ui_begin(ui_State *ui, App_Frame_Info *frame, f32 scale, const Base_UI_Theme_Preset *theme_preset, Base_UI_Appearance appearance) {
    static Base_UI_Theme theme;
    static const Base_UI_Theme_Preset *theme_preset_derived;
    static bool is_dark_derived;

    ui->scale = scale;
    Platform *platform = ui->user_data;
    platform->cursor_shape = Cursor_Shape_POINTER;
    platform->text_input = (App_Text_Input){0};

    bool system_is_dark = !!(frame->preferences & App_Preference_DARK);
    bool is_dark = appearance == Base_UI_Appearance_SYSTEM ? system_is_dark : appearance == Base_UI_Appearance_DARK;
    bool theme_is_stale = theme_preset != theme_preset_derived || is_dark != is_dark_derived;
    if (theme_is_stale) {
        theme = base_ui_theme_derive(&theme_preset->colors[is_dark], &theme_preset->style);
        theme.is_dark = is_dark;
        base_ui_theme = &theme;
        theme_preset_derived = theme_preset;
        is_dark_derived = is_dark;
        platform_window_dark_set(platform, is_dark);
    }
    if (frame->double_click_seconds > 0) ui->double_click_seconds = frame->double_click_seconds;

    bool mouse_moved = frame->mouse_position.x - base_ui__mouse_position_at_typing.x != 0.f || frame->mouse_position.y - base_ui__mouse_position_at_typing.y != 0.f;
    bool mouse_was_used = mouse_moved || frame->scroll != 0.f;
    for (int button = 0; button < App_Mouse_Button_MAX_VALUE; button += 1) mouse_was_used = mouse_was_used || frame->mouse_clicked[button];
    if (mouse_was_used) base_ui__cursor_is_hidden_by_typing = false;

    if (base_ui_icons.check_mark == 0) {
        META(embed "src/base/assets/check_mark.svg")
        META(embed "src/base/assets/cross.svg")
        META(embed "src/base/assets/gear.svg")
        META(embed "src/base/assets/magnifier.svg")
        META(embed "src/base/assets/minus.svg")
        META(embed "src/base/assets/plus.svg")
        META(embed "src/base/assets/slider_knob_pointed.svg")
        META(embed "src/base/assets/slider_knob_pointed_outline.svg")
        META(embed "src/base/assets/spinner_spoke.svg")
        META(embed "src/base/assets/title_bar_close.svg")
        META(embed "src/base/assets/title_bar_maximise.svg")
        META(embed "src/base/assets/title_bar_minimise.svg")
        META(embed "src/base/assets/title_bar_restore.svg")
        META(embed "src/base/assets/triangle.svg")
        base_ui_icons.check_mark = base_icon_from_embedded_file(platform, S("src/base/assets/check_mark.svg"));
        base_ui_icons.cross = base_icon_from_embedded_file(platform, S("src/base/assets/cross.svg"));
        base_ui_icons.gear = base_icon_from_embedded_file(platform, S("src/base/assets/gear.svg"));
        base_ui_icons.magnifier = base_icon_from_embedded_file(platform, S("src/base/assets/magnifier.svg"));
        base_ui_icons.minus = base_icon_from_embedded_file(platform, S("src/base/assets/minus.svg"));
        base_ui_icons.plus = base_icon_from_embedded_file(platform, S("src/base/assets/plus.svg"));
        base_ui_icons.slider_knob_pointed = base_icon_from_embedded_file(platform, S("src/base/assets/slider_knob_pointed.svg"));
        base_ui_icons.slider_knob_pointed_outline = base_icon_from_embedded_file(platform, S("src/base/assets/slider_knob_pointed_outline.svg"));
        base_ui_icons.spinner_spoke = base_icon_from_embedded_file(platform, S("src/base/assets/spinner_spoke.svg"));
        base_ui_icons.title_bar_close = base_icon_from_embedded_file(platform, S("src/base/assets/title_bar_close.svg"));
        base_ui_icons.title_bar_maximise = base_icon_from_embedded_file(platform, S("src/base/assets/title_bar_maximise.svg"));
        base_ui_icons.title_bar_minimise = base_icon_from_embedded_file(platform, S("src/base/assets/title_bar_minimise.svg"));
        base_ui_icons.title_bar_restore = base_icon_from_embedded_file(platform, S("src/base/assets/title_bar_restore.svg"));
        base_ui_icons.triangle = base_icon_from_embedded_file(platform, S("src/base/assets/triangle.svg"));
    }

    ui->window_size[ui_X] = (frame->window_size.x - frame->safe_area_inset_left - frame->safe_area_inset_right) / scale;
    ui->window_size[ui_Y] = (frame->window_size.y - frame->safe_area_inset_top - frame->safe_area_inset_bottom) / scale;
    assert(ui->window_size[ui_X] != 0.f);
    assert(ui->window_size[ui_Y] != 0.f);

    ui->mouse_position[ui_X] = frame->mouse_position.x / scale;
    ui->mouse_position[ui_Y] = frame->mouse_position.y / scale;

    _Static_assert(sizeof ui->mouse_clicked == sizeof frame->mouse_clicked, "Base and UI types must be identical.");
    memcpy(ui->mouse_clicked, frame->mouse_clicked, sizeof ui->mouse_clicked);

    _Static_assert(sizeof ui->mouse_down == sizeof frame->mouse_down, "Base and UI types must be identical.");
    memcpy(ui->mouse_down, frame->mouse_down, sizeof ui->mouse_down);

    enum { MOUSE_WHEEL_STEP_LOGICAL = 60 };
    ui->scroll_offset[ui_X] = 0;
    ui->scroll_offset[ui_Y] = -frame->scroll * (f32)MOUSE_WHEEL_STEP_LOGICAL * frame->dpi_scale / scale;

    _Static_assert(sizeof ui->key_down == sizeof frame->key_down, "Base and UI types must be identical.");
    memcpy(ui->key_down, frame->key_down, sizeof ui->key_down);

    bool text_focus_box_was_built = base_ui__text_focus_box != 0 && base_ui__text_focus_box->frame_id == ui->frame_id;
    if (!text_focus_box_was_built) base_ui__text_focus_box = 0;
    if (base_ui__text_focus_box != 0) {
        App_Modifiers modifiers = app_modifiers_down(frame);
        for (u32 i = 0; i < base_text_shortcuts.count; i += 1) {
            const Base_Text_Shortcut *shortcut = &base_text_shortcuts.shortcuts[i];
            bool field_uses_shortcut = shortcut->modifiers == modifiers && (!shortcut->is_multi_line_only || base_ui__text_focus_is_multi_line);
            if (field_uses_shortcut) frame->key_pressed[shortcut->key] = false;
        }
        bool command_modifier_is_down = !!(modifiers & (App_Modifier_CONTROL | App_Modifier_SUPER));
        bool alt_graph_is_down = (modifiers & (App_Modifier_CONTROL | App_Modifier_ALT)) == (App_Modifier_CONTROL | App_Modifier_ALT);
        bool keys_type_text = !command_modifier_is_down || alt_graph_is_down;
        if (keys_type_text) memset(&frame->key_pressed[' '], 0, App_Key__ASCII_DELIMITER - ' ');
    }

    Base_UI_Type_Select *type_select = &base_ui__type_select;
    enum { TYPE_SELECT_RESET_MILLISECONDS = 1000 };
    type_select->seconds_since_input += frame->seconds_since_last_frame;
    for (u32 i = 0; base_ui__text_focus_box == 0 && i < frame->input_event_count; i += 1) {
        App_Input_Event event = frame->input_events[i];
        if (event.key == App_Key_NIL) {
            bool starts_new_text = type_select->seconds_since_input * 1000.f > (f32)TYPE_SELECT_RESET_MILLISECONDS;
            if (starts_new_text) type_select->count = 0;
            u32 kept = MIN((u32)event.text_count, (u32)sizeof type_select->text - type_select->count);
            memcpy(type_select->text + type_select->count, frame->input_text + event.text_offset, kept);
            type_select->count += kept;
            type_select->seconds_since_input = 0;
            type_select->frame_id_of_input = ui->frame_id + 1;
            type_select->is_matched = false;
        }
    }

    _Static_assert(sizeof ui->key_pressed == sizeof frame->key_pressed, "Base and UI types must be identical.");
    memcpy(ui->key_pressed, frame->key_pressed, sizeof ui->key_pressed);

    ui->seconds_since_last_frame = frame->seconds_since_last_frame;
    animate_update_all(&base_ui__animations, frame->seconds_since_last_frame);
    base_ui__thumb_to_place_count = 0;
    base_ui__default_button_pulse_phase = animate_phase_advance(base_ui__default_button_pulse_phase, frame->seconds_since_last_frame, base_ui_theme->default_button_pulse_seconds);
    base_ui__progress_stripe_phase = animate_phase_advance(base_ui__progress_stripe_phase, frame->seconds_since_last_frame, base_ui_theme->progress_stripe_period_seconds);
    base_ui__spinner_phase = animate_phase_advance(base_ui__spinner_phase, frame->seconds_since_last_frame, base_ui_theme->spinner_period_seconds);

    ui_begin(ui);
    ui_Box *root = ui_push(ui, ui_Y, 0);
    root->rectangle.position[ui_X] = frame->safe_area_inset_left / scale;
    root->rectangle.position[ui_Y] = frame->safe_area_inset_top / scale;
    return root;
}


// TODO(felix): Gloss, glassiness and depth: gel highlights, specular bands, inner shadows and refraction. Try stuff!

static void base_ui__push_button_colors_set(ui_Box *box, Base_UI_Push_Button_Look look, bool pressed_down) {
    const Base_UI_Theme_Colors *colors = &base_ui_theme->colors;
    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    u32 pressed_text_colors[Base_UI_Push_Button_Look_COUNT] = {
        [Base_UI_Push_Button_Look_PLAIN] = colors->push_button_pressed_text_color,
        [Base_UI_Push_Button_Look_DEFAULT] = colors->accent_text_color,
        [Base_UI_Push_Button_Look_INSET] = colors->segment_selected_text_color,
    };
    bool shows_press = pressed_down && !disabled;
    u32 enabled_background_color = pressed_down ? colors->control_pressed_color : colors->control_color;
    box->style.bg_color = disabled ? colors->control_disabled_color : enabled_background_color;
    box->style.fg_color = shows_press ? pressed_text_colors[look] : colors->text_color;
    bool is_selected_segment = look == Base_UI_Push_Button_Look_INSET && pressed_down;
    u32 enabled_border_color = is_selected_segment ? colors->segment_selected_border_color : colors->push_button_border_color;
    box->style.border_color = disabled ? colors->control_disabled_border_color : enabled_border_color;
}


static const f32 base_ui__drag_scale_while_alt_held = 0.1f;



static void base_ui_bezel_gradient(ui_Box *control) {
    bool disabled = !!(control->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool pressed_down = !!(control->flags & ui_Flag_HELD_OVER);
    u32 background = pressed_down ? base_ui_theme->colors.bezel_gradient_pressed_color : base_ui_theme->colors.bezel_gradient_color;
    if (disabled) background = base_ui_theme->colors.control_disabled_color;

    control->flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
    control->style.bg_color = background;
    control->style.border_radius = 0;
    control->style.padding[ui_Side_LEFT] = control->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.bezel_gradient_padding;
    control->style.border_color = base_ui_theme->colors.bezel_gradient_border_color;
    control->style.border_width = 1.f;
    control->user_data = Base_UI_Draw_NONE;
}

static void base_ui_bezel_none(ui_Box *control) {
    control->flags &= ~(ui_Flags)(ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER);
    control->style.fg_color = 0;
    bool is_popup_button = (control->user_data & 0xff) == Base_UI_Draw_POPUP_BUTTON;
    if (is_popup_button) {
        control->user_data |= (u64)1 << 9;
        control->style.padding[ui_Side_LEFT] = base_ui_theme->metrics.bezel_none_popup_padding_left;
        control->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.bezel_none_popup_padding_right;
    }
}

static void base_ui_bezel_textured(ui_Box *control) {
    bool has_textured_colors = (base_ui_theme->colors.textured_top_color & 0xff) != 0;
    bool disabled = !!(control->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool pressed_down = !!(control->flags & ui_Flag_HELD_OVER);
    bool is_pushed_in_segment = (control->user_data & 0xff) == Base_UI_Draw_SEGMENT && ((control->user_data >> 8) & 1);
    if (has_textured_colors || is_pushed_in_segment) control->user_data &= ~((u64)0xff << 48);
    if (is_pushed_in_segment) control->user_data |= (u64)Base_UI_Material_Part_INSET_TEXTURED << 48;
    if (!is_pushed_in_segment) control->style.bg_color = pressed_down ? base_ui_theme->colors.bezel_textured_pressed_color : base_ui_theme->colors.bezel_textured_color;
    if (is_pushed_in_segment && !disabled) control->style.fg_color = base_ui_theme->colors.segment_selected_textured_text_color;
    if (disabled) control->style.bg_color = base_ui_theme->colors.bezel_textured_disabled_color;

    control->flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
    control->style.border_radius = base_ui_theme->metrics.bezel_textured_radius;
    control->style.border_color = has_textured_colors ? base_ui_theme->colors.textured_border_color : base_ui_theme->colors.bezel_textured_border_color;
    control->style.border_width = 1.f;
    control->style.text_double_color = is_pushed_in_segment ? base_ui_theme->colors.emboss_shadow_color : base_ui_theme->colors.emboss_highlight_color;
    control->user_data |= (u64)1 << 63;
}

typedef struct {
    ui_Box *menu_box;
    u64 frame_id_of_last_draw;
    f32 position[ui_Axis_COUNT];
    u32 parent_item;
    i32 highlighted_item;
    bool highlights_first_selectable;
    u32 rows_built;
    u32 row_count_of_last_frame;
    u64 unselectable_rows;
    u64 unselectable_rows_built;
    u64 submenu_rows;
    u64 submenu_rows_built;
} Base_UI_Menu_Level;

enum { BASE_UI_MAX_MENU_DEPTH = 4 };
enum { BASE_UI_FIRST_MENU_KEY_SIZE_GROUP = UI_MAX_SIZE_GROUPS - (BASE_UI_MAX_MENU_DEPTH + 1) };
_Static_assert(BASE_UI_FIRST_MENU_KEY_SIZE_GROUP > 0, "base reserves one size group per menu level for the shortcut key column");

typedef struct {
    ui_Box *button;
    u64 frame_id_of_last_draw;
    u64 frame_id_of_open;
    f32 menu_position[ui_Axis_COUNT];
    f32 previous_mouse_position[ui_Axis_COUNT];
    bool is_tracking_opening_press;
    bool mouse_was_down;
    f32 seconds_on_scroll_arrow;
    f32 seconds_until_next_scroll;
    Base_UI_Menu_Level levels[BASE_UI_MAX_MENU_DEPTH + 1];
    u32 open_depth;
    f32 safe_triangle_anchor[ui_Axis_COUNT];
    i32 safe_triangle_level;
    u32 safe_triangle_parent_item;
    f32 seconds_since_mouse_moved;
    i32 hover_level;
    i32 hover_item;
    f32 hover_seconds;
    i32 submenu_request_level;
    i32 submenu_request_item;
    bool submenu_request_is_from_keyboard;
    u64 frame_id_of_submenu_request;
    u64 chosen_chain_id;
    u32 chosen_item_in_level;
    u64 frame_id_of_choice;
} Base_UI_Popup_Menu;

static Base_UI_Popup_Menu base_ui__popup_menu = { .levels = { [0] = { .highlighted_item = BASE_UI_INDEX_NONE } }, .hover_item = BASE_UI_INDEX_NONE, .safe_triangle_level = BASE_UI_INDEX_NONE };

static ui_Box *base_ui_button(ui_State *ui, Base_UI_Button_Role role, const char *format, ...) {
    static ui_Box *base_ui__held_push_button;
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_DRAW_TEXT | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    App_Key role_key = App_Key_NIL;
    if (role == Base_UI_Button_Role_DEFAULT) role_key = App_Key_RETURN;
    if (role == Base_UI_Button_Role_CANCEL) role_key = App_Key_ESCAPE;
    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool menu_was_shown_last_frame = base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;
    bool role_key_applies = !disabled && role_key != App_Key_NIL && !menu_was_shown_last_frame;
    bool role_key_is_down = role_key_applies && frame->key_down[role_key];
    bool role_key_is_pressed = role_key_applies && frame->key_pressed[role_key];
    if (role_key_is_pressed) {
        box->flags |= ui_Flag_CLICKED;
        ui_show_press(ui, box);
    }

    bool pressed_down = (box->flags & ui_Flag_HELD_OVER) || role_key_is_down;

    if (box->flags & ui_Flag_HELD_LEFT) base_ui__held_push_button = box;
    bool other_push_button_is_held = ui->held_box != 0 && ui->held_box != box && ui->held_box == base_ui__held_push_button;
    bool looks_default = role == Base_UI_Button_Role_DEFAULT && !other_push_button_is_held;
    box->style = base_ui_theme->push_button_style;
    base_ui__push_button_colors_set(box, looks_default ? Base_UI_Push_Button_Look_DEFAULT : Base_UI_Push_Button_Look_PLAIN, pressed_down);
    Base_UI_Material_Part part = looks_default ? Base_UI_Material_Part_ACCENT_PULSING : Base_UI_Material_Part_NEUTRAL;
    box->user_data = (u64)part << 48;
    bool has_accent_text = looks_default && !disabled;
    if (has_accent_text) box->style.fg_color = base_ui_theme->colors.accent_text_color;

    f32 min_width = base_ui_theme->metrics.push_button_minimum_width;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = min_width };
    return box;
}

static ui_Box *base_ui_checkbox(ui_State *ui, bool *checked, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_DRAW_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);

    if (box->flags & ui_Flag_CLICKED) *checked = !*checked;

    f32 square_and_gap = base_ui_theme->metrics.checkbox_size + base_ui_theme->metrics.checkbox_label_gap;
    ui_Style style = {
        .font_size = base_ui_theme->metrics.font_size,
        .padding = { [ui_Side_LEFT] = square_and_gap + base_ui_theme->metrics.focus_ring_width, [ui_Side_TOP] = base_ui_theme->metrics.checkbox_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.checkbox_padding_right, [ui_Side_BOTTOM] = base_ui_theme->metrics.checkbox_padding_vertical },
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
        .fg_color = base_ui_theme->colors.text_color,
        .border_radius = 4.f,
    };
    box->style = style;
    bool has_label = box->display_string[0] != 0;
    if (!has_label) {
        f32 ring = base_ui_theme->metrics.focus_ring_width;
        box->style.padding[ui_Side_LEFT] = ring;
        box->style.padding[ui_Side_RIGHT] = box->style.padding[ui_Side_TOP] = box->style.padding[ui_Side_BOTTOM] = 0;
        box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.checkbox_size + 2.f * ring };
    }
    box->user_data = (u64)Base_UI_Draw_CHECKBOX | ((u64)*checked << 8);
    return box;
}

static f32 base_ui_drag_position(ui_State *ui, ui_Box *box, int axis, f32 position) {
    static f32 base_ui__drag_grab_offset;
    f32 mouse = ui->mouse_position[axis];
    if (box->flags & ui_Flag_PRESSED_LEFT) base_ui__drag_grab_offset = mouse - position;
    f32 dragged_position = (box->flags & ui_Flag_HELD_LEFT) ? mouse - base_ui__drag_grab_offset : position;
    return dragged_position;
}

static ui_Box *base_ui_column_header(ui_State *ui, f32 *width, Base_UI_Sort sort, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *cell = ui_pushv(ui, ui_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);

    bool is_sorted = sort != Base_UI_Sort_NONE;
    bool pressed_down = !!(cell->flags & ui_Flag_HELD_OVER);
    ui_Style style = {
        .font_size = base_ui_theme->metrics.small_font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.column_header_padding_left },
        .child_gap = base_ui_theme->metrics.column_header_gap,
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
        .bg_color = pressed_down ? base_ui_theme->colors.column_header_top_pressed_color : base_ui_theme->colors.column_header_top_color,
        .fg_color = base_ui_theme->colors.text_color,
    };
    cell->style = style;
    cell->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = *width };
    cell->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    if (is_sorted || pressed_down) {
        cell->flags |= ui_Flag_DRAW_BACKGROUND;
        cell->user_data = base_ui_gradient_user_data(ui_Y, base_ui_theme->colors.column_header_bottom_color);
    }

    ui_Box *previous_parent = ui_set_parent(ui, cell);
    ui_Box *text = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT | ui_Flag_CLIP_TO_PARENT, "%s###", cell->display_string);
    text->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    text->style.font_size = cell->style.font_size;
    if (is_sorted) {
        ui_Box *arrow = base_ui_icon(ui, base_ui_icons.triangle, sort == Base_UI_Sort_ASCENDING ? 0 : 0.5f, base_ui_theme->metrics.column_header_sort_arrow_width, base_ui_theme->metrics.column_header_sort_arrow_height, false);
        arrow->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.column_header_sort_arrow_padding;
        arrow->size[ui_X].value += arrow->style.padding[ui_Side_RIGHT];
    }
    ui_Box *separator = ui_push(ui, ui_Flag_DRAW_BACKGROUND, 0);
    separator->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
    separator->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    separator->style.bg_color = is_sorted ? base_ui_theme->colors.column_header_separator_sorted_color : base_ui_theme->colors.column_header_separator_color;

    f32 handle_width = base_ui_theme->metrics.column_resize_handle_width;
    ui_Box *handle = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##base ui column resize %u", cell->key_hash);
    handle->float_offset_from_parent_top_left[ui_X] = *width - 0.5f * handle_width;
    handle->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = handle_width };
    handle->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(cell->rectangle.size[ui_Y], 1.f) };
    f32 cell_left = cell->rectangle.position[ui_X];
    f32 right_edge = base_ui_drag_position(ui, handle, ui_X, cell_left + *width);
    if (handle->flags & ui_Flag_HELD_LEFT) *width = MAX(right_edge - cell_left, base_ui_theme->metrics.column_minimum_width);
    Platform *platform = ui->user_data;
    if (handle->flags & (ui_Flag_HOVERED | ui_Flag_HELD_LEFT)) platform->cursor_shape = Cursor_Shape_RESIZE_X;
    ui_set_parent(ui, previous_parent);
    return cell;
}

static ui_Box *base_ui_column_headers(ui_State *ui) {
    ui_Box *strip = ui_push(ui, ui_Y | ui_Flag_SCROLL_X | ui_Flag_CLIP_TO_PARENT, 0);
    strip->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    ui_Box *previous_parent = ui_set_parent(ui, strip);
    ui_Box *row = ui_push(ui, ui_X | ui_Flag_DRAW_BACKGROUND, 0);
    row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    row->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.column_headers_height };
    row->style.bg_color = base_ui_theme->colors.column_headers_top_color;
    row->user_data = base_ui_gradient_user_data(ui_Y, base_ui_theme->colors.column_headers_bottom_color);
    ui_Box *line = ui_push(ui, ui_Flag_DRAW_BACKGROUND, 0);
    line->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    line->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
    line->style.bg_color = base_ui_theme->colors.column_headers_line_color;
    ui_set_parent(ui, previous_parent);
    return row;
}

typedef struct {
    ui_Box *container;
    i32 item;
    f32 item_size;
    f32 press_position;
    f32 grab_offset;
    i32 insertion_index;
    f32 insertion_position;
    bool insertion_follows_item;
    bool is_dragging;
    bool has_snapshot;
} Base_UI_Reorder;

static Base_UI_Reorder base_ui__reorder;

typedef struct {
    unsigned container_key_hash;
    u32 generation;
    i32 first_displaced;
    i32 last_displaced;
    i32 dropped;
} Base_UI_Reorder_Settle;

static Base_UI_Reorder_Settle base_ui__reorder_settle;


// NOTE(felix): The dragged item is drawn once into a snapshot when its drag starts, and the snapshot follows the mouse along the axis, see-through. So the image stays when a row scrolls out of a virtualised list.
// TODO(felix): Consider a system that doesn't require this "snapshotting".
typedef struct {
    ui_Box *box_to_snapshot;
    int axis;
    f32 snapshot_position;
    f32 position;
    bool is_shown;
} Base_UI_Drag_Image;

static Base_UI_Drag_Image base_ui__drag_image;

static bool base_ui__box_is_inside(ui_Box *box, ui_Box *ancestor) {
    enum { MAX_DEPTH = 256 };
    bool is_inside = false;
    int depth = 0;
    for (ui_Box *b = box; b != 0 && !is_inside && depth < MAX_DEPTH; b = b->parent) {
        is_inside = b == ancestor;
        depth += 1;
    }
    return is_inside;
}

typedef struct {
    i32 moved_from;
    i32 moved_to;
} Base_UI_Reorder_Move;

static Base_UI_Reorder_Move base_ui__reorder_container(ui_State *ui, ui_Box *container, int axis, bool is_reorderable) {
    Platform *platform = ui->user_data;
    App_Frame_Info *app_frame = &platform->frame;
    int cross_axis = !axis;
    Base_UI_Reorder *reorder = &base_ui__reorder;
    Base_UI_Drag_Image *image = &base_ui__drag_image;
    Base_UI_Reorder_Move move = { .moved_from = BASE_UI_INDEX_NONE, .moved_to = BASE_UI_INDEX_NONE };
    if (reorder->container == container) {
        f32 mouse = ui->mouse_position[axis];
        bool mouse_is_down = app_frame->mouse_down[App_Mouse_Button_LEFT];
        bool moved_far_enough = fabsf(mouse - reorder->press_position) > 3.f;
        if (mouse_is_down && moved_far_enough && is_reorderable) reorder->is_dragging = true;

        if (reorder->is_dragging) {
            f32 view_start = container->rectangle.position[axis];
            f32 view_size = container->rectangle.size[axis];
            if (ui__scrolls_on_axis(container, axis)) {
                f32 edge = 16.f;
                f32 depth_before = (view_start + edge - mouse) / edge;
                f32 depth_after = (mouse - (view_start + view_size - edge)) / edge;
                f32 depth = MAX(depth_before, depth_after);
                f32 speed = 200.f + 600.f * MIN(depth, 4.f);
                f32 scroll_distance = speed * app_frame->seconds_since_last_frame;
                if (depth_before > 0) container->scroll_offset[axis] -= scroll_distance;
                if (depth_after > 0) container->scroll_offset[axis] += scroll_distance;
            }

            image->is_shown = true;
            image->axis = axis;
            image->position = mouse - reorder->grab_offset;

            // TODO(felix): Draw the insertion mark's circle as a ring once we have svg.h.
            ui_Box *parent = ui_set_parent(ui, container);
            f32 mark_position = reorder->insertion_position - view_start;
            f32 circle_size = 7.f;
            f32 line_thickness = 2.f;
            ui_Box *line = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND, 0);
            line->float_offset_from_parent_top_left[cross_axis] = circle_size;
            line->float_offset_from_parent_top_left[axis] = mark_position - 0.5f * line_thickness;
            line->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(container->rectangle.size[cross_axis] - circle_size, 0) };
            line->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = line_thickness };
            line->style.bg_color = base_ui_theme->colors.list_insertion_color;
            ui_Box *circle = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER, 0);
            circle->float_offset_from_parent_top_left[cross_axis] = 1.f;
            circle->float_offset_from_parent_top_left[axis] = mark_position - 0.5f * circle_size;
            circle->size[ui_X] = circle->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = circle_size };
            circle->style.bg_color = base_ui_theme->colors.list_insertion_circle_color;
            circle->style.border_color = base_ui_theme->colors.list_insertion_color;
            circle->style.border_width = line_thickness;
            circle->style.border_radius = 0.5f * circle_size;
            ui_set_parent(ui, parent);
        }

        bool cancels = app_frame->key_pressed[App_Key_ESCAPE];
        if (!mouse_is_down || cancels) {
            i32 new_index = reorder->insertion_index > reorder->item ? reorder->insertion_index - 1 : reorder->insertion_index;
            bool moves_item = reorder->is_dragging && !cancels && new_index != reorder->item;
            if (moves_item) {
                move.moved_from = reorder->item;
                move.moved_to = new_index;

                bool moves_toward_end = new_index > reorder->item;
                f32 gap = container->style.child_gap;
                f32 slot_shift = reorder->item_size + gap;
                f32 gap_before_dropped_slot = reorder->insertion_follows_item ? gap : 0;
                f32 dropped_slot_start = moves_toward_end ? reorder->insertion_position - reorder->item_size : reorder->insertion_position + gap_before_dropped_slot;
                Base_UI_Reorder_Settle *settle = &base_ui__reorder_settle;
                Base_UI_Reorder_Settle next_settle = {
                    .container_key_hash = container->key_hash,
                    .generation = settle->generation + 1,
                    .first_displaced = moves_toward_end ? reorder->item : new_index + 1,
                    .last_displaced = moves_toward_end ? new_index - 1 : reorder->item,
                    .dropped = new_index,
                };
                *settle = next_settle;
                u64 settle_id = ((u64)settle->container_key_hash << 32) | ((u64)settle->generation << 1);
                f32 displaced_start_offset = moves_toward_end ? slot_shift : -slot_shift;
                animate_start(&base_ui__animations, settle_id, displaced_start_offset, 0, base_ui_theme->reorder_curve);
                animate_start(&base_ui__animations, settle_id | 1, image->position - dropped_slot_start, 0, base_ui_theme->reorder_curve);
            }
            *reorder = (Base_UI_Reorder){0};
            image->is_shown = false;
        }
    }
    return move;
}

static void base_ui__reorder_item(ui_State *ui, ui_Box *container, int axis, u32 index, u32 first_index, ui_Box *item) {
    Base_UI_Reorder *reorder = &base_ui__reorder;
    f32 mouse = ui->mouse_position[axis];
    f32 item_start = item->rectangle.position[axis];
    f32 item_size = item->rectangle.size[axis];
    if (item->flags & ui_Flag_PRESSED_LEFT) {
        Base_UI_Reorder pressed = { .container = container, .item = (i32)index, .item_size = item_size, .press_position = mouse, .grab_offset = mouse - item_start };
        *reorder = pressed;
    }
    bool is_in_dragging_container = reorder->container == container && reorder->is_dragging;
    if (is_in_dragging_container) {
        if (index == first_index) {
            reorder->insertion_index = (i32)index;
            reorder->insertion_position = item_start;
            reorder->insertion_follows_item = false;
        }
        if (mouse > item_start + 0.5f * item_size) {
            reorder->insertion_index = (i32)index + 1;
            reorder->insertion_position = item_start + item_size;
            reorder->insertion_follows_item = true;
        }
    }

    Base_UI_Reorder_Settle *settle = &base_ui__reorder_settle;
    bool is_in_settling_container = settle->generation != 0 && settle->container_key_hash == container->key_hash;
    if (is_in_settling_container) {
        i32 item_index = (i32)index;
        bool is_displaced = settle->first_displaced <= item_index && item_index <= settle->last_displaced;
        bool is_dropped = item_index == settle->dropped;
        u64 settle_id = ((u64)settle->container_key_hash << 32) | ((u64)settle->generation << 1);
        if (is_displaced) item->offset_from_layout[axis] = animate_get(&base_ui__animations, settle_id, 0);
        if (is_dropped) item->offset_from_layout[axis] = animate_get(&base_ui__animations, settle_id | 1, 0);
    }
    bool takes_snapshot = is_in_dragging_container && reorder->item == (i32)index && !reorder->has_snapshot;
    if (takes_snapshot) {
        base_ui__drag_image.box_to_snapshot = item;
        reorder->has_snapshot = true;
    }
}

static Base_UI_List_Selection_Change base_ui__list_cursor_moved(Base_UI_List_State *state, u32 row, bool toggles, bool extends) {
    u32 previous_cursor_row = state->cursor_row;
    state->cursor_row = row;
    if (!extends) state->anchor_row = row;
    Base_UI_List_Selection_Change change = { .first_row = MIN(state->anchor_row, row), .last_row = MAX(state->anchor_row, row), .is_set = true, .toggles = toggles };
    if (extends) {
        change.cleared_first_row = MIN(state->anchor_row, previous_cursor_row);
        change.cleared_row_count = MAX(state->anchor_row, previous_cursor_row) - change.cleared_first_row + 1;
    } else if (!toggles) change.cleared_row_count = UINT32_MAX;
    return change;
}

static f32 base_ui__list_row_height(Base_UI_List_State *state, u32 row, f32 average_height) {
    bool is_recorded = row >= state->first_row && row - state->first_row < state->recorded_row_count;
    f32 height = is_recorded ? state->recorded_row_heights[row - state->first_row] : 0;
    return height > 0 ? height : average_height;
}

typedef struct {
    u32 first_row;
    f32 offset;
} Base_UI_List_Position;

static Base_UI_List_Position base_ui__list_position_settled(Base_UI_List_State *state, Base_UI_List_Position position, u32 row_count, f32 average_height, f32 view_height) {
    Base_UI_List_Position settled = position;
    settled.first_row = MIN(settled.first_row, row_count - 1);
    while (settled.offset < 0 && settled.first_row > 0) {
        settled.first_row -= 1;
        settled.offset += base_ui__list_row_height(state, settled.first_row, average_height);
    }
    settled.offset = MAX(settled.offset, 0);
    while (settled.first_row + 1 < row_count && settled.offset >= base_ui__list_row_height(state, settled.first_row, average_height)) {
        settled.offset -= base_ui__list_row_height(state, settled.first_row, average_height);
        settled.first_row += 1;
    }

    f32 filled = -settled.offset;
    for (u32 row = settled.first_row; row < row_count && filled < view_height; row += 1) filled += base_ui__list_row_height(state, row, average_height);
    if (filled < view_height) {
        settled.offset -= view_height - filled;
        while (settled.offset < 0 && settled.first_row > 0) {
            settled.first_row -= 1;
            settled.offset += base_ui__list_row_height(state, settled.first_row, average_height);
        }
        settled.offset = MAX(settled.offset, 0);
    }
    return settled;
}

static bool base_ui__box_contains_point(ui_Box *box, const f32 point[ui_Axis_COUNT]) {
    bool contains = true;
    for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        f32 start = box->rectangle.position[axis];
        f32 end = start + box->rectangle.size[axis];
        contains = contains && (start <= point[axis]);
        contains = contains && (point[axis] < end);
    }
    return contains;
}

static bool base_ui__row_mask_contains(u64 row_mask, i32 row) {
    enum { ROW_MASK_BIT_COUNT = 64 };
    bool row_fits_in_mask = 0 <= row && row < ROW_MASK_BIT_COUNT;
    bool contains = row_fits_in_mask && ((row_mask >> row) & 1);
    return contains;
}

static Base_UI_List base_ui_list_begin(ui_State *ui, Base_UI_List_Flags flags, u32 *selected_row, u32 virtual_row_count, i32 row_to_reveal, const char *format, ...) {
    static Base_UI_List_State base_ui__list_states[BASE_UI_MAX_LISTS];
    va_list arguments;
    va_start(arguments, format);
    ui_Box *frame = ui_pushv(ui, ui_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    App_Frame_Info *app_frame = &platform->frame;

    ui_Box *parent = ui_set_parent(ui, frame);
    // TODO(felix): A horizontal scroll bar, and column headers that scroll across with the rows.
    ui_Box *rows = ui_push(ui, ui_Y | ui_Flag_HOVERABLE | ui_Flag_FOCUSABLE | ui_Flag_SCROLL_X | ui_Flag_SCROLL_Y | ui_Flag_CLIP_TO_PARENT, "##base ui list rows %u", frame->key_hash);
    rows->size[ui_X] = rows->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    f32 view_height = rows->rectangle.size[ui_Y];
    Base_UI_List_State *state = 0;
    {
        Base_UI_List_State *least_recently_used = &base_ui__list_states[0];
        for (int i = 0; i < BASE_UI_MAX_LISTS; i += 1) {
            Base_UI_List_State *candidate = &base_ui__list_states[i];
            if (candidate->rows_key_hash == rows->key_hash) state = candidate;
            if (candidate->frame_id_of_last_use < least_recently_used->frame_id_of_last_use) least_recently_used = candidate;
        }
        if (state == 0) {
            state = least_recently_used;
            Base_UI_List_State fresh = { .rows_key_hash = rows->key_hash, .keyboard_row_built = BASE_UI_INDEX_NONE, .first_selected_row_built = BASE_UI_INDEX_NONE };
            *state = fresh;
        }
        state->frame_id_of_last_use = ui->frame_id;
    }
    bool rows_box_is_new = rows->rectangle.size[ui_Y] <= 0;
    if (rows_box_is_new) {
        view_height = state->view_height;
        rows->content_size[ui_Y] = state->content_height;
        rows->scroll_offset[ui_Y] = state->scroll_offset;
    }
    state->view_height = view_height;
    state->content_height = rows->content_size[ui_Y];
    state->scroll_offset = rows->scroll_offset[ui_Y];
    bool is_virtual = virtual_row_count > 0;
    u32 row_count = is_virtual ? virtual_row_count : state->row_count;
    state->row_count = 0;

    Base_UI_List_Selection_Change selection_change = {0};
    bool keyboard_is_on_list = !!(rows->flags & ui_Flag_FOCUSED);
    bool selects_multiple = !!(flags & Base_UI_List_Flag_SELECTION_MULTIPLE);
    bool menu_is_open = base_ui__popup_menu.button != 0 && base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;

    i32 arrow_step = menu_is_open ? 0 : (i32)app_frame->key_pressed[App_Key_DOWN] - (i32)app_frame->key_pressed[App_Key_UP];
    i32 page_step = menu_is_open ? 0 : (i32)app_frame->key_pressed[App_Key_PAGE_DOWN] - (i32)app_frame->key_pressed[App_Key_PAGE_UP];
    bool goes_to_first_row = !menu_is_open && app_frame->key_pressed[App_Key_HOME];
    bool goes_to_last_row = !menu_is_open && app_frame->key_pressed[App_Key_END];
    f32 estimated_row_height = row_count > 0 && rows->content_size[ui_Y] > 0 && !is_virtual ? rows->content_size[ui_Y] / (f32)row_count : 20.f;
    i32 rows_per_page = MAX((i32)(view_height / estimated_row_height) - 1, 1);
    i32 keyboard_row_step = arrow_step + page_step * rows_per_page;
    bool keyboard_moves_row = keyboard_row_step != 0 || goes_to_first_row || goes_to_last_row;

    bool keyboard_row_was_built = state->keyboard_row_built >= 0;
    bool keyboard_row_was_selected = !!(state->keyboard_row_flags & Base_UI_List_Row_Flag_SELECTED);
    bool a_selected_row_was_built = state->first_selected_row_built >= 0;
    bool keyboard_row_was_unselected = selects_multiple;
    keyboard_row_was_unselected = keyboard_row_was_unselected && keyboard_row_was_built;
    keyboard_row_was_unselected = keyboard_row_was_unselected && !keyboard_row_was_selected;
    keyboard_row_was_unselected = keyboard_row_was_unselected && a_selected_row_was_built;
    if (keyboard_row_was_unselected) state->cursor_row = state->anchor_row = (u32)state->first_selected_row_built;

    i32 expansion_step = menu_is_open ? 0 : (i32)app_frame->key_pressed[App_Key_RIGHT] - (i32)app_frame->key_pressed[App_Key_LEFT];
    u32 keyboard_row = selected_row != 0 ? *selected_row : state->cursor_row;
    bool knows_keyboard_row = state->keyboard_row_built == (i32)keyboard_row && !keyboard_row_was_unselected;
    bool expansion_key_applies = keyboard_is_on_list;
    expansion_key_applies = expansion_key_applies && (row_count > 0);
    expansion_key_applies = expansion_key_applies && (expansion_step != 0);
    expansion_key_applies = expansion_key_applies && !keyboard_moves_row;
    expansion_key_applies = expansion_key_applies && knows_keyboard_row;
    i32 row_toggling_expansion = BASE_UI_INDEX_NONE;
    i32 row_moved_to_by_expansion_key = BASE_UI_INDEX_NONE;
    if (expansion_key_applies) {
        bool is_expandable = !!(state->keyboard_row_flags & Base_UI_List_Row_Flag_EXPANDABLE);
        bool is_expanded = is_expandable && (state->keyboard_row_flags & Base_UI_List_Row_Flag_EXPANDED);
        bool expands = expansion_step > 0;
        if (is_expandable && expands != is_expanded) row_toggling_expansion = (i32)keyboard_row;
        bool moves_to_first_child = expands && is_expanded && keyboard_row + 1 < row_count;
        bool moves_to_parent = !expands && !is_expanded;
        if (moves_to_first_child) row_moved_to_by_expansion_key = (i32)keyboard_row + 1;
        if (moves_to_parent) row_moved_to_by_expansion_key = state->keyboard_row_parent;
    }
    state->keyboard_row_built = BASE_UI_INDEX_NONE;
    state->first_selected_row_built = BASE_UI_INDEX_NONE;

    if (selects_multiple && keyboard_is_on_list && row_count > 0) {
        bool shift_is_down = app_frame->key_down[App_Key_SHIFT];
        if (keyboard_moves_row) {
            i32 target_row = goes_to_first_row ? 0 : goes_to_last_row ? (i32)row_count - 1 : (i32)state->cursor_row + keyboard_row_step;
            u32 row = (u32)CLAMP(target_row, 0, (i32)row_count - 1);
            selection_change = base_ui__list_cursor_moved(state, row, false, shift_is_down);
            row_to_reveal = (i32)row;
        }
        bool selects_all = app_frame->key_down[App_Key_CONTROL] && app_frame->key_pressed['A'];
        if (selects_all) {
            Base_UI_List_Selection_Change change = { .first_row = 0, .last_row = row_count - 1, .is_set = true };
            selection_change = change;
        }
    }

    bool type_select_moves_row = state->has_type_selected_row && selected_row != 0 && state->type_selected_row < row_count;
    if (type_select_moves_row) {
        *selected_row = state->type_selected_row;
        row_to_reveal = (i32)state->type_selected_row;
    }
    state->has_type_selected_row = false;

    bool moves_single_selection = selected_row != 0 && keyboard_is_on_list && row_count > 0 && keyboard_moves_row;
    if (moves_single_selection) {
        i32 target_row = goes_to_first_row ? 0 : goes_to_last_row ? (i32)row_count - 1 : (i32)*selected_row + keyboard_row_step;
        *selected_row = (u32)CLAMP(target_row, 0, (i32)row_count - 1);
        row_to_reveal = (i32)*selected_row;
    }

    bool expansion_key_moves_row = row_moved_to_by_expansion_key >= 0 && (u32)row_moved_to_by_expansion_key < row_count;
    if (expansion_key_moves_row) {
        u32 row = (u32)row_moved_to_by_expansion_key;
        if (selects_multiple) selection_change = base_ui__list_cursor_moved(state, row, false, false);
        if (selected_row != 0) *selected_row = row;
        row_to_reveal = (i32)row;
    }

    u32 first_row_to_build = 0;
    u32 end_row_to_build = 0;
    if (is_virtual) {

        f32 recorded_total = 0;
        u32 recorded_known = 0;
        for (u32 i = 0; i < state->recorded_row_count; i += 1) {
            if (state->recorded_row_heights[i] > 0) {
                recorded_total += state->recorded_row_heights[i];
                recorded_known += 1;
            }
        }
        if (recorded_known > 0) state->average_row_height = recorded_total / (f32)recorded_known;
        f32 average_height = state->average_row_height > 0 ? state->average_row_height : 20.f;
        f32 view = view_height > 0 ? view_height : 400.f;

        Base_UI_List_Position position = { .first_row = state->first_row, .offset = rows->scroll_offset[ui_Y] };
        position = base_ui__list_position_settled(state, position, virtual_row_count, average_height, view);

        bool reveals_row = row_to_reveal >= 0 && (u32)row_to_reveal < virtual_row_count;
        if (reveals_row) {
            u32 reveal = (u32)row_to_reveal;
            u32 rows_in_view = (u32)(view / average_height) + 2;
            bool is_above_view = reveal < position.first_row || (reveal == position.first_row && position.offset > 0);
            bool is_far_below_view = reveal > position.first_row + rows_in_view;
            if (is_above_view || is_far_below_view) {
                position.first_row = reveal;
                position.offset = 0;
            } else {
                f32 reveal_bottom = -position.offset;
                for (u32 row = position.first_row; row <= reveal; row += 1) reveal_bottom += base_ui__list_row_height(state, row, average_height);
                if (reveal_bottom > view) position.offset += reveal_bottom - view;
            }
            position = base_ui__list_position_settled(state, position, virtual_row_count, average_height, view);
        }

        f32 estimated_content_height = (f32)virtual_row_count * average_height;
        if (estimated_content_height > view + 0.5f) {
            f32 estimated_offset = (f32)position.first_row * average_height + position.offset;
            Base_UI_Scroll_Source source = { .view = rows, .virtual_row_count = virtual_row_count, .list_state = state };
            ui_Box *bar = base_ui_scroll_bar(ui, &estimated_offset, view, estimated_content_height, source, ui_Y, "##base ui list scroll bar %u", frame->key_hash);
            if (bar->flags & ui_Flag_CLICKED) {
                position.first_row = (u32)MIN(floorf(estimated_offset / average_height), (f32)(virtual_row_count - 1));
                position.offset = estimated_offset - (f32)position.first_row * average_height;
                position = base_ui__list_position_settled(state, position, virtual_row_count, average_height, view);
            }
        }

        first_row_to_build = position.first_row;
        end_row_to_build = position.first_row;
        bool sizes_are_measured = view_height > 0 && state->average_row_height > 0;
        if (sizes_are_measured) {
            f32 filled = -position.offset;
            while (end_row_to_build < virtual_row_count && filled < view && end_row_to_build - first_row_to_build < BASE_UI_MAX_ROWS_IN_VIEW) {
                filled += base_ui__list_row_height(state, end_row_to_build, average_height);
                end_row_to_build += 1;
            }
        } else {
            enum { SMALLEST_ROW_HEIGHT_IN_PIXELS = 3 };
            f32 smallest_row_height = (f32)SMALLEST_ROW_HEIGHT_IN_PIXELS / ui->scale;
            u32 rows_covering_window = (u32)ceilf(ui->window_size[ui_Y] / smallest_row_height);
            ui_Capacity left = ui_capacity_left(ui);
            ui_Capacity guessed_cost = { .keyed_boxes = 2, .unkeyed_boxes = 8, .display_string_bytes = 128 };
            ui_Capacity cost = state->capacity_per_row.keyed_boxes > 0 ? state->capacity_per_row : guessed_cost;
            i32 rows_within_keyed = left.keyed_boxes / 2 / MAX(cost.keyed_boxes, 1);
            i32 rows_within_unkeyed = left.unkeyed_boxes / 2 / MAX(cost.unkeyed_boxes, 1);
            i32 rows_within_strings = left.display_string_bytes / 2 / MAX(cost.display_string_bytes, 1);
            u32 rows_within_budget = (u32)MAX(MIN(MIN(rows_within_keyed, rows_within_unkeyed), rows_within_strings), 0);
            u32 row_count_to_build = MIN(MIN(rows_covering_window, rows_within_budget), (u32)BASE_UI_MAX_ROWS_IN_VIEW);
            end_row_to_build = MIN(first_row_to_build + row_count_to_build, virtual_row_count);
        }

        state->first_row = position.first_row;
        rows->scroll_offset[ui_Y] = position.offset;
    } else {
        bool content_overflows = rows->content_size[ui_Y] > view_height + 0.5f;
        Base_UI_Scroll_Source source = { .view = rows };
        if (content_overflows) base_ui_scroll_bar(ui, &rows->scroll_offset[ui_Y], view_height, rows->content_size[ui_Y], source, ui_Y, "##base ui list scroll bar %u", frame->key_hash);
    }
    state->recorded_row_count = 0;
    // TODO(felix): Type-select for virtual lists, which do not build every row, and for lists with multiple selection.
    if (keyboard_is_on_list && selected_row != 0) base_ui__type_select_list = (Base_UI_Type_Select_List){ .state = state, .rows = rows, .first_row = first_row_to_build, .frame_id = ui->frame_id };
    if (flags & Base_UI_List_Flag_ROWS_STRIPED) rows->user_data = (u64)Base_UI_Draw_LIST_ROWS_STRIPED | ((u64)(first_row_to_build & 1) << 8);

    bool mouse_went_down = ui->mouse_clicked[ui_Mouse_Button_LEFT] || ui->mouse_clicked[ui_Mouse_Button_RIGHT];
    bool press_is_inside_list = mouse_went_down && base_ui__box_is_inside(ui->box_under_mouse, frame);
    if (press_is_inside_list) {
        ui->focused_box = rows;
        rows->flags |= ui_Flag_FOCUSED;
    }
    bool is_focused = !!(rows->flags & ui_Flag_FOCUSED);
    rows->flags &= ~(ui_Flags)ui_Flag_FOCUSED;
    if (is_focused && (flags & Base_UI_List_Flag_FOCUS_RING)) frame->flags |= ui_Flag_FOCUSED;

    ui_Style style = { .bg_color = base_ui_theme->colors.list_background_color, .border_color = base_ui_theme->colors.list_border_color, .border_width = 1.f };
    frame->style = style;
    frame->size[ui_X] = frame->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    if (frame->flags & ui_Flag_FOCUSED) frame->style.border_width = base_ui_theme->metrics.focus_ring_width;

    Base_UI_Reorder_Move move = base_ui__reorder_container(ui, rows, ui_Y, !!(flags & Base_UI_List_Flag_ROWS_REORDERABLE));
    ui_set_parent(ui, parent);

    Base_UI_List list = {
        .frame = frame,
        .box = rows,
        .state = state,
        .selected_row = selected_row,
        .selection_change = selection_change,
        .selection_change_from_keyboard = selection_change,
        .arrow_step = is_focused ? arrow_step : 0,
        .row_moved_from = move.moved_from,
        .row_moved_to = move.moved_to,
        .row_to_reveal = row_to_reveal,
        .row_toggling_expansion = row_toggling_expansion,
        .first_row_to_build = first_row_to_build,
        .end_row_to_build = end_row_to_build,
        .row_count = first_row_to_build,
        .flags = flags,
        .is_focused = is_focused,
        .is_virtual = is_virtual,
    };
    return list;
}

static ui_Box *base_ui_disclosure(ui_State *ui, bool *is_open, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);
    f32 closed_turns = 0.25f;
    f32 open_turns = 0.5f;
    u64 triangle_animation_id = box->key_hash;
    if (box->flags & ui_Flag_CLICKED) {
        f32 shown_turns = animate_get(&base_ui__animations, triangle_animation_id, *is_open ? open_turns : closed_turns);
        *is_open = !*is_open;
        animate_start(&base_ui__animations, triangle_animation_id, shown_turns, *is_open ? open_turns : closed_turns, base_ui_theme->disclosure_triangle_curve);
    }
    f32 triangle_turns = animate_get(&base_ui__animations, triangle_animation_id, *is_open ? open_turns : closed_turns);
    bool triangle_looks_open = triangle_turns > 0.5f * (closed_turns + open_turns);

    bool pressed_down = !!(box->flags & ui_Flag_HELD_OVER);
    ui_Style style = {
        .font_size = base_ui_theme->metrics.small_font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.disclosure_padding_left, [ui_Side_TOP] = base_ui_theme->metrics.disclosure_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.disclosure_padding_right, [ui_Side_BOTTOM] = base_ui_theme->metrics.disclosure_padding_vertical },
        .child_gap = base_ui_theme->metrics.disclosure_gap,
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
        .fg_color = base_ui_theme->colors.text_color,
        .border_radius = base_ui_theme->metrics.disclosure_radius,
    };
    box->style = style;

    ui_Box *previous_parent = ui_set_parent(ui, box);
    f32 triangle_width = triangle_looks_open ? base_ui_theme->metrics.disclosure_triangle_breadth : base_ui_theme->metrics.disclosure_triangle_length;
    f32 triangle_height = triangle_looks_open ? base_ui_theme->metrics.disclosure_triangle_length : base_ui_theme->metrics.disclosure_triangle_breadth;
    ui_Box *triangle = base_ui_icon(ui, base_ui_icons.triangle, triangle_turns, triangle_width, triangle_height, false);
    triangle->style.fg_color = pressed_down ? base_ui_theme->colors.disclosure_triangle_pressed_color : base_ui_theme->colors.disclosure_triangle_color;
    f32 triangle_room = base_ui_theme->metrics.disclosure_triangle_room;
    triangle->style.padding[ui_Side_LEFT] = triangle->style.padding[ui_Side_RIGHT] = 0.5f * (triangle_room - triangle_width);
    triangle->size[ui_X].value = triangle_room;
    ui_Box *title = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", box->display_string);
    title->style.font_size = box->style.font_size;
    ui_set_parent(ui, previous_parent);
    return box;
}

static ui_Box *base_ui_document_tab(ui_State *ui, Base_UI_Document_Tabs *tabs, bool selected, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *tab = ui_pushv(ui, ui_X | ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);
    u32 index = tabs->tab_count;
    tabs->tab_count += 1;
    if (tabs->pressed_tab != 0) selected = tabs->pressed_tab == tab;

    ui_Style style = {
        .font_size = base_ui_theme->metrics.small_font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.document_tab_padding, [ui_Side_RIGHT] = base_ui_theme->metrics.document_tab_padding },
        .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
        .bg_color = base_ui_theme->colors.document_tab_selected_top_color,
        .fg_color = selected ? base_ui_theme->colors.document_tab_selected_text_color : base_ui_theme->colors.document_tab_text_color,
        .text_double_color = base_ui_theme->colors.emboss_highlight_color,
    };
    tab->style = style;
    tab->size[ui_X] = tab->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    if (selected) {
        tab->flags |= ui_Flag_DRAW_BACKGROUND;
        tab->user_data = base_ui_gradient_user_data(ui_Y, base_ui_theme->colors.document_tab_selected_bottom_color);
    }

    ui_Box *previous_parent = ui_set_parent(ui, tab);
    f32 tab_height = MAX(tab->rectangle.size[ui_Y], 1.f);
    ui_Box *separator = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND, 0);
    separator->float_offset_from_parent_top_left[ui_X] = MAX(tab->rectangle.size[ui_X] - 1.f, 0);
    separator->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
    separator->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = tab_height };
    separator->style.bg_color = base_ui_theme->colors.document_tab_separator_color;

    f32 close_size = base_ui_theme->metrics.document_tab_close_size;
    ui_Box *close = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE, "##base ui document tab close %u", tab->key_hash);
    bool shows_close = (tab->flags & ui_Flag_HOVERED) || (close->flags & ui_Flag_HOVERED);
    if (shows_close) {
        close->flags |= ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND;
        close->user_data = base_ui_icon_user_data(base_ui_icons.cross, 0, false);
    }
    close->float_offset_from_parent_top_left[ui_X] = base_ui_theme->metrics.document_tab_close_offset;
    close->float_offset_from_parent_top_left[ui_Y] = 0.5f * (tab_height - close_size);
    close->size[ui_X] = close->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = close_size };
    close->style.border_radius = 0.5f * close_size;
    close->style.bg_color = (close->flags & ui_Flag_HOVERED) ? base_ui_theme->colors.document_tab_close_hovered_color : 0;
    f32 cross_size = base_ui_theme->metrics.document_tab_cross_size;
    for (int side = 0; side < ui_Side_COUNT; side += 1) close->style.padding[side] = 0.5f * (close_size - cross_size);
    close->style.fg_color = base_ui_theme->colors.document_tab_close_text_color;
    if (shows_close && (close->flags & ui_Flag_CLICKED)) tabs->closed_tab = (i32)index;
    ui_set_parent(ui, previous_parent);

    base_ui__reorder_item(ui, tabs->box, ui_X, index, 0, tab);
    return tab;
}

static Base_UI_Document_Tabs base_ui_document_tabs_begin(ui_State *ui, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *bar = ui_pushv(ui, ui_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);
    f32 add_width = base_ui_theme->metrics.document_tabs_add_width;
    ui_Style style = { .padding = { [ui_Side_RIGHT] = base_ui_theme->metrics.document_tabs_add_width }, .bg_color = base_ui_theme->colors.document_tabs_top_color };
    bar->style = style;
    bar->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    bar->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.document_tabs_height };
    bar->user_data = base_ui_gradient_user_data(ui_Y, base_ui_theme->colors.document_tabs_bottom_color);

    ui_Box *previous_parent = ui_set_parent(ui, bar);
    ui_Box *add = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##base ui document tabs add %u", bar->key_hash);
    add->user_data = base_ui_icon_user_data(base_ui_icons.plus, 0, false);
    add->float_offset_from_parent_top_left[ui_X] = MAX(bar->rectangle.size[ui_X] - add_width, 0);
    add->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = add_width };
    add->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.document_tabs_height };
    f32 plus_size = base_ui_theme->metrics.document_tabs_plus_size;
    add->style.padding[ui_Side_LEFT] = add->style.padding[ui_Side_RIGHT] = 0.5f * (add_width - plus_size);
    add->style.padding[ui_Side_TOP] = add->style.padding[ui_Side_BOTTOM] = 0.5f * (base_ui_theme->metrics.document_tabs_height - plus_size);
    bool add_is_pressed_down = !!(add->flags & ui_Flag_HELD_OVER);
    add->style.fg_color = add_is_pressed_down ? base_ui_theme->colors.document_tabs_add_text_pressed_color : base_ui_theme->colors.document_tabs_add_text_color;
    Base_UI_Reorder_Move move = base_ui__reorder_container(ui, bar, ui_X, true);
    ui_set_parent(ui, previous_parent);

    ui_Box *pressed_box = ui->pressed_box;
    bool tab_is_pressed = pressed_box != 0 && pressed_box != add && pressed_box->parent == bar;
    Base_UI_Document_Tabs tabs = {
        .box = bar,
        .pressed_tab = tab_is_pressed ? pressed_box : 0,
        .tab_moved_from = move.moved_from,
        .tab_moved_to = move.moved_to,
        .closed_tab = BASE_UI_INDEX_NONE,
        .add_clicked = !!(add->flags & ui_Flag_CLICKED),
    };
    return tabs;
}

static Base_UI_List_Row base_ui_list_row(ui_State *ui, Base_UI_List *list, Base_UI_List_Row_Flags flags, i32 parent_row, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_X | ui_Flag_DRAW_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);
    bool selected = !!(flags & Base_UI_List_Row_Flag_SELECTED);
    u32 row_index = list->row_count;
    list->row_count += 1;

    ui_Capacity used = ui_capacity_used(ui);
    bool follows_built_row = row_index > list->first_row_to_build;
    if (follows_built_row) {
        ui_Capacity *cost = &list->state->capacity_per_row;
        ui_Capacity *before = &list->capacity_used_before_row;
        cost->keyed_boxes = MAX(cost->keyed_boxes, used.keyed_boxes - before->keyed_boxes);
        cost->unkeyed_boxes = MAX(cost->unkeyed_boxes, used.unkeyed_boxes - before->unkeyed_boxes);
        cost->display_string_bytes = MAX(cost->display_string_bytes, used.display_string_bytes - before->display_string_bytes);
    }
    list->capacity_used_before_row = used;

    Base_UI_List_Selection_Change keyboard_change = list->selection_change_from_keyboard;
    if (keyboard_change.is_set) {
        bool is_cleared = row_index - keyboard_change.cleared_first_row < keyboard_change.cleared_row_count;
        bool is_in_change = keyboard_change.first_row <= row_index && row_index <= keyboard_change.last_row;
        if (is_cleared) selected = false;
        if (is_in_change) selected = keyboard_change.toggles ? !selected : true;
    }
    if (list->selected_row != 0 && (box->flags & ui_Flag_PRESSED_LEFT)) *list->selected_row = row_index;
    bool selected_before_press = selected;
    bool is_multiple = !!(list->flags & Base_UI_List_Flag_SELECTION_MULTIPLE);
    bool press_selects = list->selected_row != 0 || is_multiple;
    Platform *platform = ui->user_data;
    bool press_toggles = is_multiple && platform->frame.key_down[App_Key_CONTROL];
    bool press_extends = is_multiple && platform->frame.key_down[App_Key_SHIFT] && !press_toggles;
    ui_Box *pressed_box = ui->pressed_box;
    bool sibling_row_is_pressed = pressed_box != 0 && pressed_box != box && pressed_box->parent == box->parent;
    sibling_row_is_pressed = sibling_row_is_pressed && !!(pressed_box->flags & ui_Flag_DOUBLE_CLICKABLE);
    bool press_clears_this_row = press_selects && sibling_row_is_pressed && !press_toggles && !press_extends;
    if (press_clears_this_row) selected = false;
    bool is_pressed = press_selects && pressed_box == box;
    if (is_pressed) selected = press_toggles ? !selected_before_press : true;

    bool selection_is_flat = !!(list->flags & Base_UI_List_Flag_SELECTION_FLAT);
    bool is_striped = (list->flags & Base_UI_List_Flag_ROWS_STRIPED) && (row_index & 1);
    u32 top_color = 0;
    u32 bottom_color = 0;
    if (is_striped) top_color = bottom_color = base_ui_theme->colors.list_stripe_color;
    bool selection_is_active = list->is_focused && platform->frame.window_is_focused;
    if (selected) {
        top_color = selection_is_flat ? base_ui_theme->colors.list_selection_flat_colors[selection_is_active] : base_ui_theme->colors.list_selection_top_color;
        bottom_color = selection_is_flat ? top_color : base_ui_theme->colors.list_selection_bottom_color;
    }
    bool selection_keeps_black_text = selection_is_flat && !selection_is_active;
    u32 text_color = selected && !selection_keeps_black_text ? base_ui_theme->colors.selection_text_color : base_ui_theme->colors.text_color;

    ui_Style style = {
        .font_size = base_ui_theme->metrics.font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.list_row_padding_horizontal, [ui_Side_TOP] = base_ui_theme->metrics.list_row_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.list_row_padding_horizontal, [ui_Side_BOTTOM] = base_ui_theme->metrics.list_row_padding_vertical },
        .child_gap = base_ui_theme->metrics.list_row_gap,
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
        .bg_color = top_color,
        .fg_color = text_color,
        .text_double_color = selected && !selection_is_flat ? base_ui_theme->colors.emboss_shadow_color : 0,
    };
    if (selection_is_flat) style.padding[ui_Side_LEFT] = style.padding[ui_Side_TOP] = style.padding[ui_Side_BOTTOM] = style.child_gap = 0;
    box->style = style;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    if ((top_color & 0xff) != 0) {
        box->flags |= ui_Flag_DRAW_BACKGROUND;
        box->user_data = base_ui_gradient_user_data(ui_Y, bottom_color);
    }

    bool follows_selected_row = selected && selection_is_flat && list->previous_row_is_selected;
    if (follows_selected_row) {
        ui_Box *previous_parent = ui_set_parent(ui, box);
        ui_Box *separator = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
        separator->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        separator->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(1.f, roundf(ui->scale)) / ui->scale };
        separator->style.bg_color = base_ui_theme->colors.list_selection_separator_colors[list->is_focused];
        ui_set_parent(ui, previous_parent);
    }
    list->previous_row_is_selected = selected;

    f32 row_top = box->rectangle.position[ui_Y];
    f32 row_height = box->rectangle.size[ui_Y];
    Base_UI_List_State *state = list->state;
    state->row_count = row_index + 1;
    if (list->is_virtual && state->recorded_row_count < BASE_UI_MAX_ROWS_IN_VIEW) {
        state->recorded_row_heights[state->recorded_row_count] = row_height;
        state->recorded_row_count += 1;
    }
    bool reveals_row = !list->is_virtual && (i32)row_index == list->row_to_reveal && row_height > 0;
    if (reveals_row) {
        f32 top_in_view = row_top - list->box->rectangle.position[ui_Y];
        f32 bottom_in_view = top_in_view + row_height;
        f32 view_height = list->box->rectangle.size[ui_Y];
        if (top_in_view < 0) list->box->scroll_offset[ui_Y] += top_in_view;
        if (bottom_in_view > view_height) list->box->scroll_offset[ui_Y] += bottom_in_view - view_height;
    }

    bool selected_after_press = selected;
    bool changes_selection = is_multiple && (box->flags & ui_Flag_PRESSED_LEFT);
    if (changes_selection) list->selection_change = base_ui__list_cursor_moved(state, row_index, press_toggles, press_extends);

    u32 keyboard_row = list->selected_row != 0 ? *list->selected_row : state->cursor_row;
    if (row_index == keyboard_row) {
        state->keyboard_row_built = (i32)row_index;
        state->keyboard_row_parent = parent_row;
        state->keyboard_row_flags = (Base_UI_List_Row_Flags)((flags & ~Base_UI_List_Row_Flag_SELECTED) | (selected_after_press ? Base_UI_List_Row_Flag_SELECTED : 0));
    }
    if (selected_after_press && state->first_selected_row_built < 0) state->first_selected_row_built = (i32)row_index;

    base_ui__reorder_item(ui, list->box, ui_Y, row_index, list->first_row_to_build, box);
    Base_UI_List_Row row = { .box = box, .toggles_expansion = (i32)row_index == list->row_toggling_expansion };
    return row;
}

static ui_Style base_ui__menu_row_style(int axis) {
    ui_Style style = {
        .font_size = base_ui_theme->metrics.font_size,
        .child_gap = base_ui_theme->metrics.popup_row_gap,
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
        .fg_color = base_ui_theme->colors.text_color,
    };
    int cross_axis = !axis;
    style.padding[axis] = style.padding[ui_Axis_COUNT + axis] = base_ui_theme->metrics.popup_row_padding_along;
    style.padding[cross_axis] = style.padding[ui_Axis_COUNT + cross_axis] = base_ui_theme->metrics.popup_row_padding_across;
    return style;
}

static Base_UI_Popup base_ui__popup_beginv(ui_State *ui, u32 *selected_item, u32 item_count, int axis, bool is_context_menu, bool opens_without_press, const char *format, va_list arguments) {
    static const f32 base_ui__submenu_seconds_resting_before_leaving = 0.3f;
    static const f32 base_ui__submenu_seconds_hovering_before_opening = 0.12f;
    bool is_pull_down = selected_item == 0;
    assert(item_count > 0);
    assert(is_pull_down || *selected_item < item_count);

    ui_Box *parent = ui->current_parent;
    ui_Flags button_flags = ui_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT;
    if (is_context_menu) button_flags = ui_Flag_FLOATING;
    ui_Box *button = ui_pushv(ui, button_flags, format, arguments);

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
    int cross_axis = !axis;

    bool disabled = !!(button->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool clicked = !!(button->flags & ui_Flag_CLICKED);
    bool pressed = opens_without_press || (!is_context_menu && (button->flags & ui_Flag_PRESSED_LEFT));
    button->flags &= ~(ui_Flags)ui_Flag_CLICKED;

    bool menu_was_shown_last_frame = menu->button == button && menu->frame_id_of_last_draw + 1 == ui->frame_id;
    if (menu->button == button && !menu_was_shown_last_frame) menu->button = 0;
    bool is_open = menu_was_shown_last_frame;

    ui_Style button_style = base_ui_theme->push_button_style;
    button_style.padding[ui_Side_LEFT] = base_ui_theme->metrics.popup_button_padding_left;
    button_style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.popup_button_padding_right;
    button_style.child_gap = base_ui_theme->metrics.popup_button_gap;
    button_style.child_alignment[ui_X] = ui_Align_START;
    ui_Style menu_style = {
        .padding = { [ui_Side_LEFT] = 1.f, [ui_Side_TOP] = base_ui_theme->metrics.menu_padding_vertical, [ui_Side_RIGHT] = 1.f, [ui_Side_BOTTOM] = base_ui_theme->metrics.menu_padding_vertical },
        .bg_color = base_ui_theme->colors.menu_color,
        .border_color = base_ui_theme->colors.menu_border_color,
        .shadow_color = base_ui_theme->colors.menu_shadow_color,
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.menu_radius,
        .square_corners = is_pull_down && !is_context_menu ? (ui_Corner_Flag_TOP_LEFT | ui_Corner_Flag_TOP_RIGHT) : 0,
        .shadow_offset = { [ui_X] = 0, [ui_Y] = base_ui_theme->metrics.menu_shadow_offset },
        .shadow_blur_radius = base_ui_theme->metrics.menu_shadow_blur,
    };
    ui_Style row_style = base_ui__menu_row_style(axis);

    f32 button_content_start[ui_Axis_COUNT] = {0};
    for (int a = 0; a < ui_Axis_COUNT; a += 1) button_content_start[a] = button->rectangle.position[a] + button_style.padding[a];

    u32 chosen_item = 0;
    bool opens_with_mouse = !is_open && !disabled && pressed;
    bool opens_with_keyboard = !is_open && !disabled && clicked && !pressed;
    if (opens_with_mouse || opens_with_keyboard) {
        f32 estimated_row_size = button->rectangle.size[axis] - ui__padding_on_both_sides(button_style, axis) + ui__padding_on_both_sides(row_style, axis);
        menu->button = button;
        menu->frame_id_of_open = ui->frame_id;
        menu->levels[0].highlighted_item = is_pull_down ? BASE_UI_INDEX_NONE : (i32)*selected_item;
        menu->levels[0].highlights_first_selectable = false;
        menu->hover_item = BASE_UI_INDEX_NONE;
        menu->is_tracking_opening_press = frame->mouse_down[App_Mouse_Button_LEFT];
        menu->mouse_was_down = frame->mouse_down[App_Mouse_Button_LEFT];
        menu->seconds_on_scroll_arrow = 0;
        menu->seconds_until_next_scroll = 0;
        for (int a = 0; a < ui_Axis_COUNT; a += 1) menu->previous_mouse_position[a] = ui->mouse_position[a];
        if (is_context_menu) {
            for (int a = 0; a < ui_Axis_COUNT; a += 1) menu->menu_position[a] = ui->mouse_position[a];
        } else if (is_pull_down) {
            menu->menu_position[axis] = button->rectangle.position[axis] + button->rectangle.size[axis];
            menu->menu_position[cross_axis] = button->rectangle.position[cross_axis];
        } else {
            menu->menu_position[axis] = button_content_start[axis] - menu_style.padding[axis] - (f32)*selected_item * estimated_row_size - row_style.padding[axis];
            menu->menu_position[cross_axis] = button_content_start[cross_axis] - menu_style.padding[cross_axis] - row_style.padding[cross_axis];
        }
        is_open = true;
    }

    if (is_open) {
        if (opens_with_mouse || opens_with_keyboard) menu->open_depth = 0;
        u32 open_depth = menu->open_depth;
        for (u32 level = 1; level <= open_depth; level += 1) {
            bool was_shown = menu->levels[level].frame_id_of_last_draw + 1 == ui->frame_id;
            if (!was_shown && open_depth >= level) open_depth = level - 1;
        }
        for (u32 level = 0; level <= open_depth; level += 1) {
            Base_UI_Menu_Level *rows = &menu->levels[level];
            bool rows_were_built = level == 0 ? menu_was_shown_last_frame : true;
            rows->unselectable_rows = rows_were_built ? rows->unselectable_rows_built : 0;
            rows->submenu_rows = rows_were_built ? rows->submenu_rows_built : 0;
            rows->row_count_of_last_frame = rows_were_built ? rows->rows_built : 0;
            rows->unselectable_rows_built = 0;
            rows->submenu_rows_built = 0;
            rows->rows_built = 0;
        }

        ui_Box *first_row = menu_was_shown_last_frame ? menu->levels[0].menu_box->first_child : 0;
        bool corrects_position = !is_pull_down && ui->frame_id == menu->frame_id_of_open + 1;
        i32 row_under_mouse = BASE_UI_INDEX_NONE;
        i32 row_index = 0;
        for (ui_Box *row = first_row; row != 0; row = row->next_sibling) {
            bool contains_mouse = true;
            for (int a = 0; a < ui_Axis_COUNT; a += 1) {
                f32 m = ui->mouse_position[a];
                contains_mouse = contains_mouse && row->rectangle.position[a] <= m && m < row->rectangle.position[a] + row->rectangle.size[a];
                if (corrects_position && row_index == (i32)*selected_item) menu->menu_position[a] += button_content_start[a] - (row->rectangle.position[a] + row_style.padding[a]);
            }
            if (contains_mouse) row_under_mouse = row_index;
            row_index += 1;
        }

        f32 window_start = ui->root->rectangle.position[axis];
        f32 window_end = window_start + ui->window_size[axis];
        f32 menu_size = menu_was_shown_last_frame ? menu->levels[0].menu_box->rectangle.size[axis] : 0;
        f32 menu_cross_size = menu_was_shown_last_frame ? menu->levels[0].menu_box->rectangle.size[cross_axis] : 0;
        f32 scroll_arrow_size = MAX((menu_size - ui__padding_on_both_sides(menu_style, axis)) / (f32)item_count, 1.f);
        f32 mouse = ui->mouse_position[axis];
        f32 mouse_cross = ui->mouse_position[cross_axis];
        bool mouse_is_across_menu = menu->menu_position[cross_axis] <= mouse_cross && mouse_cross < menu->menu_position[cross_axis] + menu_cross_size;
        bool has_scroll_arrow[2] = {
            menu_was_shown_last_frame && menu->menu_position[axis] < window_start,
            menu_was_shown_last_frame && menu->menu_position[axis] + menu_size > window_end,
        };
        bool mouse_is_on_scroll_arrow[2] = {
            has_scroll_arrow[0] && mouse_is_across_menu && mouse < window_start + scroll_arrow_size,
            has_scroll_arrow[1] && mouse_is_across_menu && mouse >= window_end - scroll_arrow_size,
        };
        bool mouse_is_on_a_scroll_arrow = mouse_is_on_scroll_arrow[0] || mouse_is_on_scroll_arrow[1];

        if (mouse_is_on_a_scroll_arrow) {
            menu->seconds_on_scroll_arrow += frame->seconds_since_last_frame;
            menu->seconds_until_next_scroll -= frame->seconds_since_last_frame;
            if (menu->seconds_until_next_scroll <= 0) {
                f32 seconds_per_row = MAX(0.02f, 0.08f / (1 + menu->seconds_on_scroll_arrow));
                menu->seconds_until_next_scroll += seconds_per_row;
                if (mouse_is_on_scroll_arrow[0]) menu->menu_position[axis] = MIN(menu->menu_position[axis] + scroll_arrow_size, window_start);
                else menu->menu_position[axis] = MAX(menu->menu_position[axis] - scroll_arrow_size, window_end - menu_size);
            }
        } else {
            menu->seconds_on_scroll_arrow = 0;
            menu->seconds_until_next_scroll = 0;
        }

        bool mouse_is_inside_window = window_start <= mouse && mouse < window_end;
        i32 row_under_mouse_at_level[BASE_UI_MAX_MENU_DEPTH + 1];
        for (u32 level = 0; level <= BASE_UI_MAX_MENU_DEPTH; level += 1) row_under_mouse_at_level[level] = BASE_UI_INDEX_NONE;
        row_under_mouse_at_level[0] = (!mouse_is_on_a_scroll_arrow && mouse_is_inside_window) ? row_under_mouse : BASE_UI_INDEX_NONE;
        i32 mouse_level = BASE_UI_INDEX_NONE;
        bool mouse_is_in_root_menu = menu_was_shown_last_frame && base_ui__box_contains_point(menu->levels[0].menu_box, ui->mouse_position);
        if (mouse_is_in_root_menu || mouse_is_on_a_scroll_arrow) mouse_level = 0;
        for (u32 level = 1; level <= open_depth; level += 1) {
            ui_Box *submenu_box = menu->levels[level].menu_box;
            if (base_ui__box_contains_point(submenu_box, ui->mouse_position)) {
                mouse_level = (i32)level;
                i32 index = 0;
                for (ui_Box *row = submenu_box->first_child; row != 0; row = row->next_sibling) {
                    if (base_ui__box_contains_point(row, ui->mouse_position)) row_under_mouse_at_level[level] = index;
                    index += 1;
                }
            }
        }
        i32 selectable_row_under_mouse = BASE_UI_INDEX_NONE;
        bool row_under_mouse_opens_submenu = false;
        if (mouse_level >= 0) {
            Base_UI_Menu_Level *rows = &menu->levels[mouse_level];
            i32 row = row_under_mouse_at_level[mouse_level];
            bool is_unselectable = base_ui__row_mask_contains(rows->unselectable_rows, row);
            selectable_row_under_mouse = is_unselectable ? BASE_UI_INDEX_NONE : row;
            row_under_mouse_opens_submenu = base_ui__row_mask_contains(rows->submenu_rows, selectable_row_under_mouse);
        }

        bool mouse_moved = fabsf(ui->mouse_position[ui_X] - menu->previous_mouse_position[ui_X]) > 0 || fabsf(ui->mouse_position[ui_Y] - menu->previous_mouse_position[ui_Y]) > 0;
        bool heads_to_open_submenu = false;
        bool mouse_is_above_a_parent_of_open_submenu = mouse_level >= 0 && mouse_level < (i32)open_depth;
        u32 open_submenu_parent_item = mouse_is_above_a_parent_of_open_submenu ? menu->levels[mouse_level + 1].parent_item : 0;
        bool mouse_is_on_open_submenu_row = mouse_is_above_a_parent_of_open_submenu && row_under_mouse_at_level[mouse_level] == (i32)open_submenu_parent_item;
        if (mouse_is_on_open_submenu_row) {
            for (int a = 0; a < ui_Axis_COUNT; a += 1) menu->safe_triangle_anchor[a] = ui->mouse_position[a];
            menu->safe_triangle_level = mouse_level;
            menu->safe_triangle_parent_item = open_submenu_parent_item;
        }
        bool anchor_belongs_to_open_submenu = mouse_is_above_a_parent_of_open_submenu;
        anchor_belongs_to_open_submenu = anchor_belongs_to_open_submenu && (menu->safe_triangle_level == mouse_level);
        anchor_belongs_to_open_submenu = anchor_belongs_to_open_submenu && (menu->safe_triangle_parent_item == open_submenu_parent_item);
        if (mouse_moved && anchor_belongs_to_open_submenu && !mouse_is_on_open_submenu_row) {
            ui_Box *child_box = menu->levels[mouse_level + 1].menu_box;
            f32 child_left = child_box->rectangle.position[ui_X];
            f32 child_right = child_left + child_box->rectangle.size[ui_X];
            bool child_is_to_the_right = child_left >= menu->safe_triangle_anchor[ui_X];
            f32 edge_x = child_is_to_the_right ? child_left : child_right;
            f32 ax = menu->safe_triangle_anchor[ui_X], ay = menu->safe_triangle_anchor[ui_Y];
            f32 bx = edge_x, by = child_box->rectangle.position[ui_Y];
            f32 cx = edge_x, cy = by + child_box->rectangle.size[ui_Y];
            f32 px = ui->mouse_position[ui_X], py = ui->mouse_position[ui_Y];
            f32 side_ab = (px - bx) * (ay - by) - (ax - bx) * (py - by);
            f32 side_bc = (px - cx) * (by - cy) - (bx - cx) * (py - cy);
            f32 side_ca = (px - ax) * (cy - ay) - (cx - ax) * (py - ay);
            bool has_negative = side_ab < 0 || side_bc < 0 || side_ca < 0;
            bool has_positive = side_ab > 0 || side_bc > 0 || side_ca > 0;
            heads_to_open_submenu = !(has_negative && has_positive);
        }
        menu->seconds_since_mouse_moved = mouse_moved ? 0 : menu->seconds_since_mouse_moved + frame->seconds_since_last_frame;
        bool mouse_has_rested = menu->seconds_since_mouse_moved >= base_ui__submenu_seconds_resting_before_leaving;
        bool rests_on_another_row = mouse_is_above_a_parent_of_open_submenu && !mouse_is_on_open_submenu_row && mouse_has_rested;
        bool updates_highlight = (mouse_moved && !heads_to_open_submenu) || rests_on_another_row;
        if (updates_highlight) {
            if (mouse_level >= 0) {
                Base_UI_Menu_Level *rows = &menu->levels[mouse_level];
                rows->highlighted_item = selectable_row_under_mouse;
                rows->highlights_first_selectable = false;
                bool had_child_open = mouse_level < (i32)open_depth;
                bool keeps_child_open = had_child_open && rows->highlighted_item == (i32)menu->levels[mouse_level + 1].parent_item;
                if (had_child_open && !keeps_child_open) open_depth = (u32)mouse_level;
                bool replaces_child_with_sibling = had_child_open && !keeps_child_open && row_under_mouse_opens_submenu;
                if (replaces_child_with_sibling) {
                    menu->submenu_request_level = mouse_level;
                    menu->submenu_request_item = selectable_row_under_mouse;
                    menu->submenu_request_is_from_keyboard = false;
                    menu->frame_id_of_submenu_request = ui->frame_id;
                }
            }
            bool mouse_is_outside_deepest_level = mouse_level < (i32)open_depth;
            if (mouse_is_outside_deepest_level) menu->levels[open_depth].highlighted_item = BASE_UI_INDEX_NONE;
        }
        for (int a = 0; a < ui_Axis_COUNT; a += 1) menu->previous_mouse_position[a] = ui->mouse_position[a];

        bool mouse_level_has_open_child = mouse_level < (i32)open_depth;
        bool hovered_row_is_parent_of_open_child = mouse_level_has_open_child && menu->levels[mouse_level + 1].parent_item == (u32)selectable_row_under_mouse;
        bool hovered_submenu_row_is_closed = row_under_mouse_opens_submenu && !hovered_row_is_parent_of_open_child;
        bool hovers_closed_submenu_row = hovered_submenu_row_is_closed && menu->levels[mouse_level].highlighted_item == selectable_row_under_mouse;
        if (hovers_closed_submenu_row) {
            bool hover_is_new = menu->hover_level != mouse_level || menu->hover_item != selectable_row_under_mouse;
            if (hover_is_new) {
                menu->hover_level = mouse_level;
                menu->hover_item = selectable_row_under_mouse;
                menu->hover_seconds = 0;
            }
            menu->hover_seconds += frame->seconds_since_last_frame;
            if (menu->hover_seconds >= base_ui__submenu_seconds_hovering_before_opening) {
                menu->submenu_request_level = mouse_level;
                menu->submenu_request_item = selectable_row_under_mouse;
                menu->submenu_request_is_from_keyboard = false;
                menu->frame_id_of_submenu_request = ui->frame_id;
            }
        } else menu->hover_item = BASE_UI_INDEX_NONE;

        Base_UI_Menu_Level *deepest = &menu->levels[open_depth];
        u32 deepest_row_count = open_depth == 0 ? item_count : deepest->row_count_of_last_frame;
        App_Key key_to_previous = axis == ui_Y ? App_Key_UP : App_Key_LEFT;
        App_Key key_to_next = axis == ui_Y ? App_Key_DOWN : App_Key_RIGHT;
        i32 highlight_step = (i32)frame->key_pressed[key_to_next] - (i32)frame->key_pressed[key_to_previous];
        i32 end_item_in_step_direction = highlight_step > 0 ? 0 : (i32)deepest_row_count - 1;
        i32 first_highlight = (is_pull_down || open_depth > 0) ? end_item_in_step_direction : (i32)*selected_item;
        if (highlight_step != 0) {
            i32 candidate = deepest->highlighted_item < 0 ? first_highlight : deepest->highlighted_item + highlight_step;
            while (candidate < (i32)deepest_row_count && base_ui__row_mask_contains(deepest->unselectable_rows, candidate)) candidate += highlight_step;
            bool candidate_exists = 0 <= candidate && candidate < (i32)deepest_row_count;
            if (candidate_exists) deepest->highlighted_item = candidate;
        }
        i32 highlighted = deepest->highlighted_item;
        bool highlighted_opens_submenu = base_ui__row_mask_contains(deepest->submenu_rows, highlighted);
        bool is_vertical_menu = axis == ui_Y;
        bool confirm_key_is_pressed = frame->key_pressed[App_Key_RETURN] || frame->key_pressed[' '];
        bool open_submenu_key_is_pressed = confirm_key_is_pressed;
        open_submenu_key_is_pressed = open_submenu_key_is_pressed || (is_vertical_menu && frame->key_pressed[App_Key_RIGHT]);
        bool keyboard_opens_submenu = highlighted_opens_submenu && open_submenu_key_is_pressed;
        if (keyboard_opens_submenu) {
            menu->submenu_request_level = (i32)open_depth;
            menu->submenu_request_item = highlighted;
            menu->submenu_request_is_from_keyboard = true;
            menu->frame_id_of_submenu_request = ui->frame_id;
        }
        bool keyboard_closes_submenu = is_vertical_menu && open_depth > 0 && frame->key_pressed[App_Key_LEFT];
        if (keyboard_closes_submenu) open_depth -= 1;

        i32 item_to_select = BASE_UI_INDEX_NONE;
        i32 level_to_select = 0;
        bool should_close = false;
        bool keyboard_chooses = confirm_key_is_pressed && !opens_with_keyboard && !highlighted_opens_submenu;
        if (keyboard_chooses) {
            item_to_select = highlighted;
            level_to_select = (i32)open_depth;
            should_close = true;
        }
        if (frame->key_pressed[App_Key_ESCAPE]) should_close = true;

        bool mouse_is_down = frame->mouse_down[App_Mouse_Button_LEFT];
        bool mouse_went_up = menu->mouse_was_down && !mouse_is_down;
        bool mouse_went_down = frame->mouse_clicked[App_Mouse_Button_LEFT] && !opens_with_mouse;
        menu->mouse_was_down = mouse_is_down;
        bool mouse_requests_submenu = false;
        if (mouse_went_down) {
            menu->is_tracking_opening_press = false;
            bool press_is_on_root_level_outside_menu_box = mouse_level == 0 && row_under_mouse < 0;
            press_is_on_root_level_outside_menu_box = press_is_on_root_level_outside_menu_box && !mouse_is_on_a_scroll_arrow;
            press_is_on_root_level_outside_menu_box = press_is_on_root_level_outside_menu_box && !mouse_is_in_root_menu;
            bool press_is_outside_menus = mouse_level < 0 || press_is_on_root_level_outside_menu_box;
            if (press_is_outside_menus) should_close = true;
            mouse_requests_submenu = row_under_mouse_opens_submenu;
        }
        if (mouse_went_up) {
            f32 drag_threshold = 3.f;
            bool moved_since_press = false;
            for (int a = 0; a < ui_Axis_COUNT; a += 1) moved_since_press = moved_since_press || fabsf(ui->mouse_position[a] - ui->mouse_position_at_press[a]) > drag_threshold;
            bool release_acts = moved_since_press || (!menu->is_tracking_opening_press && selectable_row_under_mouse >= 0);
            if (release_acts && row_under_mouse_opens_submenu) mouse_requests_submenu = true;
            if (release_acts && !row_under_mouse_opens_submenu) {
                item_to_select = selectable_row_under_mouse;
                level_to_select = mouse_level;
                should_close = true;
            }
            menu->is_tracking_opening_press = false;
        }
        if (mouse_requests_submenu) {
            menu->submenu_request_level = mouse_level;
            menu->submenu_request_item = selectable_row_under_mouse;
            menu->submenu_request_is_from_keyboard = false;
            menu->frame_id_of_submenu_request = ui->frame_id;
        }

        bool selects_in_submenu = item_to_select >= 0 && level_to_select > 0;
        if (selects_in_submenu) {
            u64 chain_id = (u64)button->key_hash;
            for (i32 level = 1; level <= level_to_select; level += 1) chain_id = chain_id * 31 + menu->levels[level].parent_item + 1;
            menu->chosen_chain_id = chain_id;
            menu->chosen_item_in_level = (u32)item_to_select;
            menu->frame_id_of_choice = ui->frame_id;
        }
        bool selects_in_root = item_to_select >= 0 && level_to_select == 0;
        if (selects_in_root) {
            chosen_item = (u32)item_to_select;
            bool changes_value = is_pull_down || chosen_item != *selected_item;
            if (changes_value) button->flags |= ui_Flag_CLICKED;
            if (!is_pull_down) *selected_item = chosen_item;
        }
        if (should_close) {
            menu->button = 0;
            open_depth = 0;
            is_open = false;
        }
        menu->open_depth = open_depth;

        if (is_open) {
            menu->frame_id_of_last_draw = ui->frame_id;
            f32 root_position[ui_Axis_COUNT] = { ui->root->rectangle.position[ui_X], ui->root->rectangle.position[ui_Y] };
            ui_set_parent(ui, ui->root);

            ui_Box *input_blocker = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DISABLED_BUT_SWALLOWS_INPUT, 0);
            input_blocker->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[ui_X] };
            input_blocker->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[ui_Y] };

            ui_Box *menu_box = ui_push_styled(ui, (ui_Flags)axis | ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW, &menu_style, "##base ui pop-up menu");
            menu_box->user_data = (u64)Base_UI_Material_Part_MENU << 48;
            for (int a = 0; a < ui_Axis_COUNT; a += 1) menu_box->float_offset_from_parent_top_left[a] = menu->menu_position[a] - root_position[a];
            bool opens_this_frame = ui->frame_id == menu->frame_id_of_open;
            bool position_is_known_when_opening = is_pull_down;
            if (opens_this_frame && !position_is_known_when_opening) menu_box->style.transparency = 1.f;
            f32 button_cross_end = button->rectangle.position[cross_axis] + button->rectangle.size[cross_axis];
            f32 min_cross_size = is_context_menu ? 0 : MAX(button_cross_end - menu->menu_position[cross_axis], 0);
            menu_box->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = min_cross_size };
            menu->levels[0].menu_box = menu_box;

            f32 scroll_arrow_start[2] = { window_start, window_end - scroll_arrow_size };
            f32 scroll_arrow_turns[2][ui_Axis_COUNT] = { { -0.25f, 0 }, { 0.25f, 0.5f } };
            f32 scroll_arrow_length = base_ui_theme->metrics.menu_scroll_arrow_length;
            f32 scroll_arrow_breadth = base_ui_theme->metrics.menu_scroll_arrow_breadth;
            for (int end = 0; end < 2; end += 1) {
                if (has_scroll_arrow[end]) {
                    ui_Style arrow_style = row_style;
                    arrow_style.bg_color = menu_style.bg_color;
                    arrow_style.child_alignment[ui_X] = ui_Align_CENTER;
                    ui_Box *arrow = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND, &arrow_style, 0);
                    arrow->user_data = base_ui_icon_user_data(base_ui_icons.triangle, scroll_arrow_turns[end][axis], false);
                    arrow->style.padding[axis] = arrow->style.padding[axis + ui_Axis_COUNT] = 0.5f * (scroll_arrow_size - scroll_arrow_length);
                    arrow->style.padding[cross_axis] = arrow->style.padding[cross_axis + ui_Axis_COUNT] = 0.5f * (menu_cross_size - scroll_arrow_breadth);
                    arrow->float_offset_from_parent_top_left[axis] = scroll_arrow_start[end] - root_position[axis];
                    arrow->float_offset_from_parent_top_left[cross_axis] = menu->menu_position[cross_axis] - root_position[cross_axis];
                    arrow->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = scroll_arrow_size };
                    arrow->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = menu_cross_size };
                }
            }
            ui_set_parent(ui, parent);
        }
    }

    if (is_open) button->flags |= ui_Flag_HELD_OVER;
    if (!is_context_menu) {
        button->style = button_style;
        base_ui__push_button_colors_set(button, Base_UI_Push_Button_Look_PLAIN, !!(button->flags & ui_Flag_HELD_OVER));
        button->user_data = (u64)Base_UI_Draw_POPUP_BUTTON | ((u64)is_pull_down << 8) | ((u64)Base_UI_Material_Part_NEUTRAL << 48);
    }

    Base_UI_Popup popup = {
        .button = button,
        .item = is_pull_down ? 0 : *selected_item,
        .chosen_item = chosen_item,
        .item_count = is_open ? item_count : 0,
        .axis = axis,
        .next_row = is_context_menu ? 0 : -1,
        .parent_after_rows = parent,
        .button_content_parent = button,
    };
    return popup;
}

static Base_UI_Popup base_ui_combo_box_begin(ui_State *ui, u32 item_count, int axis, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Popup popup = base_ui__popup_beginv(ui, 0, item_count, axis, false, false, format, arguments);
    va_end(arguments);

    ui_Box *button = popup.button;
    f32 border = button->style.border_width;
    button->style.padding[ui_Side_LEFT] = button->style.padding[ui_Side_TOP] = button->style.padding[ui_Side_BOTTOM] = border;
    button->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.combo_box_button_padding_right;
    button->style.child_gap = 0;

    ui_Box *previous_parent = ui_set_parent(ui, button);
    ui_Box *field = ui_push(ui, ui_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
    field->size[ui_X] = field->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    field->style.bg_color = base_ui_theme->colors.combo_box_field_color;
    field->style.padding[ui_Side_LEFT] = base_ui_theme->metrics.combo_box_field_padding_left;
    field->style.child_gap = base_ui_theme->metrics.combo_box_field_gap;
    field->style.child_alignment[ui_Y] = ui_Align_CENTER;
    ui_Box *divider = ui_push(ui, ui_Flag_DRAW_BACKGROUND, 0);
    divider->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
    divider->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    divider->style.bg_color = base_ui_theme->colors.combo_box_divider_color;
    ui_set_parent(ui, previous_parent);

    popup.button_content_parent = field;
    return popup;
}

static Base_UI_Popup base_ui_popup_begin(ui_State *ui, u32 *selected_item, u32 item_count, int axis, const char *format, ...) {
    assert(selected_item != 0);
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Popup popup = base_ui__popup_beginv(ui, selected_item, item_count, axis, false, false, format, arguments);
    va_end(arguments);
    return popup;
}

static bool base_ui_popup_row(ui_State *ui, Base_UI_Popup *popup) {
    Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
    ui_set_parent(ui, popup->parent_after_rows);

    bool is_button_content = popup->next_row < 0;
    bool is_menu_row = !is_button_content && (u32)popup->next_row < popup->item_count;
    bool previous_row_is_complete = popup->previous_row != 0;
    bool type_selects_previous_row = previous_row_is_complete && base_ui__type_select_matches(ui->frame_id, base_ui__first_text(popup->previous_row));
    if (type_selects_previous_row) menu->levels[0].highlighted_item = (i32)popup->item;
    popup->previous_row = 0;
    popup->is_button_content = is_button_content;
    if (is_button_content) ui_set_parent(ui, popup->button_content_parent);
    if (is_menu_row) {
        u32 item = (u32)popup->next_row;
        bool highlighted = (i32)item == menu->levels[0].highlighted_item;
        ui_Style row_style = base_ui__menu_row_style(popup->axis);
        if (highlighted) {
            row_style.bg_color = base_ui_theme->colors.menu_highlight_color;
            row_style.fg_color = base_ui_theme->colors.selection_text_color;
        }
        ui_set_parent(ui, menu->levels[0].menu_box);
        ui_Box *row = ui_push_styled(ui, ui_X | (highlighted ? ui_Flag_DRAW_BACKGROUND : 0), &row_style, "##base ui pop-up row %u", item);
        if (highlighted) row->user_data = (u64)Base_UI_Material_Part_SELECTION << 48;
        row->size[!popup->axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        ui_set_parent(ui, row);
        popup->item = item;
        popup->previous_row = row;
    }

    popup->next_row += 1;
    return is_button_content || is_menu_row;
}

enum { BASE_UI_MAX_MENU_BAR_TITLES = 16 };

typedef struct {
    ui_Box *box;
    ui_Box *titles[BASE_UI_MAX_MENU_BAR_TITLES];
    u32 title_count;
    ui_Box *titles_of_last_frame[BASE_UI_MAX_MENU_BAR_TITLES];
    u32 title_count_of_last_frame;
    i32 title_to_open;
} Base_UI_Menu_Bar;

static Base_UI_Menu_Bar base_ui__menu_bar = { .title_to_open = BASE_UI_INDEX_NONE };

static ui_Box *base_ui_menu_bar(ui_State *ui) {
    Base_UI_Menu_Bar *bar = &base_ui__menu_bar;
    Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;

    memcpy(bar->titles_of_last_frame, bar->titles, sizeof bar->titles);
    bar->title_count_of_last_frame = bar->title_count;
    bar->title_count = 0;

    bool a_menu_is_shown = menu->button != 0 && menu->frame_id_of_last_draw + 1 == ui->frame_id;
    i32 open_title = BASE_UI_INDEX_NONE;
    i32 title_under_mouse = BASE_UI_INDEX_NONE;
    for (u32 i = 0; i < bar->title_count_of_last_frame; i += 1) {
        ui_Box *title = bar->titles_of_last_frame[i];
        if (a_menu_is_shown && title == menu->button) open_title = (i32)i;
        bool contains_mouse = base_ui__box_contains_point(title, ui->mouse_position);
        if (contains_mouse) title_under_mouse = (i32)i;
    }

    i32 title_to_open = BASE_UI_INDEX_NONE;
    if (open_title >= 0) {
        if (title_under_mouse >= 0 && title_under_mouse != open_title) title_to_open = title_under_mouse;
        i32 title_count = (i32)bar->title_count_of_last_frame;
        i32 key_step = (i32)frame->key_pressed[App_Key_RIGHT] - (i32)frame->key_pressed[App_Key_LEFT];
        i32 highlighted = menu->levels[0].highlighted_item;
        bool highlighted_opens_submenu = base_ui__row_mask_contains(menu->levels[0].submenu_rows_built, highlighted);
        bool keys_belong_to_submenu = menu->open_depth > 0 || (key_step > 0 && highlighted_opens_submenu);
        if (key_step != 0 && !keys_belong_to_submenu) title_to_open = (open_title + key_step + title_count) % title_count;
    }
    if (title_to_open >= 0) {
        menu->button = 0;
        menu->open_depth = 0;
    }
    bar->title_to_open = title_to_open;

    f32 bar_height = base_ui_theme->metrics.menu_bar_height;
    f32 title_inset = base_ui_theme->metrics.menu_bar_title_inset;
    ui_Style style = {
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
        .padding = { [ui_Side_BOTTOM] = 1.f },
        .bg_color = base_ui_theme->colors.menu_bar_color,
        .fg_color = base_ui_theme->colors.text_color,
    };
    ui_Box *box = ui_push_styled(ui, ui_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, &style, "##base ui menu bar");
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
    box->user_data = base_ui_gradient_user_data(ui_Y, base_ui_theme->colors.menu_bar_bottom_color);

    ui_Box *previous_parent = ui_set_parent(ui, box);
    ui_Box *line = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND, 0);
    f32 line_thickness = MAX(1.f, roundf(ui->scale)) / ui->scale;
    line->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    line->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = line_thickness };
    line->float_offset_from_parent_top_left[ui_Y] = bar_height - line_thickness;
    line->style.bg_color = base_ui_theme->colors.menu_bar_line_color;
    ui_Box *leading_space = ui_push(ui, 0, 0);
    leading_space->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = title_inset };
    ui_set_parent(ui, previous_parent);

    bar->box = box;
    return box;
}

static Base_UI_Menu base_ui_menu_begin(ui_State *ui, const char *format, ...) {
    Base_UI_Menu_Bar *bar = &base_ui__menu_bar;
    assert(ui->current_parent == bar->box);
    u32 title_index = bar->title_count;
    bool opens = bar->title_to_open == (i32)title_index;

    va_list arguments;
    va_start(arguments, format);
    Base_UI_Popup popup = base_ui__popup_beginv(ui, 0, MAX(base_ui__popup_menu.levels[0].rows_built, 1), ui_Y, false, opens, format, arguments);
    va_end(arguments);

    ui_Box *title = popup.button;
    if (title_index < BASE_UI_MAX_MENU_BAR_TITLES) {
        bar->titles[title_index] = title;
        bar->title_count += 1;
    }

    bool is_open = popup.item_count > 0;
    bool is_highlighted = is_open || (title->flags & ui_Flag_HELD_OVER);
    ui_Flags flags_without_look = title->flags & ~(ui_Flags)(ui_Flag_DRAW_BORDER | ui_Flag_DRAW_BACKGROUND | ui_Flag_FOCUSABLE);
    bool has_text = title->display_string != 0 && title->display_string[0] != 0;
    title->flags = flags_without_look | (has_text ? ui_Flag_DRAW_TEXT : 0) | (is_highlighted ? ui_Flag_DRAW_BACKGROUND : 0);
    ui_Style style = {
        .font_size = base_ui_theme->metrics.menu_font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.menu_bar_title_padding, [ui_Side_RIGHT] = base_ui_theme->metrics.menu_bar_title_padding },
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
        .bg_color = base_ui_theme->colors.menu_highlight_color,
        .fg_color = is_highlighted ? base_ui_theme->colors.selection_text_color : base_ui_theme->colors.text_color,
    };
    title->style = style;
    title->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    title->user_data = is_highlighted ? (u64)Base_UI_Material_Part_SELECTION << 48 : 0;

    Base_UI_Menu menu = { .popup = popup, .chain_id = (u64)title->key_hash, .is_open = is_open };
    return menu;
}

static Base_UI_Menu base_ui_menu_context_begin(ui_State *ui, bool opens, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Popup popup = base_ui__popup_beginv(ui, 0, MAX(base_ui__popup_menu.levels[0].rows_built, 1), ui_Y, true, opens, format, arguments);
    va_end(arguments);
    Base_UI_Menu menu = { .popup = popup, .chain_id = (u64)popup.button->key_hash, .is_open = popup.item_count > 0 };
    return menu;
}

static Base_UI_Menu_Row base_ui__menu_rowv(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, va_list arguments) {
    Base_UI_Popup_Menu *tracker = &base_ui__popup_menu;
    Base_UI_Menu_Level *rows = &tracker->levels[menu->level];
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    u32 item = menu->next_item;
    menu->next_item += 1;

    bool is_disabled = !!(flags & Base_UI_Menu_Item_Flag_DISABLED);
    bool button_was_clicked = !!(menu->popup.button->flags & ui_Flag_CLICKED);
    bool is_chosen_in_root = menu->level == 0 && button_was_clicked && menu->popup.chosen_item == item;
    bool choice_is_from_this_frame = tracker->frame_id_of_choice == ui->frame_id;
    bool choice_is_in_this_menu = tracker->chosen_chain_id == menu->chain_id;
    bool is_chosen_in_submenu = menu->level > 0;
    is_chosen_in_submenu = is_chosen_in_submenu && choice_is_from_this_frame;
    is_chosen_in_submenu = is_chosen_in_submenu && choice_is_in_this_menu;
    is_chosen_in_submenu = is_chosen_in_submenu && (tracker->chosen_item_in_level == item);
    App_Modifiers modifiers_down = app_modifiers_down(frame);
    bool shortcut_is_pressed = shortcut.key != 0 && frame->key_pressed[shortcut.key] && shortcut.modifiers == modifiers_down;
    bool is_chosen = is_chosen_in_root || is_chosen_in_submenu || shortcut_is_pressed;
    Base_UI_Menu_Row row = { .is_chosen = is_chosen && !is_disabled };

    if (menu->is_open) {
        rows->rows_built += 1;
        if (is_disabled && item < 64) rows->unselectable_rows_built |= 1ull << item;
        bool waits_for_first_selectable = rows->highlights_first_selectable && rows->highlighted_item == (i32)item;
        if (waits_for_first_selectable && is_disabled) rows->highlighted_item += 1;
        if (waits_for_first_selectable && !is_disabled) rows->highlights_first_selectable = false;
        bool is_highlighted = !is_disabled && (i32)item == rows->highlighted_item;
        ui_Style style = {
            .font_size = base_ui_theme->metrics.menu_font_size,
            .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.menu_row_padding_left, [ui_Side_TOP] = base_ui_theme->metrics.menu_row_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.menu_row_padding_right, [ui_Side_BOTTOM] = base_ui_theme->metrics.menu_row_padding_vertical },
            .child_alignment = { [ui_Y] = ui_Align_CENTER },
            .bg_color = base_ui_theme->colors.menu_highlight_color,
            .fg_color = is_disabled ? base_ui_theme->colors.disabled_text_color : is_highlighted ? base_ui_theme->colors.selection_text_color : base_ui_theme->colors.text_color,
        };
        ui_Box *previous_parent = ui_set_parent(ui, rows->menu_box);
        row.box = ui_pushv(ui, ui_X | (is_highlighted ? ui_Flag_DRAW_BACKGROUND : 0), format, arguments);
        row.box->style = style;
        bool is_deepest_open_level = menu->level == tracker->open_depth;
        bool type_selects_row = is_deepest_open_level && !is_disabled && base_ui__type_select_matches(ui->frame_id, row.box->display_string);
        if (type_selects_row) rows->highlighted_item = (i32)item;
        if (is_highlighted) row.box->user_data = (u64)Base_UI_Material_Part_SELECTION << 48;
        row.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        ui_set_parent(ui, previous_parent);
    }
    return row;
}

static Base_UI_Menu_Row base_ui_menu_row(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Menu_Row row = base_ui__menu_rowv(ui, menu, flags, shortcut, format, arguments);
    va_end(arguments);
    return row;
}

static bool base_ui_menu_item(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, ...) {
    Base_UI_Menu_Row row = base_ui_menu_row(ui, menu, flags, shortcut, "##base ui menu item %u %u", menu->level, menu->next_item);
    if (row.box != 0) {
        ui_Box *previous_parent = ui_set_parent(ui, row.box);
        f32 font_size = row.box->style.font_size;

        f32 check_column_width = base_ui_theme->metrics.menu_check_column_width;
        ui_Box *check_column = ui_push(ui, 0, 0);
        check_column->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = check_column_width };
        check_column->style.child_alignment[ui_Y] = ui_Align_CENTER;
        if (flags & Base_UI_Menu_Item_Flag_CHECKED) {
            ui_set_parent(ui, check_column);
            base_ui_icon(ui, base_ui_icons.check_mark, 0, base_ui_theme->metrics.menu_check_mark_width, base_ui_theme->metrics.menu_check_mark_height, false)->style.fg_color = row.box->style.fg_color;
            ui_set_parent(ui, row.box);
        }

        char name_text[128] = {0};
        va_list arguments;
        va_start(arguments, format);
        small_vsnprintf(name_text, sizeof name_text, format, arguments);
        va_end(arguments);
        ui_Box *name = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", name_text);
        name->style.font_size = font_size;

        if (shortcut.key != 0) {
            ui_Box *gap = ui_spacer(ui);
            gap->size[ui_X].min = base_ui_theme->metrics.menu_shortcut_gap;
            if (shortcut.modifiers != 0) {
                ui_Box *modifiers_text = ui_push(ui, ui_Flag_DRAW_TEXT, "%s%s%s###",
                    (shortcut.modifiers & App_Modifier_CONTROL) ? BASE_UTF8_CHAR_CONTROL : "",
                    (shortcut.modifiers & App_Modifier_ALT) ? BASE_UTF8_CHAR_OPTION : "",
                    (shortcut.modifiers & App_Modifier_SHIFT) ? BASE_UTF8_CHAR_SHIFT : "");
                modifiers_text->style.font_size = font_size;
            }
            char key_name[2] = { (char)shortcut.key, 0 };
            bool key_is_printable = ' ' < shortcut.key && shortcut.key <= 'Z';
            ui_Box *key_text = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", key_is_printable ? key_name : "?");
            key_text->style.font_size = font_size;
            assert(menu->level <= BASE_UI_MAX_MENU_DEPTH);
            key_text->size_group[ui_X] = BASE_UI_FIRST_MENU_KEY_SIZE_GROUP + menu->level;
        }
        ui_set_parent(ui, previous_parent);
    }
    return row.is_chosen;
}

static Base_UI_Menu base_ui_menu_pull_down_begin(ui_State *ui, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Popup popup = base_ui__popup_beginv(ui, 0, MAX(base_ui__popup_menu.levels[0].rows_built, 1), ui_Y, false, false, format, arguments);
    va_end(arguments);
    Base_UI_Menu menu = { .popup = popup, .chain_id = (u64)popup.button->key_hash, .is_open = popup.item_count > 0 };
    return menu;
}

static void base_ui_menu_separator(ui_State *ui, Base_UI_Menu *menu) {
    Base_UI_Menu_Level *rows = &base_ui__popup_menu.levels[menu->level];
    u32 item = menu->next_item;
    menu->next_item += 1;
    if (menu->is_open) {
        rows->rows_built += 1;
        if (item < 64) rows->unselectable_rows_built |= 1ull << item;
        bool waits_for_first_selectable = rows->highlights_first_selectable && rows->highlighted_item == (i32)item;
        if (waits_for_first_selectable) rows->highlighted_item += 1;
        ui_Box *previous_parent = ui_set_parent(ui, rows->menu_box);
        ui_Box *row = ui_push(ui, ui_Y, 0);
        row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        row->style.padding[ui_Side_TOP] = row->style.padding[ui_Side_BOTTOM] = base_ui_theme->metrics.menu_separator_padding;
        ui_set_parent(ui, row);
        ui_Box *line = ui_push(ui, ui_Flag_DRAW_BACKGROUND, 0);
        line->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        line->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(1.f, roundf(ui->scale)) / ui->scale };
        line->style.bg_color = base_ui_theme->colors.menu_separator_color;
        ui_set_parent(ui, previous_parent);
    }
}

static Base_UI_Menu_Submenu_Row base_ui_menu_submenu_row(ui_State *ui, Base_UI_Menu *parent, Base_UI_Menu_Item_Flags flags, const char *format, ...) {
    Base_UI_Popup_Menu *tracker = &base_ui__popup_menu;
    u32 item = parent->next_item;
    u32 child_level = parent->level + 1;
    assert(child_level <= BASE_UI_MAX_MENU_DEPTH);
    Base_UI_Shortcut no_shortcut = {0};

    va_list arguments;
    va_start(arguments, format);
    Base_UI_Menu_Row row = base_ui__menu_rowv(ui, parent, flags, no_shortcut, format, arguments);
    va_end(arguments);

    Base_UI_Menu_Level *parent_rows = &tracker->levels[parent->level];
    if (parent->is_open && item < 64) parent_rows->submenu_rows_built |= 1ull << item;

    bool is_disabled = !!(flags & Base_UI_Menu_Item_Flag_DISABLED);
    bool request_is_from_this_frame = tracker->frame_id_of_submenu_request == ui->frame_id;
    bool is_requested = request_is_from_this_frame;
    is_requested = is_requested && (tracker->submenu_request_level == (i32)parent->level);
    is_requested = is_requested && (tracker->submenu_request_item == (i32)item);
    bool opens = is_requested && parent->is_open && !is_disabled && row.box != 0;
    Base_UI_Menu_Level *child = &tracker->levels[child_level];
    if (opens) {
        bool opens_from_keyboard = tracker->submenu_request_is_from_keyboard;
        Base_UI_Menu_Level opened = {
            .parent_item = item,
            .highlighted_item = opens_from_keyboard ? 0 : BASE_UI_INDEX_NONE,
            .highlights_first_selectable = opens_from_keyboard,
        };
        *child = opened;
        f32 overlap_with_parent = base_ui_theme->metrics.menu_submenu_overlap;
        f32 menu_top_padding = base_ui_theme->metrics.menu_padding_vertical;
        child->position[ui_X] = row.box->rectangle.position[ui_X] + row.box->rectangle.size[ui_X] - overlap_with_parent;
        child->position[ui_Y] = row.box->rectangle.position[ui_Y] - menu_top_padding;
        tracker->open_depth = child_level;
        parent_rows->highlighted_item = (i32)item;
    }

    bool child_is_open = parent->is_open && tracker->open_depth >= child_level && child->parent_item == item;
    if (child_is_open) {
        ui_Box *previous_parent = ui_set_parent(ui, ui->root);
        ui_Box *menu_box = ui_push(ui, ui_Y | ui_Flag_FLOATING | ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW, "##base ui submenu %u", child_level);
        menu_box->style = tracker->levels[0].menu_box->style;
        menu_box->user_data = (u64)Base_UI_Material_Part_MENU << 48;
        menu_box->style.transparency = 0;
        menu_box->style.square_corners = 0;
        for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) menu_box->float_offset_from_parent_top_left[axis] = child->position[axis] - ui->root->rectangle.position[axis];
        menu_box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT };
        child->menu_box = menu_box;
        child->frame_id_of_last_draw = ui->frame_id;
        ui_set_parent(ui, previous_parent);
    }

    Base_UI_Menu child_menu = { .popup = parent->popup, .level = child_level, .chain_id = parent->chain_id * 31 + item + 1, .is_open = child_is_open };
    Base_UI_Menu_Submenu_Row submenu_row = { .box = row.box, .menu = child_menu };
    return submenu_row;
}

static Base_UI_Menu base_ui_menu_submenu_begin(ui_State *ui, Base_UI_Menu *parent, Base_UI_Menu_Item_Flags flags, const char *format, ...) {
    Base_UI_Menu_Submenu_Row row = base_ui_menu_submenu_row(ui, parent, flags, "##base ui submenu row %u %u", parent->level, parent->next_item);
    if (row.box != 0) {
        ui_Box *previous_parent = ui_set_parent(ui, row.box);
        f32 font_size = row.box->style.font_size;
        ui_Box *check_column = ui_push(ui, 0, 0);
        check_column->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.menu_check_column_width };

        char name_text[128] = {0};
        va_list arguments;
        va_start(arguments, format);
        small_vsnprintf(name_text, sizeof name_text, format, arguments);
        va_end(arguments);
        ui_Box *name = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", name_text);
        name->style.font_size = font_size;

        ui_Box *gap = ui_spacer(ui);
        gap->size[ui_X].min = base_ui_theme->metrics.menu_shortcut_gap;
        ui_Box *key_column = ui_push(ui, ui_X, 0);
        key_column->style.child_alignment[ui_Y] = ui_Align_CENTER;
        assert(parent->level <= BASE_UI_MAX_MENU_DEPTH);
        key_column->size_group[ui_X] = BASE_UI_FIRST_MENU_KEY_SIZE_GROUP + parent->level;
        ui_set_parent(ui, key_column);
        base_ui_icon(ui, base_ui_icons.triangle, 0.25f, base_ui_theme->metrics.menu_submenu_arrow_size, base_ui_theme->metrics.menu_submenu_arrow_size, false)->style.fg_color = row.box->style.fg_color;
        ui_set_parent(ui, previous_parent);
    }
    return row.menu;
}

static Base_UI_Shortcut base_ui_shortcut(App_Modifiers modifiers, App_Key key) {
    Base_UI_Shortcut shortcut = { .key = key, .modifiers = modifiers };
    return shortcut;
}

static ui_Box *base_ui_tab_toolbar(ui_State *ui, bool selected, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Y | ui_Flag_DRAW_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);

    bool pressed_down = !!(box->flags & ui_Flag_HELD_OVER);
    ui_Style style = {
        .font_size = base_ui_theme->metrics.small_font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.tab_toolbar_padding_horizontal, [ui_Side_TOP] = base_ui_theme->metrics.tab_toolbar_padding_top, [ui_Side_RIGHT] = base_ui_theme->metrics.tab_toolbar_padding_horizontal, [ui_Side_BOTTOM] = base_ui_theme->metrics.tab_toolbar_padding_bottom },
        .child_gap = base_ui_theme->metrics.tab_toolbar_gap,
        .child_alignment = { [ui_X] = ui_Align_CENTER },
        .bg_color = pressed_down ? base_ui_theme->colors.tab_toolbar_pressed_color : base_ui_theme->colors.tab_toolbar_color,
        .fg_color = base_ui_theme->colors.text_color,
        .border_color = base_ui_theme->colors.tab_toolbar_border_color,
        .text_double_color = base_ui_theme->colors.emboss_highlight_color,
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.tab_toolbar_radius,
    };
    box->style = style;
    if (selected || pressed_down) box->flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
    return box;
}

static ui_Box *base_ui_control_columns(ui_State *ui) {
    ui_Style style = { .child_gap = base_ui_theme->metrics.window_content_gap };
    ui_Box *box = ui_push_styled(ui, ui_X, &style, 0);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

static ui_Box *base_ui_source_list_header(ui_State *ui, const char *format, ...) {
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    ui_Style style = {
        .font_size = metrics->source_list_header_font_size,
        .font_weight = 700.f,
        .padding = { [ui_Side_LEFT] = metrics->source_list_header_padding_left, [ui_Side_TOP] = metrics->source_list_header_padding_top, [ui_Side_BOTTOM] = metrics->source_list_header_padding_bottom },
        .fg_color = base_ui_theme->colors.secondary_text_color,
        .text_double_color = base_ui_theme->colors.emboss_highlight_color,
    };
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_DRAW_TEXT, format, arguments);
    va_end(arguments);
    box->style = style;
    return box;
}

static ui_Box *base_ui_control_column(ui_State *ui) {
    ui_Style style = { .child_alignment = { [ui_X] = ui_Align_CENTER } };
    ui_Box *box = ui_push_styled(ui, ui_Y, &style, 0);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

static ui_Box *base_ui_content_view(ui_State *ui) {
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    ui_Style style = {
        .padding = {
            [ui_Side_LEFT] = metrics->window_content_padding_horizontal,
            [ui_Side_TOP] = metrics->window_content_padding_top,
            [ui_Side_RIGHT] = metrics->window_content_padding_horizontal,
            [ui_Side_BOTTOM] = metrics->window_content_padding_bottom,
        },
        .child_gap = metrics->window_content_gap,
    };
    ui_Box *box = ui_push_styled(ui, ui_Y, &style, 0);
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

static ui_Style base_ui__form_label_style(void) {
    ui_Style style = { .font_size = base_ui_theme->metrics.font_size, .child_alignment = { [ui_X] = ui_Align_END }, .fg_color = base_ui_theme->colors.text_color };
    return style;
}

static f32 base_ui_form_label_width(ui_State *ui, const char *const *labels, u32 label_count) {
    ui_Style style = base_ui__form_label_style();
    f32 width = 0;
    for (u32 i = 0; i < label_count; i += 1) {
        ui_Text_Measurement measurement = base_ui_measure_text(ui, labels[i], style, 0);
        width = MAX(width, measurement.size[ui_X]);
    }
    return width;
}

static ui_Box *base_ui_form_label_above(ui_State *ui, const char *format, ...) {
    ui_Style column_style = { .child_gap = base_ui_theme->metrics.form_label_gap_above, .child_alignment = { [ui_X] = ui_Align_CENTER } };
    ui_Box *column = ui_push_styled(ui, ui_Y, &column_style, 0);
    ui_Style label_style = base_ui__form_label_style();
    label_style.child_alignment[ui_X] = ui_Align_CENTER;
    va_list arguments;
    va_start(arguments, format);
    UI_PARENT(ui, column) ui_pushv(ui, ui_Flag_DRAW_TEXT, format, arguments)->style = label_style;
    va_end(arguments);
    return column;
}

static ui_Box *base_ui_form_row(ui_State *ui, f32 label_width, ui_Align alignment, const char *format, ...) {
    ui_Style row_style = { .child_gap = base_ui_theme->metrics.form_label_gap, .child_alignment = { [ui_Y] = alignment } };
    ui_Box *row = ui_push_styled(ui, ui_X, &row_style, 0);
    ui_Style label_style = base_ui__form_label_style();
    va_list arguments;
    va_start(arguments, format);
    UI_PARENT(ui, row) {
        ui_Box *label = ui_pushv(ui, ui_Flag_DRAW_TEXT, format, arguments);
        label->style = label_style;
        label->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = label_width };
    }
    va_end(arguments);
    return row;
}

static ui_Box *base_ui_group_box(ui_State *ui) {
    f32 padding = base_ui_theme->metrics.group_box_padding;
    ui_Style style = {
        .padding = { [ui_Side_LEFT] = padding, [ui_Side_TOP] = padding, [ui_Side_RIGHT] = padding, [ui_Side_BOTTOM] = padding },
        .child_gap = base_ui_theme->metrics.window_content_gap,
        .bg_color = base_ui_theme->colors.tab_view_color,
        .border_color = base_ui_theme->colors.tab_view_border_color,
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.tab_view_radius,
    };
    ui_Box *box = ui_push_styled(ui, ui_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, &style, 0);
    box->user_data = (u64)Base_UI_Material_Part_PANEL << 48;
    return box;
}

static ui_Box *base_ui_radio_group(ui_State *ui) {
    ui_Style style = { .child_gap = base_ui_theme->metrics.radio_button_stack_gap };
    ui_Box *box = ui_push_styled(ui, ui_Y, &style, 0);
    return box;
}

static ui_Box *base_ui_tab_view(ui_State *ui) {
    f32 content_padding = base_ui_theme->metrics.tab_view_content_padding;
    ui_Style style = {
        .padding = {
            [ui_Side_LEFT] = content_padding,
            [ui_Side_TOP] = base_ui_theme->metrics.tab_view_padding_top,
            [ui_Side_RIGHT] = content_padding,
            [ui_Side_BOTTOM] = content_padding,
        },
        .child_gap = content_padding,
        .child_alignment = { [ui_X] = ui_Align_CENTER },
        .bg_color = base_ui_theme->colors.tab_view_color,
        .border_color = base_ui_theme->colors.tab_view_border_color,
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.tab_view_radius,
    };
    ui_Box *box = ui_push_styled(ui, ui_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, &style, 0);
    box->user_data = (u64)Base_UI_Draw_TAB_VIEW | ((u64)Base_UI_Material_Part_PANEL << 48);
    return box;
}

static struct {
    ui_Box *bar;
    ui_Box *line;
    ui_Box *button_close;
    ui_Box *button_maximise;
    ui_Box *button_minimise;
} base_ui__title_bar;

static ui_Box *base_ui_title_bar(ui_State *ui) {
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    const Base_UI_Theme_Colors *colors = &base_ui_theme->colors;
    bool is_active = frame->window_is_focused;
    u32 glyph_color = is_active ? colors->window_title_color : colors->window_title_inactive_color;
    f32 bar_height = metrics->title_bar_height;

    ui_Style bar_style = {
        .bg_color = is_active ? colors->unified_toolbar_top_color : colors->menu_bar_color,
        .fg_color = glyph_color,
    };
    ui_Box *bar = ui_push_styled(ui, ui_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, &bar_style, "##base ui title bar");
    bar->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    bar->user_data = base_ui_gradient_user_data(ui_Y, is_active ? colors->unified_toolbar_bottom_color : colors->menu_bar_bottom_color);
    base_ui__title_bar.bar = bar;

    UI_PARENT(ui, bar) {
        ui_Box *highlight = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
        highlight->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        highlight->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f / ui->scale };
        highlight->style.bg_color = colors->emboss_highlight_color;

        ui_Box *line = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
        f32 line_thickness = MAX(1.f, roundf(ui->scale)) / ui->scale;
        line->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        line->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = line_thickness };
        line->style.bg_color = is_active ? colors->unified_toolbar_line_color : colors->window_title_bar_line_color;
        base_ui__title_bar.line = line;

#if BASE_OS == BASE_OS_WINDOWS
        assert(platform->window_title_bar_is_drawn_by_app);
        ui_Box *title_row = ui_push(ui, ui_X, 0);
        title_row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        title_row->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
        title_row->style.child_alignment[ui_Y] = ui_Align_CENTER;
        UI_PARENT(ui, title_row) {
            ui_Box *leading_space = ui_push(ui, 0, 0);
            leading_space->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->window_title_bar_padding_horizontal };

            ui_Style title_style = {
                .font_size = metrics->font_size,
                .fg_color = glyph_color,
                .text_double_color = is_active ? colors->emboss_highlight_color : 0,
            };
            ui_Box *title = ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &title_style, "%s###base ui title bar title", platform->window_name);
            title->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };

            Icon_Id maximise_icon = frame->window_is_maximised ? base_ui_icons.title_bar_restore : base_ui_icons.title_bar_maximise;
            struct { Window_Button kind; Icon_Id icon; ui_Box **box; const char *key; } buttons[] = {
                { .kind = Window_Button_MINIMISE, .icon = base_ui_icons.title_bar_minimise, .box = &base_ui__title_bar.button_minimise, .key = "minimise" },
                { .kind = Window_Button_MAXIMISE, .icon = maximise_icon, .box = &base_ui__title_bar.button_maximise, .key = "maximise" },
                { .kind = Window_Button_CLOSE, .icon = base_ui_icons.title_bar_close, .box = &base_ui__title_bar.button_close, .key = "close" },
            };
            for (u32 button_index = 0; button_index < COUNT_OF(buttons); button_index += 1) {
                ui_Style button_style = { .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER } };
                ui_Box *button = ui_push_styled(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &button_style, "##base ui title bar %s", buttons[button_index].key);
                button->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->title_bar_button_width };
                button->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
                *buttons[button_index].box = button;

                bool is_close = buttons[button_index].kind == Window_Button_CLOSE;
                bool is_held = ui->held_box == button;
                if (!is_held) button->flags &= ~(ui_Flags)ui_Flag_HELD_OVER;
                bool is_pressed = !!(button->flags & ui_Flag_HELD_OVER);
                bool is_hovered = !!(button->flags & ui_Flag_HOVERED) || is_pressed;
                if (is_hovered) {
                    Base_UI_Material_Part part = is_close ? Base_UI_Material_Part_BOX_COLOR : Base_UI_Material_Part_NEUTRAL;
                    button->flags |= ui_Flag_DRAW_BACKGROUND;
                    button->style.bg_color = is_close ? colors->title_bar_close_button_hovered_color : colors->materials.control.neutral_color;
                    button->user_data = (u64)part << 48;
                }
                bool glyph_is_on_red = is_close && is_hovered;
                u32 button_glyph_color = glyph_is_on_red ? colors->selection_text_color : glyph_color;
                bool glyph_is_embossed = is_active;
                f32 glyph_size = metrics->title_bar_glyph_size;
                UI_PARENT(ui, button) base_ui_icon(ui, buttons[button_index].icon, 0, glyph_size, glyph_size, glyph_is_embossed)->style.fg_color = button_glyph_color;

                if (button->flags & ui_Flag_CLICKED) platform->window_button_clicked = buttons[button_index].kind;
            }
        }
#else
        (void)bar_height;
        (void)glyph_color;
#endif
    }
    return bar;
}

static ui_Box *base_ui_toolbar(ui_State *ui) {
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    ui_Style style = {
        .padding = {
            [ui_Side_LEFT] = metrics->toolbar_padding_horizontal,
            [ui_Side_TOP] = metrics->toolbar_padding_top,
            [ui_Side_RIGHT] = metrics->toolbar_padding_horizontal,
            [ui_Side_BOTTOM] = metrics->toolbar_padding_bottom,
        },
        .child_gap = metrics->toolbar_gap,
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
    };
    ui_Box *box = ui_push_styled(ui, ui_X, &style, 0);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

static ui_Box *base_ui__segmentv(ui_State *ui, bool selected, bool is_inset, const char *format, va_list arguments) {
    ui_Box *box = ui_pushv(ui, ui_Flag_DRAW_TEXT | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);

    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    ui_Box *pressed_box = ui->pressed_box;
    bool is_pressed = pressed_box == box && !disabled;
    bool sibling_segment_is_pressed = pressed_box != 0 && pressed_box != box && pressed_box->parent == box->parent;
    sibling_segment_is_pressed = sibling_segment_is_pressed && (pressed_box->user_data & 0xff) == Base_UI_Draw_SEGMENT;
    sibling_segment_is_pressed = sibling_segment_is_pressed && !(pressed_box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool selected_after_press = (selected || is_pressed) && !sibling_segment_is_pressed;
    bool looks_pushed_in = selected_after_press || (box->flags & ui_Flag_HELD_OVER);
    bool is_pushed_in = is_inset && looks_pushed_in && !disabled;
    box->style = base_ui_theme->push_button_style;
    box->style.padding[ui_Side_LEFT] = box->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.segment_padding_horizontal;
    bool is_selected = selected_after_press && !disabled;
    base_ui__push_button_colors_set(box, is_inset || is_selected ? Base_UI_Push_Button_Look_INSET : Base_UI_Push_Button_Look_PLAIN, looks_pushed_in);
    is_pushed_in = is_pushed_in || is_selected;
    Base_UI_Material_Part part = is_pushed_in ? Base_UI_Material_Part_INSET : Base_UI_Material_Part_NEUTRAL;
    box->user_data = (u64)Base_UI_Draw_SEGMENT | ((u64)is_pushed_in << 8) | ((u64)part << 48);
    return box;
}

static ui_Box *base_ui_segment(ui_State *ui, bool selected, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = base_ui__segmentv(ui, selected, false, format, arguments);
    va_end(arguments);
    return box;
}

static ui_Box *base_ui_segment_inset(ui_State *ui, bool selected, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = base_ui__segmentv(ui, selected, true, format, arguments);
    va_end(arguments);
    return box;
}

static ui_Box *base_ui_segmented_control(ui_State *ui) {
    ui_Box *box = ui_push(ui, ui_X, 0);
    box->style.child_gap = -base_ui_theme->push_button_style.border_width;
    return box;
}

typedef struct {
    ui_Box *from;
    ui_Box *target;
    i32 direction;
    u64 frame_id;
} Base_UI_Radio_Move;

typedef struct {
    ui_Box *box;
    u32 *selection;
    u32 value;
} Base_UI_Radio_Record;

enum { BASE_UI_MAX_RADIO_BUTTONS = 64 };
static struct {
    Base_UI_Radio_Record records[BASE_UI_MAX_RADIO_BUTTONS];
    u32 count;
    u64 frame_id;
    u32 *clicked_selection;
    u32 clicked_value;
} base_ui__radios;


static ui_Box *base_ui_radio_button(ui_State *ui, u32 *selection, u32 value, bool label_below, const char *format, ...) {
    static Base_UI_Radio_Move base_ui__radio_move;
    bool starts_frame = base_ui__radios.frame_id != ui->frame_id;
    if (starts_frame) {
        base_ui__radios.clicked_selection = 0;
        for (u32 i = 0; i < base_ui__radios.count; i += 1) {
            Base_UI_Radio_Record *record = &base_ui__radios.records[i];
            bool is_clicked_this_frame = ui->clicked_box != 0 && record->box == ui->clicked_box;
            if (is_clicked_this_frame) {
                base_ui__radios.clicked_selection = record->selection;
                base_ui__radios.clicked_value = record->value;
            }
        }
        base_ui__radios.frame_id = ui->frame_id;
        base_ui__radios.count = 0;
    }
    bool group_is_clicked_this_frame = base_ui__radios.clicked_selection == selection;
    u32 selected_value = group_is_clicked_this_frame ? base_ui__radios.clicked_value : *selection;
    bool selected = selected_value == value;
    ui_Flags flags = ui_Flag_DRAW_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT;
    if (selected) flags |= ui_Flag_FOCUSABLE;
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, flags, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    Base_UI_Radio_Move *move = &base_ui__radio_move;

    bool move_is_stale = move->direction != 0 && move->frame_id + 1 < ui->frame_id;
    if (move_is_stale) move->direction = 0;
    bool previous_is_radio_button = box->previous_sibling != 0 && (box->previous_sibling->user_data & 0xff) == Base_UI_Draw_RADIO_BUTTON;
    bool is_next_target = move->direction > 0 && previous_is_radio_button && box->previous_sibling == move->from;
    bool is_previous_target = move->direction < 0 && box == move->target;
    if (is_next_target || is_previous_target) {
        box->flags |= ui_Flag_CLICKED | ui_Flag_FOCUSED;
        ui->focused_box = box;
        move->direction = 0;
    }

    bool focused = !!(box->flags & ui_Flag_FOCUSED);
    bool arrow_to_previous = frame->key_pressed[App_Key_LEFT] || frame->key_pressed[App_Key_UP];
    bool arrow_to_next = frame->key_pressed[App_Key_RIGHT] || frame->key_pressed[App_Key_DOWN];
    if (focused && selected && (arrow_to_previous || arrow_to_next)) {
        move->from = box;
        move->direction = arrow_to_next ? 1 : -1;
        move->target = arrow_to_previous && previous_is_radio_button ? box->previous_sibling : 0;
        move->frame_id = ui->frame_id;
        if (arrow_to_previous && !previous_is_radio_button) move->direction = 0;
    }


    if (box->flags & ui_Flag_CLICKED) {
        *selection = value;
        selected = true;
    }
    assert(base_ui__radios.count < BASE_UI_MAX_RADIO_BUTTONS);
    Base_UI_Radio_Record record = { .box = box, .selection = selection, .value = value };
    base_ui__radios.records[base_ui__radios.count] = record;
    base_ui__radios.count += 1;

    f32 circle_and_gap = base_ui_theme->metrics.radio_button_size + (label_below ? base_ui_theme->metrics.radio_button_label_gap_below : base_ui_theme->metrics.radio_button_label_gap);
    ui_Style style = {
        .font_size = base_ui_theme->metrics.font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.radio_button_padding_horizontal, [ui_Side_TOP] = base_ui_theme->metrics.radio_button_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.radio_button_padding_horizontal, [ui_Side_BOTTOM] = base_ui_theme->metrics.radio_button_padding_vertical },
        .child_alignment = { [ui_Y] = ui_Align_CENTER },
        .fg_color = base_ui_theme->colors.text_color,
    };
    if (label_below) {
        style.padding[ui_Side_TOP] = circle_and_gap;
        style.child_alignment[ui_X] = ui_Align_CENTER;
    } else style.padding[ui_Side_LEFT] = circle_and_gap;
    box->style = style;
    box->user_data = (u64)Base_UI_Draw_RADIO_BUTTON | ((u64)selected << 8) | ((u64)label_below << 9);
    return box;
}

typedef struct {
    ui_Box *box;
    f32 grab_offset;
    f32 value_at_press;
    f32 previous_mouse_x;
    bool press_is_on_knob;
    bool previous_press_is_on_knob;
} Base_UI_Slider_Drag;



typedef struct {
    ui_Box *dismissed_box;
    f64 last_shown_seconds;
} Base_UI_Help_Tag;

static void base_ui_help_tag(ui_State *ui, ui_Box *box, const char *format, ...) {
    static Base_UI_Help_Tag base_ui__help_tag;
    Base_UI_Help_Tag *tag = &base_ui__help_tag;
    bool mouse_is_resting_on_box = ui->box_resting_under_mouse == box;
    if (!mouse_is_resting_on_box && tag->dismissed_box == box) tag->dismissed_box = 0;

    bool another_tag_was_just_shown = ui->seconds - tag->last_shown_seconds < 0.5;
    f32 delay = another_tag_was_just_shown ? 0 : 1.f;
    bool shows = mouse_is_resting_on_box && box->seconds_hovered >= delay && tag->dismissed_box != box && ui->held_box == 0;
    Platform *platform = ui->user_data;
    if (shows && platform->frame.key_pressed[App_Key_ESCAPE]) {
        tag->dismissed_box = box;
        shows = false;
    }

    if (shows) {
        tag->last_shown_seconds = ui->seconds;
        va_list arguments;
        va_start(arguments, format);
        char text[256] = {0};
        small_vsnprintf(text, sizeof text, format, arguments);
        va_end(arguments);

        ui_Box *previous_parent = ui_set_parent(ui, ui->root);
        int previous_disabled = ui_set_disabled(ui, 0);
        ui_Box *label = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_TEXT, &base_ui_theme->help_tag_style, "%s###base ui help tag", text);
        label->user_data = (u64)Base_UI_Material_Part_NEUTRAL << 48;
        label->float_offset_from_parent_top_left[ui_X] = ui->mouse_position[ui_X] - ui->root->rectangle.position[ui_X];
        label->float_offset_from_parent_top_left[ui_Y] = ui->mouse_position[ui_Y] - ui->root->rectangle.position[ui_Y] + base_ui_theme->metrics.help_tag_offset_below_mouse;
        ui_set_disabled(ui, previous_disabled);
        ui_set_parent(ui, previous_parent);
    }
}

static ui_Box *base_ui_slider(ui_State *ui, f32 *value, f32 min, f32 max, u32 tick_count, const char *format, ...) {
    static Base_UI_Slider_Drag base_ui__slider_drag;
    assert(max > min);
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    Base_UI_Slider_Drag *drag = &base_ui__slider_drag;

    f32 knob_size = base_ui_theme->metrics.slider_knob_size;
    f32 travel = MAX(box->rectangle.size[ui_X] - knob_size, 1.f);
    f32 travel_left = box->rectangle.position[ui_X] + 0.5f * knob_size;
    f32 range = max - min;
    f32 old_value = *value;
    f32 fraction = CLAMP((*value - min) / range, 0, 1.f);
    f32 mouse_x = ui->mouse_position[ui_X];

    if (box->flags & ui_Flag_PRESSED_LEFT) {
        f32 knob_centre = travel_left + fraction * travel;
        bool press_is_on_knob = fabsf(mouse_x - knob_centre) <= 0.5f * knob_size;
        drag->previous_press_is_on_knob = drag->press_is_on_knob;
        drag->press_is_on_knob = press_is_on_knob;
        drag->box = box;
        drag->grab_offset = press_is_on_knob ? mouse_x - knob_centre : 0;
        drag->value_at_press = *value;
        drag->previous_mouse_x = mouse_x;
    }
    bool is_dragging = (box->flags & ui_Flag_HELD_LEFT) && drag->box == box;
    if (is_dragging) {
        bool is_fine = frame->key_down[App_Key_ALT];
        if (is_fine) {
            fraction = CLAMP(fraction + base_ui__drag_scale_while_alt_held * (mouse_x - drag->previous_mouse_x) / travel, 0, 1.f);
            drag->grab_offset = mouse_x - (travel_left + fraction * travel);
        } else fraction = CLAMP((mouse_x - drag->grab_offset - travel_left) / travel, 0, 1.f);
        *value = min + fraction * range;
        drag->previous_mouse_x = mouse_x;

        const char *value_format = range >= 100.f ? "%.0f" : range >= 10.f ? "%.1f" : "%.2f";
        char readout[32] = {0};
        small_snprintf(readout, sizeof readout, value_format, (f64)*value);
        ui_Box *previous_parent = ui_set_parent(ui, box);
        ui_Box *tag = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_TEXT, &base_ui_theme->help_tag_style, "%s###base ui slider readout", readout);
        tag->user_data = (u64)Base_UI_Material_Part_NEUTRAL << 48;
        ui_Style tag_style = base_ui_theme->help_tag_style;
        ui_Text_Measurement readout_measurement = ui->measure_text(ui, readout, tag_style, 0);
        f32 tag_width = readout_measurement.size[ui_X] +tag_style.padding[ui_Side_LEFT] + tag_style.padding[ui_Side_RIGHT];
        tag->float_offset_from_parent_top_left[ui_X] = fraction * travel + 0.5f * (knob_size - tag_width);
        tag->float_offset_from_parent_top_left[ui_Y] = -base_ui_theme->metrics.slider_readout_offset_above;
        ui_set_parent(ui, previous_parent);
    }
    bool drag_is_cancelled = (box->flags & ui_Flag_RELEASED_LEFT) && drag->box == box && ui->released_box_was_cancelled;
    if (drag_is_cancelled) *value = drag->value_at_press;
    bool knob_is_double_clicked = (box->flags & ui_Flag_DOUBLE_CLICKED) && drag->press_is_on_knob && drag->previous_press_is_on_knob;
    if (knob_is_double_clicked) *value = min + 0.5f * range;
    if ((box->flags & ui_Flag_RELEASED_LEFT) && drag->box == box) drag->box = 0;

    bool focused = !!(box->flags & ui_Flag_FOCUSED);
    if (focused) {
        f32 step = range / 20.f;
        if (frame->key_pressed[App_Key_LEFT] || frame->key_pressed[App_Key_DOWN]) *value = MAX(*value - step, min);
        if (frame->key_pressed[App_Key_RIGHT] || frame->key_pressed[App_Key_UP]) *value = MIN(*value + step, max);
    }

    box->flags &= ~(ui_Flags)ui_Flag_CLICKED;
    if (fabsf(*value - old_value) > 0) box->flags |= ui_Flag_CLICKED;

    fraction = CLAMP((*value - min) / range, 0, 1.f);
    u16 knob_position = (u16)(fraction * 65535.f + 0.5f);
    f32 tick_area = tick_count >= 2 ? base_ui_theme->metrics.slider_tick_area_height : 0;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.slider_width };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = (base_ui_theme->metrics.slider_knob_size + tick_area) };
    box->user_data = (u64)Base_UI_Draw_SLIDER | ((u64)knob_position << 8) | ((u64)(tick_count & 0xff) << 24);
    return box;
}

typedef struct {
    ui_Box *box;
    i32 direction;
    f32 seconds_until_repeat;
} Base_UI_Hold;

typedef struct {
    i32 steps;
    bool is_pressed_down;
} Base_UI_Hold_Steps;

static Base_UI_Hold_Steps base_ui__hold_steps(ui_State *ui, ui_Box *box, i32 direction_under_mouse) {
    static Base_UI_Hold base_ui__hold;
    Platform *platform = ui->user_data;
    Base_UI_Hold *hold = &base_ui__hold;
    i32 steps = 0;
    if (box->flags & ui_Flag_PRESSED_LEFT) {
        hold->box = box;
        hold->direction = direction_under_mouse;
        hold->seconds_until_repeat = 0.5f;
        steps += direction_under_mouse;
    }
    bool is_holding = (box->flags & ui_Flag_HELD_LEFT) && hold->box == box;
    bool mouse_is_on_held_part = is_holding && (box->flags & ui_Flag_HOVERED) && direction_under_mouse == hold->direction;
    if (mouse_is_on_held_part && !(box->flags & ui_Flag_PRESSED_LEFT)) {
        hold->seconds_until_repeat -= platform->frame.seconds_since_last_frame;
        if (hold->seconds_until_repeat <= 0) {
            steps += hold->direction;
            hold->seconds_until_repeat += 0.1f;
        }
    }
    if ((box->flags & ui_Flag_RELEASED_LEFT) && hold->box == box) hold->box = 0;
    Base_UI_Hold_Steps result = { .steps = steps, .is_pressed_down = mouse_is_on_held_part };
    return result;
}

static ui_Box *base_ui_spinner(ui_State *ui, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, 0, format, arguments);
    va_end(arguments);
    f32 size = base_ui_theme->metrics.spinner_size;
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = size };
    box->style.fg_color = base_ui_theme->colors.secondary_text_color;
    u64 leading_spoke = (u64)(base_ui__spinner_phase * (f32)BASE_UI_SPINNER_SPOKE_COUNT) % BASE_UI_SPINNER_SPOKE_COUNT;
    box->user_data = (u64)Base_UI_Draw_SPINNER | (leading_spoke << 8);
    return box;
}

static ui_Box *base_ui_split_divider(ui_State *ui, f32 *size, f32 min, f32 max, int axis, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *line = ui_pushv(ui, ui_Flag_DRAW_BACKGROUND, format, arguments);
    va_end(arguments);
    int cross_axis = !axis;
    line->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
    line->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    line->style.bg_color = base_ui_theme->colors.split_divider_color;

    f32 handle_size = base_ui_theme->metrics.split_divider_handle_size;
    ui_Box *previous_parent = ui_set_parent(ui, line);
    ui_Box *handle = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##base ui split divider handle %u", line->key_hash);
    handle->float_offset_from_parent_top_left[axis] = -0.5f * (handle_size - 1.f);
    handle->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = handle_size };
    handle->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(line->rectangle.size[cross_axis], 1.f) };
    ui_set_parent(ui, previous_parent);

    static f32 size_at_press;
    static f32 unclamped_size;
    static f32 previous_mouse;
    f32 mouse = ui->mouse_position[axis];
    if (handle->flags & ui_Flag_PRESSED_LEFT) {
        size_at_press = *size;
        unclamped_size = *size;
        previous_mouse = mouse;
    }
    if (handle->flags & ui_Flag_HELD_LEFT) {
        Platform *frame_platform = ui->user_data;
        f32 speed = frame_platform->frame.key_down[App_Key_ALT] ? base_ui__drag_scale_while_alt_held : 1.f;
        unclamped_size += speed * (mouse - previous_mouse);
        *size = CLAMP(unclamped_size, min, max);
        previous_mouse = mouse;
    }
    bool drag_is_cancelled = (handle->flags & ui_Flag_RELEASED_LEFT) && ui->released_box_was_cancelled;
    if (drag_is_cancelled) *size = size_at_press;
    Platform *platform = ui->user_data;
    if (handle->flags & (ui_Flag_HOVERED | ui_Flag_HELD_LEFT)) platform->cursor_shape = (Cursor_Shape)(Cursor_Shape_RESIZE_X + axis);
    return line;
}

static ui_Box *base_ui_switch(ui_State *ui, bool *on, const char *format, ...) {
    static f32 knob_fraction_at_press;
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE, format, arguments);
    va_end(arguments);

    f32 ring = base_ui_theme->metrics.focus_ring_width;
    f32 width = base_ui_theme->metrics.switch_width;
    f32 height = base_ui_theme->metrics.switch_height;
    f32 inset = base_ui_theme->metrics.switch_knob_inset;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = width + 2.f * ring };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = height + 2.f * ring };

    f32 knob_size = height - 2.f * inset;
    f32 travel = width - 2.f * inset - knob_size;
    u64 knob_animation_id = box->key_hash;
    f32 resting_fraction = *on ? 1.f : 0;
    f32 shown_fraction = animate_get(&base_ui__animations, knob_animation_id, resting_fraction);
    if (box->flags & ui_Flag_PRESSED_LEFT) knob_fraction_at_press = shown_fraction;

    f32 drag_threshold = 3.f;
    f32 drag = ui->mouse_position[ui_X] - ui->mouse_position_at_press[ui_X];
    bool is_held = !!(box->flags & ui_Flag_HELD_LEFT);
    bool is_released = !!(box->flags & ui_Flag_RELEASED_LEFT);
    bool has_moved = (is_held || is_released) && fabsf(drag) > drag_threshold;
    f32 dragged_fraction = CLAMP(knob_fraction_at_press + drag / MAX(travel, 1.f), 0, 1.f);

    bool ends_drag = is_released && has_moved;
    bool toggles = (box->flags & ui_Flag_CLICKED) && !has_moved;
    if (ends_drag) {
        *on = dragged_fraction > 0.5f;
        animate_start(&base_ui__animations, knob_animation_id, dragged_fraction, *on ? 1.f : 0, base_ui_theme->switch_knob_curve);
    }
    if (toggles) {
        *on = !*on;
        animate_start(&base_ui__animations, knob_animation_id, shown_fraction, *on ? 1.f : 0, base_ui_theme->switch_knob_curve);
    }

    f32 knob_fraction = animate_get(&base_ui__animations, knob_animation_id, *on ? 1.f : 0);
    if (is_held && has_moved) knob_fraction = dragged_fraction;
    u64 fraction_bits = (u64)(CLAMP(knob_fraction, 0, 1.f) * 65535.f + 0.5f);
    box->user_data = (u64)Base_UI_Draw_SWITCH | ((u64)*on << 8) | (fraction_bits << 16);
    return box;
}

typedef struct {
    f32 area_start;
    f32 travel;
    f32 start;
    f32 length;
} Base_UI_Scroll_Thumb;

static Base_UI_Scroll_Thumb base_ui__scroll_thumb(f32 track_start, f32 track_length, f32 view, f32 content, f32 offset) {
    f32 thumb_inset_along = base_ui_theme->metrics.scroll_thumb_inset_along;
    f32 smallest_thumb_length = base_ui_theme->metrics.scroll_thumb_minimum_length;
    f32 area_length = MAX(track_length - 2.f * thumb_inset_along, 0);
    f32 max_offset = MAX(content - view, 0);
    f32 length = content > 0 ? MAX(area_length * view / content, smallest_thumb_length) : area_length;
    length = MIN(length, area_length);
    Base_UI_Scroll_Thumb thumb = {
        .area_start = track_start + thumb_inset_along,
        .travel = MAX(area_length - length, 0),
        .length = length,
    };
    thumb.start = thumb.area_start + (max_offset > 0 ? thumb.travel * CLAMP(offset, 0, max_offset) / max_offset : 0);
    return thumb;
}

static ui_Box *base_ui_scroll_bar(ui_State *ui, f32 *offset_pointer, f32 view_size, f32 content_size, Base_UI_Scroll_Source source, int axis, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *bar = ui_pushv(ui, (ui_Flags)axis | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);

    int cross_axis = !axis;
    f32 thickness = base_ui_theme->metrics.scroll_bar_thickness;
    f32 line = 16.f;
    bar->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = thickness };
    bar->size[axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    f32 view = view_size;
    f32 content = content_size;
    f32 max_offset = MAX(content - view, 0);
    bool can_scroll = max_offset > 0 && !(bar->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    f32 starting_offset = CLAMP(*offset_pointer, 0, max_offset);
    f32 offset = starting_offset;

    bar->style.child_gap = -1.f;
    ui_Box *previous_parent = ui_set_parent(ui, bar);
    ui_Box *track = ui_push(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##base ui scroll bar track %u", bar->key_hash);
    track->size[axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    track->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    u64 lit_from_left_bit = axis == ui_Y ? (u64)1 << 56 : 0;
    track->style.bg_color = base_ui_theme->colors.scroll_bar_track_top_color;
    track->style.border_color = base_ui_theme->colors.scroll_bar_track_border_color;
    track->style.border_width = 0;
    track->style.border_radius = 0;
    track->user_data = ((u64)Base_UI_Material_Part_SCROLL_TROUGH << 48) | lit_from_left_bit;

    f32 track_start = track->rectangle.position[axis];
    Base_UI_Scroll_Thumb geometry = base_ui__scroll_thumb(track_start, track->rectangle.size[axis], view, content, offset);
    f32 thumb_inset_across = base_ui_theme->metrics.scroll_thumb_inset_across;
    f32 thumb_area_start = geometry.area_start;
    f32 thumb_length = geometry.length;
    f32 thumb_travel = geometry.travel;
    f32 thumb_start = geometry.start;
    f32 mouse = ui->mouse_position[axis];

    if (can_scroll) {
        i32 direction_to_mouse = mouse < thumb_start ? -1 : 1;
        Base_UI_Hold_Steps pages = base_ui__hold_steps(ui, track, direction_to_mouse);
        offset += (f32)pages.steps * MAX(view - line, line);

        ui_set_parent(ui, track);
        ui_Box *thumb = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT, "##base ui scroll bar thumb %u", bar->key_hash);
        thumb->float_offset_from_parent_top_left[axis] = thumb_start - track_start;
        f32 thumb_thickness = thickness - 2.f * thumb_inset_across;
        thumb->float_offset_from_parent_top_left[cross_axis] = thumb_inset_across;
        thumb->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = thumb_length };
        thumb->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = thumb_thickness };
        thumb->style.bg_color = base_ui_theme->colors.scroll_bar_thumb_color;
        thumb->style.border_color = base_ui_theme->colors.scroll_bar_thumb_border_color;
        thumb->style.border_width = 1.f;
        thumb->style.border_radius = 0.5f * thumb_thickness;
        thumb->user_data = (u64)Base_UI_Material_Part_SCROLL_THUMB << 48;
        if (source.view != 0) {
            assert(base_ui__thumb_to_place_count < BASE_UI_MAX_THUMBS_TO_PLACE);
            base_ui__thumbs_to_place[base_ui__thumb_to_place_count] = (Base_UI_Thumb_To_Place){ .thumb = thumb, .track = track, .axis = axis, .source = source };
            base_ui__thumb_to_place_count += 1;
        }

        static f32 offset_at_press;
        if (thumb->flags & ui_Flag_PRESSED_LEFT) offset_at_press = offset;
        f32 dragged_thumb_start = base_ui_drag_position(ui, thumb, axis, thumb_start);
        if ((thumb->flags & ui_Flag_HELD_LEFT) && thumb_travel > 0) offset = (dragged_thumb_start - thumb_area_start) / thumb_travel * max_offset;
        if ((thumb->flags & ui_Flag_RELEASED_LEFT) && ui->released_box_was_cancelled) offset = offset_at_press;
        ui_set_parent(ui, bar);
    }

    f32 arrow_turns[2][ui_Axis_COUNT] = { { -0.25f, 0 }, { 0.25f, 0.5f } };
    f32 arrow_icon_length = base_ui_theme->metrics.scroll_arrow_icon_length;
    f32 arrow_icon_breadth = base_ui_theme->metrics.scroll_arrow_icon_breadth;
    for (int end = 0; end < 2; end += 1) {
        ui_Box *arrow = ui_push(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##base ui scroll bar arrow %u %d", bar->key_hash, end);
        arrow->size[axis] = arrow->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = thickness };
        arrow->user_data = base_ui_icon_user_data(base_ui_icons.triangle, arrow_turns[end][axis], false) | ((u64)Base_UI_Material_Part_SCROLL_ARROW << 48) | lit_from_left_bit;
        arrow->style.padding[axis] = arrow->style.padding[axis + ui_Axis_COUNT] = 0.5f * (thickness - arrow_icon_length);
        arrow->style.padding[cross_axis] = arrow->style.padding[cross_axis + ui_Axis_COUNT] = 0.5f * (thickness - arrow_icon_breadth);
        arrow->style.border_color = base_ui_theme->colors.scroll_bar_arrow_border_color;
        arrow->style.border_width = 1.f;
        arrow->style.fg_color = can_scroll ? base_ui_theme->colors.scroll_bar_arrow_icon_color : base_ui_theme->colors.disabled_text_color;
        i32 direction = end == 0 ? -1 : 1;
        Base_UI_Hold_Steps steps = can_scroll ? base_ui__hold_steps(ui, arrow, direction) : (Base_UI_Hold_Steps){0};
        arrow->style.bg_color = steps.is_pressed_down ? base_ui_theme->colors.scroll_bar_arrow_pressed_color : base_ui_theme->colors.scroll_bar_arrow_color;
        offset += (f32)steps.steps * line;
    }
    ui_set_parent(ui, previous_parent);

    offset = CLAMP(offset, 0, max_offset);
    if (fabsf(offset - starting_offset) > 0) bar->flags |= ui_Flag_CLICKED;
    *offset_pointer = offset;
    return bar;
}

static i32 base_ui_stepper(ui_State *ui, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;

    f32 middle = box->rectangle.position[ui_Y] + 0.5f * box->rectangle.size[ui_Y];
    i32 arrow_under_mouse = ui->mouse_position[ui_Y] < middle ? 1 : -1;
    Base_UI_Hold_Steps hold_steps = base_ui__hold_steps(ui, box, arrow_under_mouse);
    i32 steps = hold_steps.steps;
    bool mouse_is_on_held_arrow = hold_steps.is_pressed_down;

    bool focused = !!(box->flags & ui_Flag_FOCUSED);
    if (focused && frame->key_pressed[App_Key_UP]) steps += 1;
    if (focused && frame->key_pressed[App_Key_DOWN]) steps -= 1;

    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    box->style = base_ui_theme->push_button_style;
    base_ui__push_button_colors_set(box, Base_UI_Push_Button_Look_PLAIN, false);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.stepper_width };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.stepper_height };
    bool up_is_pressed = mouse_is_on_held_arrow && arrow_under_mouse > 0;
    bool down_is_pressed = mouse_is_on_held_arrow && arrow_under_mouse < 0;
    box->user_data = (u64)Base_UI_Draw_STEPPER | ((u64)up_is_pressed << 8) | ((u64)down_is_pressed << 9) | ((u64)Base_UI_Material_Part_NEUTRAL << 48);
    return disabled ? 0 : steps;
}


typedef struct {
    u32 start;
    u32 end;
    u32 content_end;
    u32 next_start;
    f32 indent;
    f32 alignment_shift;
} Base_UI_Text_Line;

typedef struct {
    Base_UI_Text_Line *lines;
    u32 line_count;
    f32 line_height;
} Base_UI_Text_Layout;

static f32 base_ui__text_width(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, u32 start, u32 end) {
    f32 width = 0;
    if (end > start) {
        char saved = field->buffer[end];
        field->buffer[end] = 0;
        style.text_flags |= Text_Flag_MEASURE_TRAILING_SPACES;
        ui_Text_Measurement measurement = ui->measure_text(ui, field->buffer + start, style, 0);
        width = measurement.size[ui_X];
        field->buffer[end] = saved;
    }
    return width;
}

static f32 base_ui__text_x(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, u32 line_start, u32 offset, f32 indent) {
    const Base_UI_Paragraph_Style *paragraph = &field->paragraph;
    f32 x = indent;
    u32 segment_start = line_start;
    while (segment_start < offset) {
        u32 segment_end = segment_start;
        while (segment_end < offset && field->buffer[segment_end] != '\t') segment_end += 1;
        x += base_ui__text_width(ui, field, style, segment_start, segment_end);
        bool is_at_tab = segment_end < offset;
        if (is_at_tab) {
            f32 next_stop = 0;
            bool has_stop = false;
            for (u32 i = 0; i < paragraph->tab_stop_count; i += 1) {
                f32 stop = paragraph->tab_stops[i];
                bool is_nearer = stop > x + 0.5f && (!has_stop || stop < next_stop);
                if (is_nearer) {
                    next_stop = stop;
                    has_stop = true;
                }
            }
            enum { MACOS_DEFAULT_TAB_INTERVAL = 28 };
            f32 interval = paragraph->default_tab_interval > 0 ? paragraph->default_tab_interval : (f32)MACOS_DEFAULT_TAB_INTERVAL;
            x = has_stop ? next_stop : (floorf((x + 0.5f) / interval) + 1.f) * interval;
            segment_end += 1;
        }
        segment_start = segment_end;
    }
    return x;
}

// TODO(felix): Cache the layout per line and rebuild it from the edit position. Now the whole text is laid out each frame, so large documents cost time in proportion to their length.
static Base_UI_Text_Layout base_ui__text_layout(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, f32 wrap_width) {
    Platform *platform = ui->user_data;
    const Base_UI_Paragraph_Style *paragraph = &field->paragraph;
    bool is_multi_line = !!(field->flags & Base_UI_Text_Field_Flag_MULTI_LINE);
    ui_Text_Measurement line_measurement = ui->measure_text(ui, "Mg", style, 0);
    Base_UI_Text_Layout layout = { .line_height = line_measurement.size[ui_Y] };
    layout.lines = arena_make(platform->frame_arena, (size_t)field->count + 1, Base_UI_Text_Line);
    text_input_Span span = { .data = field->buffer, .count = field->count };
    text_input_Text text = { .spans = &span, .span_count = 1, .total_count = field->count };
    f32 right_edge = paragraph->tail_indent > 0 ? paragraph->tail_indent : wrap_width + paragraph->tail_indent;
    bool wraps = is_multi_line && wrap_width > 0;
    static const f32 alignment_fractions[ui_Align_COUNT] = { [ui_Align_START] = 0, [ui_Align_CENTER] = 0.5f, [ui_Align_END] = 1.f };

    u32 position = 0;
    bool starts_paragraph = true;
    bool needs_line = true;
    while (needs_line) {
        u32 line_start = position;
        f32 indent = starts_paragraph ? paragraph->first_line_head_indent : paragraph->head_indent;
        u32 hard_end = line_start;
        while (hard_end < field->count && field->buffer[hard_end] != '\n') hard_end += 1;
        u32 line_end = hard_end;
        u32 next_start = hard_end < field->count ? hard_end + 1 : hard_end;

        bool may_wrap = wraps && line_start < hard_end && right_edge > indent;
        if (may_wrap) {
            u32 fitting_end = line_start;
            u32 scan = line_start;
            bool scanned = false;
            while (!scanned) {
                u32 word_end = scan;
                while (word_end < hard_end && field->buffer[word_end] != ' ' && field->buffer[word_end] != '\t') word_end += 1;
                u32 after_spaces = word_end;
                while (after_spaces < hard_end && (field->buffer[after_spaces] == ' ' || field->buffer[after_spaces] == '\t')) after_spaces += 1;
                bool fits = base_ui__text_x(ui, field, style, line_start, word_end, indent) <= right_edge;
                if (fits) {
                    fitting_end = after_spaces;
                    scan = after_spaces;
                }
                scanned = !fits || after_spaces >= hard_end;
            }
            bool paragraph_fits = fitting_end >= hard_end;
            if (!paragraph_fits && fitting_end > line_start) {
                line_end = fitting_end;
                next_start = fitting_end;
            }
            if (!paragraph_fits && fitting_end == line_start) {
                u32 cut = (u32)text_input_offset_from_movement(text, line_start, text_input_Movement_RIGHT);
                bool grows = true;
                while (grows) {
                    u32 next_cut = (u32)text_input_offset_from_movement(text, cut, text_input_Movement_RIGHT);
                    grows = next_cut > cut && next_cut <= hard_end && base_ui__text_x(ui, field, style, line_start, next_cut, indent) <= right_edge;
                    if (grows) cut = next_cut;
                }
                line_end = cut;
                next_start = cut;
            }
        }

        u32 content_end = line_end;
        while (content_end > line_start && (field->buffer[content_end - 1] == ' ' || field->buffer[content_end - 1] == '\t')) content_end -= 1;
        f32 alignment_shift = 0;
        if (wraps) {
            f32 content_right = base_ui__text_x(ui, field, style, line_start, content_end, indent);
            alignment_shift = MAX(right_edge - content_right, 0) * alignment_fractions[paragraph->alignment];
        }
        layout.lines[layout.line_count] = (Base_UI_Text_Line){ .start = line_start, .end = line_end, .content_end = content_end, .next_start = next_start, .indent = indent, .alignment_shift = alignment_shift };
        layout.line_count += 1;
        starts_paragraph = line_end == hard_end;
        position = next_start;
        bool ends_with_newline = hard_end < field->count && next_start == field->count;
        needs_line = next_start < field->count || ends_with_newline;
        needs_line = needs_line && layout.line_count <= field->count;
    }
    return layout;
}

static u32 base_ui__text_line_of(const Base_UI_Text_Layout *layout, u64 offset) {
    u32 line = 0;
    for (u32 i = 1; i < layout->line_count; i += 1) {
        if (layout->lines[i].start <= offset) line = i;
    }
    return line;
}

// TODO(felix): Bidirectional text: visual caret position, selection rectangles and arrow-key direction in mixed right-to-left and left-to-right lines.
static f32 base_ui__text_offset_x(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, const Base_UI_Text_Layout *layout, u64 offset) {
    const Base_UI_Text_Line *line = &layout->lines[base_ui__text_line_of(layout, offset)];
    f32 x = line->alignment_shift + base_ui__text_x(ui, field, style, line->start, (u32)offset, line->indent);
    return x;
}

static u32 base_ui__text_offset_at(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, const Base_UI_Text_Layout *layout, u32 line_index, f32 x) {
    const Base_UI_Text_Line *line = &layout->lines[line_index];
    bool is_soft_wrapped = line_index + 1 < layout->line_count && line->end == line->next_start;
    u32 last_offset = line->end;
    text_input_Span span = { .data = field->buffer, .count = field->count };
    text_input_Text text = { .spans = &span, .span_count = 1, .total_count = field->count };
    if (is_soft_wrapped && last_offset > line->start) last_offset = (u32)text_input_offset_from_movement(text, last_offset, text_input_Movement_LEFT);
    u32 nearest_offset = line->start;
    f32 nearest_distance = fabsf(x - (line->alignment_shift + line->indent));
    for (u32 offset = line->start; offset < last_offset;) {
        offset = (u32)text_input_offset_from_movement(text, offset, text_input_Movement_RIGHT);
        f32 distance = fabsf(x - (line->alignment_shift + base_ui__text_x(ui, field, style, line->start, offset, line->indent)));
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest_offset = offset;
        }
    }
    return nearest_offset;
}

static void base_text_history_record(Arena *arena, Base_UI_Text_History *history, text_input_Result result, const char *removed, text_input_State before, Base_UI_Text_Edit_Kind kind, f64 seconds) {
    static const f64 base_text_history_pause_seconds = 1.5;
    u32 removed_count = (u32)(result.edit_end - result.edit_start);
    u32 inserted_count = (u32)result.insert_count;
    history->edit_count = history->applied_count;
    Base_UI_Text_Edit *top = history->edit_count > 0 ? &history->edits[history->edit_count - 1] : 0;
    history->byte_count = top != 0 ? top->bytes_offset + top->removed_count + top->inserted_count : 0;
    history->bytes = arena_array_reserve(arena, history->bytes, history->byte_count, &history->byte_capacity, history->byte_count + removed_count + inserted_count);

    bool follows_without_pause = seconds - history->seconds_of_last_edit <= base_text_history_pause_seconds;
    bool extends_top = top != 0 && history->extends_last_edit && follows_without_pause && top->kind == kind && kind != Base_UI_Text_Edit_Kind_OTHER;
    bool continues_typing = extends_top && kind == Base_UI_Text_Edit_Kind_TYPING && removed_count == 0 && result.edit_start == top->start + top->inserted_count;
    bool continues_backward_delete = extends_top && kind == Base_UI_Text_Edit_Kind_DELETE_BACKWARD && inserted_count == 0 && result.edit_end == top->start;
    bool continues_forward_delete = extends_top && kind == Base_UI_Text_Edit_Kind_DELETE_FORWARD && inserted_count == 0 && result.edit_start == top->start;
    char *end = history->bytes + history->byte_count;
    if (continues_typing) {
        if (inserted_count > 0) memcpy(end, result.insert, inserted_count);
        top->inserted_count += inserted_count;
        top->after = result.state;
    } else if (continues_forward_delete) {
        if (removed_count > 0) memcpy(end, removed, removed_count);
        top->removed_count += removed_count;
        top->after = result.state;
    } else if (continues_backward_delete) {
        char *top_removed = history->bytes + top->bytes_offset;
        for (u32 i = top->removed_count; i > 0; i -= 1) top_removed[i - 1 + removed_count] = top_removed[i - 1];
        if (removed_count > 0) memcpy(top_removed, removed, removed_count);
        top->start = (u32)result.edit_start;
        top->removed_count += removed_count;
        top->after = result.state;
    } else {
        history->edits = arena_array_reserve(arena, history->edits, history->edit_count, &history->edit_capacity, history->edit_count + 1);
        history->edits[history->edit_count] = (Base_UI_Text_Edit){
            .start = (u32)result.edit_start,
            .removed_count = removed_count,
            .inserted_count = inserted_count,
            .bytes_offset = history->byte_count,
            .before = before,
            .after = result.state,
            .kind = kind,
        };
        if (removed_count > 0) memcpy(end, removed, removed_count);
        if (inserted_count > 0) memcpy(end + removed_count, result.insert, inserted_count);
        history->edit_count += 1;
    }
    history->byte_count += removed_count + inserted_count;
    history->applied_count = history->edit_count;
    history->seconds_of_last_edit = seconds;
    history->extends_last_edit = kind != Base_UI_Text_Edit_Kind_OTHER;
}

static text_input_Result base_text_history_redo(Base_UI_Text_History *history, text_input_State current) {
    text_input_Result result = { .state = current };
    if (history->applied_count < history->edit_count) {
        const Base_UI_Text_Edit *edit = &history->edits[history->applied_count];
        result = (text_input_Result){
            .has_edit = true,
            .edit_start = edit->start,
            .edit_end = edit->start + edit->removed_count,
            .insert = history->bytes + edit->bytes_offset + edit->removed_count,
            .insert_count = edit->inserted_count,
            .state = edit->after,
        };
        history->applied_count += 1;
    }
    history->extends_last_edit = false;
    return result;
}

static text_input_Result base_text_history_undo(Base_UI_Text_History *history, text_input_State current) {
    text_input_Result result = { .state = current };
    if (history->applied_count > 0) {
        history->applied_count -= 1;
        const Base_UI_Text_Edit *edit = &history->edits[history->applied_count];
        result = (text_input_Result){
            .has_edit = true,
            .edit_start = edit->start,
            .edit_end = edit->start + edit->inserted_count,
            .insert = history->bytes + edit->bytes_offset,
            .insert_count = edit->removed_count,
            .state = edit->before,
        };
    }
    history->extends_last_edit = false;
    return result;
}

static ui_Box *base_ui__text_field_floating_text(ui_State *ui, const char *text, u32 count, ui_Style style, f32 x, f32 y) {
    Platform *platform = ui->user_data;
    char *copy = arena_make(platform->frame_arena, (size_t)count + 1, char);
    memcpy(copy, text, count);
    copy[count] = 0;
    ui_Box *box = ui_push(ui, ui_Flag_FLOATING | ui_Flag_CLIP_TO_PARENT, 0);
    box->display_string = copy;
    if (count > 0) box->flags |= ui_Flag_DRAW_TEXT;
    box->style = style;
    box->float_offset_from_parent_top_left[ui_X] = x;
    box->float_offset_from_parent_top_left[ui_Y] = y;
    return box;
}

static ui_Box *base_ui__text_field_rectangle(ui_State *ui, u32 color, f32 x, f32 y, f32 width, f32 height) {
    ui_Box *box = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
    box->float_offset_from_parent_top_left[ui_X] = x;
    box->float_offset_from_parent_top_left[ui_Y] = y;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = width };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = height };
    box->style.bg_color = color;
    return box;
}

// TODO(felix): Edit menu items that act on the focused field, drag and drop of selected text, and accessibility (UI Automation TextPattern, NSAccessibility).
static Base_UI_Text_Field_Result base_ui_text_field(ui_State *ui, Base_UI_Text_Field *field, const char *format, ...) {
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    const Base_UI_Theme_Colors *colors = &base_ui_theme->colors;
    assert(field->capacity > 0 && field->count < field->capacity);
    field->buffer[field->count] = 0;
    Base_UI_Text_History *history = &field->history;
    bool text_changed_outside_field = history->edit_count > 0 && history->text_count_after_last_edit != field->count;
    if (text_changed_outside_field) {
        history->edit_count = 0;
        history->applied_count = 0;
        history->byte_count = 0;
        history->extends_last_edit = false;
    }
    bool is_multi_line = !!(field->flags & Base_UI_Text_Field_Flag_MULTI_LINE);
    bool is_search = !!(field->flags & Base_UI_Text_Field_Flag_SEARCH);
    bool is_borderless = !!(field->flags & Base_UI_Text_Field_Flag_BORDERLESS);

    ui_Style text_style = field->text_style;
    if (text_style.font_size <= 0) text_style.font_size = base_ui_theme->metrics.font_size;
    if (text_style.fg_color == 0) text_style.fg_color = colors->text_color;
    ui_Text_Measurement line_measurement = ui->measure_text(ui, "Mg", text_style, 0);
    f32 line_height = line_measurement.size[ui_Y];
    f32 border_width = is_borderless ? 0 : 1.f;
    f32 padding_vertical = is_borderless ? 0 : base_ui_theme->metrics.text_field_padding_vertical;
    f32 single_line_height = line_height + 2.f * (padding_vertical + border_width);
    f32 search_icon_size = roundf(0.7f * single_line_height);
    f32 padding_left = is_borderless ? 0 : base_ui_theme->metrics.text_field_padding_horizontal;
    f32 padding_right = padding_left;
    if (is_search) {
        padding_left = 0.3f * single_line_height + search_icon_size + 3.f;
        padding_right = 0.3f * single_line_height + search_icon_size;
    }

    va_list arguments;
    va_start(arguments, format);
    ui_Flags box_flags = ui_X | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT;
    if (!is_borderless) box_flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
    ui_Box *box = ui_pushv(ui, box_flags, format, arguments);
    va_end(arguments);
    box->size[ui_Y] = is_multi_line ? (ui_Size){ .kind = ui_Size_Kind_GROW } : (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = single_line_height };
    u32 field_color = is_search ? colors->search_field_color : colors->combo_box_field_color;
    box->style.bg_color = field_color;
    box->style.border_color = colors->control_border_color;
    box->style.border_width = border_width;
    box->style.fg_color = colors->text_color;
    if (is_search) box->style.border_radius = 0.5f * single_line_height;
    if (is_borderless) box->flags &= ~(ui_Flags)ui_Flag_FOCUSED;
    Base_UI_Text_Field_Result result = { .box = box };

    ui_Box *previous_parent = ui_set_parent(ui, box);
    bool shows_cancel = is_search && field->count > 0;
    bool cancel_is_clicked = false;
    if (shows_cancel) {
        f32 cancel_size = roundf(0.6f * single_line_height);
        ui_Box *cancel = ui_push(ui, ui_Flag_FLOATING | ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND, "##text field cancel %x", box->key_hash);
        cancel->float_offset_from_parent_top_left[ui_X] = box->rectangle.size[ui_X] - 0.5f * (single_line_height + cancel_size);
        cancel->float_offset_from_parent_top_left[ui_Y] = 0.5f * (single_line_height - cancel_size);
        cancel->size[ui_X] = cancel->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = cancel_size };
        cancel->style.bg_color = colors->disabled_text_color;
        cancel->style.border_radius = 0.5f * cancel_size;
        cancel->style.fg_color = field_color;
        cancel->user_data = base_ui_icon_user_data(base_ui_icons.cross, 0, false);
        cancel_is_clicked = !!(cancel->flags & ui_Flag_CLICKED);
    }

    bool is_disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool mouse_is_over_or_dragging = ui->hovered_box == box || ui->held_box == box;
    if (mouse_is_over_or_dragging && !is_disabled) platform->cursor_shape = Cursor_Shape_TEXT;

    bool was_focused = base_ui__text_focus_box == box;
    bool any_mouse_button_went_down = false;
    for (int button = 0; button < ui_Mouse_Button_COUNT; button += 1) any_mouse_button_went_down = any_mouse_button_went_down || ui->mouse_clicked[button];
    bool pressed_here = ui->pressed_box == box;
    bool pressed_child = ui->pressed_box != 0 && ui->pressed_box->parent == box;
    bool right_pressed_here = ui->right_pressed_box == box || (ui->right_pressed_box != 0 && ui->right_pressed_box->parent == box);
    bool tab_moved_focus_here = !was_focused && ui->focused_box == box;
    bool focus_moved_away = was_focused && ui->focused_box != 0 && ui->focused_box != box;
    bool clicked_elsewhere = was_focused && any_mouse_button_went_down && !pressed_here && !pressed_child && !right_pressed_here && !field->context_menu_is_open;
    bool stays_focused = was_focused && !focus_moved_away && !clicked_elsewhere;
    bool is_focused = (stays_focused || pressed_here || pressed_child || right_pressed_here || tab_moved_focus_here) && !is_disabled;
    if (is_focused) {
        base_ui__text_focus_box = box;
        base_ui__text_focus_is_multi_line = is_multi_line;
        ui->focused_box = box;
    } else if (was_focused) {
        base_ui__text_focus_box = 0;
    }
    result.is_focused = is_focused;

    f32 text_left = border_width + padding_left;
    f32 text_top = border_width + padding_vertical;
    f32 inner_width = box->rectangle.size[ui_X] - text_left - border_width - padding_right;
    f32 inner_height = box->rectangle.size[ui_Y] - 2.f * text_top;
    Base_UI_Text_Layout layout = base_ui__text_layout(ui, field, text_style, inner_width);

    text_input_Command commands[2 * APP_INPUT_EVENT_CAPACITY + 8] = {0};
    Base_Text_Shortcut_Action command_actions[2 * APP_INPUT_EVENT_CAPACITY + 8] = {0};
    u32 command_count = 0;
    if (cancel_is_clicked) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_SELECT_ALL };
        commands[command_count + 1] = (text_input_Command){ .kind = text_input_Command_Kind_DELETE };
        command_count += 2;
    }
    if (tab_moved_focus_here) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_SELECT_ALL };
        command_count += 1;
    }

    bool drags = is_focused && !pressed_here && ui->held_box == box;
    bool right_presses = right_pressed_here && !is_disabled;
    if (pressed_here || drags || right_presses) {
        f32 mouse_x = ui->mouse_position[ui_X] - (box->rectangle.position[ui_X] + text_left) + field->scroll[ui_X];
        f32 mouse_y = ui->mouse_position[ui_Y] - (box->rectangle.position[ui_Y] + text_top) + field->scroll[ui_Y];
        i32 line_index = (i32)floorf(mouse_y / MAX(layout.line_height, 1.f));
        line_index = CLAMP(line_index, 0, (i32)layout.line_count - 1);
        u32 nearest_offset = base_ui__text_offset_at(ui, field, text_style, &layout, (u32)line_index, mouse_x);
        if (pressed_here) {
            bool continues_clicks = ui->seconds - field->last_press_seconds <= ui->double_click_seconds && field->press_count < 3;
            field->press_count = continues_clicks ? (u8)(field->press_count + 1) : 1;
            field->last_press_seconds = ui->seconds;
            bool extends_selection = was_focused && !!(app_modifiers_down(frame) & App_Modifier_SHIFT);
            commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_CLICK, .offset = nearest_offset, .click_count = field->press_count, .extends_selection = extends_selection };
            command_count += 1;
        } else if (right_presses) {
            u64 selection_start = MIN(field->state.head, field->state.tail);
            u64 selection_end = MAX(field->state.head, field->state.tail);
            bool is_in_selection = selection_start < selection_end && selection_start <= nearest_offset && nearest_offset <= selection_end;
            if (!is_in_selection) {
                commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_CLICK, .offset = nearest_offset, .click_count = 1 };
                command_count += 1;
            }
        } else {
            commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_DRAG, .offset = nearest_offset };
            command_count += 1;
        }
    }

    typedef struct { i8 line_step; bool steps_page; } Vertical_Step;
    Vertical_Step vertical_steps[2 * APP_INPUT_EVENT_CAPACITY + 8] = {0};
    for (u32 event_index = 0; is_focused && event_index < frame->input_event_count; event_index += 1) {
        App_Input_Event event = frame->input_events[event_index];
        if (event.key == App_Key_NIL) {
            commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_INSERT, .insert = frame->input_text + event.text_offset, .insert_count = event.text_count };
            command_count += 1;
        }
        const Base_Text_Shortcut *found = 0;
        for (u32 i = 0; event.key != App_Key_NIL && found == 0 && i < base_text_shortcuts.count; i += 1) {
            const Base_Text_Shortcut *shortcut = &base_text_shortcuts.shortcuts[i];
            bool applies = !shortcut->is_multi_line_only || is_multi_line;
            bool matches = shortcut->key == event.key && shortcut->modifiers == event.modifiers && applies;
            if (matches) found = shortcut;
        }
        bool is_typed_text = event.key == App_Key_NIL;
        bool is_menu_equivalent = found != 0 && (found->action != Base_Text_Shortcut_Action_COMMAND || found->command.kind == text_input_Command_Kind_COPY || found->command.kind == text_input_Command_Kind_CUT || found->command.kind == text_input_Command_Kind_SELECT_ALL);
        bool hides_cursor = is_typed_text || (found != 0 && !is_menu_equivalent);
        if (hides_cursor) {
            base_ui__cursor_is_hidden_by_typing = true;
            base_ui__mouse_position_at_typing = frame->mouse_position;
        }
        bool submits = !is_multi_line && event.key == App_Key_RETURN && event.modifiers == 0;
        if (submits) result.submitted = true;
        bool search_is_cleared = is_search && event.key == App_Key_ESCAPE && event.modifiers == 0 && field->count > 0;
        if (search_is_cleared) {
            commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_SELECT_ALL };
            commands[command_count + 1] = (text_input_Command){ .kind = text_input_Command_Kind_DELETE };
            command_count += 2;
        }
        if (found != 0) {
            text_input_Command command = found->command;
            if (found->action == Base_Text_Shortcut_Action_PASTE) {
                String pasted = platform_clipboard_text(platform, platform->frame_arena);
                command.insert = pasted.data;
                command.insert_count = pasted.count;
            }
            vertical_steps[command_count] = (Vertical_Step){ .line_step = found->line_step, .steps_page = found->steps_page };
            command_actions[command_count] = found->action;
            commands[command_count] = command;
            command_count += 1;
        }
    }

    Base_UI_Menu context_menu = base_ui_menu_context_begin(ui, right_presses, "##text field menu %x", box->key_hash);
    field->context_menu_is_open = context_menu.is_open;
    Base_UI_Shortcut no_shortcut = {0};
    Base_UI_Menu_Item_Flags needs_selection = field->state.head != field->state.tail ? 0 : Base_UI_Menu_Item_Flag_DISABLED;
    Base_UI_Menu_Item_Flags needs_text = field->count > 0 ? 0 : Base_UI_Menu_Item_Flag_DISABLED;
    bool cuts = base_ui_menu_item(ui, &context_menu, needs_selection, no_shortcut, "Cut");
    bool copies = base_ui_menu_item(ui, &context_menu, needs_selection, no_shortcut, "Copy");
    bool pastes = base_ui_menu_item(ui, &context_menu, 0, no_shortcut, "Paste");
    base_ui_menu_separator(ui, &context_menu);
    bool selects_all = base_ui_menu_item(ui, &context_menu, needs_text, no_shortcut, "Select All");
    if (cuts) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_CUT };
        command_count += 1;
    }
    if (copies) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_COPY };
        command_count += 1;
    }
    if (pastes) {
        String pasted = platform_clipboard_text(platform, platform->frame_arena);
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_INSERT, .insert = pasted.data, .insert_count = pasted.count };
        command_actions[command_count] = Base_Text_Shortcut_Action_PASTE;
        command_count += 1;
    }
    if (selects_all) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_SELECT_ALL };
        command_count += 1;
    }
    bool commits_composition = was_focused && !is_focused && frame->composition_text_count > 0;
    if (commits_composition) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_INSERT, .insert = frame->composition_text, .insert_count = frame->composition_text_count };
        command_count += 1;
    }

    for (u32 i = 0; i < command_count; i += 1) {
        text_input_Command command = commands[i];
        if (!is_multi_line) {
            u64 line_count = 0;
            while (line_count < command.insert_count && command.insert[line_count] != '\n' && command.insert[line_count] != '\r') line_count += 1;
            command.insert_count = line_count;
        }
        const Base_UI_Text_Line *head_line = &layout.lines[base_ui__text_line_of(&layout, field->state.head)];
        bool is_vertical = command.movement == text_input_Movement_OFFSET_VERTICAL;
        if (is_vertical) {
            f32 x = field->state.caret_x_for_vertical_moves_is_known ? field->state.caret_x_for_vertical_moves : base_ui__text_offset_x(ui, field, text_style, &layout, field->state.head);
            i32 lines_per_page = MAX((i32)(inner_height / MAX(layout.line_height, 1.f)) - 1, 1);
            i32 step = vertical_steps[i].line_step * (vertical_steps[i].steps_page ? lines_per_page : 1);
            i32 target_line = (i32)base_ui__text_line_of(&layout, field->state.head) + step;
            u32 offset = target_line < 0 ? 0 : field->count;
            if (0 <= target_line && target_line < (i32)layout.line_count) offset = base_ui__text_offset_at(ui, field, text_style, &layout, (u32)target_line, x);
            command.offset = offset;
            field->state.caret_x_for_vertical_moves = x;
            field->state.caret_x_for_vertical_moves_is_known = true;
        }
        bool moves_to_visual_line_edge = is_multi_line && (command.movement == text_input_Movement_LINE_START || command.movement == text_input_Movement_LINE_END);
        bool is_mouse_command = command.kind == text_input_Command_Kind_CLICK || command.kind == text_input_Command_Kind_DRAG;
        if (moves_to_visual_line_edge && !is_mouse_command) {
            bool is_soft_wrapped = head_line->end == head_line->next_start && head_line->next_start < field->count;
            u32 line_end = is_soft_wrapped ? head_line->content_end : head_line->end;
            command.offset = command.movement == text_input_Movement_LINE_START ? head_line->start : line_end;
            command.movement = text_input_Movement_OFFSET;
        }
        text_input_Span span = { .data = field->buffer, .count = field->count };
        text_input_Text text = { .spans = &span, .span_count = 1, .total_count = field->count, .capacity = field->capacity - 1, .flags = field->text_input_flags };
        Base_Text_Shortcut_Action action = command_actions[i];
        bool is_history_step = action == Base_Text_Shortcut_Action_UNDO || action == Base_Text_Shortcut_Action_REDO;
        text_input_State before = field->state;
        text_input_Result command_result = {0};
        if (action == Base_Text_Shortcut_Action_UNDO) command_result = base_text_history_undo(history, field->state);
        else if (action == Base_Text_Shortcut_Action_REDO) command_result = base_text_history_redo(history, field->state);
        else command_result = text_input_command(field->state, text, command);
        bool records_edit = command_result.has_edit && !is_history_step;
        if (records_edit) {
            Base_UI_Text_Edit_Kind kind = Base_UI_Text_Edit_Kind_OTHER;
            bool is_typing = command.kind == text_input_Command_Kind_INSERT && action == Base_Text_Shortcut_Action_COMMAND;
            bool deletes_at_caret = command.kind == text_input_Command_Kind_DELETE && before.head == before.tail;
            if (is_typing) kind = Base_UI_Text_Edit_Kind_TYPING;
            if (deletes_at_caret) kind = command_result.edit_end == before.head ? Base_UI_Text_Edit_Kind_DELETE_BACKWARD : Base_UI_Text_Edit_Kind_DELETE_FORWARD;
            base_text_history_record(platform->persistent_arena, history, command_result, field->buffer + command_result.edit_start, before, kind, ui->seconds);
        }
        if (!command_result.has_edit && !is_history_step) history->extends_last_edit = false;
        if (command_result.has_copy) platform_clipboard_text_set(platform, (String){ .data = field->buffer + command_result.copy_start, .count = command_result.copy_end - command_result.copy_start });
        field->count = (u32)text_input_buffer_edit(field->buffer, field->count, command_result);
        field->buffer[field->count] = 0;
        field->state = command_result.state;
        field->caret_shown_since_seconds = ui->seconds;
        result.changed = result.changed || command_result.has_edit;
        if (command_result.has_edit) {
            history->text_count_after_last_edit = field->count;
            layout = base_ui__text_layout(ui, field, text_style, inner_width);
        }
    }

    bool shows_composition = is_focused && was_focused && frame->composition_text_count > 0;
    u64 composition_start = MIN(field->state.head, field->state.tail);
    u64 composition_end = composition_start + frame->composition_text_count;
    Base_UI_Text_Field composed_field = *field;
    if (shows_composition) {
        u64 replaced_end = MAX(field->state.head, field->state.tail);
        u32 composed_count = (u32)(field->count - (replaced_end - composition_start) + frame->composition_text_count);
        char *composed_buffer = arena_make(platform->frame_arena, (size_t)composed_count + 1, char);
        memcpy(composed_buffer, field->buffer, composition_start);
        memcpy(composed_buffer + composition_start, frame->composition_text, frame->composition_text_count);
        memcpy(composed_buffer + composition_end, field->buffer + replaced_end, field->count - replaced_end);
        composed_buffer[composed_count] = 0;
        composed_field.buffer = composed_buffer;
        composed_field.count = composed_count;
        composed_field.capacity = composed_count + 1;
        composed_field.state.head = composition_start + MIN(frame->composition_caret, frame->composition_text_count);
        composed_field.state.tail = composed_field.state.head;
        layout = base_ui__text_layout(ui, &composed_field, text_style, inner_width);
    }
    Base_UI_Text_Field *shown = shows_composition ? &composed_field : field;

    f32 caret_x = base_ui__text_offset_x(ui, shown, text_style, &layout, shown->state.head);
    f32 caret_y = (f32)base_ui__text_line_of(&layout, shown->state.head) * layout.line_height;
    if (inner_width > 0 && !is_multi_line) {
        if (caret_x - field->scroll[ui_X] > inner_width) field->scroll[ui_X] = caret_x - inner_width;
        if (caret_x < field->scroll[ui_X]) field->scroll[ui_X] = caret_x;
        f32 text_width = base_ui__text_offset_x(ui, shown, text_style, &layout, shown->count);
        field->scroll[ui_X] = CLAMP(field->scroll[ui_X], 0, MAX(0, text_width + 1.f - inner_width));
    }
    if (inner_height > 0 && is_multi_line) {
        if (caret_y + layout.line_height - field->scroll[ui_Y] > inner_height) field->scroll[ui_Y] = caret_y + layout.line_height - inner_height;
        if (caret_y < field->scroll[ui_Y]) field->scroll[ui_Y] = caret_y;
        f32 content_height = (f32)layout.line_count * layout.line_height;
        field->scroll[ui_Y] = CLAMP(field->scroll[ui_Y], 0, MAX(0, content_height - inner_height));
    }
    f32 origin_x = text_left - field->scroll[ui_X];
    f32 origin_y = text_top - field->scroll[ui_Y];

    if (is_search) {
        ui_Box *magnifier = base_ui_icon(ui, base_ui_icons.magnifier, 0, search_icon_size, search_icon_size, false);
        magnifier->flags |= ui_Flag_FLOATING;
        magnifier->float_offset_from_parent_top_left[ui_X] = 0.3f * single_line_height;
        magnifier->float_offset_from_parent_top_left[ui_Y] = 0.5f * (single_line_height - search_icon_size);
        magnifier->style.fg_color = colors->secondary_text_color;
    }

    u64 selection_start = MIN(shown->state.head, shown->state.tail);
    u64 selection_end = MAX(shown->state.head, shown->state.tail);
    bool has_selection = selection_start != selection_end;
    for (u32 line_index = 0; is_focused && has_selection && line_index < layout.line_count; line_index += 1) {
        const Base_UI_Text_Line *line = &layout.lines[line_index];
        bool overlaps = selection_start <= line->end && selection_end > line->start;
        bool continues_past_line = selection_end > line->end && line_index + 1 < layout.line_count;
        if (overlaps) {
            u64 from = MAX(selection_start, line->start);
            u64 to = MIN(selection_end, line->end);
            f32 left = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, (u32)from, line->indent);
            f32 right = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, (u32)to, line->indent);
            if (continues_past_line) right = is_multi_line && inner_width > 0 ? MAX(right, inner_width) : right + 4.f;
            f32 line_top = origin_y + (f32)line_index * layout.line_height;
            u32 selection_color = frame->window_is_focused ? colors->text_selection_color : colors->list_selection_flat_colors[0];
            if (right > left) base_ui__text_field_rectangle(ui, selection_color, origin_x + left, line_top, right - left, layout.line_height);
        }
    }

    bool shows_placeholder = shown->count == 0 && field->placeholder != 0;
    if (shows_placeholder) {
        ui_Style placeholder_style = text_style;
        placeholder_style.fg_color = colors->disabled_text_color;
        base_ui__text_field_floating_text(ui, field->placeholder, (u32)cstring_length(field->placeholder), placeholder_style, origin_x + field->paragraph.first_line_head_indent, origin_y);
    }
    for (u32 line_index = 0; line_index < layout.line_count; line_index += 1) {
        const Base_UI_Text_Line *line = &layout.lines[line_index];
        f32 line_top = origin_y + (f32)line_index * layout.line_height;
        bool is_visible = line_top + layout.line_height >= 0 && (inner_height <= 0 || line_top <= inner_height + 2.f * text_top);
        u32 segment_start = line->start;
        while (is_visible && segment_start < line->content_end) {
            u32 segment_end = segment_start;
            while (segment_end < line->content_end && shown->buffer[segment_end] != '\t') segment_end += 1;
            f32 segment_x = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, segment_start, line->indent);
            if (segment_end > segment_start) base_ui__text_field_floating_text(ui, shown->buffer + segment_start, segment_end - segment_start, text_style, origin_x + segment_x, line_top);
            segment_start = segment_end + 1;
        }
    }
    for (u32 line_index = 0; shows_composition && line_index < layout.line_count; line_index += 1) {
        const Base_UI_Text_Line *line = &layout.lines[line_index];
        bool overlaps = composition_start < line->end && composition_end > line->start;
        if (overlaps) {
            u64 from = MAX(composition_start, line->start);
            u64 to = MIN(composition_end, line->end);
            f32 left = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, (u32)from, line->indent);
            f32 right = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, (u32)to, line->indent);
            f32 line_top = origin_y + (f32)line_index * layout.line_height;
            base_ui__text_field_rectangle(ui, text_style.fg_color, origin_x + left, line_top + layout.line_height - 1.f, right - left, 1.f);
        }
    }

    f64 caret_blink_seconds = platform->frame.caret_blink_seconds;
    bool caret_blinks = caret_blink_seconds > 0;
    bool caret_blink_is_on = !caret_blinks || fmod(ui->seconds - field->caret_shown_since_seconds, 2.0 * caret_blink_seconds) < caret_blink_seconds;
    if (is_focused && frame->window_is_focused && !has_selection && caret_blink_is_on) base_ui__text_field_rectangle(ui, colors->text_color, origin_x + caret_x, origin_y + caret_y, 1.f, layout.line_height);
    if (is_focused) {
        f32 composition_x = base_ui__text_offset_x(ui, shown, text_style, &layout, composition_start);
        f32 composition_y = (f32)base_ui__text_line_of(&layout, composition_start) * layout.line_height;
        f32 left = box->rectangle.position[ui_X] + origin_x + composition_x;
        f32 top = box->rectangle.position[ui_Y] + origin_y + composition_y;
        App_Text_Input_Flags text_input_flags = 0;
        if (is_multi_line) text_input_flags |= App_Text_Input_Flag_MULTI_LINE;
        if (is_search) text_input_flags |= App_Text_Input_Flag_SEARCH;
        platform->text_input = (App_Text_Input){
            .field_id = box->key_hash,
            .flags = text_input_flags,
            .caret_rectangle = { .x = left * ui->scale, .y = top * ui->scale, .z = (left + 1.f) * ui->scale, .w = (top + layout.line_height) * ui->scale },
        };
    }
    ui_set_parent(ui, previous_parent);
    return result;
}

static bool base_ui__token_field_commit(Base_UI_Token_Field *field, const char *text, u32 count) {
    u32 start = 0;
    u32 end = count;
    while (start < end && (text[start] == ' ' || text[start] == ',')) start += 1;
    while (end > start && (text[end - 1] == ' ' || text[end - 1] == ',')) end -= 1;
    u32 separator_count = field->tokens_count > 0 ? 1 : 0;
    bool fits = field->tokens_count + separator_count + (end - start) < field->tokens_capacity;
    bool commits = end > start && fits;
    if (commits) {
        if (separator_count > 0) field->tokens[field->tokens_count] = '\n';
        field->tokens_count += separator_count;
        memcpy(field->tokens + field->tokens_count, text + start, end - start);
        field->tokens_count += end - start;
        field->tokens[field->tokens_count] = 0;
    }
    return commits;
}

static Base_UI_Text_Field_Result base_ui_token_field(ui_State *ui, Base_UI_Token_Field *field, const char *format, ...) {
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    const Base_UI_Theme_Colors *colors = &base_ui_theme->colors;
    if (field->entry.buffer == 0) field->entry = (Base_UI_Text_Field){ .buffer = field->entry_buffer, .capacity = BASE_UI_TOKEN_ENTRY_CAPACITY, .flags = Base_UI_Text_Field_Flag_BORDERLESS };
    field->entry.text_style = field->text_style;
    field->entry.placeholder = field->tokens_count == 0 ? field->placeholder : 0;
    ui_Style text_style = field->text_style;
    if (text_style.font_size <= 0) text_style.font_size = base_ui_theme->metrics.font_size;

    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_X | ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);
    f32 padding = base_ui_theme->metrics.text_field_padding_horizontal;
    box->style.bg_color = colors->combo_box_field_color;
    box->style.border_color = colors->control_border_color;
    box->style.border_width = 1.f;
    box->style.child_gap = 3.f;
    box->style.child_alignment[ui_Y] = ui_Align_CENTER;
    for (int side = 0; side < ui_Side_COUNT; side += 1) box->style.padding[side] = padding;
    if (ui->hovered_box == box) platform->cursor_shape = Cursor_Shape_TEXT;
    Base_UI_Text_Field_Result result = { .box = box };

    ui_Box *previous_parent = ui_set_parent(ui, box);
    bool a_token_was_pressed = false;
    u32 token_start = 0;
    for (u32 token = 0; token_start < field->tokens_count; token += 1) {
        u32 token_end = token_start;
        while (token_end < field->tokens_count && field->tokens[token_end] != '\n') token_end += 1;
        bool is_selected = field->has_selected_token && field->selected_token == token;
        ui_Box *token_box = ui_push(ui, ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_TEXT | ui_Flag_CLIP_TO_PARENT, "%S##token %x %u", (String){ .data = field->tokens + token_start, .count = token_end - token_start }, box->key_hash, token);
        token_box->style = text_style;
        token_box->style.bg_color = is_selected ? colors->list_selection_top_color : colors->text_selection_color;
        token_box->style.fg_color = is_selected ? colors->selection_text_color : colors->text_color;
        token_box->style.border_color = is_selected ? colors->list_selection_bottom_color : colors->control_border_color;
        token_box->style.border_width = 1.f;
        token_box->style.border_radius = 4.f;
        token_box->style.padding[ui_Side_LEFT] = token_box->style.padding[ui_Side_RIGHT] = 5.f;
        token_box->style.padding[ui_Side_TOP] = token_box->style.padding[ui_Side_BOTTOM] = 1.f;
        if (token_box->flags & ui_Flag_PRESSED_LEFT) {
            field->has_selected_token = true;
            field->selected_token = token;
            a_token_was_pressed = true;
        }
        token_start = token_end + 1;
    }
    Base_UI_Text_Field_Result entry = base_ui_text_field(ui, &field->entry, "##token entry %x", box->key_hash);
    entry.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    ui_set_parent(ui, previous_parent);

    bool field_is_pressed = ui->pressed_box == box;
    if (field_is_pressed) {
        base_ui__text_focus_box = entry.box;
        ui->focused_box = entry.box;
        field->entry.state = (text_input_State){ .head = field->entry.count, .tail = field->entry.count };
    }
    bool any_mouse_button_went_down = false;
    for (int button = 0; button < ui_Mouse_Button_COUNT; button += 1) any_mouse_button_went_down = any_mouse_button_went_down || ui->mouse_clicked[button];
    if (any_mouse_button_went_down && !a_token_was_pressed) field->has_selected_token = false;

    bool entry_is_focused = entry.is_focused || field_is_pressed;
    bool deletes_selected_token = false;
    bool selects_last_token = false;
    for (u32 i = 0; entry_is_focused && i < frame->input_event_count; i += 1) {
        App_Input_Event event = frame->input_events[i];
        bool is_delete_key = (event.key == App_Key_BACKSPACE || event.key == App_Key_DELETE) && event.modifiers == 0;
        bool entry_is_empty = field->entry.count == 0;
        if (is_delete_key && entry_is_empty && field->has_selected_token) deletes_selected_token = true;
        else if (event.key == App_Key_BACKSPACE && event.modifiers == 0 && entry_is_empty && field->tokens_count > 0) selects_last_token = true;
        if (event.key == App_Key_NIL) field->has_selected_token = false;
    }
    if (deletes_selected_token) {
        u32 start = 0;
        for (u32 token = 0; token < field->selected_token && start < field->tokens_count; token += 1) {
            while (start < field->tokens_count && field->tokens[start] != '\n') start += 1;
            start += 1;
        }
        u32 end = start;
        while (end < field->tokens_count && field->tokens[end] != '\n') end += 1;
        bool has_following_separator = end < field->tokens_count;
        bool has_preceding_separator = start > 0;
        if (has_following_separator) end += 1;
        else if (has_preceding_separator) start -= 1;
        for (u32 i = 0; i < field->tokens_count - end; i += 1) field->tokens[start + i] = field->tokens[end + i];
        field->tokens_count -= end - start;
        field->tokens[field->tokens_count] = 0;
        field->has_selected_token = false;
        result.changed = true;
    } else if (selects_last_token) {
        u32 token_count = 1;
        for (u32 i = 0; i < field->tokens_count; i += 1) {
            if (field->tokens[i] == '\n') token_count += 1;
        }
        field->has_selected_token = true;
        field->selected_token = token_count - 1;
    }

    u32 comma = 0;
    while (comma < field->entry.count && field->entry.buffer[comma] != ',') comma += 1;
    bool has_comma = comma < field->entry.count;
    bool commits_entry = entry.submitted || has_comma;
    if (commits_entry) {
        u32 committed_count = has_comma ? comma : field->entry.count;
        if (base_ui__token_field_commit(field, field->entry.buffer, committed_count)) result.changed = true;
        u32 rest = has_comma ? field->entry.count - comma - 1 : 0;
        for (u32 i = 0; i < rest; i += 1) field->entry.buffer[i] = field->entry.buffer[field->entry.count - rest + i];
        field->entry.count = rest;
        field->entry.buffer[rest] = 0;
        field->entry.state = (text_input_State){ .head = rest, .tail = rest };
    }
    if (entry_is_focused) box->flags |= ui_Flag_FOCUSED;
    result.is_focused = entry_is_focused;
    return result;
}

static ui_Box *base_ui_progress_bar(ui_State *ui, f32 fraction, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, 0, format, arguments);
    va_end(arguments);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.progress_bar_height };
    bool is_indeterminate = fraction < 0;
    u64 fraction_bits = (u64)(CLAMP(fraction, 0, 1.f) * 65535.f + 0.5f);
    u64 stripe_phase_bits = (u64)(base_ui__progress_stripe_phase * 4294967296.0) & 0xffffffffull;
    box->user_data = (u64)Base_UI_Draw_PROGRESS_BAR | ((u64)is_indeterminate << 8) | (fraction_bits << 16) | (stripe_phase_bits << 32);
    return box;
}

static Base_UI_Scroll_View base_ui_scroll_view(ui_State *ui, ui_Flags scroll_axes, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *frame = ui_pushv(ui, ui_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, format, arguments);
    va_end(arguments);
    ui_Style frame_style = { .bg_color = base_ui_theme->colors.list_background_color, .border_color = base_ui_theme->colors.list_border_color, .border_width = 1.f };
    frame->style = frame_style;
    frame->size[ui_X] = frame->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    ui_Box *previous_parent = ui_set_parent(ui, frame);
    ui_Box *column = ui_push(ui, ui_Y, 0);
    column->size[ui_X] = column->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    ui_set_parent(ui, column);
    ui_Flags scroll_flags = scroll_axes & (ui_Flag_SCROLL_X | ui_Flag_SCROLL_Y);
    ui_Box *content = ui_push(ui, ui_Y | scroll_flags | ui_Flag_HOVERABLE | ui_Flag_CLIP_TO_PARENT, "##base ui scroll view content %u", frame->key_hash);
    content->size[ui_X] = content->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    f32 view_size[ui_Axis_COUNT] = { content->rectangle.size[ui_X], content->rectangle.size[ui_Y] };
    bool overflows_x = (scroll_flags & ui_Flag_SCROLL_X) && content->content_size[ui_X] > view_size[ui_X] + 0.5f;
    bool overflows_y = (scroll_flags & ui_Flag_SCROLL_Y) && content->content_size[ui_Y] > view_size[ui_Y] + 0.5f;
    Base_UI_Scroll_Source source = { .view = content };
    if (overflows_x) base_ui_scroll_bar(ui, &content->scroll_offset[ui_X], view_size[ui_X], content->content_size[ui_X], source, ui_X, "##base ui scroll view bar x %u", frame->key_hash);
    ui_set_parent(ui, frame);
    if (overflows_y) base_ui_scroll_bar(ui, &content->scroll_offset[ui_Y], view_size[ui_Y], content->content_size[ui_Y], source, ui_Y, "##base ui scroll view bar y %u", frame->key_hash);
    ui_set_parent(ui, previous_parent);

    Base_UI_Scroll_View view = { .frame = frame, .content = content };
    return view;
}

static ui_Box *base_ui_window(ui_State *ui, Base_UI_Window *window, Base_UI_Window_Flags flags, const char *title, const char *format, ...) {
    Platform *platform = ui->user_data;
    char key[96] = {0};
    va_list arguments;
    va_start(arguments, format);
    small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    ui_Box *previous_parent = ui_set_parent(ui, ui->root);
    if (flags & Base_UI_Window_Flag_MODAL) {
        ui_Box *input_blocker = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DISABLED_BUT_SWALLOWS_INPUT, 0);
        input_blocker->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[ui_X] };
        input_blocker->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[ui_Y] };
    }

    ui_Style frame_style = {
        .fg_color = base_ui_theme->colors.text_color,
        .bg_color = base_ui_theme->colors.window_color,
        .border_color = base_ui_theme->colors.window_border_color,
        .shadow_color = base_ui_theme->colors.window_shadow_color,
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.window_radius,
        .shadow_offset = { [ui_X] = 0, [ui_Y] = base_ui_theme->metrics.window_shadow_offset },
        .shadow_blur_radius = base_ui_theme->metrics.window_shadow_blur,
        .shadow_spread = base_ui_theme->metrics.window_shadow_spread,
    };
    bool is_resizable = window->size[ui_X] > 0 && window->size[ui_Y] > 0;
    enum { RESIZE_GRIP_COUNT = 5 };
    ui_Box *resize_grips[RESIZE_GRIP_COUNT] = {0};
    f32 grab_outside = base_ui_theme->metrics.window_resize_grab_outside;
    f32 grab_inside = base_ui_theme->metrics.window_resize_grab_inside;
    if (is_resizable) {
        ui_Box *band = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##%s resize band", key);
        for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            band->float_offset_from_parent_top_left[axis] = window->position[axis] - grab_outside;
            band->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = window->size[axis] + 2.f * grab_outside };
        }
        resize_grips[0] = band;
    }
    ui_Box *frame = ui_push_styled(ui, ui_Y | ui_Flag_FLOATING | ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &frame_style, "##%s window", key);
    if (is_resizable) {
        frame->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = window->size[ui_X] };
        frame->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = window->size[ui_Y] };
    }

    ui_Box *drag_handle = frame;
    ui_set_parent(ui, frame);

    if (is_resizable) {
        for (u32 edge = 0; edge < 4; edge += 1) {
            int along = edge < 2 ? ui_X : ui_Y;
            int across = !along;
            bool is_far_edge = edge & 1;
            ui_Box *strip = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##%s resize strip %u", key, edge);
            strip->float_offset_from_parent_top_left[along] = 0;
            strip->float_offset_from_parent_top_left[across] = is_far_edge ? window->size[across] - grab_inside : 0;
            strip->size[along] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = window->size[along] };
            strip->size[across] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = grab_inside };
            resize_grips[1 + edge] = strip;
        }

        f32 corner_length_along_edge = MAX(frame_style.border_radius, 8.f);
        i32 sides_under_mouse[ui_Axis_COUNT] = {0};
        for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            f32 mouse = ui->mouse_position[axis] - ui->root->rectangle.position[axis];
            f32 window_start = window->position[axis];
            f32 window_end = window_start + window->size[axis];
            if (mouse < window_start + corner_length_along_edge) sides_under_mouse[axis] = -1;
            if (mouse > window_end - corner_length_along_edge) sides_under_mouse[axis] = 1;
        }

        ui_Flags grip_signals = 0;
        for (u32 grip = 0; grip < RESIZE_GRIP_COUNT; grip += 1) grip_signals |= resize_grips[grip]->flags;
        if (grip_signals & ui_Flag_PRESSED_LEFT) {
            for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                window->resize_sides[axis] = sides_under_mouse[axis];
                window->position_at_press[axis] = window->position[axis];
                window->size_at_press[axis] = window->size[axis];
            }
        }
        bool is_held = !!(grip_signals & ui_Flag_HELD_LEFT);
        const i32 *sides = is_held ? window->resize_sides : sides_under_mouse;
        bool is_active = !!(grip_signals & (ui_Flag_HOVERED | ui_Flag_HELD_LEFT));
        bool is_on_a_side = sides[ui_X] != 0 || sides[ui_Y] != 0;
        Cursor_Shape cursor = sides[ui_X] == 0 ? Cursor_Shape_RESIZE_Y : sides[ui_Y] == 0 ? Cursor_Shape_RESIZE_X : sides[ui_X] == sides[ui_Y] ? Cursor_Shape_RESIZE_DIAGONAL_DOWN : Cursor_Shape_RESIZE_DIAGONAL_UP;
        if (is_active && is_on_a_side) platform->cursor_shape = cursor;
        if (is_held) {
            for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                f32 drag = ui->mouse_position[axis] - ui->mouse_position_at_press[axis];
                if (sides[axis] > 0) window->size[axis] = MAX(window->size_at_press[axis] + drag, window->minimum_size[axis]);
                if (sides[axis] < 0) {
                    window->size[axis] = MAX(window->size_at_press[axis] - drag, window->minimum_size[axis]);
                    window->position[axis] = window->position_at_press[axis] + window->size_at_press[axis] - window->size[axis];
                }
            }
        }
    }
    if (title != 0) {
        ui_Style title_bar_style = {
            .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.window_title_bar_padding_horizontal, [ui_Side_TOP] = base_ui_theme->metrics.window_title_bar_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.window_title_bar_padding_horizontal, [ui_Side_BOTTOM] = base_ui_theme->metrics.window_title_bar_padding_vertical },
            .child_alignment = { [ui_Y] = ui_Align_CENTER },
        };
        ui_Box *title_bar = ui_push_styled(ui, ui_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &title_bar_style, "##%s title bar", key);
        title_bar->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        drag_handle = title_bar;
        ui_set_parent(ui, title_bar);

        ui_Box *left_of_title = ui_push(ui, 0, 0);
        left_of_title->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        ui_Style title_style = { .font_size = base_ui_theme->metrics.font_size, .fg_color = base_ui_theme->colors.window_title_color, .text_double_color = base_ui_theme->colors.emboss_highlight_color };
        ui_push_styled(ui, ui_Flag_DRAW_TEXT, &title_style, "%s###", title);
        ui_Box *right_of_title = ui_push(ui, ui_X, 0);
        right_of_title->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        bool close_is_on_left = !!(BASE_OS & BASE_OS_ANY_APPLE);
        ui_Box *close_side = close_is_on_left ? left_of_title : right_of_title;
        close_side->flags |= ui_X;
        close_side->style.child_alignment[ui_X] = close_is_on_left ? ui_Align_START : ui_Align_END;
        close_side->style.child_alignment[ui_Y] = ui_Align_CENTER;
        ui_set_parent(ui, close_side);
        f32 close_size = base_ui_theme->metrics.window_close_button_size;
        f32 close_glyph_size = base_ui_theme->metrics.window_close_glyph_size;
        ui_Style close_style = {
            .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
            .bg_color = base_ui_theme->colors.control_pressed_color,
            .border_radius = 0.5f * close_size,
        };
        ui_Box *close_button = ui_push_styled(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &close_style, "##%s close", key);
        close_button->size[ui_X] = close_button->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = close_size };
        bool close_is_under_mouse = !!(close_button->flags & (ui_Flag_HOVERED | ui_Flag_HELD_OVER));
        if (close_is_under_mouse) close_button->flags |= ui_Flag_DRAW_BACKGROUND;
        UI_PARENT(ui, close_button) base_ui_icon(ui, base_ui_icons.cross, 0, close_glyph_size, close_glyph_size, false)->style.fg_color = base_ui_theme->colors.secondary_text_color;
        if (close_button->flags & ui_Flag_CLICKED) window->is_open = false;
        ui_set_parent(ui, frame);
        base_ui_separator_line(ui, base_ui_theme->colors.window_title_bar_line_color);
    }

    if (drag_handle->flags & ui_Flag_PRESSED_LEFT) {
        for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) window->grab_offset[axis] = ui->mouse_position[axis] - window->position[axis];
    }
    if (drag_handle->flags & ui_Flag_HELD_LEFT) {
        for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) window->position[axis] = ui->mouse_position[axis] - window->grab_offset[axis];
    }

    for (int axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        f32 room = MAX(ui->window_size[axis] - frame->rectangle.size[axis], 0);
        window->position[axis] = CLAMP(window->position[axis], 0, room);
        frame->float_offset_from_parent_top_left[axis] = window->position[axis];
    }

    ui_Box *content = ui_push(ui, ui_Y, 0);
    if (is_resizable) content->size[ui_X] = content->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    ui_set_parent(ui, previous_parent);
    return content;
}

static ui_Box *base_ui_separator(ui_State *ui) {
    int along_parent = (int)(ui->current_parent->flags & ui_Flag_CHILD_AXIS);
    ui_Box *box = base_ui_separator_line(ui, base_ui_theme->colors.separator_dark_color);
    box->size[along_parent].value *= 2.f;
    box->user_data = (u64)Base_UI_Draw_SEPARATOR_ETCHED | ((u64)base_ui_theme->colors.separator_light_color << 32);
    return box;
}

static ui_Box *base_ui_separator_line(ui_State *ui, u32 color) {
    int along_parent = (int)(ui->current_parent->flags & ui_Flag_CHILD_AXIS);
    ui_Box *box = ui_push(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
    box->style.bg_color = color;
    box->size[along_parent] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(1.f, roundf(ui->scale)) / ui->scale };
    box->size[!along_parent] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

static void base_ui_create(ui_State *ui, Platform *platform) {
    ui_create(ui, base_ui_measure_text);
    ui->user_data = platform;
}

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

#define BASE_GLSL_OKLAB STRINGIFY( \
    float interleaved_gradient_noise() { \
        return fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715)))); \
    } \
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
    _Static_assert(GPU_MAX_VERTEX_ATTRIBUTES == 8, "the Slug vertex shader reads instance attributes from locations 8 to 11");
    static struct { GPU_Shader_Id id; u64 frame_id; } shader_cache;
    assert(platform->frame.id != 0);
    if (shader_cache.frame_id != platform->frame.id) {
        bool shader_ok = false;
        shader_cache.id = gpu_shader_id(platform, &shader_source, &shader_ok);
        ensure(shader_ok);
        shader_cache.frame_id = platform->frame.id;
    }
    GPU_Shader_Id shader = shader_cache.id;

    Slug_Arguments clipped_arguments = *arguments;
    clipped_arguments.options.w = clip.rounded_radius;
    clipped_arguments.rounded_clip = clip.rounded_rectangle;
    clipped_arguments.clip_options.x = (f32)clip.rounded_square_corners;
    GPU_Draw draw = {
        .clip = clip.rectangle,
        .transform = transform,
        .shader = shader,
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
        calc_M4 transform = calc_m4_from_m3_affine(calc_m3_model(scale, radians, em_center, calc_v2_sub(center, em_center)));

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
    // TODO(felix): Support arbitrary MVP transforms, where rectangle units are pixels. The AA width, AA margin, and circular corner snapping all need pixels per unit.
    GPU_Shader rectangle_shader_source = {
        .fragment_source = S(BASE_GLSL_ROUNDED_RECTANGLE BASE_GLSL_OKLAB STRINGIFY(
            layout(std140) uniform gpu_arguments {
                vec4 background_oklch[4]; // lightness, chroma, hue in radians, alpha for the top left, top right, bottom left and bottom right corners
                vec4 border_color;
                vec4 corner_radii; // top left, top right, bottom left, bottom right
                vec4 rounded_clip;
                float border_width;
                bool circular_corners;
                float antialiasing_margin;
                float rounded_clip_radius;
                float shadow_width;
                float shadow_height;
                float shadow_corner_radius;
                float shadow_min_edge;
                float shadow_inverse_levien_deviation;
                float shadow_exponent;
                float shadow_inverse_exponent;
                float shadow_scale;
                float rounded_clip_square_corners;
            };
            // https://raphlinus.github.io/graphics/2020/04/21/blurred-rounded-rects.html
            float erf7(float x) {
                float y = clamp(x * 1.1283791671, -100.0, 100.0);
                float yy = y * y;
                float z = y + (0.24295 + (0.03395 + 0.0104 * yy) * yy) * (y * yy);
                return z / sqrt(1.0 + z * z);
            }
            vec4 background_color_at(vec2 blend) {
                vec4 top = mix(background_oklch[0], background_oklch[1], blend.x);
                vec4 bottom = mix(background_oklch[2], background_oklch[3], blend.x);
                vec4 oklch = mix(top, bottom, blend.y);
                vec3 oklab = vec3(oklch.x, oklch.y * cos(oklch.z), oklch.y * sin(oklch.z));
                // NOTE(felix): Gradients are dithered with interleaved gradient noise (Jimenez 2014) to fix banding in the 8-bit target.
                bool is_flat = background_oklch[0] == background_oklch[1] && background_oklch[0] == background_oklch[2] && background_oklch[0] == background_oklch[3];
                float dither = is_flat ? 0.0 : (interleaved_gradient_noise() - 0.5) / 255.0;
                return vec4(srgb_from_oklab(oklab) + dither, oklch.w);
            }
            void main() {
                vec2 pixel = mix(gpu_rectangle.xy, gpu_rectangle.zw, gpu_uv);
                vec2 box_min = gpu_rectangle.xy + antialiasing_margin;
                vec2 box_max = gpu_rectangle.zw - antialiasing_margin;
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

                float outer_coverage = clamp(0.5 - outer_distance, 0.0, 1.0);
                float inner_coverage = drawn_border_width > 0.0 ? clamp(0.5 - inner_distance, 0.0, 1.0) : 1.0;

                vec2 blend = clamp((pixel - box_min) / max(box_max - box_min, vec2(0.0001)), 0.0, 1.0);
                vec4 background_color = background_color_at(blend);
                vec4 premultiplied_background = vec4(background_color.rgb * background_color.a, background_color.a);
                vec4 premultiplied_border = vec4(border_color.rgb * border_color.a, border_color.a);
                float clip_coverage = rounded_clip_radius > 0.0 ? rounded_clip_coverage(pixel, rounded_clip, rounded_clip_radius, rounded_clip_square_corners) : 1.0;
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
        calc_V4 background_oklch[Corner_COUNT];
        calc_V4 border_color;
        calc_V4 corner_radii;
        calc_V4 rounded_clip;
        f32 border_width;
        u32 circular_corners;
        f32 antialiasing_margin;
        f32 rounded_clip_radius;
        f32 shadow_width;
        f32 shadow_height;
        f32 shadow_corner_radius;
        f32 shadow_min_edge;
        f32 shadow_inverse_levien_deviation;
        f32 shadow_exponent;
        f32 shadow_inverse_exponent;
        f32 shadow_scale;
        f32 rounded_clip_square_corners;
        f32 padding[3];
    } Rectangle_Arguments;

    enum { ANTIALIASING_MARGIN = 1 };
    bool circular_corners = false; // Always use superellipses

    Rectangle_Arguments arguments = {
        .corner_radii = {
            .x = rectangle->corner_radii[Corner_TOP_LEFT],
            .y = rectangle->corner_radii[Corner_TOP_RIGHT],
            .z = rectangle->corner_radii[Corner_BOTTOM_LEFT],
            .w = rectangle->corner_radii[Corner_BOTTOM_RIGHT],
        },
        .rounded_clip = rectangle->clip.rounded_rectangle,
        .border_width = rectangle->border_width,
        .circular_corners = circular_corners,
        .antialiasing_margin = ANTIALIASING_MARGIN,
        .rounded_clip_radius = rectangle->clip.rounded_radius,
        .rounded_clip_square_corners = (f32)rectangle->clip.rounded_square_corners,
    };
    colour_float_from_packed(rectangle->border_color, &arguments.border_color.x);

    f32 standard_deviation = rectangle->shadow_standard_deviation;
    f32 margin = (f32)ANTIALIASING_MARGIN;
    if (standard_deviation > 0) {
        f32 levien_deviation = 1.41421356f * standard_deviation;
        f32 width = rectangle->rectangle.z - rectangle->rectangle.x;
        f32 height = rectangle->rectangle.w - rectangle->rectangle.y;
        f32 corner_radius = MAX(
            MAX(rectangle->corner_radii[Corner_TOP_LEFT], rectangle->corner_radii[Corner_TOP_RIGHT]),
            MAX(rectangle->corner_radii[Corner_BOTTOM_LEFT], rectangle->corner_radii[Corner_BOTTOM_RIGHT])
        );
        f32 min_edge = MIN(width, height);
        f32 max_corner_radius = 0.5f * min_edge;
        f32 inner_corner_radius = MIN(sqrtf(corner_radius * corner_radius + 1.15f * 1.15f * levien_deviation * levien_deviation), max_corner_radius);
        f32 outer_corner_radius = MIN(sqrtf(corner_radius * corner_radius + 4.f * levien_deviation * levien_deviation), max_corner_radius);
        f32 exponent = 2.f * outer_corner_radius / inner_corner_radius;
        f32 inverse_levien_deviation = 1.f / levien_deviation;
        f32 half_width_in_deviations = 0.5f * inverse_levien_deviation * width;
        f32 half_height_in_deviations = 0.5f * inverse_levien_deviation * height;
        f32 eccentricity_correction = 1.25f * levien_deviation * (expf(-half_width_in_deviations * half_width_in_deviations) - expf(-half_height_in_deviations * half_height_in_deviations));
        f32 corrected_width = width + MIN(eccentricity_correction, 0);
        f32 corrected_height = height - MAX(eccentricity_correction, 0);

        f32 erf7_input = 1.1283791671f * inverse_levien_deviation * 0.5f * (MAX(corrected_width, corrected_height) - 0.5f * corner_radius);
        f32 erf7_y = CLAMP(erf7_input, -100.f, 100.f);
        f32 erf7_z = erf7_y + (0.24295f + (0.03395f + 0.0104f * erf7_y * erf7_y) * erf7_y * erf7_y) * erf7_y * erf7_y * erf7_y;
        f32 erf7_result = erf7_z / sqrtf(1.f + erf7_z * erf7_z);

        arguments.shadow_width = corrected_width;
        arguments.shadow_height = corrected_height;
        arguments.shadow_corner_radius = outer_corner_radius;
        arguments.shadow_min_edge = min_edge;
        arguments.shadow_inverse_levien_deviation = inverse_levien_deviation;
        arguments.shadow_exponent = exponent;
        arguments.shadow_inverse_exponent = 1.f / exponent;
        arguments.shadow_scale = 0.5f * erf7_result;

        margin += ceilf(3.f * standard_deviation);
        arguments.antialiasing_margin = margin;
    }

    f32 achromatic_chroma = 0.001f;
    calc_V4 corner_oklch[Corner_COUNT] = {0};
    int most_chromatic_corner = 0;
    for (int corner = 0; corner < Corner_COUNT; corner += 1) {
        colour_oklch_from_packed(rectangle->background_colors[corner], &corner_oklch[corner].x);
        if (corner_oklch[corner].y > corner_oklch[most_chromatic_corner].y) most_chromatic_corner = corner;
    }
    f32 reference_hue = corner_oklch[most_chromatic_corner].z;
    for (int corner = 0; corner < Corner_COUNT; corner += 1) {
        calc_V4 oklch = corner_oklch[corner];
        f32 hue = oklch.y < achromatic_chroma ? reference_hue : oklch.z;
        hue -= 360.f * roundf((hue - reference_hue) / 360.f);
        arguments.background_oklch[corner] = (calc_V4){ .x = oklch.x, .y = oklch.y, .z = calc_radians_from_degrees(hue), .w = oklch.w };
    }

    static struct { GPU_Shader_Id id; u64 frame_id; } rectangle_shader_cache;
    assert(platform->frame.id != 0);
    if (rectangle_shader_cache.frame_id != platform->frame.id) {
        bool shader_ok = false;
        rectangle_shader_cache.id = gpu_shader_id(platform, &rectangle_shader_source, &shader_ok);
        ensure(shader_ok);
        rectangle_shader_cache.frame_id = platform->frame.id;
    }
    GPU_Shader_Id rectangle_shader = rectangle_shader_cache.id;

    GPU_Draw draw = {
        .clip = rectangle->clip.rectangle,
        .shader = rectangle_shader,
        .rectangle = {
            .x = rectangle->rectangle.x - margin,
            .y = rectangle->rectangle.y - margin,
            .z = rectangle->rectangle.z + margin,
            .w = rectangle->rectangle.w + margin,
        },
        .arguments = gpu_arguments(arguments),
        .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
        .target = platform->gpu_draw_target,
    };
    gpu_draw(platform, &draw);
}

static void base_ui__draw_material(Platform *platform, const Base_UI_Material_Draw *draw, f32 scale) {
    const Base_UI_Material *material = draw->material;
    bool is_glass = material->opacity < 1.f || material->translucent_edge > 0 || material->reflectivity > 0;
    f32 margin = ceilf((material->coloured_shadow > 0 ? 12.f : 3.f) * scale) + 1.f;
    calc_V4 drawn = { .x = draw->rectangle.x - margin, .y = draw->rectangle.y - margin, .z = draw->rectangle.z + margin, .w = draw->rectangle.w + margin };
    calc_V2 window_size = platform->frame.window_size;

    GPU_Texture_Id window_textures[3] = {0};
    if (is_glass) {
        for (u32 index = 0; index < COUNT_OF(window_textures); index += 1) {
            GPU_Texture description = {
                .key = 0x626173656d617400ull + index,
                .width = (u32)window_size.x,
                .height = (u32)window_size.y,
                .format = GPU_Texture_Format_RGBA8,
                .flags = GPU_Texture_Flag_RENDER_TARGET,
            };
            window_textures[index] = gpu_texture_id(platform, &description);
        }
        GPU_Texture_Id backdrop = window_textures[0];
        calc_V4 copied = { .x = MAX(drawn.x, 0), .y = MAX(drawn.y, 0), .z = MIN(drawn.z, window_size.x), .w = MIN(drawn.w, window_size.y) };
        gpu_copy(platform, platform->gpu_draw_target, backdrop, copied);

        GPU_Shader downsample_source = {
            .fragment_source = S(STRINGIFY(
                layout(std140) uniform gpu_arguments {
                    vec4 source_rectangle;
                    vec4 destination_offset_window_size;
                };
                void main() {
                    vec2 window_size = destination_offset_window_size.zw;
                    vec2 destination = mix(gpu_rectangle.xy, gpu_rectangle.zw, gpu_uv) - destination_offset_window_size.xy;
                    vec2 source = clamp(2.0 * destination, vec2(1.0), source_rectangle.zw - 1.0) + source_rectangle.xy;
                    vec3 sum = 4.0 * texture(gpu_texture_0, source / window_size).rgb;
                    sum += texture(gpu_texture_0, (source + vec2(-1.0, -1.0)) / window_size).rgb;
                    sum += texture(gpu_texture_0, (source + vec2(1.0, -1.0)) / window_size).rgb;
                    sum += texture(gpu_texture_0, (source + vec2(-1.0, 1.0)) / window_size).rgb;
                    sum += texture(gpu_texture_0, (source + vec2(1.0, 1.0)) / window_size).rgb;
                    gpu_color_out = vec4(sum / 8.0, 1.0);
                }
            )),
        };
        static struct { GPU_Shader_Id id; u64 frame_id; } downsample_shader_cache;
        if (downsample_shader_cache.frame_id != platform->frame.id) {
            bool shader_ok = false;
            downsample_shader_cache.id = gpu_shader_id(platform, &downsample_source, &shader_ok);
            ensure(shader_ok);
            downsample_shader_cache.frame_id = platform->frame.id;
        }

        enum { BLUR_LEVEL_COUNT = 5 };
        f32 atlas_gap = 8.f;
        f32 region_margin = 96.f;
        calc_V2 level_sizes[BLUR_LEVEL_COUNT + 1] = { window_size };
        for (u32 level = 1; level <= BLUR_LEVEL_COUNT; level += 1) {
            f32 divisor = (f32)(1u << level);
            level_sizes[level] = (calc_V2){ .x = ceilf(window_size.x / divisor), .y = ceilf(window_size.y / divisor) };
        }
        calc_V2 level_offsets[BLUR_LEVEL_COUNT + 1] = {0};
        level_offsets[3].x = level_sizes[1].x + atlas_gap;
        level_offsets[4].x = level_sizes[2].x + atlas_gap;
        level_offsets[5].x = level_sizes[1].x + level_sizes[3].x + 2.f * atlas_gap;
        for (u32 level = 1; level <= BLUR_LEVEL_COUNT; level += 1) {
            f32 divisor = (f32)(1u << level);
            calc_V4 region = {
                .x = MAX(floorf((drawn.x - region_margin) / divisor) - 2.f, 0),
                .y = MAX(floorf((drawn.y - region_margin) / divisor) - 2.f, 0),
                .z = MIN(ceilf((drawn.z + region_margin) / divisor) + 2.f, level_sizes[level].x),
                .w = MIN(ceilf((drawn.w + region_margin) / divisor) + 2.f, level_sizes[level].y),
            };
            calc_V2 offset = level_offsets[level];
            calc_V4 destination = { .x = region.x + offset.x, .y = region.y + offset.y, .z = region.z + offset.x, .w = region.w + offset.y };
            u32 source_level = level - 1;
            struct { calc_V4 source_rectangle; calc_V4 destination_offset_window_size; } downsample_arguments = {
                .source_rectangle = { .x = level_offsets[source_level].x, .y = level_offsets[source_level].y, .z = level_sizes[source_level].x, .w = level_sizes[source_level].y },
                .destination_offset_window_size = { .x = offset.x, .y = offset.y, .z = window_size.x, .w = window_size.y },
            };
            GPU_Texture_Id source_texture = source_level == 0 ? backdrop : window_textures[1 + (source_level + 1) % 2];
            bool region_is_empty = region.z <= region.x || region.w <= region.y;
            if (!region_is_empty) {
                GPU_Draw downsample = {
                    .target = window_textures[1 + (level + 1) % 2],
                    .clip = destination,
                    .shader = downsample_shader_cache.id,
                    .rectangle = destination,
                    .textures = { source_texture },
                    .arguments = gpu_arguments(downsample_arguments),
                    .blend_mode = GPU_Blend_Mode_NONE,
                };
                gpu_draw(platform, &downsample);
            }
        }
    }

    GPU_Shader material_shader_source = {
        .fragment_source = S(BASE_GLSL_ROUNDED_RECTANGLE BASE_GLSL_OKLAB STRINGIFY(
            layout(std140) uniform gpu_arguments {
                vec4 base_color;
                vec4 border_top_color;
                vec4 border_bottom_color;
                vec4 corner_radii;
                vec4 rounded_clip;
                vec4 clip_lighting_scale;
                vec4 state;
                vec4 glass_body;
                vec4 glass_edge;
                vec4 gloss_shape;
                vec4 gel_body;
                vec4 border_shadow;
                vec4 shadow_window;
                vec4 inset;
                vec4 options;
                vec4 shape;
            };
            float coverage(float d) {
                return clamp(0.5 - d, 0.0, 1.0);
            }
            float ring(float d, float width) {
                return clamp(coverage(d) - coverage(d + width), 0.0, 1.0);
            }
            float erf_approximation(float x) {
                float y = clamp(x * 1.1283791671, -100.0, 100.0);
                float yy = y * y;
                float z = y + (0.24295 + (0.03395 + 0.0104 * yy) * yy) * (y * yy);
                return z / sqrt(1.0 + z * z);
            }
            float soft_coverage(float d, float deviation) {
                return 0.5 - 0.5 * erf_approximation(d / (1.41421356 * max(deviation, 0.001)));
            }
            vec4 paint(vec4 below, vec3 lab, float alpha) {
                return vec4(lab * alpha, alpha) + below * (1.0 - alpha);
            }
            float chroma_amount(vec3 lab) {
                return clamp(length(lab.yz) / 0.1, 0.0, 1.0);
            }
            vec3 lighten(vec3 lab, float amount) {
                return mix(lab, vec3(1.0, 0.0, 0.0), amount);
            }
            vec3 darken(vec3 lab, float amount) {
                return lab * (1.0 - amount);
            }
            float rounded_distance(vec2 q, vec2 half_size, float radius) {
                vec2 superellipse = superellipse_radius_and_exponent_matching_circle(min(radius, min(half_size.x, half_size.y)), half_size);
                return rounded_rectangle_distance(q, half_size, superellipse.x, superellipse.y);
            }
            float shape_distance(vec2 q, vec2 half_size) {
                float radius = q.y < 0.0 ? (q.x < 0.0 ? corner_radii.x : corner_radii.y) : (q.x < 0.0 ? corner_radii.z : corner_radii.w);
                vec2 size = max(half_size, vec2(0.5));
                float d = rounded_distance(q, size, radius);
                float point_height = shape.x;
                if (point_height > 0.0) {
                    vec2 point_edge_normal = normalize(vec2(point_height, size.x));
                    d = max(d, dot(vec2(abs(q.x), q.y - size.y), point_edge_normal));
                }
                return d;
            }
            vec2 blur_level_size(int level) {
                return ceil(shadow_window.zw / exp2(float(level)));
            }
            vec2 blur_level_offset(int level) {
                float gap = 8.0;
                vec2 offset = vec2(0.0);
                if (level == 3) offset.x = blur_level_size(1).x + gap;
                if (level == 4) offset.x = blur_level_size(2).x + gap;
                if (level == 5) offset.x = blur_level_size(1).x + blur_level_size(3).x + 2.0 * gap;
                return offset;
            }
            vec3 blur_level_tap(int level, vec2 atlas_pixel) {
                vec2 uv = atlas_pixel / shadow_window.zw;
                return level == 1 || level == 3 || level == 5 ? texture(gpu_texture_1, uv).rgb : texture(gpu_texture_2, uv).rgb;
            }
            vec3 blur_level(int level, vec2 window_pixel) {
                if (level == 0) return texture(gpu_texture_0, window_pixel / shadow_window.zw).rgb;
                vec2 size = blur_level_size(level);
                vec2 q = clamp(window_pixel / exp2(float(level)), vec2(1.5), size - 1.5) + blur_level_offset(level);
                vec3 sum = 2.0 * (blur_level_tap(level, q + vec2(-0.5, -0.5)) + blur_level_tap(level, q + vec2(0.5, -0.5)) + blur_level_tap(level, q + vec2(-0.5, 0.5)) + blur_level_tap(level, q + vec2(0.5, 0.5)));
                sum += blur_level_tap(level, q + vec2(-1.0, 0.0)) + blur_level_tap(level, q + vec2(1.0, 0.0)) + blur_level_tap(level, q + vec2(0.0, -1.0)) + blur_level_tap(level, q + vec2(0.0, 1.0));
                return sum / 12.0;
            }
            vec3 backdrop_blur(vec2 window_pixel, float radius) {
                float level = clamp(log2(max(radius, 1.0) / 1.2), 0.0, 5.0);
                int lower = int(floor(level));
                int upper = min(lower + 1, 5);
                return mix(blur_level(lower, window_pixel), blur_level(upper, window_pixel), level - float(lower));
            }
            void main() {
                vec2 pixel = mix(gpu_rectangle.xy, gpu_rectangle.zw, gpu_uv);
                float margin = state.z;
                vec2 box_min = gpu_rectangle.xy + margin;
                vec2 box_max = gpu_rectangle.zw - margin;
                vec2 half_size = 0.5 * (box_max - box_min);
                vec2 q = pixel - 0.5 * (box_min + box_max);
                float S = clip_lighting_scale.w;
                float hover = state.x;
                float press = state.y;
                bool is_glass = state.w > 0.5;
                bool is_lit_from_left = clip_lighting_scale.z > 0.5;
                vec2 lit_q = is_lit_from_left ? q.yx : q;
                vec2 lit_half_size = is_lit_from_left ? half_size.yx : half_size;
                float d = shape_distance(q, half_size);
                float t = clamp((lit_q.y + lit_half_size.y) / (2.0 * lit_half_size.y), 0.0, 1.0);
                vec3 base = oklab_from_srgb(base_color.rgb);
                vec4 o = vec4(0.0);

                float shadow = border_shadow.w;
                float coloured_shadow = shadow_window.x;
                if (coloured_shadow > 0.0) {
                    float coloured_shadow_d = shape_distance(q - vec2(0.0, (3.0 + hover) * S), half_size - vec2(2.0 * S, S));
                    o = paint(o, darken(base, 0.25), coloured_shadow * (0.22 + 0.14 * hover - 0.12 * press) * soft_coverage(coloured_shadow_d, (5.0 + 2.0 * hover) * S));
                }
                o = paint(o, vec3(0.0), shadow * 0.16 * soft_coverage(shape_distance(q - vec2(0.0, 0.55 * S), half_size), 0.25 * S));

                float rim = glass_edge.w;
                vec2 normal = vec2(0.0, -1.0);
                if (is_glass || rim > 0.0) {
                    vec2 gradient = vec2(shape_distance(q + vec2(0.5, 0.0), half_size) - shape_distance(q - vec2(0.5, 0.0), half_size), shape_distance(q + vec2(0.0, 0.5), half_size) - shape_distance(q - vec2(0.0, 0.5), half_size));
                    if (length(gradient) > 0.0001) normal = normalize(gradient);
                }

                vec3 body = base;
                vec3 seen_at_edge = base;
                float opacity = glass_body.x;
                if (is_glass) {
                    o = paint(o, darken(base, 0.3), shadow * (1.0 - 0.8 * opacity) * 0.10 * soft_coverage(shape_distance(q - vec2(0.0, 3.0 * S), half_size - vec2(S, 0.0)), 4.0 * S));
                    float band = min(min(half_size.x, half_size.y), 10.0 * S);
                    float edge = clamp(1.0 + d / band, 0.0, 1.0);
                    float bend = 1.0 - sqrt(max(1.0 - edge * edge, 0.0));
                    float refraction = glass_body.y;
                    vec2 seen_at = pixel - q * 0.3 * refraction + normal * bend * band * (0.5 + 0.7 * refraction);
                    vec3 seen = oklab_from_srgb(backdrop_blur(seen_at, max(glass_body.z, 0.3 * S)));
                    seen.yz *= 1.12;
                    float tint_amount = glass_edge.x * mix(0.12, 1.0, chroma_amount(base));
                    vec3 glass = mix(seen, base * (0.66 + 0.5 * seen.x), tint_amount);
                    glass = mix(glass, vec3(1.0, 0.0, 0.0), glass_body.w * (1.0 - 0.85 * tint_amount));
                    glass.x *= mix(0.95, 1.04, t);
                    body = mix(glass, base, opacity);
                    seen_at_edge = oklab_from_srgb(texture(gpu_texture_0, (pixel - normal * 2.0 * S) / shadow_window.zw).rgb);
                }

                float caustic = gel_body.w;
                float caustic_start = border_shadow.x;
                vec3 glow = vec3(1.0, 0.0, 0.0);
                vec3 top_of_body = darken(body, gel_body.y);
                body = mix(top_of_body, mix(body, glow, caustic), smoothstep(caustic_start, 1.0, t));
                body = mix(body, darken(base, 0.3), gel_body.z * smoothstep(-4.0 * S, 0.0, d + S));
                if (inset.x > 0.0 || inset.w > 0.0) {
                    float top_distance = lit_q.y + lit_half_size.y;
                    float bottom_distance = lit_half_size.y - lit_q.y;
                    float side_distance = lit_half_size.x - abs(lit_q.x);
                    float shadow_size = max(inset.z * S, 0.001);
                    float inner_shadow = inset.x * (exp(-top_distance / shadow_size) + inset.y * exp(-side_distance / shadow_size));
                    body = darken(body, clamp(inner_shadow, 0.0, 1.0));
                    body = lighten(body, clamp(inset.w * exp(-bottom_distance / max(shadow_window.y * S, 0.001)), -1.0, 1.0));
                }
                if (is_glass && glass_edge.y > 0.0) {
                    float top = pixel.y - q.y - half_size.y;
                    vec2 mirrored = vec2(pixel.x, top - (pixel.y - top) * 0.8 - 3.0 * S);
                    vec3 reflection = mix(oklab_from_srgb(backdrop_blur(mirrored, 2.0 * S)), base, 0.35);
                    body = mix(body, reflection, glass_edge.y * 0.5 * smoothstep(0.6, 0.0, t));
                }
                body = mix(body, lighten(body, 0.12), hover);
                body = mix(body, darken(body, 0.17), press);
                if (is_glass) body = mix(body, mix(seen_at_edge, base, 0.5), glass_edge.z * smoothstep(-2.5 * S, 0.0, d));
                o = paint(o, body, coverage(d));

                float largest_radius = min(max(max(corner_radii.x, corner_radii.y), max(corner_radii.z, corner_radii.w)), min(half_size.x, half_size.y));
                float gloss_inset = gloss_shape.w;
                float inset_across = gloss_inset * max(0.55 * min(largest_radius, lit_half_size.y), 2.0 * S);
                float border_width = border_shadow.z * S;
                float gloss_top = -lit_half_size.y + mix(border_width, 1.5 * S, gloss_inset);
                float gloss_height = max(gel_body.x * 2.0 * lit_half_size.y - (gloss_top + lit_half_size.y), S);
                vec2 gloss_half_size = vec2(max(lit_half_size.x - inset_across, 0.5), 0.5 * gloss_height);
                float gloss_radius = mix(max(largest_radius - S, 0.0), min(max(largest_radius - S, S), gloss_half_size.y), gloss_inset);
                float gloss_d = rounded_distance(lit_q - vec2(0.0, gloss_top + gloss_half_size.y), gloss_half_size + vec2(0.0, (1.0 - gloss_inset) * gloss_half_size.y), gloss_radius);
                gloss_d = max(gloss_d, lit_q.y - (gloss_top + gloss_height));
                float gloss_coverage = mix(coverage(gloss_d), soft_coverage(gloss_d + 1.5 * S, 2.5 * S), gloss_shape.z) * coverage(d + border_width);
                float gloss_alpha = min(mix(gloss_shape.x, gloss_shape.y, clamp((lit_q.y - gloss_top) / gloss_height, 0.0, 1.0)), 1.0);
                o = paint(o, vec3(1.0, 0.0, 0.0), (1.0 - 0.45 * press) * gloss_alpha * gloss_coverage);

                float border_blend = smoothstep(0.35, 0.9, t);
                vec3 border = mix(oklab_from_srgb(border_top_color.rgb), oklab_from_srgb(border_bottom_color.rgb), border_blend);
                float border_alpha = mix(border_top_color.a, border_bottom_color.a, border_blend);
                if (options.w > 0.5) {
                    vec3 side_border = mix(oklab_from_srgb(border_top_color.rgb), oklab_from_srgb(border_bottom_color.rgb), options.z);
                    float side_border_alpha = mix(border_top_color.a, border_bottom_color.a, options.z);
                    float corner_size = max(max(max(corner_radii.x, corner_radii.y), max(corner_radii.z, corner_radii.w)), S);
                    float side_weight = clamp(0.5 + ((half_size.y - abs(q.y)) - (half_size.x - abs(q.x))) / (2.0 * corner_size), 0.0, 1.0);
                    border = mix(border, side_border, side_weight);
                    border_alpha = mix(border_alpha, side_border_alpha, side_weight);
                }
                float border_d = options.x > 0.5 ? abs(q.y) - half_size.y : d;
                o = paint(o, border, border_alpha * border_shadow.y * ring(border_d, border_width) * coverage(d));

                if (rim > 0.0) {
                    float facing_up = max(-normal.y, 0.0);
                    float facing_down = max(normal.y, 0.0);
                    float facing_side = 1.0 - abs(normal.y);
                    o = paint(o, darken(base, 0.5), rim * (0.12 + 0.38 * facing_side * facing_side) * ring(d, 0.6 * S));
                    o = paint(o, vec3(1.0, 0.0, 0.0), rim * 0.85 * facing_up * facing_up * ring(d + 0.6 * S, 0.6 * S));
                    o = paint(o, vec3(1.0, 0.0, 0.0), rim * 0.22 * facing_up * facing_up * ring(d + 1.2 * S, 1.2 * S));
                    o = paint(o, lighten(base, 0.75), options.y * rim * 0.6 * facing_down * facing_down * ring(d + 0.6 * S, 0.9 * S));
                }

                float clip_coverage = clip_lighting_scale.x > 0.0 ? rounded_clip_coverage(pixel, rounded_clip, clip_lighting_scale.x, clip_lighting_scale.y) : 1.0;
                float alpha = o.a * clip_coverage;
                vec3 lab = o.rgb / max(o.a, 0.0001);
                float dither = (interleaved_gradient_noise() - 0.5) / 255.0;
                float dithered_alpha = clamp(alpha + dither * clamp(alpha * 255.0, 0.0, 1.0), 0.0, 1.0);
                gpu_color_out = vec4((srgb_from_oklab(lab) + dither) * dithered_alpha, dithered_alpha);
            }
        )),
    };
    static struct { GPU_Shader_Id id; u64 frame_id; } material_shader_cache;
    if (material_shader_cache.frame_id != platform->frame.id) {
        bool shader_ok = false;
        material_shader_cache.id = gpu_shader_id(platform, &material_shader_source, &shader_ok);
        ensure(shader_ok);
        material_shader_cache.frame_id = platform->frame.id;
    }

    typedef struct {
        calc_V4 base_color;
        calc_V4 border_top_color;
        calc_V4 border_bottom_color;
        calc_V4 corner_radii;
        calc_V4 rounded_clip;
        calc_V4 clip_lighting_scale;
        calc_V4 state;
        calc_V4 glass_body;
        calc_V4 glass_edge;
        calc_V4 gloss_shape;
        calc_V4 gel_body;
        calc_V4 border_shadow;
        calc_V4 shadow_window;
        calc_V4 inset;
        calc_V4 options;
        calc_V4 shape;
    } Material_Arguments;
    f32 neutral_chroma_limit = 0.03f;
    calc_V4 base_oklch = {0};
    colour_oklch_from_packed(draw->base_color, &base_oklch.x);
    bool base_is_neutral = base_oklch.y < neutral_chroma_limit;
    bool neutral_lightening_is_hidden = base_ui_theme->is_dark && !is_glass && !draw->is_accent && base_is_neutral;
    f32 dark_neutral_gloss_kept = 0.2f;
    f32 gloss_scale = draw->is_accent ? material->accent_gloss_scale : 1.f;
    if (neutral_lightening_is_hidden) gloss_scale = dark_neutral_gloss_kept;
    f32 bottom_rim_scale = neutral_lightening_is_hidden ? 0 : 1.f;
    Material_Arguments arguments = {
        .corner_radii = { .x = draw->corner_radii[Corner_TOP_LEFT], .y = draw->corner_radii[Corner_TOP_RIGHT], .z = draw->corner_radii[Corner_BOTTOM_LEFT], .w = draw->corner_radii[Corner_BOTTOM_RIGHT] },
        .rounded_clip = draw->clip.rounded_rectangle,
        .clip_lighting_scale = { .x = draw->clip.rounded_radius, .y = (f32)draw->clip.rounded_square_corners, .z = draw->is_lit_from_left ? 1.f : 0, .w = scale },
        .state = { .x = draw->hover * material->hover_lightening, .y = draw->press, .z = margin, .w = is_glass ? 1.f : 0 },
        .glass_body = { .x = material->opacity, .y = material->refraction, .z = material->blur * scale, .w = material->frost },
        .glass_edge = { .x = material->tint, .y = material->reflectivity, .z = material->translucent_edge, .w = material->top_down_rim },
        .gloss_shape = { .x = gloss_scale * material->gloss, .y = gloss_scale * material->gloss_at_middle, .z = material->gloss_softness, .w = material->gloss_inset },
        .gel_body = { .x = material->gloss_height, .y = material->body_darkening, .z = material->edge_depth, .w = draw->is_accent ? material->accent_caustic : material->caustic },
        .border_shadow = { .x = draw->is_accent ? material->accent_caustic_start : material->caustic_start, .y = material->border * draw->border_strength, .z = material->border_width, .w = material->shadow },
        .shadow_window = { .x = material->coloured_shadow, .y = material->bottom_light_size, .z = window_size.x, .w = window_size.y },
        .inset = { .x = material->inner_shadow, .y = material->inner_shadow_from_sides, .z = material->inner_shadow_size, .w = material->bottom_light },
        .options = { .x = material->border_is_horizontal_only ? 1.f : 0, .y = bottom_rim_scale, .z = material->border_side_blend, .w = material->border_sides_are_constant ? 1.f : 0 },
        .shape = { .x = draw->bottom_point_height },
    };
    colour_float_from_packed(draw->base_color, &arguments.base_color.x);
    colour_float_from_packed(draw->border_top_color, &arguments.border_top_color.x);
    colour_float_from_packed(draw->border_bottom_color, &arguments.border_bottom_color.x);
    GPU_Draw gpu_draw_description = {
        .target = platform->gpu_draw_target,
        .clip = draw->clip.rectangle,
        .shader = material_shader_cache.id,
        .rectangle = drawn,
        .textures = { window_textures[0], window_textures[1], window_textures[2] },
        .arguments = gpu_arguments(arguments),
        .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
    };
    gpu_draw(platform, &gpu_draw_description);
}

static void base_ui__highlight_top_draw(Platform *platform, calc_V4 rectangle, const f32 corner_radii[Corner_COUNT], Rectangle_Clip clip, u32 fill_color, u32 highlight_color, f32 scale) {
    f32 line = roundf(MAX(1.f, scale));
    f32 outer_line = roundf(MAX(1.f, 0.5f * scale));
    f32 highlight_amount = (f32)(highlight_color & 0xff) / 255.f;
    u32 lit_inner_color = colour_mixed(fill_color, highlight_color | 0xff, 0.2f * highlight_amount);
    u32 lit_outer_color = colour_mixed(fill_color, highlight_color | 0xff, 0.75f * highlight_amount);
    Rectangle_Clip top_band_clip = clip;
    top_band_clip.rectangle.w = MIN(top_band_clip.rectangle.w, rectangle.y + line);
    Rectangle_Draw highlight_inner = {
        .rectangle = rectangle,
        .clip = top_band_clip,
        .border_color = lit_inner_color,
        .border_width = line,
        .corner_radii = { corner_radii[Corner_TOP_LEFT], corner_radii[Corner_TOP_RIGHT], corner_radii[Corner_BOTTOM_LEFT], corner_radii[Corner_BOTTOM_RIGHT] },
    };
    base_gpu_draw_rectangle(platform, &highlight_inner);
    Rectangle_Draw highlight_outer = highlight_inner;
    highlight_outer.border_color = lit_outer_color;
    highlight_outer.border_width = outer_line;
    base_gpu_draw_rectangle(platform, &highlight_outer);
}

static u32 base_ui__emboss_color(u32 foreground_color, u32 emboss_color) {
    enum { LUMA_MIDDLE = 128 };
    bool foreground_is_light = colour_luma(foreground_color) >= LUMA_MIDDLE;
    bool emboss_is_light = colour_luma(emboss_color) >= LUMA_MIDDLE;
    bool emboss_blurs_foreground = (emboss_color & 0xff) != 0 && foreground_is_light == emboss_is_light;
    u32 color = emboss_color;
    if (emboss_blurs_foreground) color = foreground_is_light ? base_ui_theme->colors.emboss_shadow_color : base_ui_theme->colors.emboss_highlight_color;
    return color;
}

static void base_ui__render_box(Platform *platform, ui_Box *box, f32 scale) {
    ui_Rectangle clip_rectangle = box->clip_rectangle;
    bool is_clipped_away = clip_rectangle.size[ui_X] <= 0 || clip_rectangle.size[ui_Y] <= 0;
    bool draws_something = (box->flags & (UI_FLAG_ANY_VISIBLE | ui_Flag_FOCUSED)) || box->user_data != 0;
    if (draws_something && !is_clipped_away) {
        ui_Rectangle rounded = box->rounded_clip_rectangle;
        Rectangle_Clip clip = {
            .rectangle = {
                .x = roundf(scale * clip_rectangle.position[ui_X]),
                .y = roundf(scale * clip_rectangle.position[ui_Y]),
                .z = roundf(scale * (clip_rectangle.position[ui_X] + clip_rectangle.size[ui_X])),
                .w = roundf(scale * (clip_rectangle.position[ui_Y] + clip_rectangle.size[ui_Y])),
            },
            .rounded_rectangle = {
                .x = roundf(scale * rounded.position[ui_X]),
                .y = roundf(scale * rounded.position[ui_Y]),
                .z = roundf(scale * (rounded.position[ui_X] + rounded.size[ui_X])),
                .w = roundf(scale * (rounded.position[ui_Y] + rounded.size[ui_Y])),
            },
            .rounded_radius = box->rounded_clip_radius * scale,
            .rounded_square_corners = box->rounded_clip_square_corners,
        };

        calc_V4 box_rectangle = {
            .x = roundf(scale * box->rectangle.position[ui_X]),
            .y = roundf(scale * box->rectangle.position[ui_Y]),
            .z = roundf(scale * (box->rectangle.position[ui_X] + box->rectangle.size[ui_X])),
            .w = roundf(scale * (box->rectangle.position[ui_Y] + box->rectangle.size[ui_Y])),
        };

        Base_UI_Draw draw = (Base_UI_Draw)(box->user_data & 0xff);
        f32 radius = box->style.border_radius * scale;
        f32 corner_radii[Corner_COUNT] = {0};
        for (int corner = 0; corner < Corner_COUNT; corner += 1) corner_radii[corner] = (box->style.square_corners & (1u << corner)) ? 0 : radius;

        // TODO(felix): Background blur.

        // TODO(felix): Proper shadow.
        if (box->flags & ui_Flag_DRAW_SHADOW) {
            calc_V2 offset = { .x = roundf(box->style.shadow_offset[ui_X] * scale), .y = roundf(box->style.shadow_offset[ui_Y] * scale) };
            u32 shadow_color = box->style.shadow_color;
            f32 spread = roundf(box->style.shadow_spread * scale);
            Rectangle_Draw shadow = {
                .rectangle = { .x = box_rectangle.x + offset.x - spread, .y = box_rectangle.y + offset.y - spread, .z = box_rectangle.z + offset.x + spread, .w = box_rectangle.w + offset.y + spread },
                .clip = clip,
                .background_colors = { shadow_color, shadow_color, shadow_color, shadow_color },
                .corner_radii = { corner_radii[Corner_TOP_LEFT] + spread, corner_radii[Corner_TOP_RIGHT] + spread, corner_radii[Corner_BOTTOM_LEFT] + spread, corner_radii[Corner_BOTTOM_RIGHT] + spread },
                .shadow_standard_deviation = 0.5f * box->style.shadow_blur_radius * scale,
            };
            base_gpu_draw_rectangle(platform, &shadow);
        }

        if (draw == Base_UI_Draw_CUSTOM && base_ui_custom_draw_function != 0) base_ui_custom_draw_function(platform, box, box_rectangle, clip);

        // TODO(felix): Draw focus as a soft blue glow outside the control that fades in, replacing the solid ring.
        bool draws_own_focus_ring =draw == Base_UI_Draw_SLIDER || draw == Base_UI_Draw_RADIO_BUTTON || draw == Base_UI_Draw_SWITCH;
        bool is_focused = !!(box->flags & ui_Flag_FOCUSED) && platform->frame.window_is_focused;
        bool shows_focus_ring = is_focused && !draws_own_focus_ring;
        bool is_disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
        u32 text_color = is_disabled ? base_ui_theme->colors.disabled_text_color : box->style.fg_color;
        bool draw_background = !!(box->flags & ui_Flag_DRAW_BACKGROUND);
        bool draw_border = !!(box->flags & ui_Flag_DRAW_BORDER) || shows_focus_ring;
        u32 box_border_color = shows_focus_ring ? base_ui_theme->colors.focus_ring_color : box->style.border_color;
        f32 box_border_width = (shows_focus_ring ? base_ui_theme->metrics.focus_ring_width : box->style.border_width) * scale;

        if (draw == Base_UI_Draw_LIST_ROWS_STRIPED) {
            u32 row_count = (u32)((box->user_data >> 8) & 1);
            f32 stripe_top = box_rectangle.y;
            f32 stripe_height = roundf(base_ui_theme->metrics.list_stripe_height * scale);
            for (ui_Box *row = box->first_child; row != 0; row = row->next_sibling) {
                if (!(row->flags & ui_Flag_FLOATING)) {
                    row_count += 1;
                    stripe_top = roundf(scale * (row->rectangle.position[ui_Y] + row->rectangle.size[ui_Y]));
                    stripe_height = roundf(scale * row->rectangle.size[ui_Y]);
                }
            }
            u32 stripe_color = base_ui_theme->colors.list_stripe_color;
            for (u32 row = row_count; stripe_height > 0 && stripe_top < box_rectangle.w; row += 1) {
                if (row & 1) {
                    Rectangle_Draw stripe = {
                        .rectangle = { .x = box_rectangle.x, .y = stripe_top, .z = box_rectangle.z, .w = stripe_top + stripe_height },
                        .clip = clip,
                        .background_colors = { stripe_color, stripe_color, stripe_color, stripe_color },
                    };
                    base_gpu_draw_rectangle(platform, &stripe);
                }
                stripe_top += stripe_height;
            }
        }
        if (draw_background || draw_border) {
            u32 background_color = draw_background ? box->style.bg_color : 0;
            Rectangle_Draw background = {
                .rectangle = box_rectangle,
                .clip = clip,
                .background_colors = { background_color, background_color, background_color, background_color },
                .border_color = box_border_color,
                .border_width = draw_border ? box_border_width : 0,
                .corner_radii = { corner_radii[Corner_TOP_LEFT], corner_radii[Corner_TOP_RIGHT], corner_radii[Corner_BOTTOM_LEFT], corner_radii[Corner_BOTTOM_RIGHT] },
            };

            // TODO(felix): Background blur.
            if (draw == Base_UI_Draw_SEGMENT) {
                if (box->previous_sibling != 0) background.corner_radii[Corner_TOP_LEFT] = background.corner_radii[Corner_BOTTOM_LEFT] = 0;
                if (box->next_sibling != 0) background.corner_radii[Corner_TOP_RIGHT] = background.corner_radii[Corner_BOTTOM_RIGHT] = 0;
            }

            bool background_is_visible = (background_color & 0xff) != 0;
            bool has_vertical_gradient = background_is_visible && (box->flags & ui_Flag_CLICKABLE) && draw != Base_UI_Draw_GRADIENT;
            bool is_pushed_in = draw == Base_UI_Draw_SEGMENT && ((box->user_data >> 8) & 1);
            bool has_textured_bezel = !!((box->user_data >> 63) & 1);
            const Base_UI_Material *control_material = &base_ui_theme->materials.control;
            const Base_UI_Material_Colors *control_material_colors = &base_ui_theme->colors.materials.control;
            bool has_textured_colors = (base_ui_theme->colors.textured_top_color & 0xff) != 0;
            bool draws_textured_colors = has_vertical_gradient && has_textured_bezel && has_textured_colors && !is_pushed_in && !is_disabled;
            bool draws_highlight_below = draws_textured_colors && (base_ui_theme->colors.textured_highlight_below_color & 0xff) != 0;
            if (draws_highlight_below) {
                f32 line = roundf(MAX(1.f, scale));
                Rectangle_Draw highlight = {
                    .rectangle = { .x = box_rectangle.x, .y = box_rectangle.y + line, .z = box_rectangle.z, .w = box_rectangle.w + line },
                    .clip = clip,
                    .background_colors = { base_ui_theme->colors.textured_highlight_below_color, base_ui_theme->colors.textured_highlight_below_color, base_ui_theme->colors.textured_highlight_below_color, base_ui_theme->colors.textured_highlight_below_color },
                    .corner_radii = { background.corner_radii[Corner_TOP_LEFT], background.corner_radii[Corner_TOP_RIGHT], background.corner_radii[Corner_BOTTOM_LEFT], background.corner_radii[Corner_BOTTOM_RIGHT] },
                };
                base_gpu_draw_rectangle(platform, &highlight);
            }
            if (has_vertical_gradient) {
                f32 gradient_lightness_change = has_textured_bezel ? 0.1f : 0.03f;
                if (is_pushed_in) gradient_lightness_change = has_textured_bezel ? -0.1f : -0.06f;
                calc_V4 top_oklch = {0};
                colour_oklch_from_packed(background_color, &top_oklch.x);
                calc_V4 bottom_oklch = top_oklch;
                top_oklch.x += gradient_lightness_change;
                bottom_oklch.x -= gradient_lightness_change;
                u32 top_color = colour_packed_from_oklch(&top_oklch.x);
                u32 bottom_color = colour_packed_from_oklch(&bottom_oklch.x);
                if (draws_textured_colors) {
                    f32 pressed_darkening = (box->flags & ui_Flag_HELD_OVER) ? 0.18f : 0;
                    top_color = colour_darkened(base_ui_theme->colors.textured_top_color, pressed_darkening);
                    bottom_color = colour_darkened(base_ui_theme->colors.textured_bottom_color, pressed_darkening);
                }
                background.background_colors[Corner_TOP_LEFT] = top_color;
                background.background_colors[Corner_TOP_RIGHT] = top_color;
                background.background_colors[Corner_BOTTOM_LEFT] = bottom_color;
                background.background_colors[Corner_BOTTOM_RIGHT] = bottom_color;
            }

            if (draw == Base_UI_Draw_TAB_VIEW && box->first_child != 0) {
                ui_Rectangle tabs = box->first_child->rectangle;
                background.rectangle.y = roundf(scale * (tabs.position[ui_Y] + 0.5f * tabs.size[ui_Y]));
            }

            if (draw == Base_UI_Draw_GRADIENT) {
                u32 end_color = (u32)(box->user_data >> 32);
                bool is_vertical = ((box->user_data >> 8) & 1) == ui_Y;
                background.background_colors[is_vertical ? Corner_BOTTOM_LEFT : Corner_TOP_RIGHT] = end_color;
                background.background_colors[Corner_BOTTOM_RIGHT] = end_color;
            }

            if (draw == Base_UI_Draw_SEPARATOR_ETCHED) {
                u32 light_color = (u32)(box->user_data >> 32);
                Rectangle_Draw light_line = background;
                for (int corner = 0; corner < Corner_COUNT; corner += 1) light_line.background_colors[corner] = light_color;

                bool is_horizontal = box_rectangle.z - box_rectangle.x >= box_rectangle.w - box_rectangle.y;
                if (is_horizontal) {
                    f32 middle = roundf(0.5f * (box_rectangle.y + box_rectangle.w));
                    background.rectangle.w = middle;
                    light_line.rectangle.y = middle;
                } else {
                    f32 middle = roundf(0.5f * (box_rectangle.x + box_rectangle.z));
                    background.rectangle.z = middle;
                    light_line.rectangle.x = middle;
                }
                base_gpu_draw_rectangle(platform, &light_line);
            }

            Base_UI_Material_Part material_part = (Base_UI_Material_Part)((box->user_data >> 48) & 0xff);
            bool user_data_can_hold_part = draw != Base_UI_Draw_GRADIENT && draw != Base_UI_Draw_PROGRESS_BAR && draw != Base_UI_Draw_SEPARATOR_ETCHED;
            bool is_opaque_menu = material_part == Base_UI_Material_Part_MENU && base_ui_theme->materials.menu.opacity >= 1.f;
            bool draws_material = user_data_can_hold_part && material_part != Base_UI_Material_Part_NONE && background_is_visible && !is_disabled && !is_opaque_menu;
            if (draws_material) {
                const Base_UI_Material *material = control_material;
                const Base_UI_Material_Colors *material_colors = control_material_colors;
                if (material_part == Base_UI_Material_Part_SCROLL_THUMB) { material = &base_ui_theme->materials.scroll_bar; material_colors = &base_ui_theme->colors.materials.scroll_bar; }
                if (material_part == Base_UI_Material_Part_INSET) { material = &base_ui_theme->materials.inset; material_colors = &base_ui_theme->colors.materials.inset; }
                if (material_part == Base_UI_Material_Part_INSET_TEXTURED) { material = &base_ui_theme->materials.textured_inset; material_colors = &base_ui_theme->colors.materials.textured_inset; }
                if (material_part == Base_UI_Material_Part_SELECTION) { material = &base_ui_theme->materials.selection; material_colors = &base_ui_theme->colors.materials.selection; }
                if (material_part == Base_UI_Material_Part_PANEL) { material = &base_ui_theme->materials.panel; material_colors = &base_ui_theme->colors.materials.panel; }
                if (material_part == Base_UI_Material_Part_MENU) { material = &base_ui_theme->materials.menu; material_colors = &base_ui_theme->colors.materials.menu; }
                if (material_part == Base_UI_Material_Part_SCROLL_TROUGH) { material = &base_ui_theme->materials.scroll_trough; material_colors = &base_ui_theme->colors.materials.scroll_trough; }
                if (material_part == Base_UI_Material_Part_SCROLL_ARROW) { material = &base_ui_theme->materials.scroll_arrow; material_colors = &base_ui_theme->colors.materials.scroll_arrow; }
                bool press_shows_selection = draw == Base_UI_Draw_SEGMENT || material_part == Base_UI_Material_Part_SELECTION;
                bool press_shows_nothing = draw == Base_UI_Draw_STEPPER || material_part == Base_UI_Material_Part_SCROLL_TROUGH;
                bool is_held_scroll_thumb = material_part == Base_UI_Material_Part_SCROLL_THUMB && !!(box->flags & ui_Flag_HELD_LEFT);
                bool is_held_over = !!(box->flags & ui_Flag_HELD_OVER) && !press_shows_nothing && !press_shows_selection;
                bool is_pressed = is_held_over || is_held_scroll_thumb;
                bool is_hovered = !!(box->flags & ui_Flag_HOVERED);
                bool is_accent = material_part == Base_UI_Material_Part_ACCENT || material_part == Base_UI_Material_Part_ACCENT_PULSING || material_part == Base_UI_Material_Part_SELECTION;
                bool uses_box_colors = material_part == Base_UI_Material_Part_BOX_COLOR;
                u32 base_color = material_colors->neutral_color;
                u32 border_top_color = material_colors->neutral_border_top_color;
                u32 border_bottom_color = material_colors->neutral_border_bottom_color;
                if (material_part == Base_UI_Material_Part_NEUTRAL && is_pressed && material->press_turns_accent > 0) base_color = colour_mixed(base_color, material_colors->accent_color, material->press_turns_accent);
                if (is_accent) {
                    base_color = material_colors->accent_color;
                    border_top_color = material_colors->accent_border_top_color;
                    border_bottom_color = material_colors->accent_border_bottom_color;
                }
                if (material_part == Base_UI_Material_Part_ACCENT_PULSING && !is_pressed) {
                    f32 pulse = animate_pulse(base_ui__default_button_pulse_phase) * material->default_pulse;
                    base_color = colour_mixed(base_color, 0xffffffff, base_ui__default_button_pulse_lightening * pulse);
                }
                if (uses_box_colors) {
                    base_color = box->style.bg_color;
                    border_top_color = border_bottom_color = box->style.border_color;
                }
                if (material_part == Base_UI_Material_Part_MENU) {
                    base_color = box->style.bg_color;
                    border_top_color = border_bottom_color = box->style.border_color;
                }
                if (material_part == Base_UI_Material_Part_SCROLL_THUMB) {
                    base_color = base_ui_theme->colors.scroll_bar_thumb_color;
                    border_top_color = border_bottom_color = base_ui_theme->colors.scroll_bar_thumb_border_color;
                }

                f32 width = box_rectangle.z - box_rectangle.x;
                f32 height = box_rectangle.w - box_rectangle.y;
                f32 half_short_side = 0.5f * MIN(width, height);
                f32 material_radius = control_material->corner_radius > 0 ? MIN(control_material->corner_radius * scale, half_short_side) : half_short_side;
                bool has_textured_popup_radius = draw == Base_UI_Draw_POPUP_BUTTON && control_material->corner_radius <= 0 && has_textured_colors;
                if (has_textured_popup_radius) material_radius = 4.f * scale;
                bool is_pushed_in_part = material_part == Base_UI_Material_Part_INSET || material_part == Base_UI_Material_Part_INSET_TEXTURED;
                bool is_pull_down_shape = draw == Base_UI_Draw_POPUP_BUTTON && ((box->user_data >> 8) & 1);
                bool follows_material_radius = !is_pull_down_shape && (material_part == Base_UI_Material_Part_NEUTRAL || is_pushed_in_part || (is_accent && material_part != Base_UI_Material_Part_SELECTION));
                Base_UI_Material_Draw material_draw = {
                    .rectangle = background.rectangle,
                    .clip = clip,
                    .base_color = base_color,
                    .border_top_color = border_top_color,
                    .border_bottom_color = border_bottom_color,
                    .border_strength = draw_border ? 1.f : 0,
                    .hover = is_hovered ? 1.f : 0,
                    .press = is_pressed ? 1.f : 0,
                    .is_lit_from_left = (material_part == Base_UI_Material_Part_SCROLL_THUMB && height > width) || !!((box->user_data >> 56) & 1),
                    .is_accent = is_accent || material_part == Base_UI_Material_Part_BOX_COLOR,
                    .material = material,
                };
                for (int corner = 0; corner < Corner_COUNT; corner += 1) {
                    f32 box_corner_radius = background.corner_radii[corner];
                    material_draw.corner_radii[corner] = follows_material_radius && box_corner_radius > 0 ? MAX(box_corner_radius, material_radius) : box_corner_radius;
                }
                bool has_selection_margin = material_part == Base_UI_Material_Part_SELECTION && material->selection_margin > 0;
                if (has_selection_margin) {
                    f32 margin = roundf(material->selection_margin * scale);
                    material_draw.rectangle.x += margin;
                    material_draw.rectangle.z -= margin;
                    f32 selection_radius = MIN(material->corner_radius * scale, 0.5f * (material_draw.rectangle.w - material_draw.rectangle.y));
                    for (int corner = 0; corner < Corner_COUNT; corner += 1) material_draw.corner_radii[corner] = selection_radius;
                }
                u32 material_highlight_top_color = base_ui_theme->colors.material_highlight_top_color;
                bool is_lit_inside_frame = (material_highlight_top_color & 0xff) != 0 && draw == Base_UI_Draw_SEGMENT && (material_part == Base_UI_Material_Part_NEUTRAL || material_part == Base_UI_Material_Part_INSET);
                bool keeps_frame = is_lit_inside_frame && material_part == Base_UI_Material_Part_INSET;
                if (keeps_frame) material_draw.border_strength = 0;
                base_ui__draw_material(platform, &material_draw, scale);
                f32 frame_line = roundf(MAX(material->border_width * scale, 1.f));
                if (keeps_frame) {
                    const Base_UI_Material_Colors *frame_colors = &base_ui_theme->colors.materials.control;
                    Rectangle_Clip frame_clip = clip;
                    if (box->previous_sibling != 0) frame_clip.rectangle.x = MAX(frame_clip.rectangle.x, box_rectangle.x + frame_line);
                    if (box->next_sibling != 0) frame_clip.rectangle.z = MIN(frame_clip.rectangle.z, box_rectangle.z - frame_line);
                    Rectangle_Draw frame = {
                        .rectangle = material_draw.rectangle,
                        .clip = frame_clip,
                        .border_color = frame_colors->neutral_border_bottom_color,
                        .border_width = frame_line,
                        .corner_radii = { material_draw.corner_radii[Corner_TOP_LEFT], material_draw.corner_radii[Corner_TOP_RIGHT], material_draw.corner_radii[Corner_BOTTOM_LEFT], material_draw.corner_radii[Corner_BOTTOM_RIGHT] },
                    };
                    base_gpu_draw_rectangle(platform, &frame);
                    frame.clip.rectangle.w = MIN(frame.clip.rectangle.w, material_draw.rectangle.y + frame_line);
                    frame.border_color = frame_colors->neutral_border_top_color;
                    base_gpu_draw_rectangle(platform, &frame);
                }
                if (is_lit_inside_frame) {
                    calc_V4 inside_frame = material_draw.rectangle;
                    inside_frame.y += frame_line;
                    base_ui__highlight_top_draw(platform, inside_frame, material_draw.corner_radii, clip, base_color, material_highlight_top_color, scale);
                }
                if (shows_focus_ring) {
                    Rectangle_Draw ring = background;
                    for (int corner = 0; corner < Corner_COUNT; corner += 1) {
                        ring.background_colors[corner] = 0;
                        ring.corner_radii[corner] = material_draw.corner_radii[corner];
                    }
                    base_gpu_draw_rectangle(platform, &ring);
                }
            } else {
                base_gpu_draw_rectangle(platform, &background);
            }

            u32 highlight_top_color = base_ui_theme->colors.textured_highlight_top_color;
            bool draws_highlight_top = draws_textured_colors && (highlight_top_color & 0xff) != 0;
            if (draws_highlight_top) base_ui__highlight_top_draw(platform, box_rectangle, background.corner_radii, clip, background.background_colors[Corner_TOP_LEFT], highlight_top_color, scale);

            bool is_textured_divider = draws_textured_colors && control_material->divider_inset > 0;
            ui_Box *previous = box->previous_sibling;
            Base_UI_Material_Part previous_part = previous != 0 ? (Base_UI_Material_Part)((previous->user_data >> 48) & 0xff) : Base_UI_Material_Part_NONE;
            bool previous_is_pushed_in = draw == Base_UI_Draw_SEGMENT && previous != 0 && (previous->user_data & 0xff) == Base_UI_Draw_SEGMENT && (previous_part == Base_UI_Material_Part_INSET || previous_part == Base_UI_Material_Part_INSET_TEXTURED);
            bool previous_is_segment = draw == Base_UI_Draw_SEGMENT && previous != 0 && (previous->user_data & 0xff) == Base_UI_Draw_SEGMENT;
            bool previous_is_focused = previous_is_segment && !!(previous->flags & ui_Flag_FOCUSED) && platform->frame.window_is_focused;
            u32 previous_border_color = previous_is_focused ? base_ui_theme->colors.focus_ring_color : (previous_is_segment ? previous->style.border_color : 0);
            calc_V4 previous_border_oklch = {0};
            calc_V4 box_border_oklch = {0};
            colour_oklch_from_packed(previous_border_color, &previous_border_oklch.x);
            colour_oklch_from_packed(box_border_color, &box_border_oklch.x);
            bool previous_border_is_darker = previous_is_segment && previous_border_oklch.x < box_border_oklch.x;
            bool previous_owns_shared_border = previous_is_focused || (previous_border_is_darker && !shows_focus_ring && !is_pushed_in);
            bool previous_keeps_frame = previous_is_pushed_in && previous_part == Base_UI_Material_Part_INSET && (base_ui_theme->colors.material_highlight_top_color & 0xff) != 0;
            if (previous_keeps_frame) {
                f32 line = roundf(MAX(base_ui_theme->materials.inset.border_width * scale, 1.f));
                u32 previous_body_color = base_ui_theme->colors.materials.inset.neutral_color;
                Rectangle_Draw covered_side = {
                    .rectangle = { .x = box_rectangle.x, .y = box_rectangle.y + line, .z = box_rectangle.x + line, .w = box_rectangle.w - line },
                    .clip = clip,
                    .background_colors = { previous_body_color, previous_body_color, previous_body_color, previous_body_color },
                };
                base_gpu_draw_rectangle(platform, &covered_side);
            } else if (previous_is_pushed_in) {
                const Base_UI_Material *previous_material = previous_part == Base_UI_Material_Part_INSET ? &base_ui_theme->materials.inset : &base_ui_theme->materials.textured_inset;
                const Base_UI_Material_Colors *previous_material_colors = previous_part == Base_UI_Material_Part_INSET ? &base_ui_theme->colors.materials.inset : &base_ui_theme->colors.materials.textured_inset;
                f32 line = roundf(MAX(previous_material->border_width * scale, 1.f));
                Rectangle_Draw shared_border = {
                    .rectangle = { .x = box_rectangle.x, .y = box_rectangle.y, .z = box_rectangle.x + line, .w = box_rectangle.w },
                    .clip = clip,
                    .background_colors = { previous_material_colors->neutral_border_top_color, previous_material_colors->neutral_border_top_color, previous_material_colors->neutral_border_bottom_color, previous_material_colors->neutral_border_bottom_color },
                };
                base_gpu_draw_rectangle(platform, &shared_border);
            } else if (previous_is_segment && is_textured_divider) {
                f32 line = roundf(MAX(1.f, scale));
                f32 inset = roundf(control_material->divider_inset * scale);
                Rectangle_Draw covered_border = {
                    .rectangle = { .x = box_rectangle.x, .y = box_rectangle.y + line, .z = box_rectangle.x + line, .w = box_rectangle.w - line },
                    .clip = clip,
                    .background_colors = { background.background_colors[Corner_TOP_LEFT], background.background_colors[Corner_TOP_LEFT], background.background_colors[Corner_BOTTOM_LEFT], background.background_colors[Corner_BOTTOM_LEFT] },
                };
                base_gpu_draw_rectangle(platform, &covered_border);
                u32 divider_color = base_ui_theme->colors.segment_divider_color;
                Rectangle_Draw divider = {
                    .rectangle = { .x = box_rectangle.x, .y = box_rectangle.y + inset, .z = box_rectangle.x + line, .w = box_rectangle.w - inset },
                    .clip = clip,
                    .background_colors = { divider_color, divider_color, divider_color, divider_color },
                };
                base_gpu_draw_rectangle(platform, &divider);
            } else if (previous_owns_shared_border) {
                u32 shared_border_color = previous_border_color;
                f32 shared_border_width = roundf(previous->style.border_width * scale);
                Rectangle_Draw shared_border = {
                    .rectangle = { .x = box_rectangle.x, .y = box_rectangle.y, .z = box_rectangle.x + shared_border_width, .w = box_rectangle.w },
                    .clip = clip,
                    .background_colors = { shared_border_color, shared_border_color, shared_border_color, shared_border_color },
                };
                base_gpu_draw_rectangle(platform, &shared_border);
            }
        }

        if (draw == Base_UI_Draw_ICON) {
            Icon_Id icon = (Icon_Id)((box->user_data >> 8) & 0xffff);
            f32 turns = (f32)((box->user_data >> 32) & 0xffff) / 65536.f;
            bool embossed = !!((box->user_data >> 24) & 1);
            calc_V4 inside = {
                .x = box_rectangle.x + roundf(box->style.padding[ui_Side_LEFT] * scale),
                .y = box_rectangle.y + roundf(box->style.padding[ui_Side_TOP] * scale),
                .z = box_rectangle.z - roundf(box->style.padding[ui_Side_RIGHT] * scale),
                .w = box_rectangle.w - roundf(box->style.padding[ui_Side_BOTTOM] * scale),
            };
            if (embossed) {
                f32 emboss_offset = roundf(MAX(1.f, scale));
                base_gpu_draw_icon(platform, icon, turns, (calc_V4){
                    .x = inside.x,
                    .y = inside.y + emboss_offset,
                    .z = inside.z,
                    .w = inside.w + emboss_offset,
                }, base_ui__emboss_color(text_color, base_ui_theme->colors.emboss_highlight_color), clip, 0);
            }
            base_gpu_draw_icon(platform, icon, turns, inside, text_color, clip, 0);
        }

        if (draw == Base_UI_Draw_PROGRESS_BAR) {
            bool is_indeterminate = !!((box->user_data >> 8) & 1);
            f32 fraction = (f32)((box->user_data >> 16) & 0xffff) / 65535.f;
            f32 stripe_phase = (f32)((f64)(u32)(box->user_data >> 32) / 4294967296.0);
            f32 bar_radius = roundf(base_ui_theme->metrics.progress_bar_radius * scale);
            f32 border = MAX(1.f, roundf(scale));
            Rectangle_Draw track = {
                .rectangle = box_rectangle,
                .clip = clip,
                .background_colors = { base_ui_theme->colors.progress_track_top_color, base_ui_theme->colors.progress_track_top_color, base_ui_theme->colors.progress_track_bottom_color, base_ui_theme->colors.progress_track_bottom_color },
                .border_color = base_ui_theme->colors.progress_track_border_color,
                .border_width = border,
                .corner_radii = { bar_radius, bar_radius, bar_radius, bar_radius },
            };
            base_gpu_draw_rectangle(platform, &track);

            calc_V4 inside = { .x = box_rectangle.x + border, .y = box_rectangle.y + border, .z = box_rectangle.z - border, .w = box_rectangle.w - border };
            f32 inside_radius = MAX(bar_radius - border, 0);
            if (is_indeterminate) {
                GPU_Shader stripe_shader_source = {
                    .fragment_source = S(STRINGIFY(
                        layout(std140) uniform gpu_arguments { vec4 size_phase_radius; vec4 light_color; vec4 dark_color; };
                        void main() {
                            vec2 size = size_phase_radius.xy;
                            vec2 pixel = gpu_uv * size;
                            float radius = size_phase_radius.w;
                            vec2 nearest_inside = clamp(pixel, vec2(radius), size - vec2(radius));
                            float coverage = clamp(0.5 - (length(pixel - nearest_inside) - radius), 0.0, 1.0);
                            float period = 1.6 * size.y;
                            float phase = fract((pixel.x + pixel.y) / period - size_phase_radius.z);
                            float edge = 1.0 / period;
                            float darkness = smoothstep(0.0, edge, phase) * (1.0 - smoothstep(0.5, 0.5 + edge, phase));
                            vec4 color = mix(light_color, dark_color, darkness);
                            float shade = 1.0 - 0.15 * gpu_uv.y;
                            gpu_color_out = vec4(color.rgb * shade, 1.0) * coverage;
                        }
                    )),
                };
                static struct { GPU_Shader_Id id; u64 frame_id; } stripe_shader_cache;
                assert(platform->frame.id != 0);
                if (stripe_shader_cache.frame_id != platform->frame.id) {
                    bool shader_ok = false;
                    stripe_shader_cache.id = gpu_shader_id(platform, &stripe_shader_source, &shader_ok);
                    ensure(shader_ok);
                    stripe_shader_cache.frame_id = platform->frame.id;
                }
                GPU_Shader_Id stripe_shader = stripe_shader_cache.id;
                typedef struct { calc_V4 size_phase_radius; calc_V4 light_color; calc_V4 dark_color; } Stripe_Arguments;
                Stripe_Arguments stripe_arguments = {
                    .size_phase_radius = { .x = inside.z - inside.x, .y = inside.w - inside.y, .z = stripe_phase, .w = inside_radius },
                };
                colour_float_from_packed(base_ui_theme->colors.progress_stripe_light_color, &stripe_arguments.light_color.x);
                colour_float_from_packed(base_ui_theme->colors.progress_stripe_dark_color, &stripe_arguments.dark_color.x);
                GPU_Draw stripes = {
                    .target = platform->gpu_draw_target,
                    .clip = clip.rectangle,
                    .shader = stripe_shader,
                    .rectangle = inside,
                    .arguments = gpu_arguments(stripe_arguments),
                    .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
                };
                gpu_draw(platform, &stripes);
            }
            bool draws_fill = !is_indeterminate && fraction > 0;
            if (draws_fill) {
                f32 fill_right = inside.x + roundf(fraction * (inside.z - inside.x));
                const Base_UI_Material *material = &base_ui_theme->materials.control;
                const Base_UI_Material_Colors *material_colors = &base_ui_theme->colors.materials.control;
                Base_UI_Material_Draw fill = {
                    .rectangle = { .x = inside.x, .y = inside.y, .z = fill_right, .w = inside.w },
                    .clip = clip,
                    .corner_radii = { inside_radius, inside_radius, inside_radius, inside_radius },
                    .base_color = material_colors->accent_color,
                    .border_top_color = material_colors->accent_border_top_color,
                    .border_bottom_color = material_colors->accent_border_bottom_color,
                    .is_accent = true,
                    .material = material,
                };
                base_ui__draw_material(platform, &fill, scale);
            }
        }

        if (draw == Base_UI_Draw_POPUP_BUTTON) {
            const Base_UI_Material *material = &base_ui_theme->materials.control;
            const Base_UI_Material_Colors *material_colors = &base_ui_theme->colors.materials.control;
            bool is_pull_down_button = !!((box->user_data >> 8) & 1);
            bool has_cap = material->popup_cap != Base_UI_Popup_Cap_NONE && ((box->user_data >> 48) & 0xff) != 0 && !is_disabled && !is_pull_down_button && (box->flags & ui_Flag_DRAW_BACKGROUND);
            if (has_cap) {
                bool is_flush = material->popup_cap == Base_UI_Popup_Cap_ACCENT_FLUSH;
                f32 cap_width = roundf(base_ui_theme->metrics.popup_cap_width * scale);
                f32 inset = is_flush ? 0 : roundf(base_ui_theme->metrics.popup_cap_inset * scale);
                Rectangle_Clip cap_clip = clip;
                cap_clip.rectangle.x = MAX(cap_clip.rectangle.x, box_rectangle.z - cap_width);
                f32 cap_radius = is_flush ? MAX(roundf(box->style.border_radius * scale), 4.f * scale) : 0.5f * (box_rectangle.w - box_rectangle.y) - inset;
                Base_UI_Material cap_material = *material;
                cap_material.shadow = 0;
                cap_material.coloured_shadow = 0;
                Base_UI_Material_Draw cap = {
                    .rectangle = { .x = is_flush ? box_rectangle.x : box_rectangle.z - cap_width + inset, .y = box_rectangle.y + inset, .z = box_rectangle.z - inset, .w = box_rectangle.w - inset },
                    .clip = cap_clip,
                    .corner_radii = { cap_radius, cap_radius, cap_radius, cap_radius },
                    .base_color = material_colors->accent_color,
                    .border_top_color = material_colors->accent_border_top_color,
                    .border_bottom_color = material_colors->accent_border_bottom_color,
                    .border_strength = 1.f,
                    .press = (box->flags & ui_Flag_HELD_OVER) ? 1.f : 0,
                    .is_accent = true,
                    .material = &cap_material,
                };
                base_ui__draw_material(platform, &cap, scale);
                text_color = base_ui_theme->colors.accent_text_color;
            }
            bool is_pull_down = !!((box->user_data >> 8) & 1);
            f32 width = roundf((is_pull_down ? base_ui_theme->metrics.pull_down_arrow_width : base_ui_theme->metrics.popup_arrow_width) * scale);
            f32 arrow_height = roundf((is_pull_down ? base_ui_theme->metrics.pull_down_arrow_height : base_ui_theme->metrics.popup_arrow_height) * scale);
            f32 gap = roundf(base_ui_theme->metrics.popup_arrow_gap * scale);
            f32 height = is_pull_down ? arrow_height : 2.f * arrow_height + gap;
            f32 cap_width = MIN(box->style.padding[ui_Side_RIGHT], base_ui_theme->metrics.popup_arrow_area_width) * scale;
            f32 left = roundf(box_rectangle.z - 0.5f * (cap_width + width));
            bool arrows_at_left = !!((box->user_data >> 9) & 1);
            if (arrows_at_left) left = box_rectangle.x + roundf(base_ui_theme->metrics.popup_arrow_inset_when_left * scale);

            f32 top = roundf(0.5f * (box_rectangle.y + box_rectangle.w - height));
            if (!is_pull_down) base_gpu_draw_icon(platform, base_ui_icons.triangle, 0, (calc_V4){
                .x = left,
                .y = top,
                .z = left + width,
                .w = top + arrow_height,
            }, text_color, clip, 0);

            f32 down_top = top + height - arrow_height;
            base_gpu_draw_icon(platform, base_ui_icons.triangle, 0.5f, (calc_V4){
                .x = left,
                .y = down_top,
                .z = left + width,
                .w = down_top + arrow_height,
            }, text_color, clip, 0);
        }

        if (draw == Base_UI_Draw_STEPPER) {
            bool up_is_pressed = !!((box->user_data >> 8) & 1);
            bool down_is_pressed = !!((box->user_data >> 9) & 1);
            f32 line = roundf(MAX(1.f, scale));
            f32 middle = roundf(0.5f * (box_rectangle.y + box_rectangle.w));
            for (int half = 0; half < 2; half += 1) {
                bool is_up = half == 0;
                bool is_pressed = is_up ? up_is_pressed : down_is_pressed;
                if (is_pressed) {
                    const Base_UI_Material *material = &base_ui_theme->materials.control;
                    const Base_UI_Material_Colors *material_colors = &base_ui_theme->colors.materials.control;
                    Rectangle_Clip half_clip = clip;
                    if (is_up) half_clip.rectangle.w = MIN(half_clip.rectangle.w, middle);
                    else half_clip.rectangle.y = MAX(half_clip.rectangle.y, middle);
                    f32 half_radius = MAX(roundf(box->style.border_radius * scale), material->corner_radius > 0 ? material->corner_radius * scale : 0.5f * (box_rectangle.z - box_rectangle.x));
                    Base_UI_Material_Draw pressed_half = {
                        .rectangle = box_rectangle,
                        .clip = half_clip,
                        .corner_radii = { half_radius, half_radius, half_radius, half_radius },
                        .base_color = material_colors->neutral_color,
                        .border_top_color = material_colors->neutral_border_top_color,
                        .border_bottom_color = material_colors->neutral_border_bottom_color,
                        .border_strength = 1.f,
                        .press = 1.f,
                        .material = material,
                    };
                    base_ui__draw_material(platform, &pressed_half, scale);
                }
            }
            u32 divider_color = box->style.border_color;
            Rectangle_Draw divider = {
                .rectangle = { .x = box_rectangle.x, .y = middle, .z = box_rectangle.z, .w = middle + line },
                .clip = clip,
                .background_colors = { divider_color, divider_color, divider_color, divider_color },
            };
            base_gpu_draw_rectangle(platform, &divider);
            for (int half = 0; half < 2; half += 1) {
                f32 turns = half == 0 ? 0 : 0.5f;
                f32 width = roundf(base_ui_theme->metrics.stepper_arrow_width * scale);
                f32 height = roundf(base_ui_theme->metrics.stepper_arrow_height * scale);
                f32 half_top = half == 0 ? box_rectangle.y : middle;
                f32 half_bottom = half == 0 ? middle : box_rectangle.w;
                f32 left = roundf(0.5f * (box_rectangle.x + box_rectangle.z - width));
                f32 top = roundf(0.5f * (half_top + half_bottom - height));
                base_gpu_draw_icon(platform, base_ui_icons.triangle, turns, (calc_V4){ .x = left, .y = top, .z = left + width, .w = top + height }, text_color, clip, 0);
            }
        }

        if (draw == Base_UI_Draw_SLIDER) {
            f32 knob_fraction = (f32)((box->user_data >> 8) & 0xffff) / 65535.f;
            u32 tick_count = (u32)((box->user_data >> 24) & 0xff);
            bool is_pressed = !!(box->flags & ui_Flag_HELD_LEFT);
            f32 line = roundf(MAX(1.f, scale));
            f32 knob_size = roundf(base_ui_theme->metrics.slider_knob_size * scale);
            f32 track_height = roundf(base_ui_theme->metrics.slider_track_height * scale);
            f32 track_top = box_rectangle.y + roundf(0.5f * (knob_size - track_height));
            u32 track_top_color = is_disabled ? base_ui_theme->colors.slider_track_disabled_top_color : base_ui_theme->colors.slider_track_top_color;
            u32 track_bottom_color = is_disabled ? base_ui_theme->colors.slider_track_disabled_bottom_color : base_ui_theme->colors.slider_track_bottom_color;
            u32 track_border = is_disabled ? base_ui_theme->colors.slider_track_border_disabled_color : base_ui_theme->colors.slider_track_border_color;
            f32 track_border_width = MAX(1.f, roundf(base_ui_theme->metrics.slider_track_border_width * scale));
            Rectangle_Draw track = {
                .rectangle = { .x = box_rectangle.x, .y = track_top, .z = box_rectangle.z, .w = track_top + track_height },
                .clip = clip,
                .background_colors = { track_top_color, track_top_color, track_bottom_color, track_bottom_color },
                .border_color = track_border,
                .border_width = track_border_width,
                .corner_radii = { 0.5f * track_height, 0.5f * track_height, 0.5f * track_height, 0.5f * track_height },
            };
            base_gpu_draw_rectangle(platform, &track);
            if (!is_disabled) {
                Rectangle_Draw track_shadow = track;
                for (int corner = 0; corner < Corner_COUNT; corner += 1) track_shadow.background_colors[corner] = 0;
                track_shadow.border_color = base_ui_theme->colors.slider_track_shadow_color;
                track_shadow.clip.rectangle.w = MIN(track_shadow.clip.rectangle.w, track_top + 0.5f * track_height);
                base_gpu_draw_rectangle(platform, &track_shadow);
            }

            f32 travel = box_rectangle.z - box_rectangle.x - knob_size;
            if (tick_count >= 2) {
                u32 tick_color = is_disabled ? base_ui_theme->colors.slider_tick_disabled_color : base_ui_theme->colors.slider_tick_color;
                f32 tick_top = box_rectangle.y + knob_size + roundf(base_ui_theme->metrics.slider_tick_gap * scale);
                f32 tick_bottom = tick_top + roundf(base_ui_theme->metrics.slider_tick_length * scale);
                for (u32 tick = 0; tick < tick_count; tick += 1) {
                    f32 tick_x = roundf(box_rectangle.x + 0.5f * knob_size + travel * (f32)tick / (f32)(tick_count - 1) - 0.5f * line);
                    Rectangle_Draw tick_mark = {
                        .rectangle = { .x = tick_x, .y = tick_top, .z = tick_x + line, .w = tick_bottom },
                        .clip = clip,
                        .background_colors = { tick_color, tick_color, tick_color, tick_color },
                    };
                    base_gpu_draw_rectangle(platform, &tick_mark);
                }
            }

            f32 knob_left = roundf(box_rectangle.x + knob_fraction * travel);
            u32 knob_color = is_disabled ? base_ui_theme->colors.control_disabled_color : is_pressed ? base_ui_theme->colors.control_pressed_color : base_ui_theme->colors.control_color;
            bool has_pointed_knob = tick_count >= 2;
            if (has_pointed_knob) {
                f32 width = roundf(base_ui_theme->metrics.slider_pointed_knob_width * scale);
                f32 height = roundf(base_ui_theme->metrics.slider_pointed_knob_height * scale);
                f32 pointed_left = roundf(knob_left + 0.5f * (knob_size - width));
                f32 pointed_top = roundf(track_top + 0.5f * track_height - base_ui_theme->metrics.slider_pointed_knob_rise * scale);
                calc_V4 knob_rectangle = { .x = pointed_left, .y = pointed_top, .z = pointed_left + width, .w = pointed_top + height };
                if (is_focused) {
                    f32 ring = roundf(base_ui_theme->metrics.focus_ring_width * scale);
                    base_gpu_draw_icon(platform, base_ui_icons.slider_knob_pointed_outline, 0, knob_rectangle, base_ui_theme->colors.focus_ring_color, clip, ring);
                }
                if (is_disabled) {
                    base_gpu_draw_icon(platform, base_ui_icons.slider_knob_pointed_outline, 0, knob_rectangle, base_ui_theme->colors.control_disabled_border_color, clip, 0);
                    base_gpu_draw_icon(platform, base_ui_icons.slider_knob_pointed, 0, knob_rectangle, knob_color, clip, 0);
                } else {
                    f32 knob_outline_width = 15.f;
                    f32 knob_outline_corner_radius = 2.5f;
                    f32 knob_outline_height = 17.f;
                    f32 knob_outline_point_height = 9.f;
                    f32 corner_radius = width * knob_outline_corner_radius / knob_outline_width;
                    const Base_UI_Material_Colors *material_colors = &base_ui_theme->colors.materials.control;
                    Base_UI_Material_Draw material_draw = {
                        .rectangle = knob_rectangle,
                        .clip = clip,
                        .corner_radii = { corner_radius, corner_radius, 0, 0 },
                        .base_color = material_colors->neutral_color,
                        .border_top_color = material_colors->neutral_border_top_color,
                        .border_bottom_color = material_colors->neutral_border_bottom_color,
                        .border_strength = 1.f,
                        .hover = (box->flags & ui_Flag_HOVERED) ? 1.f : 0,
                        .press = is_pressed ? 1.f : 0,
                        .bottom_point_height = height * knob_outline_point_height / knob_outline_height,
                        .material = &base_ui_theme->materials.control,
                    };
                    base_ui__draw_material(platform, &material_draw, scale);
                }
            }
            f32 knob_radius = 0.5f * knob_size;
            Rectangle_Draw knob = {
                .rectangle = { .x = knob_left, .y = box_rectangle.y, .z = knob_left + knob_size, .w = box_rectangle.y + knob_size },
                .clip = clip,
                .background_colors = { knob_color, knob_color, knob_color, knob_color },
                .border_color = is_focused ? base_ui_theme->colors.focus_ring_color : (is_disabled ? base_ui_theme->colors.control_disabled_border_color : base_ui_theme->colors.control_border_color),
                .border_width = is_focused ? roundf(base_ui_theme->metrics.focus_ring_width * scale) : line,
                .corner_radii = { knob_radius, knob_radius, knob_radius, knob_radius },
            };
            bool draws_material_knob = !has_pointed_knob && !is_disabled;
            if (draws_material_knob) {
                const Base_UI_Material *material = &base_ui_theme->materials.control;
                const Base_UI_Material_Colors *material_colors = &base_ui_theme->colors.materials.control;
                Base_UI_Material_Draw material_draw = {
                    .rectangle = knob.rectangle,
                    .clip = clip,
                    .corner_radii = { knob_radius, knob_radius, knob_radius, knob_radius },
                    .base_color = material_colors->neutral_color,
                    .border_top_color = material_colors->neutral_border_top_color,
                    .border_bottom_color = material_colors->neutral_border_bottom_color,
                    .border_strength = 1.f,
                    .hover = (box->flags & ui_Flag_HOVERED) ? 1.f : 0,
                    .press = is_pressed ? 1.f : 0,
                    .material = material,
                };
                base_ui__draw_material(platform, &material_draw, scale);
                if (is_focused) {
                    for (int corner = 0; corner < Corner_COUNT; corner += 1) knob.background_colors[corner] = 0;
                    base_gpu_draw_rectangle(platform, &knob);
                }
            } else if (!has_pointed_knob) base_gpu_draw_rectangle(platform, &knob);
        }

        if (draw == Base_UI_Draw_SPINNER) {
            u32 leading_spoke = (u32)((box->user_data >> 8) & 0xff);
            f32 alpha = (f32)(text_color & 0xff);
            for (u32 spoke = 0; spoke < BASE_UI_SPINNER_SPOKE_COUNT; spoke += 1) {
                u32 age = (leading_spoke + BASE_UI_SPINNER_SPOKE_COUNT - spoke) % BASE_UI_SPINNER_SPOKE_COUNT;
                f32 strength = MAX(1.f - (f32)age / (f32)BASE_UI_SPINNER_SPOKE_COUNT, 0.2f);
                u32 spoke_color = (text_color & 0xffffff00u) | (u32)(alpha * strength + 0.5f);
                f32 turns = (f32)spoke / (f32)BASE_UI_SPINNER_SPOKE_COUNT;
                base_gpu_draw_icon(platform, base_ui_icons.spinner_spoke, turns, box_rectangle, spoke_color, clip, 0);
            }
        }

        if (draw == Base_UI_Draw_SWITCH) {
            bool is_on = !!((box->user_data >> 8) & 1);
            f32 knob_fraction = (f32)((box->user_data >> 16) & 0xffff) / 65535.f;
            bool is_pressed = !!(box->flags & ui_Flag_HELD_LEFT);
            f32 line = roundf(MAX(1.f, scale));
            f32 ring_room = roundf(base_ui_theme->metrics.focus_ring_width * scale);
            calc_V4 track = { .x = box_rectangle.x + ring_room, .y = box_rectangle.y + ring_room, .z = box_rectangle.z - ring_room, .w = box_rectangle.w - ring_room };
            f32 track_radius = 0.5f * (track.w - track.y);
            const Base_UI_Material *material = &base_ui_theme->materials.control;
            const Base_UI_Material_Colors *material_colors = &base_ui_theme->colors.materials.control;
            u32 track_color = colour_mixed(base_ui_theme->colors.control_pressed_color, material_colors->accent_color, knob_fraction);
            if (is_disabled) {
                u32 disabled_color = is_on ? base_ui_theme->colors.selection_disabled_color : base_ui_theme->colors.control_disabled_color;
                Rectangle_Draw flat_track = {
                    .rectangle = track,
                    .clip = clip,
                    .background_colors = { disabled_color, disabled_color, disabled_color, disabled_color },
                    .border_color = is_on ? base_ui_theme->colors.selection_disabled_border_color : base_ui_theme->colors.control_disabled_border_color,
                    .border_width = line,
                    .corner_radii = { track_radius, track_radius, track_radius, track_radius },
                };
                base_gpu_draw_rectangle(platform, &flat_track);
            } else {
                Base_UI_Material_Draw track_draw = {
                    .rectangle = track,
                    .clip = clip,
                    .corner_radii = { track_radius, track_radius, track_radius, track_radius },
                    .base_color = track_color,
                    .border_top_color = colour_mixed(base_ui_theme->colors.indicator_border_top_color, base_ui_theme->colors.indicator_checked_border_top_color, knob_fraction),
                    .border_bottom_color = colour_mixed(base_ui_theme->colors.indicator_border_bottom_color, base_ui_theme->colors.indicator_checked_border_bottom_color, knob_fraction),
                    .border_strength = 1.f,
                    .is_accent = knob_fraction > 0.5f,
                    .material = material,
                };
                base_ui__draw_material(platform, &track_draw, scale);
            }

            f32 inset = roundf(base_ui_theme->metrics.switch_knob_inset * scale);
            f32 knob_size = track.w - track.y - 2.f * inset;
            f32 travel = track.z - track.x - 2.f * inset - knob_size;
            f32 knob_left = roundf(track.x + inset + knob_fraction * travel);
            f32 knob_top = track.y + inset;
            f32 knob_radius = 0.5f * knob_size;
            calc_V4 knob = { .x = knob_left, .y = knob_top, .z = knob_left + knob_size, .w = knob_top + knob_size };
            if (is_disabled) {
                u32 knob_color = base_ui_theme->colors.control_disabled_color;
                Rectangle_Draw flat_knob = {
                    .rectangle = knob,
                    .clip = clip,
                    .background_colors = { knob_color, knob_color, knob_color, knob_color },
                    .border_color = base_ui_theme->colors.control_disabled_border_color,
                    .border_width = line,
                    .corner_radii = { knob_radius, knob_radius, knob_radius, knob_radius },
                };
                base_gpu_draw_rectangle(platform, &flat_knob);
            } else {
                f32 dark_knob_lightening = 0.55f;
                u32 knob_color = base_ui_theme->is_dark ? colour_mixed(material_colors->neutral_color, base_ui_theme->colors.text_color, dark_knob_lightening) : material_colors->neutral_color;
                Base_UI_Material_Draw knob_draw = {
                    .rectangle = knob,
                    .clip = clip,
                    .corner_radii = { knob_radius, knob_radius, knob_radius, knob_radius },
                    .base_color = knob_color,
                    .border_top_color = material_colors->neutral_border_top_color,
                    .border_bottom_color = material_colors->neutral_border_bottom_color,
                    .border_strength = 1.f,
                    .hover = (box->flags & ui_Flag_HOVERED) ? 1.f : 0,
                    .press = is_pressed ? 1.f : 0,
                    .material = material,
                };
                base_ui__draw_material(platform, &knob_draw, scale);
            }

            if (is_focused) {
                f32 ring_width = roundf(base_ui_theme->metrics.focus_ring_width * scale);
                f32 ring_radius = track_radius + ring_width;
                Rectangle_Draw focus_ring = {
                    .rectangle = { .x = track.x - ring_width, .y = track.y - ring_width, .z = track.z + ring_width, .w = track.w + ring_width },
                    .clip = clip,
                    .border_color = base_ui_theme->colors.focus_ring_color,
                    .border_width = ring_width,
                    .corner_radii = { ring_radius, ring_radius, ring_radius, ring_radius },
                };
                base_gpu_draw_rectangle(platform, &focus_ring);
            }
        }

        if (draw == Base_UI_Draw_CHECKBOX || draw == Base_UI_Draw_RADIO_BUTTON) {
            bool is_radio_button = draw == Base_UI_Draw_RADIO_BUTTON;
            bool is_selected = !!((box->user_data >> 8) & 1);
            bool is_pressed = !!(box->flags & ui_Flag_HELD_OVER);
            bool label_is_below = is_radio_button && ((box->user_data >> 9) & 1);
            f32 line = roundf(MAX(1.f, scale));
            f32 size = roundf((is_radio_button ? base_ui_theme->metrics.radio_button_size : base_ui_theme->metrics.checkbox_size) * scale);
            f32 left = box_rectangle.x + roundf((is_radio_button ? base_ui_theme->metrics.radio_button_inset : base_ui_theme->metrics.focus_ring_width) * scale);
            f32 top = roundf(0.5f * (box_rectangle.y + box_rectangle.w - size));
            if (label_is_below) {
                left = roundf(0.5f * (box_rectangle.x + box_rectangle.z - size));
                top = box_rectangle.y + roundf(1.f * scale);
            }
            u32 fill_top_color = is_selected ? base_ui_theme->colors.indicator_checked_top_color : base_ui_theme->colors.control_color;
            u32 fill_bottom_color = is_selected ? base_ui_theme->colors.indicator_checked_bottom_color : base_ui_theme->colors.indicator_unchecked_bottom_color;
            if (is_pressed) {
                fill_top_color = is_selected ? base_ui_theme->colors.indicator_checked_pressed_top_color : base_ui_theme->colors.control_pressed_color;
                fill_bottom_color = is_selected ? base_ui_theme->colors.indicator_checked_pressed_bottom_color : base_ui_theme->colors.control_pressed_color;
            }
            u32 border_color = is_selected ? base_ui_theme->colors.indicator_checked_border_color : base_ui_theme->colors.indicator_border_color;
            if (is_disabled) {
                fill_top_color = fill_bottom_color = is_selected ? base_ui_theme->colors.selection_disabled_color : base_ui_theme->colors.control_disabled_color;
                border_color = is_selected ? base_ui_theme->colors.selection_disabled_border_color : base_ui_theme->colors.control_disabled_border_color;
            }
            f32 indicator_radius = is_radio_button ? 0.5f * size : base_ui_theme->metrics.checkbox_radius * scale;
            Rectangle_Draw indicator = {
                .rectangle = { .x = left, .y = top, .z = left + size, .w = top + size },
                .clip = clip,
                .background_colors = { fill_top_color, fill_top_color, fill_bottom_color, fill_bottom_color },
                .border_color = border_color,
                .border_width = line,
                .corner_radii = { indicator_radius, indicator_radius, indicator_radius, indicator_radius },
            };
            if (is_disabled) base_gpu_draw_rectangle(platform, &indicator);
            else {
                const Base_UI_Material *material = &base_ui_theme->materials.control;
                const Base_UI_Material_Colors *material_colors = &base_ui_theme->colors.materials.control;
                calc_V4 checked_oklch = {0};
                colour_oklch_from_packed(base_ui_theme->colors.indicator_checked_color, &checked_oklch.x);
                checked_oklch.x += material->checked_lightening * (1.f - checked_oklch.x);
                Base_UI_Material_Draw material_draw = {
                    .rectangle = indicator.rectangle,
                    .clip = clip,
                    .corner_radii = { indicator_radius, indicator_radius, indicator_radius, indicator_radius },
                    .base_color = is_selected ? colour_packed_from_oklch(&checked_oklch.x) : material_colors->neutral_color,
                    .border_top_color = is_selected ? base_ui_theme->colors.indicator_checked_border_top_color : base_ui_theme->colors.indicator_border_top_color,
                    .border_bottom_color = is_selected ? base_ui_theme->colors.indicator_checked_border_bottom_color : base_ui_theme->colors.indicator_border_bottom_color,
                    .border_strength = 1.f,
                    .hover = (box->flags & ui_Flag_HOVERED) ? 1.f : 0,
                    .press = is_pressed ? 1.f : 0,
                    .is_accent = is_selected,
                    .material = material,
                };
                base_ui__draw_material(platform, &material_draw, scale);
            }

            if (!is_radio_button && is_selected) {
                f32 check_left = roundf(left + 0.2f * size);
                f32 check_top = roundf(top - 0.17f * size);
                f32 check_right = roundf(left + 1.07f * size);
                f32 check_bottom = roundf(top + 0.8f * size);
                u32 check_color = is_disabled ? base_ui_theme->colors.disabled_text_color : base_ui_theme->colors.check_mark_color;
                base_gpu_draw_icon(platform, base_ui_icons.check_mark, 0, (calc_V4){ .x = check_left, .y = check_top, .z = check_right, .w = check_bottom }, check_color, clip, 0);
            }

            if (is_radio_button && is_focused) {
                f32 ring_width = roundf(base_ui_theme->metrics.focus_ring_width * scale);
                f32 ring_outset = ring_width + line;
                f32 ring_radius = indicator_radius + ring_outset;
                Rectangle_Draw ring = {
                    .rectangle = { .x = left - ring_outset, .y = top - ring_outset, .z = left + size + ring_outset, .w = top + size + ring_outset },
                    .clip = clip,
                    .border_color = base_ui_theme->colors.focus_ring_color,
                    .border_width = ring_width,
                    .corner_radii = { ring_radius, ring_radius, ring_radius, ring_radius },
                };
                base_gpu_draw_rectangle(platform, &ring);
            }

            if (is_radio_button && is_selected) {
                f32 dot_size = roundf(base_ui_theme->metrics.radio_button_dot_size * scale);
                f32 dot_left = left + roundf(0.5f * (size - dot_size));
                f32 dot_top = top + roundf(0.5f * (size - dot_size));
                u32 dot_color = base_ui_theme->colors.radio_button_dot_color;
                f32 dot_radius = 0.5f * dot_size;
                Rectangle_Draw dot = {
                    .rectangle = { .x = dot_left, .y = dot_top, .z = dot_left + dot_size, .w = dot_top + dot_size },
                    .clip = clip,
                    .background_colors = { dot_color, dot_color, dot_color, dot_color },
                    .corner_radii = { dot_radius, dot_radius, dot_radius, dot_radius },
                };
                base_gpu_draw_rectangle(platform, &dot);
            }
        }

        if (box->flags & ui_Flag_DRAW_TEXT) {
            String text = string_from_cstring(box->display_string);
            bool text_is_cut = box->text_cut_length >= 0;
            if (text_is_cut) text.count = (u64)box->text_cut_length;
            calc_V2 position = { .x = roundf(scale * box->text_position[ui_X]), .y = roundf(scale * box->text_position[ui_Y]) };
            // TODO(felix): Render style.font_id. Every font renders as the embedded Inter for now.
            String font_file = box->style.font_italic ? platform->font_file_italic : platform->font_file;
            u32 shadow_color = base_ui__emboss_color(text_color, box->style.text_double_color);
            bool has_text_shadow = (shadow_color & 0xff) != 0;
            f32 shadow_offset = roundf(MAX(1.f, scale));
            u32 colors[2] = { shadow_color, text_color };
            f32 offsets[2] = { shadow_offset, 0 };

            for (u32 pass = has_text_shadow ? 0 : 1; pass < 2; pass += 1) {
                calc_V2 pass_position = { .x = position.x, .y = position.y + offsets[pass] };
                Text_Measurement drawn = base_gpu_draw_or_measure_text(platform, font_file, text, pass_position, box->style.font_size * scale, box->style.font_weight, box->style.font_size, (Text_Flags)box->style.text_flags, box->text_wrap_width * scale, colors[pass], clip);

                if (text_is_cut) {
                    calc_V2 dots_position = { .x = pass_position.x + drawn.size.x, .y = pass_position.y };
                    base_gpu_draw_or_measure_text(
                        platform,
                        font_file,
                        S(UI_TEXT_ELLIPSIS),
                        dots_position,
                        box->style.font_size * scale,
                        box->style.font_weight,
                        box->style.font_size,
                        (Text_Flags)box->style.text_flags,
                        0,
                        colors[pass],
                        clip
                    );
                }
            }
        }
    }
}

static GPU_Texture_Id base_ui__group_texture(Platform *platform, u32 depth) {
    GPU_Texture description = {
        .key = 0x6261736575696700ull + depth,
        .width = (u32)platform->frame.window_size.x,
        .height = (u32)platform->frame.window_size.y,
        .format = GPU_Texture_Format_RGBA8,
        .flags = GPU_Texture_Flag_RENDER_TARGET,
    };
    return gpu_texture_id(platform, &description);
}

static void base_ui__composite_group(Platform *platform, GPU_Texture_Id texture, GPU_Texture_Id target, f32 opacity, calc_V2 offset) {
    GPU_Shader composite_shader_source = {
        .fragment_source = S(STRINGIFY(
            layout(std140) uniform gpu_arguments { vec4 opacity; };
            void main() {
                gpu_color_out = texture(gpu_texture_0, gpu_uv) * opacity.x;
            }
        )),
    };
    static struct { GPU_Shader_Id id; u64 frame_id; } shader_cache;
    assert(platform->frame.id != 0);
    if (shader_cache.frame_id != platform->frame.id) {
        bool shader_ok = false;
        shader_cache.id = gpu_shader_id(platform, &composite_shader_source, &shader_ok);
        ensure(shader_ok);
        shader_cache.frame_id = platform->frame.id;
    }
    GPU_Shader_Id shader = shader_cache.id;

    calc_V2 window_size = platform->frame.window_size;
    calc_V4 opacity_argument = { .x = opacity };
    GPU_Draw draw = {
        .target = target,
        .clip = { .x = 0, .y = 0, .z = window_size.x, .w = window_size.y },
        .shader = shader,
        .rectangle = { .x = offset.x, .y = offset.y, .z = window_size.x + offset.x, .w = window_size.y + offset.y },
        .textures = { texture },
        .arguments = gpu_arguments(opacity_argument),
        .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
    };
    gpu_draw(platform, &draw);
}

static void base_ui_render(ui_State *ui) {
    Platform *platform = ui->user_data;
    assert(platform != 0);

    Window_Title_Bar title_bar = {0};
    ui_Box *bar = base_ui__title_bar.bar;
    bool bar_is_built = bar != 0 && bar->frame_id == ui->frame_id;
    if (bar_is_built) {
        ui_Box *line = base_ui__title_bar.line;
        line->rectangle.position[ui_Y] = bar->rectangle.position[ui_Y] + bar->rectangle.size[ui_Y] - line->rectangle.size[ui_Y];

        for (ui_Box *box = bar->first_child; box != 0;) {
            bool is_window_button = box == base_ui__title_bar.button_close || box == base_ui__title_bar.button_maximise || box == base_ui__title_bar.button_minimise;
            bool is_interactable = !!(box->flags & UI_FLAG_ANY_INTERACTABLE);
            bool is_client = is_interactable && !is_window_button && title_bar.client_rectangle_count < WINDOW_TITLE_BAR_CLIENT_RECTANGLE_CAPACITY;
            if (is_client) {
                ui_Rectangle rectangle = box->rectangle;
                title_bar.client_rectangles[title_bar.client_rectangle_count] = (calc_V4){
                    .x = roundf(ui->scale * rectangle.position[ui_X]),
                    .y = roundf(ui->scale * rectangle.position[ui_Y]),
                    .z = roundf(ui->scale * (rectangle.position[ui_X] + rectangle.size[ui_X])),
                    .w = roundf(ui->scale * (rectangle.position[ui_Y] + rectangle.size[ui_Y])),
                };
                title_bar.client_rectangle_count += 1;
            }
            ui_Box *next = !is_interactable ? box->first_child : 0;
            for (ui_Box *climber = box; next == 0 && climber != bar; climber = climber->parent) next = climber->next_sibling;
            box = next;
        }
    }
    bool title_bar_is_built = bar_is_built && base_ui__title_bar.button_close != 0 && base_ui__title_bar.button_close->frame_id == ui->frame_id;
    if (title_bar_is_built) {
        ui_Box *boxes[] = { base_ui__title_bar.bar, base_ui__title_bar.button_close, base_ui__title_bar.button_maximise, base_ui__title_bar.button_minimise };
        calc_V4 *rectangles[] = { &title_bar.rectangle, &title_bar.button_close, &title_bar.button_maximise, &title_bar.button_minimise };
        for (u32 box_index = 0; box_index < COUNT_OF(boxes); box_index += 1) {
            ui_Rectangle rectangle = boxes[box_index]->rectangle;
            *rectangles[box_index] = (calc_V4){
                .x = roundf(ui->scale * rectangle.position[ui_X]),
                .y = roundf(ui->scale * rectangle.position[ui_Y]),
                .z = roundf(ui->scale * (rectangle.position[ui_X] + rectangle.size[ui_X])),
                .w = roundf(ui->scale * (rectangle.position[ui_Y] + rectangle.size[ui_Y])),
            };
        }
    }
    platform->window_title_bar = title_bar;
    if (base_ui__cursor_is_hidden_by_typing) platform->cursor_shape = Cursor_Shape_HIDDEN;

    Base_UI_Type_Select_List *type_select_list = &base_ui__type_select_list;
    bool list_takes_type_select = type_select_list->frame_id == ui->frame_id && type_select_list->rows != 0;
    u32 row_index = list_takes_type_select ? type_select_list->first_row : 0;
    for (ui_Box *row = list_takes_type_select ? type_select_list->rows->first_child : 0; row != 0; row = row->next_sibling) {
        bool is_row = !!(row->flags & ui_Flag_DOUBLE_CLICKABLE);
        if (is_row && base_ui__type_select_matches(ui->frame_id, base_ui__first_text(row))) {
            type_select_list->state->has_type_selected_row = true;
            type_select_list->state->type_selected_row = row_index;
        }
        if (is_row) row_index += 1;
    }

    for (u32 i = 0; i < base_ui__thumb_to_place_count; i += 1) {
        Base_UI_Thumb_To_Place *to_place = &base_ui__thumbs_to_place[i];
        int axis = to_place->axis;
        ui_Box *view = to_place->source.view;
        f32 content_length = view->content_size[axis];
        f32 offset = view->scroll_offset[axis];
        bool is_virtual = to_place->source.virtual_row_count > 0;
        if (is_virtual) {
            f32 built_rows_length = 0;
            u32 built_row_count = 0;
            for (ui_Box *row = view->first_child; row != 0; row = row->next_sibling) {
                bool is_row = !(row->flags & ui_Flag_FLOATING);
                if (is_row) {
                    built_rows_length += row->rectangle.size[axis];
                    built_row_count += 1;
                }
            }
            f32 average_row_length = built_row_count > 0 ? built_rows_length / (f32)built_row_count : 0;
            content_length = (f32)to_place->source.virtual_row_count * average_row_length;
            offset = (f32)to_place->source.list_state->first_row * average_row_length + view->scroll_offset[axis];
        }
        ui_Rectangle track = to_place->track->rectangle;
        Base_UI_Scroll_Thumb geometry = base_ui__scroll_thumb(track.position[axis], track.size[axis], view->rectangle.size[axis], content_length, offset);
        to_place->thumb->rectangle.position[axis] = geometry.start;
        to_place->thumb->rectangle.size[axis] = geometry.length;
    }
    base_ui__thumb_to_place_count = 0;

    enum { BASE_UI_MAX_RENDER_GROUPS = 8 };
    typedef struct { ui_Box *box; GPU_Texture_Id texture; f32 opacity; } Render_Group;
    Render_Group groups[BASE_UI_MAX_RENDER_GROUPS] = {0};
    u32 group_count = 0;
    platform->gpu_draw_target = 0;

    for (int draw_index = 0; draw_index <= ui->draw_order_count; draw_index += 1) {
        ui_Box *box = draw_index < ui->draw_order_count ? ui->draw_order[draw_index] : 0;
        while (group_count > 0 && (box == 0 || !base_ui__box_is_inside(box, groups[group_count - 1].box))) {
            group_count -= 1;
            GPU_Texture_Id outer_target = group_count > 0 ? groups[group_count - 1].texture : 0;
            base_ui__composite_group(platform, groups[group_count].texture, outer_target, groups[group_count].opacity, (calc_V2){0});
            platform->gpu_draw_target = outer_target;
        }
        if (box != 0) {
            bool starts_group = box->style.transparency > 0 && group_count < BASE_UI_MAX_RENDER_GROUPS;
            if (starts_group) {
                GPU_Texture_Id texture = base_ui__group_texture(platform, group_count);
                gpu_clear(platform, texture, 0);
                Render_Group group = { .box = box, .texture = texture, .opacity = 1.f - MIN(box->style.transparency, 1.f) };
                groups[group_count] = group;
                group_count += 1;
                platform->gpu_draw_target = texture;
            }
            base_ui__render_box(platform, box, ui->scale);
        }
    }

    Base_UI_Drag_Image *image = &base_ui__drag_image;
    GPU_Texture_Id snapshot = base_ui__group_texture(platform, BASE_UI_MAX_RENDER_GROUPS);
    if (image->box_to_snapshot != 0) {
        ui_Box *snapshot_box = image->box_to_snapshot;
        int image_index = ui->draw_order_count;
        for (int i = ui->draw_order_count - 1; i >= 0; i -= 1) if (ui->draw_order[i] == snapshot_box) image_index = i;
        gpu_clear(platform, snapshot, 0);
        platform->gpu_draw_target = snapshot;
        for (int i = image_index; i < ui->draw_order_count && base_ui__box_is_inside(ui->draw_order[i], snapshot_box); i += 1) base_ui__render_box(platform, ui->draw_order[i], ui->scale);
        platform->gpu_draw_target = 0;
        image->snapshot_position = snapshot_box->rectangle.position[image->axis];
        image->box_to_snapshot = 0;
    }
    if (image->is_shown) {
        f32 offset_along_axis = roundf((image->position - image->snapshot_position) * ui->scale);
        calc_V2 offset = image->axis == ui_X ? (calc_V2){ .x = offset_along_axis } : (calc_V2){ .y = offset_along_axis };
        f32 image_opacity = 0.7f;
        base_ui__composite_group(platform, snapshot, 0, image_opacity, offset);
    }
}

static u64 base_ui_gradient_user_data(int axis, u32 end_color) {
    return (u64)Base_UI_Draw_GRADIENT | ((u64)axis << 8) | ((u64)end_color << 32);
}

static ui_Box *base_ui_icon(ui_State *ui, Icon_Id icon, f32 turns, f32 width, f32 height, bool embossed) {
    ui_Box *box = ui_push(ui, ui_Flag_CLIP_TO_PARENT, 0);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = width };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = height };
    box->user_data = base_ui_icon_user_data(icon, turns, embossed);
    return box;
}

static u64 base_ui_icon_user_data(Icon_Id icon, f32 turns, bool embossed) {
    assert(icon <= 0xffff);
    enum { TURN_STEPS = 65536 };
    u64 turn_steps = (u64)((u32)(i32)roundf(turns * (f32)TURN_STEPS) & (TURN_STEPS - 1));
    u64 user_data = (u64)Base_UI_Draw_ICON | ((u64)icon << 8) | ((u64)embossed << 24) | (turn_steps << 32);
    return user_data;
}

static ui_Text_Measurement base_ui_measure_text(ui_State *ui, const char *string, ui_Style style, f32 wrap_width) {
    String text = { .data = string, .count = cstring_length(string) };
    Platform *platform = ui->user_data;
    f32 scale = ui->scale;
    String font_file = style.font_italic ? platform->font_file_italic : platform->font_file;
    Text_Measurement measurement = base_gpu_draw_or_measure_text(platform, font_file, text, (calc_V2){0}, style.font_size * scale, style.font_weight, style.font_size, (Text_Flags)style.text_flags, wrap_width * scale, 0, (Rectangle_Clip){0});
    ui_Text_Measurement result = {
        .size = { [ui_X] = measurement.size.x / scale, [ui_Y] = measurement.size.y / scale },
        .ascent = measurement.ascent / scale,
    };
    return result;
}


#endif // defined(BASE_IMPLEMENTATION)
