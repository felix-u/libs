#if !defined(BASE_H)
#define BASE_H


#include "base/base_context.h"

#if !defined(META)
    #define META(...)
#endif

#if BASE_OS == BASE_OS_WINDOWS
    META(applies_to = NtAllocateVirtualMemory: allocates)
    META(applies_to = NtTerminateProcess: never_returns)
    META(applies_to = RtlExitUserProcess: never_returns)
#elif BASE_OS == BASE_OS_WASM
    META(applies_to = __builtin_trap: never_returns)
    META(applies_to = __builtin_wasm_memory_grow: allocates)
    META(applies_to = os_exit_js: never_returns)
#endif
#if BASE_OS != BASE_OS_WASM
    META(applies_to = memcpy: allow_ignored_result)
    META(applies_to = memset: allow_ignored_result)
#endif

#if COMPILER_CLANG || COMPILER_GCC || COMPILER_TCC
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
        META(indistinct) typedef _Bool bool;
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

META(indistinct) typedef unsigned char       u8;
META(indistinct) typedef unsigned short     u16;
META(indistinct) typedef unsigned           u32;
META(indistinct) typedef unsigned long long u64;
META(indistinct) typedef signed char         i8;
META(indistinct) typedef short              i16;
META(indistinct) typedef int                i32;
META(indistinct) typedef long long          i64;
META(indistinct) typedef float              f32;
META(indistinct) typedef double             f64;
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

#if BASE_OS & BASE_OS_ANY_POSIX
    #define _WSTATUS(x)    ((x) & 0177)
    #define	_WSTOPPED      0177
    #define WEXITSTATUS(x) (int)(((unsigned)(x) >> 8) & 0xff)
    #define WIFEXITED(x)   (_WSTATUS(x) == 0)
    #define WIFSIGNALED(x) (_WSTATUS(x) != _WSTOPPED && _WSTATUS(x) != 0)
    #define WTERMSIG(x)	   (_WSTATUS(x))

    META(indistinct) typedef unsigned long uintptr_t;

    #if BASE_OS == BASE_OS_LINUX
        #if BASE_ARCH != BASE_ARCH_X86_64
            #error "UNIMPLEMENTED: libc types on Linux outside x86-64"
        #endif

        int *__errno_location(void);
        #define errno (*__errno_location())

        META(indistinct) typedef i64           blkcnt_t;
        META(indistinct) typedef i64           blksize_t;
        META(indistinct) typedef u64           dev_t;
        META(indistinct) typedef u32           gid_t;
        META(indistinct) typedef u64           ino_t;
        META(indistinct) typedef u32           mode_t;
        META(indistinct) typedef u64           nlink_t;
        META(indistinct) typedef i64           off_t;
        META(indistinct) typedef i32           pid_t;
        typedef union { char opaque[56]; long align; } pthread_attr_t;
        META(indistinct) typedef unsigned long pthread_t;
        META(indistinct) typedef unsigned long size_t; _Static_assert(sizeof(size_t) == 8, "assumes 64-bit");
        META(indistinct) typedef long          ssize_t; _Static_assert(sizeof(ssize_t) == 8, "assumes 64-bit");
        META(indistinct) typedef long          time_t;
        META(indistinct) typedef u32           uid_t;
    #else
        extern int errno;

        META(indistinct) typedef i64 __darwin_blkcnt_t;
        META(indistinct) typedef i32 __darwin_blksize_t;
        META(indistinct) typedef i32 __darwin_dev_t;
        META(indistinct) typedef u32 __darwin_gid_t;
        META(indistinct) typedef u64 __darwin_ino_t; // assumes __DARWIN_64_BIT_INO_T
        META(indistinct) typedef u16 __darwin_mode_t;
        META(indistinct) typedef i64 __darwin_off_t;
        META(indistinct) typedef i32 __darwin_pid_t;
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
        struct _opaque_pthread_t {
            long sig;
            struct __darwin_pthread_handler_rec *cleanup_stack;
            char opaque[__PTHREAD_SIZE__];
        };
        typedef struct _opaque_pthread_t *__darwin_pthread_t;
        META(indistinct) typedef unsigned long __darwin_size_t; _Static_assert(sizeof(__darwin_size_t) == 8, "assumes 64-bit");
        META(indistinct) typedef long __darwin_ssize_t; _Static_assert(sizeof(__darwin_ssize_t) == 8, "assumes 64-bit");
        META(indistinct) typedef u32 __darwin_uid_t;
        META(indistinct) typedef long __darwin_time_t;

        META(indistinct) typedef __darwin_blkcnt_t       blkcnt_t;
        META(indistinct) typedef __darwin_blksize_t      blksize_t;
        META(indistinct) typedef __darwin_dev_t          dev_t;
        META(indistinct) typedef __darwin_gid_t          gid_t;
        META(indistinct) typedef __darwin_ino_t          ino_t;
        META(indistinct) typedef __darwin_mode_t         mode_t;
        META(indistinct) typedef u16                     nlink_t;
        META(indistinct) typedef __darwin_off_t          off_t;
        META(indistinct) typedef __darwin_pid_t          pid_t;
        typedef __darwin_pthread_attr_t pthread_attr_t;
        typedef __darwin_pthread_t      pthread_t;
        META(indistinct) typedef __darwin_size_t         size_t;
        META(indistinct) typedef __darwin_ssize_t        ssize_t;
        META(indistinct) typedef __darwin_time_t         time_t;
        META(indistinct) typedef __darwin_uid_t          uid_t;
    #endif

    META(indistinct) typedef int clockid_t; // system enum
    typedef void FILE;
    struct timespec {
        time_t tv_sec;
        long tv_nsec;
    };
    struct tm {
        int tm_sec;
        int tm_min;
        int tm_hour;
        int tm_mday;
        int tm_mon;
        int tm_year;
        int tm_wday;
        int tm_yday;
        int tm_isdst;
        long tm_gmtoff;
        char *tm_zone;
    };
    #if BASE_OS == BASE_OS_LINUX
        struct stat {
            dev_t           st_dev;
            ino_t           st_ino;
            nlink_t         st_nlink;
            mode_t          st_mode;
            uid_t           st_uid;
            gid_t           st_gid;
            i32             st_padding;
            dev_t           st_rdev;
            off_t           st_size;
            blksize_t       st_blksize;
            blkcnt_t        st_blocks;
            struct timespec st_atim;
            struct timespec st_mtim;
            struct timespec st_ctim;
            i64             st_reserved[3];
        };
        _Static_assert(sizeof(struct stat) == 144, "must match libc");
    #else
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
    #endif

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
    struct tm *localtime_r(const time_t *clock, struct tm *result);
    int     lstat(const char *path, struct stat *buffer);
    int     mkdir(const char *path, mode_t mode);
    META(called_by_os)
    typedef void *(*pthread_start_routine)(void *parameter);
    int     pthread_create(pthread_t *, const pthread_attr_t *, pthread_start_routine start_routine, void *argument);
    int     pthread_join(pthread_t, void **result);
    char   *realpath(const char *file_name, char *resolved_name); //  __DARWIN_EXTSN(realpath); // NOTE(felix): `__DARWIN_EXTSN` needed to silence "error: cannot apply asm label to function after its first use"
    int     close(int descriptor);
    int     dup2(int descriptor, int new_descriptor);
    int     kill(pid_t, int signal);
    int     pipe(int descriptors[2]);
    ssize_t read(int descriptor, void *buffer, size_t number_of_bytes);
    int     remove(const char *path);
    int     stat(const char *path, struct stat *buf);
    time_t  time(time_t *clock);
    void    rewind(FILE *file);
    pid_t   waitpid(pid_t, int *status, int options);
    ssize_t write(int descriptor, const void *buffer, size_t number_of_bytes);

    #if LINK_CRT
        void *memcpy(void *destination, const void *source, size_t number_of_bytes);
        void *memset(void *destination, int byte, size_t length);
        int   memcmp(const void *s1, const void *s2, size_t number_of_bytes);
    #endif

    #define os_abort() abort()
    #define os_exit(code) exit(code)
#elif BASE_OS == BASE_OS_WINDOWS
    #if BASE_ARCH_BITS == 64
        META(indistinct) typedef u64 size_t;
    #else
        #error "UNIMPLEMENTED"
    #endif

    #define os_abort() NtTerminateProcess((void *)-1, 1)
    #define os_exit(code) RtlExitUserProcess((int)(code))

    META(link = "Kernel32")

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
    int  TerminateProcess(void *process, unsigned exit_code);
    int  CreateProcessW(const unsigned short *application_name, unsigned short *command_line, struct _SECURITY_ATTRIBUTES *process_attributes, struct _SECURITY_ATTRIBUTES *thread_attributes, int should_inherit_handles, unsigned long creation_flags, void *environment, const unsigned short *current_directory, STARTUPINFOW *, PROCESS_INFORMATION *);
    int  SetHandleInformation(void *object, unsigned long mask, unsigned long flags);
    void OutputDebugStringW(const unsigned short *output_string);
    int  WriteConsoleW(void *console_output, const void *buffer, unsigned long number_of_characters_to_write, unsigned long *number_of_characters_written, void *reserved);

    META(allow_ignored_result)
    int           CloseHandle(META(invalidates) void *object);
    META(called_by_os)
    typedef unsigned long (*LPTHREAD_START_ROUTINE)(void *parameter);
    void         *CreateThread(void *thread_attributes, size_t stack_size, LPTHREAD_START_ROUTINE start_address, void *parameter, unsigned long creation_flags, unsigned long *thread_id);
    unsigned long GetActiveProcessorCount(unsigned short group_number);
    typedef int (*PROC)(void);
    PROC          GetProcAddress(void *module, const char *procedure_name);
    void         *LoadLibraryA(const char *library_name);
    unsigned long GetEnvironmentVariableW(const unsigned short *name, unsigned short *value, unsigned long value_capacity);
    unsigned long WaitForSingleObject(void *object, unsigned long milliseconds);

    META(link = "Synchronization")
    int  WaitOnAddress(volatile void *address, void *compare_address, size_t address_size, unsigned long milliseconds);
    void WakeByAddressAll(void *address);
    void WakeByAddressSingle(void *address);

    META(link = "User32")
    int MessageBoxW(void *window, const unsigned short *text, const unsigned short *caption, unsigned type);

    META(link = "Ntdll")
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
    META(allow_ignored_result)
    long NtClose(META(invalidates) void *Handle);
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
    META(allow_ignored_result)
    long          NtTerminateProcess(void *ProcessHandle, long ExitStatus);
    long          NtWaitForSingleObject(void *Handle, unsigned char Alertable, long long *Timeout);
    long          NtWriteFile(void *FileHandle, void *Event, void *ApcRoutine, void *ApcContext, IO_STATUS_BLOCK *IoStatusBlock, const void *Buffer, unsigned long Length, long long *ByteOffset, unsigned long *Key);
    void          RtlExitUserProcess(long ExitStatus);
    PEB          *RtlGetCurrentPeb(void);
    unsigned long RtlGetLastWin32Error(void);
#elif BASE_OS == BASE_OS_WASM
    META(indistinct) typedef __SIZE_TYPE__ size_t; _Static_assert(sizeof(size_t) == 4, "Assumes wasm32");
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
    #define builtin_unreachable __assume(0)

    long      _InterlockedCompareExchange(volatile long *target, long desired, long expected);
    long long _InterlockedCompareExchange64(volatile long long *target, long long desired, long long expected);
    META(allow_ignored_result)
    long      _InterlockedExchange(volatile long *target, long value);
    META(allow_ignored_result)
    long long _InterlockedExchange64(volatile long long *target, long long value);
    long      _InterlockedExchangeAdd(volatile long *target, long value);
    long long _InterlockedExchangeAdd64(volatile long long *target, long long value);
    void      _ReadWriteBarrier(void);
    #pragma intrinsic(_InterlockedCompareExchange, _InterlockedCompareExchange64, _InterlockedExchange, _InterlockedExchange64, _InterlockedExchangeAdd, _InterlockedExchangeAdd64, _ReadWriteBarrier)

#elif COMPILER_TCC
    #define builtin_assume(expr) { if (!(expr)) unreachable; }
    #define builtin_unreachable __builtin_unreachable()
    #define breakpoint __asm__ volatile("ud2")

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

// TODO(felix): Prove asserts at build time by tracking number ranges. Keep the unproven ones as real checks in release. Try counting how many we can prove first.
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
#define BASE_UTF8_CHAR_DEGREE "\xc2\xb0"
#define BASE_UTF8_CHAR_ELLIPSES "\xe2\x80\xa6"
#define BASE_UTF8_CHAR_LEFT_ARROW "\xe2\x86\x90"
#define BASE_UTF8_CHAR_MIDDLE_DOT "\xc2\xb7"
#define BASE_UTF8_CHAR_MULTIPLICATION "\xc3\x97"
#define BASE_UTF8_CHAR_OPTION "\xe2\x8c\xa5"
#define BASE_UTF8_CHAR_RIGHT_ARROW "\xe2\x86\x92"
#define BASE_UTF8_CHAR_SHIFT "\xe2\x87\xa7"

#define TIME_FUNCTION static
#define TIME_NO_SYSTEM_INCLUDE
#include "base/time.h"

#define ATOMIC_FUNCTION static
#define ATOMIC_NO_SYSTEM_INCLUDE
#include "base/atomic.h"

META(applies_to = Thread_Entry: called_by_os)
#if BASE_OS == BASE_OS_WINDOWS || BASE_OS == BASE_OS_LINUX || defined(__wasm_atomics__)
    META(applies_to = thread_address_wait_while_equal: may_never_end)
#endif
META(applies_to = thread_barrier_wait: allow_ignored_result)
#if COMPILER_TCC
    #define THREAD_ATOMIC_ADD_U32(target, value) atomic_add_u32((target), (value))
    #define THREAD_ATOMIC_LOAD_U32(target) atomic_load_u32(target)
    #define THREAD_ATOMIC_STORE_U32(target, value) atomic_store_u32((target), (value))
#endif
#define THREAD_FUNCTION static
#define THREAD_NO_SYSTEM_INCLUDE
#include "base/thread.h"

#define PRNG_FUNCTION static
#include "base/prng.h"

#define ANIMATE_FUNCTION static
#define ANIMATE_MAX_ACTIVE 512
#include "base/animate.h"

META(applies_to = scratch_begin: closed_by = scratch_end)
META(applies_to = arena_clear: invalidates = arena)
META(applies_to = arena_free: invalidates = arena)
META(applies_to = scratch_end: invalidates = scratch)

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
#if BASE_OS == BASE_OS_LINUX && !PLATFORM_NONE
    static void linux__fatal_error_notify(const char *text);
#endif

#define panic(...) do { \
    os_show_fatal_error(__FILE__, __LINE__, __func__, "panic: " __VA_ARGS__); \
    breakpoint; os_abort(); \
} while (0)

static inline size_t size_t_from_u64(u64 value) {
    assert(value <= (size_t)-1);
    return (size_t)value;
}

#define arena_array_reserve(arena, data, count, capacity, min) arena_array_reserve_((arena), (data), sizeof *(data), (count), (capacity), (min))
static void *arena_array_reserve_(Arena *arena, META(invalidates) void *data, size_t item_size, u64 count, u64 *capacity, u64 min);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP_LOW MAX
#define CLAMP_HIGH MIN
#define CLAMP(value, low, high) CLAMP_HIGH(CLAMP_LOW((value), (low)), (high))
#define COUNT_OF(array) (sizeof (array) / sizeof (array)[0])
#if COMPILER_CLANG || COMPILER_GCC || COMPILER_TCC
    #define OFFSET_OF(type, member) __builtin_offsetof(type, member)
#else
    #define OFFSET_OF(type, member) ((u64)&(((type *)0)->member))
#endif

static inline int memcmp_(const void *a_, const void *b_, u64 byte_count) {
    #pragma pack(push, 1)
    typedef struct { u64 bytes; } Eight_Bytes;
    #pragma pack(pop)

    u64 i = 0;
    const u8 *a = a_;
    const u8 *b = b_;
    while (i + sizeof(Eight_Bytes) <= byte_count && ((const Eight_Bytes *)&a[i])->bytes == ((const Eight_Bytes *)&b[i])->bytes) i += sizeof(Eight_Bytes);

    int result = 0;
    for (; result == 0 && i < byte_count; i += 1) result = a[i] - b[i];
    return result;
}

#if !LINK_CRT && BASE_OS != BASE_OS_WASM
    #if BASE_OS == BASE_OS_WINDOWS
        #pragma function(memcmp)
        #pragma function(memcpy)
        #pragma function(memset)
    #endif

    int memcmp(const void *a, const void *b, size_t byte_count) {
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

    void *memcpy(void *destination, const void *source, size_t byte_count) {
        if (byte_count != 0) assert(destination != 0 && source != 0);

        #if COMPILER_MSVC && BASE_ARCH == BASE_ARCH_X86_64
        {
            __movsb(destination, source, size_t_from_u64(byte_count));
        }
        #elif (COMPILER_CLANG || COMPILER_GCC || COMPILER_TCC) && BASE_ARCH == BASE_ARCH_X86_64
        {
            void *destination_cursor = destination;
            __asm__ volatile("rep movsb" : "+D"(destination_cursor), "+S"(source), "+c"(byte_count) : : "memory");
        }
        #else
        {
            volatile u8 *destination_bytes = destination;
            const u8 *source_bytes = source;
            for (u64 i = 0; i < byte_count; i += 1) destination_bytes[i] = source_bytes[i];
        }
        #endif

        return destination;
    }

    void *memset(void *destination, int byte, size_t byte_count) {
        assert(byte_count == 0 || destination != 0);

        #if COMPILER_MSVC && BASE_ARCH == BASE_ARCH_X86_64
        {
            __stosb(destination, (u8)byte, size_t_from_u64(byte_count));
        }
        #elif (COMPILER_CLANG || COMPILER_GCC || COMPILER_TCC) && BASE_ARCH == BASE_ARCH_X86_64
        {
            void *destination_cursor = destination;
            __asm__ volatile("rep stosb" : "+D"(destination_cursor), "+c"(byte_count) : "a"(byte) : "memory");
        }
        #else
        {
            volatile u8 *destination_bytes = destination;
            for (u64 i = 0; i < byte_count; i += 1) destination_bytes[i] = (u8)byte;
        }
        #endif

        return destination;
    }
#endif

#if BASE_OS == BASE_OS_WASM
    // NOTE(felix): We build without compiler-rt, which defines the 128-bit multiply that ubsan needs for wasm32 signed 64-bit multiply overflow checks.
    META(indistinct) __extension__ typedef __int128 i128;
    META(indistinct) __extension__ typedef unsigned __int128 u128;

    i128 __multi3(i128 a, i128 b) {
        u64 a_low = (u64)a;
        u64 b_low = (u64)b;

        u64 half_mask = 0xffffffff;

        u64 low_times_low = (a_low & half_mask) * (b_low & half_mask);
        u64 high_times_low = (a_low >> 32) * (b_low & half_mask);
        u64 low_times_high = (a_low & half_mask) * (b_low >> 32);
        u64 middle = (low_times_low >> 32) + (high_times_low & half_mask) + (low_times_high & half_mask);
        u64 high_times_high = (a_low >> 32) * (b_low >> 32);
        u64 result_high = high_times_high + (high_times_low >> 32) + (low_times_high >> 32) + (middle >> 32);
        u64 a_high = (u64)((u128)a >> 64);
        u64 b_high = (u64)((u128)b >> 64);
        result_high += a_high * b_low + a_low * b_high;

        u64 result_low = (low_times_low & half_mask) | (middle << 32);
        u128 result = ((u128)result_high << 64) | result_low;
        return (i128)result;
    }
#endif

#define CALC_FUNCTION static inline
#include "base/calc.h"
typedef calc_M3 M3;
typedef calc_M4 M4;
typedef calc_V2 V2;
typedef calc_V3 V3;
typedef calc_V4 V4;
typedef struct { i32 x, y; } V2_i32;
typedef struct { u32 x, y; } V2_u32;
typedef struct { i32 x, y, z, w; } V4_i32;
typedef struct { u32 x, y, z, w; } V4_u32;

META(applies_to = simd_f32x1_eq: allow_float_equality)
META(applies_to = simd_f32x1_ne: allow_float_equality)
#if !COMPILER_MSVC
    META(applies_to = simd_f32x4_eq: allow_float_equality)
    META(applies_to = simd_f32x4_ne: allow_float_equality)
#endif
#define SIMD_FUNCTION static inline
#define SIMD_SQRTF sqrtf
#include "base/simd.h"

#if !LINK_CRT
    #if COMPILER_CLANG
        #if BASE_OS == BASE_OS_WASM // TODO(felix): is this the right solution?
            // #define memcmp(a, b, c) __builtin_memcmp((a), (b), (size_t)(c))
            #define memcmp(a, b, c) memcmp_((a), (b), (u64)(c))
            #define memcpy(d, s, c) __builtin_memcpy((d), (s), (size_t)(c))
            #define memset(m, b, c) __builtin_memset((m), (b), (size_t)(c))
        #else
            #define memcmp __builtin_memcmp
            #define memcpy __builtin_memcpy
        #endif
    #endif
#endif

static const char **os_get_arguments(Arena *, u64 *out_count);

typedef struct { V2 size; f32 ascent; } Text_Measurement;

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
#elif COMPILER_TCC
    static inline int abs(int x) { return x < 0 ? -x : x; }
    static inline f64 fabs(f64 x) { return x < 0 ? -x : x; }
    static inline f32 fabsf(f32 x) { return x < 0 ? -x : x; }
    #define atanf  calc_atanf
    #define atan2f calc_atan2f
    #define pow    calc_pow
    #define powf(x, e) ((f32)calc_pow((f64)(x), (f64)(e)))
    #define roundf calc_roundf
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
#define TEXT_INPUT_ASSERT assert
#include "base/text_input.h"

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
static   void string_builder_null_terminate(Arena *arena, META(invalidates) String_Builder *builder);
static   void string_builder_print(Arena *arena, META(invalidates) String_Builder *builder, const char* format, ...);
static   void string_builder_print_(Arena *arena, META(invalidates) String_Builder *builder, const char *fmt, va_list arguments);
static   void string_builder_reserve_unused(Arena *arena, META(invalidates) String_Builder *builder, u64 unused_count);
static String string_builder_string(String_Builder builder);

META(applies_to = fs_close: invalidates = file)
META(applies_to = fs_folder_iterate: invalidates = it)
META(applies_to = fs_folder_iterator_end: invalidates = it)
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
    OS_Process_Flag_PRINT_COMMAND_BEFORE_RUNNING = 1 << 0,
    OS_Process_Flag_PRINT_EXECUTION_TIME = 1 << 1,
    OS_Process_Flag_PRINT_EXIT_CODE = 1 << 2,
    OS_Process_Flag_CAPTURE_OUTPUT = 1 << 3,
    OS_Process_Flag_CAPTURE_ERRORS = 1 << 4,
} OS_Process_Flags;

typedef struct {
    const char *name;
    OS_Process_Flags flags;
    f64 start_time;
    bool is_started;
    #if BASE_OS == BASE_OS_WINDOWS
        void *handle;
        void *output_read_pipe;
    #elif BASE_OS & BASE_OS_ANY_POSIX
        pid_t id;
        int output_read_file;
    #endif
} OS_Process;

typedef struct {
    u32 exit_code;
    String output;
} OS_Process_Result;

static OS_Process_Result os_process_finish(Arena *arena, OS_Process *process, bool stops_it);
static OS_Process_Result os_process_run(Arena *arena, const char **arguments, const char *directory, OS_Process_Flags flags);
static OS_Process os_process_start(Arena *arena, const char **arguments, const char *directory, OS_Process_Flags flags);
static void  os_write_console(const char *bytes, u64 count);

static void print(const char *format, ...);
static void print_(const char *format, va_list arguments);

#define CPARSE_FUNCTION static
#define CPARSE_BUFFER_COUNT_MAX 1024
#include "base/cparse.h"

#define SVG_FUNCTION static
#include "base/svg.h"

static String base_string_from_cparse_string(cparse_String string);
static String base_string_from_cparse_token(const cparse_Lexer *lexer);
static cparse_String cparse_string_from_base_string(String string);

META(applies_to = object__memcpy: allow_ignored_result)
#define OBJECT_FUNCTION static
#include "base/object_files.h"

#define PNG_FUNCTION static
#include "base/png.h"

#define SERIAL_FUNCTION static
#include "base/serial.h"

typedef enum {
    Build_Compiler_MSVC,
    Build_Compiler_CLANG,
    Build_Compiler_GCC,
    Build_Compiler_TCC,
    Build_Compiler_COUNT,
} Build_Compiler;

typedef enum {
    Build_Linker_MSVC,
    Build_Linker_CLANG,
    Build_Linker_GCC,
    Build_Linker_TCC,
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
    const char *icon_path;
} Build_Options;

enum { BUILD_WINDOWS_ICON_ID = 1 };

static u32 build_default_everything(Arena *scratch_arena, const char *program_name, const Build_Options *build_options);

// NOTE(felix): synced with ui_Key
typedef enum {
    App_Key_NIL = 0,

    App_Key_SPACE = ' ', App_Key_MINUS = '-', App_Key_EQUALS = '=',
    App_Key_0 = '0', App_Key_1 = '1', App_Key_2 = '2', App_Key_3 = '3', App_Key_4 = '4',
    App_Key_5 = '5', App_Key_6 = '6', App_Key_7 = '7', App_Key_8 = '8', App_Key_9 = '9',
    App_Key_A = 'A', App_Key_B = 'B', App_Key_C = 'C', App_Key_D = 'D', App_Key_E = 'E',
    App_Key_F = 'F', App_Key_G = 'G', App_Key_H = 'H', App_Key_I = 'I', App_Key_J = 'J',
    App_Key_K = 'K', App_Key_L = 'L', App_Key_M = 'M', App_Key_N = 'N', App_Key_O = 'O',
    App_Key_P = 'P', App_Key_Q = 'Q', App_Key_R = 'R', App_Key_S = 'S', App_Key_T = 'T',
    App_Key_U = 'U', App_Key_V = 'V', App_Key_W = 'W', App_Key_X = 'X', App_Key_Y = 'Y',
    App_Key_Z = 'Z',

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

typedef u8 Camera_Status;
enum {
    Camera_Status_OFF,
    Camera_Status_STARTING,
    Camera_Status_RUNNING,
    Camera_Status_PERMISSION_DENIED,
    Camera_Status_NOT_AVAILABLE,

    Camera_Status_COUNT,
};

typedef u32 GPU_Texture_Id;
typedef u32 GPU_Texture_Unsigned_Id;

typedef struct {
    u8 *pixels;
    u32 width;
    u32 height;
    u32 stride;
    u64 index;
    bool is_front_facing;
    GPU_Texture_Id texture;
} Camera_Image;

typedef u8 Platform_Result;
enum {
    Platform_Result_NONE,
    Platform_Result_DONE,
    Platform_Result_CANCELLED,
    Platform_Result_FAILED,
};

typedef u8 OS_Clipboard_Content_Type;
enum {
    OS_Clipboard_Content_Type_TEXT_UTF8,
    OS_Clipboard_Content_Type_IMAGE_RGBA8,
};

typedef struct {
    String bytes;
    u32 image_width;
    u32 image_height;
    OS_Clipboard_Content_Type type;
} OS_Clipboard_Content;

// TODO(felix): Record input and replay it. Only the platform layer can be allowed to read the clock, input and files.
typedef struct {
    u64 id;
    V2 window_size;
    f32 dpi_scale;
    f32 seconds_since_last_frame;
    f64 timestamp_at_frame_start;
    V2 mouse_position_read_without_redraw_on_move;
    f32 scroll;
    f32 zoom_doublings;
    bool second_finger_is_down;
    V2 second_finger_position;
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
    f32 page_zoom;
    bool hover_is_supported;
    bool main_pointer_is_finger;
    // TODO(felix): Report whether a hardware keyboard is attached.
    bool window_is_focused;
    bool window_is_maximised;
    bool window_is_hidden;
    f32 caret_blink_seconds;
    f32 double_click_seconds;
    f32 key_repeat_delay_seconds;
    f32 key_repeat_interval_seconds;
    char composition_text[APP_COMPOSITION_TEXT_CAPACITY];
    u16 composition_text_count;
    u16 composition_caret;
    Camera_Status camera_status;
    Camera_Image camera_image_to_show;
    Camera_Image camera_image_as_cpu_readable_pixels;
    Camera_Image camera_still;
    Platform_Result clipboard_result;
    Platform_Result file_save_result;
    bool gpu_was_restored;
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
    V4 caret_rectangle;
} App_Text_Input;

static void          app_frame_info_reset_end_of_frame(App_Frame_Info *);
static void          app_input_event_push(App_Frame_Info *frame, App_Key key, const char *text, u32 text_count);
static App_Modifiers app_modifiers_down(const App_Frame_Info *frame);

#define BYTE_FROM_BITS(_0, _1, _2, _3, _4, _5, _6, _7) \
    ( ((_0) << 7) | ((_1) << 6) | ((_2) << 5) | ((_3) << 4) | \
      ((_4) << 3) | ((_5) << 2) | ((_6) << 1) | ((_7) << 0) )

typedef u32 GPU_Mesh_Id;

typedef struct {
    const void *data;
    u64 size;
} GPU_Bytes;

#define gpu_arguments(value) ((GPU_Bytes){ .data = &(value), .size = sizeof(value) })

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
    GPU_Texture_Flag_RENDER_TARGET     = 1 << 0,
    GPU_Texture_Flag_DEPTH_BUFFER      = 1 << 1,
    GPU_Texture_Flag_MIPMAPS           = 1 << 2,
    GPU_Texture_Flag_COPY_REPLACES_ALL = 1 << 3,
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

// TODO(felix): Vertex pulling once more backends can read vertices from real buffers (Metal, Vulkan). Only GLES would then need GPU_Vertex_Format.
typedef u8 GPU_Vertex_Format;
enum {
    GPU_Vertex_Format_NONE = 0,
    GPU_Vertex_Format_F32X1,
    GPU_Vertex_Format_F32X2,
    GPU_Vertex_Format_F32X3,
    GPU_Vertex_Format_F32X4,
    GPU_Vertex_Format_U32X1,
    GPU_Vertex_Format_U32X2,
    GPU_Vertex_Format_U32X3,
    GPU_Vertex_Format_U32X4,

    GPU_Vertex_Format_COUNT,
};

#define GPU_MAX_CHANGED_AREAS 4
#define GPU_MAX_TEXTURES_PER_DRAW 4

#define GPU_MAX_VERTEX_ATTRIBUTES 4
#define GPU_MAX_INSTANCE_ATTRIBUTES 12
#define GPU_MAX_ATTRIBUTES (GPU_MAX_VERTEX_ATTRIBUTES + GPU_MAX_INSTANCE_ATTRIBUTES)
_Static_assert(GPU_MAX_ATTRIBUTES <= 16, "GLES 3.0 and WebGL2 guarantee 16 vertex attributes");

typedef struct {
    u16 offset;
    GPU_Vertex_Format format;
    u8 padding;
} GPU_Shader_Attribute;

typedef struct {
    u32 vertex_offset;
    u32 vertex_size;
    u32 fragment_offset;
    u32 fragment_size;
    GPU_Shader_Attribute attributes[GPU_MAX_ATTRIBUTES];
    u16 vertex_stride;
    u16 instance_stride;
    u16 texture_offsets[GPU_MAX_TEXTURES_PER_DRAW];
    u8 texture_count;
    u8 unsigned_integer_texture_slots;
    u16 arguments_size;
    bool has_arguments_block;
    bool has_vertex_function;
    u8 padding[2];
} GPU_Shader;

#define GPU_SHADER_BLOCK_NAME_ARGUMENTS "gpu_arguments"
#define GPU_SHADER_BLOCK_NAME_INPUT "gpu_input"
#define GPU_SHADER_TEXTURE_NAME_FORMAT "gpu_texture_%u"

typedef struct {
    M4 transform;
    V4 rectangle;
    V2 target_size;
    V2 target_origin;
    f32 target_y_direction;
    f32 padding_1;
    f32 padding_2;
    f32 padding_3;
    V2 uv;
} GPU_Shader_Input;

enum { GPU_SHADER_INPUT_BLOCK_SIZE = OFFSET_OF(GPU_Shader_Input, uv) };

extern const u32 gpu_shader_count;
extern const GPU_Shader gpu_shaders[];

typedef struct {
    GPU_Bytes vertices;
    GPU_Bytes indices;
    GPU_Index_Format index_format;
} GPU_Mesh;

// NOTE(felix): The GPU layer creates the texture, with the pixels if given, only when the key isn't cached or the size, format or flags differ from the cached ones. Otherwise it writes the pixels into the cached texture when pixels_version differs from the cached one, and ignores them when it doesn't. Omit size to just get what the key references.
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
    u64 pixels_version;
} GPU_Texture;

typedef struct {
    V4 drawn;
    V2 origin;
} GPU_Target_Area;

META(compact) typedef struct {
    GPU_Bytes arguments;
    GPU_Bytes instances;
    const GPU_Shader *shader;

    GPU_Texture_Id target;
    V4 clip;
    // TODO(felix): The transform maps vertices into pixels, with zero meaning identity. The backend applies its own pixel-to-clip projection. Reconsider this for 3D, where we may want to write clip-space projections directly.
    M4 transform;

    GPU_Mesh_Id mesh;
    V4 rectangle;
    V4 bounds;
    V4 dependent_bounds;
    f32 dependent_reach;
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
    u32 cache_hits;
    u32 cache_misses;
    u32 promotions;
    u32 evictions;
    u32 failed_draws;
    u64 bytes_uploaded;
    u64 cached_bytes;
} GPU_Frame_Stats;

static const u32 gpu_index_format_size[GPU_Index_Format_COUNT] = {
    [GPU_Index_Format_NONE] = 0,
    [GPU_Index_Format_U16] = 2,
    [GPU_Index_Format_U32] = 4,
};

static const u32 gpu_texture_bytes_per_pixel[GPU_Texture_Format_COUNT] = {
    [GPU_Texture_Format_RGBA8]   = 4,
    [GPU_Texture_Format_R8]      = 1,
    [GPU_Texture_Format_RGBA16F] = 8,
    [GPU_Texture_Format_RG16UI]  = 4,
};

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

typedef struct {
    u64 stream_frame;
    u64 stream_vertices_offset;
    u64 stream_indices_offset;
    u64 vertices_size;
    u32 index_count;
    GPU_Index_Format index_format;
    bool is_streamed;
    u8 padding[2];
} GPU_Cached_Mesh;

typedef struct {
    u64 pixels_version;
    u64 drawn_content_hash;
    u64 last_requested_frame;
    u32 width;
    u32 height;
    GPU_Texture_Format format;
    GPU_Texture_Flags flags;
    u8 padding[6];
} GPU_Cached_Texture;

typedef enum {
    GPU_Command_Kind_CLEAR,
    GPU_Command_Kind_DRAW,
    GPU_Command_Kind_COPY,
    GPU_Command_Kind_READ,
} GPU_Command_Kind;

META(compact) typedef struct {
    GPU_Draw draw;
    u64 input_offset;
    u64 arguments_offset;
    u64 instances_offset;
    void *read_destination;

    GPU_Command_Kind kind;
    u32 target_slot;
    u32 clear_color;
    u32 copy_destination_slot;
    V2 copy_offset;
    V2 target_origin;
    u32 mesh_slot;
    u32 texture_slots[GPU_MAX_TEXTURES_PER_DRAW];

    bool has_mesh;
    bool has_target;
    bool samples_window_copy;
    bool shows_window;
    bool must_draw_all;
} GPU_Command;

typedef struct {
    u64 content_hash;
    i16 left, top, right, bottom;
} GPU_Drawn;
_Static_assert(sizeof(GPU_Drawn) == 16, "no padding, so equal draws have equal bytes");

typedef struct {
    V4 areas[GPU_MAX_CHANGED_AREAS + 1];
    u32 count;
} GPU_Changed_Areas;

typedef enum {
    GPU_Stream_Kind_VERTEX,
    GPU_Stream_Kind_INDEX,
    GPU_Stream_Kind_UNIFORM,

    GPU_Stream_Kind_COUNT,
} GPU_Stream_Kind;

typedef struct {
    u8 *data;
    u64 size;
    u64 capacity;
} GPU_Stream;

typedef struct {
    GPU_Cache mesh_cache;
    GPU_Cached_Mesh *meshes;
    GPU_Cache texture_cache;
    GPU_Cached_Texture *textures;
    u64 memory_limit_in_bytes;
    u64 cached_bytes;

    GPU_Command *commands;
    u64 command_count;
    u64 command_capacity;
    GPU_Stream streams[GPU_Stream_Kind_COUNT];
    u64 uniform_offset_alignment;
    f32 texture_target_y_direction;

    GPU_Frame_Stats stats;
    u64 frame_index;
    GPU_Drawn *presented_draws;
    u64 presented_draw_count;
    u64 presented_draw_capacity;
    GPU_Changed_Areas changed_areas;
    GPU_Changed_Areas changed_areas_last_frame;
    u32 window_buffer_count;
    u32 presented_frame_count;
    bool has_read_this_frame;
    bool is_ready;
} GPU_State;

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
    V4 rectangle;
    V4 icon;
    V4 button_close;
    V4 button_maximise;
    V4 button_minimise;
    V4 client_rectangles[WINDOW_TITLE_BAR_CLIENT_RECTANGLE_CAPACITY];
    u8 client_rectangle_count;
} Window_Title_Bar;

struct Platform;
typedef struct {
    Thread thread;
    struct Platform *platform;
    u32 index;
} Lanes_Worker;

typedef struct {
    Thread_Lane_Group group;
    Lanes_Worker *workers;
    volatile u32 wake_count;
    volatile u32 finished_wake_count;
} Lanes;

// TODO(felix): Allow changing lane count dynamically.
static void lanes_start(struct Platform *platform, u32 lane_count, bool uses_worker_threads);
static void lanes_wait(Lanes *lanes);
static void lanes_wake(struct Platform *platform);

#if !defined(BASE_PLATFORM_PERSISTENT_ROOM)
    #define BASE_PLATFORM_PERSISTENT_ROOM (32 * 1024 * 1024)
#endif
#if !defined(BASE_PLATFORM_FRAME_ROOM)
    #define BASE_PLATFORM_FRAME_ROOM (32 * 1024 * 1024)
#endif

enum { APP_MEMORY_NEED_COUNT_MAX = 16 };

typedef struct Platform {
    App_Frame_Info frame;
    Arena *persistent_arena;
    Arena *frame_arena;
    GPU_State gpu;
    u32 lane_count_at_startup;
    GPU_Frame_Stats gpu_stats_of_last_frame;
    bool wants_redraw_checks;

    Cursor_Shape cursor_shape;
    App_Text_Input text_input;
    bool should_quit;
    u64 clipboard_byte_count_max;
    const char *window_name;
    V2 window_min_size_logical;
    bool window_title_bar_is_drawn_by_app;
    Window_Title_Bar window_title_bar;
    Window_Button window_button_clicked;
    bool camera_is_wanted;
    bool camera_stays_on_when_window_hidden;
    bool camera_is_turned_on;
    bool camera_still_is_requested;
    bool camera_image_as_cpu_readable_pixels_is_requested;
    Arena camera_still_arena;
    u32 clear_color;
    String font_file; // TODO(felix): Support multiple fonts.
    String font_file_italic;
    GPU_Texture_Id gpu_draw_target; // what base_gpu_draw_rectangle and base_gpu_draw_or_measure_text draw into, 0 for the window
    Lanes lanes;
    volatile u32 frame_is_requested;
    f64 frame_requested_timestamp;
    bool mouse_position_is_read;
    V4 mouse_rest_rectangle;
} Platform;

#if PLATFORM_NONE
    typedef Platform Platform_Implementation;
#else
    struct Platform_Implementation;
    typedef struct Platform_Implementation Platform_Implementation;

    static u32 app_memory_needs(const Platform *platform, u64 camera_image_byte_count, arena_Need *needs);
    static void app_start(Platform *);
    static void app_update_and_render(Platform *);
    static void app_update_lanes(Platform *);
#endif

enum { BASE_CAMERA_SLOT_COUNT = 3, BASE_CAMERA_SLOT_MASK = 3, BASE_CAMERA_SLOT_IS_NEW = 4, BASE_CAMERA_PIXEL_COUNT_MAX = 4096 * 3072, BASE_CAMERA_YUV_WIDTH_MIN = 16 };
typedef struct {
    Thread thread;
    bool thread_is_running;
    volatile u32 thread_has_ended;
    volatile u32 should_stop;
    volatile u32 status;
    volatile u32 ready_slot;
    u32 back_slot;
    u32 front_slot;
    u32 width;
    u32 height;
    bool is_front_facing;
    Arena slot_arena;
    u8 *slot_pixels[BASE_CAMERA_SLOT_COUNT];
    u64 slot_index[BASE_CAMERA_SLOT_COUNT];
    u64 image_index;
    Platform *platform;
} Base_Camera;

static void base_platform__wake(Platform *platform);
static void base_platform_begin_frame(Platform *platform);
static u64  base_platform_camera_format_score(u32 width, u32 height, u32 frames_per_second);
static u64  base_platform_camera_image_byte_count(Platform *platform, const Base_Camera *camera, Camera_Status camera_thread_status);
static void base_platform_camera_image_publish(Base_Camera *camera);
static void base_platform_camera_rgba8_from_yuv_row(u8 *rgba, const u8 *luma, const u8 *chroma, u32 width, bool is_bt601, bool is_full_range);
static bool base_platform_camera_should_be_on(Platform *platform);
static void base_platform_camera_still_copy(Platform *platform, Camera_Image image);
static void base_platform_camera_update(Platform *platform, Base_Camera *camera, Camera_Status camera_thread_status, Thread_Entry *camera_thread);
static bool base_platform_memory_get(Platform *platform, Arena *persistent_arena, Arena *frame_arena, u64 camera_image_byte_count);
static bool base_platform_mouse_is_resting(Platform *platform);
static V2 base_platform_mouse_position(Platform *platform);
static void base_platform_request_frame(Platform *platform);
static void base_platform_request_frame_at(Platform *platform, f64 timestamp);
static void base_platform_start_lanes(Platform *platform);

static Platform_Result os_clipboard_set(OS_Clipboard_Content content);
static String          os_clipboard_text(Arena *arena);

static bool platform_app_icon_rgba8(u32 size, u32 *pixels);
static void platform_window_dark_set(Platform *platform, bool is_dark);

static void            gpu_backend_commands_draw(Platform *platform);
static void            gpu_backend_mesh_delete(Platform *platform, u32 slot);
static void            gpu_backend_mesh_write(Platform *platform, u32 slot, const GPU_Mesh *mesh);
static void            gpu_backend_texture_delete(Platform *platform, u32 slot);
static void            gpu_backend_texture_write(Platform *platform, u32 slot, const GPU_Texture *texture);
static void            gpu_clear(Platform *platform, GPU_Texture_Id target, u32 color);
static void            gpu_copy(Platform *platform, GPU_Texture_Id source, GPU_Texture_Id destination, V4 rectangle, V2 destination_position);
static void            gpu_draw(Platform *platform, const GPU_Draw *draw);
static GPU_Mesh_Id     gpu_mesh_id(Platform *platform, const GPU_Mesh *mesh);
static void            gpu_read_pixels_rgba8_at_frame_end(Platform *platform, GPU_Texture_Id source, V4 rectangle, void *rows_top_first);
static GPU_Target_Area gpu_target_fit_to_commands(Platform *platform, GPU_Texture_Id target, u64 first_command_index);
static GPU_Texture_Id  gpu_texture_id(Platform *platform, const GPU_Texture *texture);

#include "base/base_gpu.h"

#if PLATFORM_NONE
    META(shader_language = glsl)
    static void gpu_backend_commands_draw(Platform *platform) { (void)platform; panic("PLATFORM=NONE"); }
    static void gpu_backend_mesh_delete(Platform *platform, u32 slot) { (void)platform; (void)slot; panic("PLATFORM=NONE"); }
    static void gpu_backend_mesh_write(Platform *platform, u32 slot, const GPU_Mesh *mesh) { (void)platform; (void)slot; (void)mesh; panic("PLATFORM=NONE"); }
    static void gpu_backend_texture_delete(Platform *platform, u32 slot) { (void)platform; (void)slot; panic("PLATFORM=NONE"); }
    static void gpu_backend_texture_write(Platform *platform, u32 slot, const GPU_Texture *texture) { (void)platform; (void)slot; (void)texture; panic("PLATFORM=NONE"); }

    static Platform_Result os_clipboard_set(OS_Clipboard_Content content) { (void)content; panic("PLATFORM=NONE"); return Platform_Result_FAILED; }
    static String os_clipboard_text(Arena *arena) { (void)arena; panic("PLATFORM=NONE"); return (String){0}; }
    static bool platform_app_icon_rgba8(u32 size, u32 *pixels) { (void)size; (void)pixels; panic("PLATFORM=NONE"); return false; }
    static void platform_window_dark_set(Platform *platform, bool is_dark) { (void)platform; (void)is_dark; panic("PLATFORM=NONE"); }
    static void base_platform__wake(Platform *platform) { (void)platform; panic("PLATFORM=NONE"); }
#endif

#include "base/base_ui.h"


#endif // !defined(BASE_H)


#if defined(BASE_IMPLEMENTATION)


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

    int main(int argc, char **argv) {
        main_argc__ = argc;
        main_argv__ = argv;
        program();
        os_exit(0);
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
        (void)utf8_from_utf16(command_line, count, command_line_utf16.Buffer, unit_count);

        bool program_name_is_quoted = count > 0 && command_line[0] == '"';
        // NOTE(felix): Follows the splitting rules of the Microsoft C runtime since 2008.
        u64 read = 0;
        read += program_name_is_quoted;
        u64 written = 0;
        while (read < count && (program_name_is_quoted ? command_line[read] != '"' : !os_windows_is_argument_separator(command_line[read]))) {
            command_line[written++] = command_line[read++];
        }

        read += program_name_is_quoted && read < count;
        while (read < count && os_windows_is_argument_separator(command_line[read])) read += 1;
        command_line[written++] = 0;
        u64 argument_count = 0;
        argument_count += 1;

        for (u64 argument_number = 0; argument_number < count && read < count; argument_number += 1) {
            bool in_quotes = false;
            bool is_in_argument = !os_windows_is_argument_separator(command_line[read]);
            for (u64 part_number = 0; part_number < count && read < count && is_in_argument; part_number += 1) {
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

                if (read < count) is_in_argument = in_quotes || !os_windows_is_argument_separator(command_line[read]);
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
    void *result = 0;
    if (new_size != 0) {
        Arena *arena = context;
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
        size_t used_size = size_t_from_u64(count) * item_size;
        result = arena_make_(arena, size_t_from_u64(new_capacity), item_size, used_size == 0);

        if (used_size > 0) {
            memcpy(result, data, used_size);
            memset((u8 *)result + used_size, 0, size_t_from_u64(new_capacity) * item_size - used_size);
        }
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

#define SIMD_IMPLEMENTATION
#include "base/simd.h"

#define COLOUR_IMPLEMENTATION
#include "base/colour.h"

#define TEXT_INPUT_IMPLEMENTATION
#include "base/text_input.h"

static f64 f64_from_string(String s) {
    f64 result = 0;
    if (s.count == 0) return result;

    bool is_negative = s.data[0] == '-';
    s.data += is_negative;
    s.count -= is_negative;

    u64 decimal_index = 0;
    while (decimal_index < s.count && s.data[decimal_index] != '.') decimal_index += 1;

    f64 decimal_part = 0;
    if (decimal_index != s.count) {
        String decimal_string = string_range(s, decimal_index + 1, s.count);
        decimal_part = (f64)int_from_string_base(decimal_string, 10);
        u64 digit_count = decimal_string.count;
        for (u64 i = 0; i < digit_count; i += 1) decimal_part *= 0.1;
    }

    String int_string = string_range(s, 0, decimal_index);
    f64 int_part = (f64)int_from_string_base(int_string, 10);
    result = int_part + decimal_part;
    result *= (f64)is_negative * -2.0 + 1.0;
    return result;
}

static i64 int_from_string_base(String s, u64 base) {
    i64 sign = 1;
    if (s.count > 0 && s.data[0] == '-') {
        sign = -1;
        s.data += 1;
        s.count -= 1;
    }

    i64 result = 0;
    bool digits_ok = true;
    for (u64 i = 0; digits_ok && i < s.count; i += 1) {
        char c = s.data[i];
        u64 digit = base;
        if ('0' <= c && c <= '9') digit = (u64)(c - '0');
        if ('A' <= c && c <= 'F') digit = (u64)(c - 'A') + 10;
        if ('a' <= c && c <= 'f') digit = (u64)(c - 'a') + 10;

        digits_ok = digit < base;
        if (digits_ok) result = result * (i64)base + (i64)digit;
        else log_error("digit '%c' is invalid in base %llu", c, base);
    }

    return digits_ok ? result * sign : 0;
}

#define STR_IMPLEMENTATION
#define STR_ASSERT assert
#include "base/str.h"

#define UTF_IMPLEMENTATION
#include "base/utf.h"

#define SMALL_SNPRINTF_IMPLEMENTATION
#define SMALL_SNPRINTF_UNKNOWN_FORMAT_HANDLER small_snprintf_unknown_format_handler
static int small_snprintf_unknown_format_handler(char *buffer, size_t buffer_size, const char *format, size_t *format_index, va_list *arguments) {
    int written = -1;
    if (format[*format_index] == 'S') {
        String s = va_arg(*arguments, String);
        for (size_t i = 0; i + 1 < buffer_size && i < s.count; i += 1) buffer[i] = s.data[i];
        written = (int)s.count;
    }

    return written;
}
#include "base/small_snprintf.h"

#if BASE_OS == BASE_OS_WASM
    extern double js_date_get_timezone_offset(double date);
    extern double js_date_now(void);
    extern double js_performance_now(void);
    #define TIME_JS_DATE_GET_TIMEZONE_OFFSET js_date_get_timezone_offset
    #define TIME_JS_DATE_NOW js_date_now
    #define TIME_JS_PERFORMANCE_NOW js_performance_now
#endif
#define TIME_IMPLEMENTATION
#include "base/time.h"

#define ATOMIC_IMPLEMENTATION
#include "base/atomic.h"

#define THREAD_IMPLEMENTATION
#define THREAD_ASSERT assert
#if BASE_OS == BASE_OS_WASM
    extern bool js_cross_origin_isolated(void);
    extern u32 js_navigator_hardware_concurrency(void);
    extern bool js_thread_start(Thread_Entry *entry, Thread *thread, void *stack_top);
    #define THREAD_JS_CROSS_ORIGIN_ISOLATED js_cross_origin_isolated
    #define THREAD_JS_NAVIGATOR_HARDWARE_CONCURRENCY js_navigator_hardware_concurrency
    #define THREAD_JS_THREAD_START js_thread_start
    static Arena *base__thread_memory_arena;
    #define THREAD_WASM_ALLOCATE(byte_count) arena_make_(base__thread_memory_arena, (size_t)(byte_count), 1, true)
#endif
#if BASE_OS == BASE_OS_WINDOWS && !LINK_CRT
    #define THREAD_DEFINES_TLS_DIRECTORY
#endif
#include "base/thread.h"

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
    for (u64 i = 0; i < string.count; i += 1) cstring[i] = string.data[i];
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
    assert(2 <= base && base <= 10);
    enum { DIGIT_COUNT_MAX = 64 };
    bool is_negative = _num < 0;
    u64 magnitude = is_negative ? 0 - (u64)_num : (u64)_num;
    u64 digit_count = 1;
    for (u64 left = magnitude / base; left > 0 && digit_count < DIGIT_COUNT_MAX; left /= base) digit_count += 1;

    u64 count = is_negative + digit_count;
    char *string = arena_make(arena, size_t_from_u64(count), char);
    if (is_negative) string[0] = '-';
    for (u64 i = 0; i < digit_count; i += 1) {
        string[count - 1 - i] = (char)((magnitude % base) + '0');
        magnitude /= base;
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
    static _Bool fs_executable_path(char *buffer, unsigned long long buffer_size) {
        (void)buffer;
        (void)buffer_size;
        panic("unimplemented for WASM");
        return 0;
    }
    static _Bool fs_file_info(const char *path, fs_File_Info *info) {
        (void)path;
        (void)info;
        panic("unimplemented for WASM");
        return 0;
    }
    static _Bool fs_folder_iterate(fs_Folder_Iterator *it) {
        (void)it;
        panic("unimplemented for WASM");
        return 0;
    }
    static fs_Folder_Iterator fs_folder_iterator(const char *relative_path, fs_Folder_Iterator_Flags flags) {
        (void)relative_path;
        (void)flags;
        panic("unimplemented for WASM");
        return (fs_Folder_Iterator){0};
    }
    static void fs_folder_iterator_end(fs_Folder_Iterator *it) {
        (void)it;
        panic("unimplemented for WASM");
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

#if !PLATFORM_NONE
    extern const char embedded_files[];

    static String base_embedded_files_get(String name) {
        u64 file_count;
        memcpy(&file_count, embedded_files, sizeof file_count);

        String result = {0};
        for (u64 i = 0; i < file_count && result.data == 0; i += 1) {
            Embedded_File_Entry entry;
            memcpy(&entry, embedded_files + sizeof file_count + i * sizeof entry, sizeof entry);

            String entry_name = string_from_cstring(embedded_files + entry.name_offset);
            if (string_equals(entry_name, name)) result = (String){ .data = embedded_files + entry.data_offset, .count = entry.data_size };
        }

        return result;
    }
#endif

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

    (void)fs_close(file);
    *ok = read_ok;
    return result;
}

static bool os_write_entire_file(const char *path, const void *data, u64 count) {
    bool ok = false;

    #if BASE_OS == BASE_OS_WASM
    {
        void js_file_write(const char *name, const void *bytes, u32 count);
        ok = count <= UINT32_MAX;
        if (ok) js_file_write(path, data, (u32)count);
    }
    #else
    {
        fs_File file = fs_open(path, fs_File_Flag_WRITE);
        ok = fs_file_write(file, data, count);
        ok = fs_close(file) && ok;
    }
    #endif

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

    if (BUILD_DEBUG) {
        if (BASE_OS == BASE_OS_WINDOWS) print("%s(%llu,1): note: in %s()", file, line, func);
        else print("%s:%llu: in %s()", file, line, func);
    }
}

static u16 *os_utf16_from_utf8(Arena *arena, const char *utf8, u64 count) {
    size_t source_count = size_t_from_u64(count);
    size_t unit_count = utf16_from_utf8(0, 0, utf8, source_count).destination_units_written;
    u16 *utf16 = arena_make(arena, unit_count + 1, u16);
    (void)utf16_from_utf8(utf16, unit_count, utf8, source_count);
    utf16[unit_count] = 0;
    return utf16;
}

static String os_environment_variable(Arena *arena, const char *name) {
    String value = {0};

    #if BASE_OS == BASE_OS_WINDOWS
    {
        u16 *name_utf16 = os_utf16_from_utf8(arena, name, cstring_length(name));
        u32 unit_capacity = GetEnvironmentVariableW(name_utf16, 0, 0);
        u16 *value_utf16 = arena_make(arena, unit_capacity + 1, u16);
        u32 unit_count = GetEnvironmentVariableW(name_utf16, value_utf16, unit_capacity);

        size_t count = utf8_from_utf16(0, 0, value_utf16, unit_count).destination_units_written;
        char *bytes = arena_make(arena, count + 1, char);
        (void)utf8_from_utf16(bytes, count, value_utf16, unit_count);
        value = (String){ .data = bytes, .count = count };
    }
    #else
    {
        (void)arena;
        (void)name;
        panic("TODO(felix): Read environment variables on this OS.");
    }
    #endif

    return value;
}

static OS_Process_Result os_process_finish(Arena *arena, OS_Process *process, bool stops_it) {
    char *output_data = 0;
    u64 output_count = 0;
    u32 exit_code = 1;
    f64 seconds = 0;
    bool capture_output = !!(process->flags & OS_Process_Flag_CAPTURE_OUTPUT);
    u64 output_capacity = 0;
    u64 output_read_size = 4096;
    #if BASE_OS == BASE_OS_WINDOWS
    {
        if (process->is_started) {
            bool stop_ok = !stops_it || TerminateProcess(process->handle, 1);
            if (!stop_ok) log_error("unable to stop '%s' (error %u)", process->name, RtlGetLastWin32Error());

            enum { READ_COUNT_MAX = 1 << 30 };
            bool reading = capture_output;
            for (u32 read_number = 0; reading && read_number < READ_COUNT_MAX; read_number += 1) {
                output_data = arena_array_reserve(arena, output_data, output_count, &output_capacity, output_count + output_read_size);
                IO_STATUS_BLOCK status_block = {0};
                unsigned long unused_capacity = (unsigned long)MIN(output_capacity - output_count, UINT32_MAX);
                long read_status = NtReadFile(process->output_read_pipe, 0, 0, 0, &status_block, output_data + output_count, unused_capacity, 0, 0);
                reading = read_status >= 0 && status_block.Information > 0;
                if (reading) output_count += status_block.Information;
            }
            ensure(!reading);

            int wait_status = NtWaitForSingleObject(process->handle, false, 0);

            enum { ProcessBasicInformation = 0, ProcessTimes = 4 };
            PROCESS_BASIC_INFORMATION information = {0};
            int query_status = wait_status >= 0 ? NtQueryInformationProcess(process->handle, ProcessBasicInformation, &information, sizeof information, 0) : wait_status;
            if (query_status >= 0) exit_code = (u32)information.ExitStatus;
            else log_error("unable to get the exit code of '%s' (status 0x%x)", process->name, (u32)query_status);

            struct {
                i64 creation;
                i64 exit;
                i64 in_kernel;
                i64 in_program;
            } times = {0};
            int times_status = NtQueryInformationProcess(process->handle, ProcessTimes, &times, sizeof times, 0);
            enum { TIME_UNITS_PER_SECOND = 10 * 1000 * 1000 };
            if (times_status >= 0) seconds = (f64)(times.exit - times.creation) / (f64)TIME_UNITS_PER_SECOND;

            NtClose(process->handle);
            process->handle = 0;
        }
        if (process->output_read_pipe != 0) {
            NtClose(process->output_read_pipe);
            process->output_read_pipe = 0;
        }
    }
    #elif BASE_OS & BASE_OS_ANY_POSIX
    {
        if (process->is_started) {
            enum { SIGKILL = 9 };
            if (stops_it) (void)kill(process->id, SIGKILL);

            enum { READ_COUNT_MAX = 1 << 30 };
            bool reading = capture_output;
            for (u32 read_number = 0; reading && read_number < READ_COUNT_MAX; read_number += 1) {
                output_data = arena_array_reserve(arena, output_data, output_count, &output_capacity, output_count + output_read_size);
                ssize_t read_count = read(process->output_read_file, output_data + output_count, output_capacity - output_count);
                reading = read_count > 0;
                if (reading) output_count += (u64)read_count;
            }
            ensure(!reading);
            if (capture_output) (void)close(process->output_read_file);

            int status = 0;
            pid_t result = waitpid(process->id, &status, 0);
            if (result == -1) log_error("unable to wait on '%s' (errno=%d)", process->name, errno);

            bool wait_ok = result != -1;
            if (wait_ok) {
                if (WIFEXITED(status)) exit_code = (u32)WEXITSTATUS(status);
                else if (WIFSIGNALED(status)) exit_code = 128 + WTERMSIG(status);
            }
            seconds = time_seconds_between_relative_timestamps(process->start_time, time_relative_timestamp());
        }
    }
    #else
    {
        (void)arena;
        (void)capture_output;
        (void)output_capacity;
        (void)output_read_size;
        (void)stops_it;
        panic("unimplemented");
    }
    #endif

    bool prints = !stops_it && !!(process->flags & (OS_Process_Flag_PRINT_EXECUTION_TIME | OS_Process_Flag_PRINT_EXIT_CODE));
    if (prints) {
        print("'%s' exited", process->name);
        if (process->flags & OS_Process_Flag_PRINT_EXECUTION_TIME) print(" after %.2lf seconds", seconds);
        if (process->flags & OS_Process_Flag_PRINT_EXIT_CODE) print(": %u", exit_code);
        print("\n");
    }

    *process = (OS_Process){0};
    OS_Process_Result result = { .exit_code = exit_code, .output = { .data = output_data, .count = output_count } };
    return result;
}

static OS_Process_Result os_process_run(Arena *arena, const char **arguments, const char *directory, OS_Process_Flags flags) {
    OS_Process process = os_process_start(arena, arguments, directory, flags);
    return os_process_finish(arena, &process, false);
}

static OS_Process os_process_start(Arena *arena, const char **arguments, const char *directory, OS_Process_Flags flags) {
    enum { ARGUMENT_COUNT_MAX = 1 << 16 };
    u64 argument_count = 0;
    while (argument_count < ARGUMENT_COUNT_MAX && arguments[argument_count] != 0) argument_count += 1;
    ensure(argument_count < ARGUMENT_COUNT_MAX);

    if (flags & OS_Process_Flag_PRINT_COMMAND_BEFORE_RUNNING) {
        if (directory != 0) print("[./%s] ", directory);
        for (u64 i = 0; i < argument_count; i += 1) print("%s ", arguments[i]);
        print("\n");
    }

    OS_Process process = { .name = arguments[0], .flags = flags, .start_time = time_relative_timestamp() };
    bool capture_output = !!(flags & OS_Process_Flag_CAPTURE_OUTPUT);
    bool capture_errors = capture_output && !!(flags & OS_Process_Flag_CAPTURE_ERRORS);
    #if BASE_OS == BASE_OS_WINDOWS
    {
        Scratch scratch = scratch_begin(arena);

        u64 capacity = 0;
        for (u64 i = 0; i < argument_count; i += 1) {
            u64 escaped_length_at_most = 2 * cstring_length(arguments[i]);
            u64 enclosing_quote_count = 2;
            u64 separator_count = 1;
            capacity += escaped_length_at_most + enclosing_quote_count + separator_count;
        }

        char *command_line = arena_make(scratch.arena, capacity, char);
        u64 command_length = 0;

        for (u64 argument_index = 0; argument_index < argument_count; argument_index += 1) {
            const char *argument = arguments[argument_index];
            u64 argument_length = cstring_length(argument);
            if (argument_index > 0) command_line[command_length++] = ' ';

            bool needs_quotes = argument[0] == 0;
            for (u64 i = 0; i < argument_length; i += 1) needs_quotes |= argument[i] == ' ' || argument[i] == '\t' || argument[i] == '\n' || argument[i] == '\v' || argument[i] == '"';

            if (!needs_quotes) command_length += cstring_copy(command_line + command_length, argument);
            else {
                command_line[command_length++] = '"';
                const char *c = argument;
                bool at_end = false;
                for (u64 part_number = 0; !at_end && part_number <= argument_length; part_number += 1) {
                    u64 backslash_count = 0;
                    while (c < argument + argument_length && *c == '\\') {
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
            enum { PIPE_SIZE = 1024 * 1024 };
            struct _SECURITY_ATTRIBUTES pipe_attributes = { .nLength = sizeof pipe_attributes, .bInheritHandle = true };
            pipe_ok = CreatePipe(&output_read_pipe, &output_write_pipe, &pipe_attributes, PIPE_SIZE);
            pipe_ok = pipe_ok && SetHandleInformation(output_read_pipe, HANDLE_FLAG_INHERIT, 0);
            if (!pipe_ok) log_error("unable to create an output pipe for '%s' (error %u)", arguments[0], RtlGetLastWin32Error());
        }

        STARTUPINFOW startup_info = { .cb = sizeof startup_info };
        if (capture_output) {
            enum { STARTF_USESTDHANDLES = 0x100 };
            RTL_USER_PROCESS_PARAMETERS *parameters = RtlGetCurrentPeb()->ProcessParameters;
            startup_info.dwFlags = STARTF_USESTDHANDLES;
            startup_info.hStdInput = parameters->StandardInput;
            startup_info.hStdOutput = output_write_pipe;
            startup_info.hStdError = capture_errors ? output_write_pipe : parameters->StandardError;
        }

        const u16 *application_name = 0;
        struct _SECURITY_ATTRIBUTES *process_attributes = 0;
        struct _SECURITY_ATTRIBUTES *thread_attributes = 0;
        int inherit_handles = capture_output;
        u32 creation_flags = 0;
        void *environment = 0;
        PROCESS_INFORMATION process_info = {0};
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

        if (pipe_ok && !ok) log_error("unable to start process '%s'; CreateProcessW() failed with error %u", arguments[0], RtlGetLastWin32Error());
        if (ok) NtClose(process_info.hThread);

        process.is_started = ok;
        process.handle = process_info.hProcess;
        process.output_read_pipe = output_read_pipe;
    }
    #elif BASE_OS & BASE_OS_ANY_POSIX
    {
        (void)arena;
        enum { PIPE_READ_END = 0, PIPE_WRITE_END = 1, STANDARD_OUTPUT = 1, STANDARD_ERROR = 2 };
        int output_pipe[2] = { -1, -1 };
        bool pipe_ok = !capture_output || pipe(output_pipe) == 0;
        if (!pipe_ok) log_error("unable to create an output pipe for '%s' (errno=%d)", arguments[0], errno);

        pid_t pid = pipe_ok ? fork() : -1;
        if (pipe_ok && pid < 0) {
            log_error("unable to fork() to start process '%s' (errno=%d)", arguments[0], errno);
        } else if (pid == 0) {
            if (capture_output) {
                (void)dup2(output_pipe[PIPE_WRITE_END], STANDARD_OUTPUT);
                if (capture_errors) (void)dup2(output_pipe[PIPE_WRITE_END], STANDARD_ERROR);
                (void)close(output_pipe[PIPE_READ_END]);
                (void)close(output_pipe[PIPE_WRITE_END]);
            }

            bool directory_ok = directory == 0;
            if (directory != 0) {
                int result = chdir(directory);
                directory_ok = result == 0;
                if (result != 0) log_error("unable to chdir('%s') (errno=%d)", directory, errno);
            }

            if (directory_ok) {
                (void)execvp(arguments[0], (char *const *)arguments);
                log_error("unable to execvp '%s' (errno=%d)", arguments[0], errno);
            }

            os_exit(1);
        } else if (pid > 0) { // parent
            if (capture_output) (void)close(output_pipe[PIPE_WRITE_END]);
            process.is_started = true;
            process.id = pid;
            process.output_read_file = output_pipe[PIPE_READ_END];
        }
    }
    #else
    {
        (void)arena;
        (void)capture_errors;
        panic("unimplemented");
    }
    #endif

    return process;
}

static void os_write_console(const char *bytes, u64 count) {
    // TODO(felix): stderr support
    // NOTE(felix): can't use assert in this function because panic() will call os_write_console, so we'll end up with a recursively failing assert and stack overflow. Instead, use `if (!condition) { breakpoint; abort(); }`
    #if BASE_OS == BASE_OS_WINDOWS
    {
        if (count > UINT32_MAX) {
            breakpoint;
            os_abort();
        }

        bool is_console = false;
        if (WINDOWS_SUBSYSTEM == WINDOWS_SUBSYSTEM_CONSOLE) {
            void *output_handle = RtlGetCurrentPeb()->ProcessParameters->StandardOutput;
            void *invalid_handle_value = (void *)(long long)-1;
            if (output_handle == 0 || output_handle == invalid_handle_value) {
                breakpoint;
                os_abort();
            }

            enum { FileFsDeviceInformation = 4, FILE_DEVICE_CONSOLE = 0x50 };
            IO_STATUS_BLOCK device_status_block = {0};
            FILE_FS_DEVICE_INFORMATION device = {0};
            int device_status = NtQueryVolumeInformationFile(output_handle, &device_status_block, &device, sizeof device, FileFsDeviceInformation);
            is_console = device_status >= 0 && device.DeviceType == FILE_DEVICE_CONSOLE;

            if (!is_console) {
                IO_STATUS_BLOCK status_block = {0};
                int status = NtWriteFile(output_handle, 0, 0, 0, &status_block, bytes, (unsigned)count, 0, 0);

                enum { STATUS_PENDING = 0x103 };
                if (status == STATUS_PENDING) {
                    status = NtWaitForSingleObject(output_handle, false, 0);
                    if (status >= 0) status = status_block.Status;
                }
                if (status < 0 || status_block.Information != count) {
                    breakpoint;
                    os_abort();
                }
            }
        }

        bool writes_debug_output = BUILD_DEBUG || WINDOWS_SUBSYSTEM == WINDOWS_SUBSYSTEM_WINDOWS;
        bool is_writing = is_console || writes_debug_output;
        for (size_t converted = 0; is_writing && converted < count;) {
            enum { UNIT_CAPACITY = 1024 };
            u16 units[UNIT_CAPACITY + 1] = {0};
            utf_Conversion conversion = utf16_from_utf8(units, UNIT_CAPACITY, bytes + converted, (size_t)count - converted);
            converted += 1;
            if (conversion.source_units_converted > 1) converted += conversion.source_units_converted - 1;
            units[conversion.destination_units_written] = 0;
            if (writes_debug_output) OutputDebugStringW(units);

            if (WINDOWS_SUBSYSTEM == WINDOWS_SUBSYSTEM_CONSOLE) {
                unsigned long console_units_written = 0;
                int ok = !is_console || WriteConsoleW(RtlGetCurrentPeb()->ProcessParameters->StandardOutput, units, (unsigned)conversion.destination_units_written, &console_units_written, 0);
                bool is_incomplete = is_console && console_units_written != conversion.destination_units_written;
                if (!ok || is_incomplete) {
                    breakpoint;
                    os_abort();
                }
            }
        }
    }
    #elif BASE_OS & BASE_OS_ANY_POSIX
    {
        int stdout_handle = 1;
        META(may_never_end)
        for (u64 total_written = 0; total_written < count;) {
            enum { os_write_console__EINTR = 4 };
            i64 bytes_written = write(stdout_handle, bytes + total_written, count - total_written);
            bool interrupted = bytes_written < 0 && errno == os_write_console__EINTR;
            if (bytes_written <= 0 && !interrupted) {
                breakpoint;
                os_abort();
            }
            if (bytes_written > 0) total_written += (u64)bytes_written;
        }
    }
    #elif BASE_OS == BASE_OS_WASM
    {
        if (count > UINT32_MAX) {
            breakpoint;
            os_abort();
        }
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
    enum { PRINT_MEMORY_SIZE = 64 * 1024 };
    static thread_local u8 memory[PRINT_MEMORY_SIZE];
    Arena arena = { .memory = memory, .capacity = sizeof memory, .committed = sizeof memory };

    String_Builder output = {0};
    string_builder_reserve_unused(&arena, &output, cstring_length(format));
    string_builder_print_(&arena, &output, format, arguments);
    string_builder_null_terminate(&arena, &output);
    os_write_console(output.data, output.count);
}

static void os_show_fatal_error(const char *file, u64 line, const char *function, const char *format, ...) {
    enum { TEXT_CAPACITY = 4096 };
    va_list arguments;
    va_start(arguments, format);
    char text[TEXT_CAPACITY] = {0};
    (void)small_vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);
    os_write_console(text, cstring_length(text));
    os_write_console("\n", 1);

    if (BUILD_DEBUG) {
        char location[TEXT_CAPACITY] = {0};
        if (BASE_OS == BASE_OS_WINDOWS) (void)small_snprintf(location, sizeof location, "%s(%llu,1): note: in %s()\n", file, line, function);
        else (void)small_snprintf(location, sizeof location, "%s:%llu: in %s()\n", file, line, function);
        os_write_console(location, cstring_length(location));
    }

    #if (BASE_OS == BASE_OS_WINDOWS) && WINDOWS_SUBSYSTEM == WINDOWS_SUBSYSTEM_WINDOWS
    {
        char message[TEXT_CAPACITY] = {0};
        (void)small_snprintf(message, sizeof message, "%s\n\n%s(%llu) in %s()", text, file, line, function);
        u16 message_utf16[TEXT_CAPACITY] = {0};
        (void)utf16_from_utf8(message_utf16, TEXT_CAPACITY - 1, message, (size_t)cstring_length(message));

        enum { MB_ICONERROR = 0x10, MB_TASKMODAL = 0x2000, MB_SETFOREGROUND = 0x10000 };
        (void)MessageBoxW(0, message_utf16, L"panic", MB_ICONERROR | MB_TASKMODAL | MB_SETFOREGROUND);
    }
    #elif BASE_OS == BASE_OS_LINUX && !PLATFORM_NONE
    {
        char message[TEXT_CAPACITY] = {0};
        (void)small_snprintf(message, sizeof message, "%s\n\n%s:%llu in %s()", text, file, line, function);
        linux__fatal_error_notify(message);
    }
    #endif
}

static long long build_source_answer(void *user_data, const cparse_Lexer *lexer, cparse_String name, cparse_String argument);

META(applies_to = cparse__infix_precedence: partial)
META(applies_to = word_from_kind: partial)
#define CPARSE_IMPLEMENTATION
#define CPARSE_ANSWER build_source_answer
#define CPARSE_ASSERT assert
#include "base/cparse.h"

static String base_string_from_cparse_string(cparse_String string) {
    return string_from_pointers(string.start, string.end);
}

static String base_string_from_cparse_token(const cparse_Lexer *lexer) {
    return base_string_from_cparse_string(cparse_token_string_current(lexer));
}

static cparse_String cparse_string_from_base_string(String string) {
    return (cparse_String){ .start = string.data, .end = string.data + string.count };
}

#define OBJECT_IMPLEMENTATION
#define OBJECT_ASSERT assert
#include "base/object_files.h"

#define PNG_IMPLEMENTATION
#define PNG_ASSERT assert
#include "base/png.h"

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
    for (u32 i = 0; i < BUILD_ARGUMENTS_MAX && list[i] != 0; i += 1) build_push_argument(arguments, list[i]);
}

enum {
    BUILD_NUMBER_TYPE_NONE = 0,
    BUILD_NUMBER_TYPE_PLAIN,
    BUILD_NUMBER_TYPE_CONSTANT,

    BUILD_NUMBER_TYPE_FIRST_DISTINCT,
};

enum { BUILD_FOLDER_ENTRY_COUNT_MAX = 1 << 20 };

static bool build_character_is_in_name(char character) {
    bool is_letter = 'a' <= (character | 0x20) && (character | 0x20) <= 'z';
    bool is_digit = '0' <= character && character <= '9';
    return is_letter || is_digit || character == '_';
}

static String build_error_start_text(Arena *arena, const cparse_Lexer *lexer, cparse_Location location) {
    int column = 0;
    int line = cparse_location_line(lexer, location, &column);

    enum { PATH_CAPACITY = 4096 };
    char path_as_given[PATH_CAPACITY] = {0};
    String path = base_string_from_cparse_string(lexer->paths[location.buffer_index]);
    u64 path_count = MIN(path.count, PATH_CAPACITY - 1);
    if (path_count > 0) memcpy(path_as_given, path.data, size_t_from_u64(path_count));
    char absolute_path[PATH_CAPACITY] = {0};
    bool has_absolute_path = path_count > 0 && fs_absolute_path(path_as_given, absolute_path, sizeof absolute_path);

    const char *shown_path = path_count > 0 ? path_as_given : "<MACRO>";
    if (has_absolute_path) shown_path = absolute_path;
    return string_print(arena, "%s(%d,%d): error: ", shown_path, line, column);
}

static void build_log_error_start(const cparse_Lexer *lexer, cparse_Location location) {
    enum { TEXT_CAPACITY = 16 * 1024 };
    u8 memory[TEXT_CAPACITY] = {0};
    Arena arena = { .memory = memory, .capacity = sizeof memory, .committed = sizeof memory };
    print("%S", build_error_start_text(&arena, lexer, location));
}

static bool build_eat_token(cparse_Lexer *lexer, cparse_Token_Kind expected, const char *format, ...) {
    (void)cparse_lex(lexer);

    va_list arguments;
    va_start(arguments, format);
    bool ok = cparse_token_kind(lexer->token) == expected;
    if (!ok) {
        build_log_error_start(lexer, cparse_location_current(lexer));
        print_(format, arguments);
        print("; got '%S'\n", base_string_from_cparse_token(lexer));
    }
    va_end(arguments);

    return ok;
}

static void build_log_error(const cparse_Lexer *lexer, const char *format, ...) {
    build_log_error_start(lexer, cparse_location_current(lexer));
    va_list arguments;
    va_start(arguments, format);
    print_(format, arguments);
    va_end(arguments);
    print("\n");
}

typedef u8 Build_Shader_Language;
enum {
    Build_Shader_Language_GLSL = 0,
    Build_Shader_Language_HLSL,

    Build_Shader_Language_COUNT,
};

typedef u8 Build_Shader_Parameter;
enum {
    Build_Shader_Parameter_ARGUMENTS = 0,
    Build_Shader_Parameter_INSTANCE,
    Build_Shader_Parameter_VARYINGS,
    Build_Shader_Parameter_VERTEX,

    Build_Shader_Parameter_COUNT,
};

typedef u8 Build_Shader_Stage;
enum {
    Build_Shader_Stage_VERTEX = 0,
    Build_Shader_Stage_FRAGMENT,

    Build_Shader_Stage_COUNT,
};

typedef u8 Build_Shader_Vector;
enum {
    Build_Shader_Vector_M3 = 0,
    Build_Shader_Vector_M4,
    Build_Shader_Vector_V2,
    Build_Shader_Vector_V2_I32,
    Build_Shader_Vector_V2_U32,
    Build_Shader_Vector_V3,
    Build_Shader_Vector_V4,
    Build_Shader_Vector_V4_I32,
    Build_Shader_Vector_V4_U32,

    Build_Shader_Vector_COUNT,
};

typedef u8 Build_Shader_Texture;
enum {
    Build_Shader_Texture_FLOAT = 0,
    Build_Shader_Texture_UNSIGNED,

    Build_Shader_Texture_COUNT,
};

static const char *build_shader_texture_names[Build_Shader_Language_COUNT][Build_Shader_Texture_COUNT] = {
    [Build_Shader_Language_GLSL] = {
        [Build_Shader_Texture_FLOAT] = "sampler2D",
        [Build_Shader_Texture_UNSIGNED] = "highp usampler2D",
    },
    [Build_Shader_Language_HLSL] = {
        [Build_Shader_Texture_FLOAT] = "gpu_Texture",
        [Build_Shader_Texture_UNSIGNED] = "gpu_Texture_Unsigned",
    },
};

static u32 build_number_type_index(const cparse_Types *types, const u16 *number_type_index_from_identifier_index, u32 type_index) {
    u32 plain_type_index = types->types[type_index].plain_type_index;
    cparse_Node_Kind plain_type_kind = cparse_type_kind(types->types[plain_type_index]);
    bool is_basic = plain_type_index != 0 && plain_type_index < CPARSE_TYPE_INDEX_FIRST_NOT_BASIC;
    is_basic = is_basic && plain_type_kind != cparse_Node_VOID && plain_type_kind != cparse_Node_AUTO_TYPE;
    bool is_number = is_basic || plain_type_kind == cparse_Node_ENUM;

    u32 distinct = 0;
    u32 type_count = types->type_count;
    for (u32 type_number = 0; type_number < type_count && is_number && distinct == 0 && type_index != plain_type_index; type_number += 1) {
        cparse_Type type = types->types[type_index];
        if (cparse_type_kind(type) == cparse_Node_NAMED_TYPE) distinct = number_type_index_from_identifier_index[type.detail];
        type_index = cparse_type_inner_type_index(type);
    }

    u32 result = is_number ? BUILD_NUMBER_TYPE_PLAIN : BUILD_NUMBER_TYPE_NONE;
    return distinct != 0 ? distinct : result;
}

typedef enum {
    Build_Effect_NONE,
    Build_Effect_CHANGES_ARGUMENTS,
    Build_Effect_SETS,
    Build_Effect_UNKNOWN,
} Build_Effect;

typedef enum {
    Build_Reach_LOCAL,
    Build_Reach_ARGUMENTS,
    Build_Reach_ANYWHERE,
} Build_Reach;

typedef enum {
    Build_Step_BRANCH_END,
    Build_Step_BRANCH_OTHER,
    Build_Step_BRANCH_START,
    Build_Step_CALL,
    Build_Step_CASE,
    Build_Step_CASE_END,
    Build_Step_CHANGE,
    Build_Step_LOOP_END,
    Build_Step_LOOP_START,
} Build_Step_Kind;

typedef struct {
    u32 token_index;
    u32 called_identifier_index;
    Build_Step_Kind kind;
    Build_Reach reach;
    Build_Reach reach_without_body;
    bool loop_body_always_runs;
    bool process_ends_after;
} Build_Step;

typedef struct {
    u32 identifier_index;
    u32 token_index;
    u64 first_step_index;
    u64 step_count;
} Build_Function_Steps;

typedef struct {
    u32 node_index;
    u32 macro_use_index;
    bool is_reported;
} Build_Effect_In_Macro;

typedef struct {
    u32 function_identifier_index;
    u32 parameter_index;
} Build_Invalidation;

typedef struct {
    u32 declarator_index;
    u32 common_body_index;
    u32 first_use_index;
    u32 last_use_index;
    u32 limit_index;
    u32 value_end_index;
    bool is_static;
    bool is_in_wrong_block;
} Build_Local;

enum {
    Build_Report_Group_PROGRAM,
    Build_Report_Group_DECLARATION,
    Build_Report_Group_FUNCTION,
    Build_Report_Group_COUNT,
};

typedef struct {
    u32 order;
    String text;
} Build_Report;

typedef struct {
    Arena *arena;
    Build_Report *items;
    u64 count;
    u64 capacity;
    u64 printed_count;
    u32 order;
} Build_Reports;

typedef struct {
    u64 origins;
    u64 outliving_origins;
    u64 outliving_owner_origins;
    u64 replaced_fields;
    u32 invalid_token_index;
    u32 outliving_invalid_token_index;
} Build_Pointer;

typedef struct {
    Build_Pointer *pointers;
    u32 version;
    bool is_unreachable;
} Build_Pointer_Flow;

typedef struct {
    u32 node_index;
    u32 step;
    u32 flow_count_before;
    bool follows_children;
    bool outer_switch_has_default;
    Build_Pointer_Flow flows[3];
} Build_Level;

enum {
    BUILD_POINTER_ORIGIN_COUNT_MAX = 64,
    BUILD_POINTER_COUNT_MAX = 512,
    BUILD_POINTER_REPORT_COUNT_MAX = 64,
};

typedef struct {
    Arena *arena;
    Build_Reports *reports;
    const cparse_Parser *parser;
    const Build_Invalidation *invalidations;
    u64 invalidation_count;
    u32 *node_indices;
    u64 *symbol_bits;
    bool *is_known_from_symbol_index;
    bool *is_static_from_symbol_index;
    bool *can_point_to_local_from_symbol_index;
    bool *can_point_elsewhere_from_symbol_index;
    u32 *known_count_before_node_index;
    u16 *found_from_node_index;
    bool *adds_origins_from_node_index;
    u32 count;
    u32 report_count;
    u32 reported_token_indices[BUILD_POINTER_REPORT_COUNT_MAX];
    Build_Pointer_Flow flow;
    Build_Pointer_Flow flow_at_break;
    Build_Pointer *saved_pointers;
    u32 flow_count;
    u32 flow_capacity;
    Build_Pointer_Flow flow_at_switch;
    u32 flow_version_last;
    u64 owner_origins;
    bool switch_has_default;
} Build_Pointers;

static u32 build_pointer_find(const Build_Pointers *pointers, u32 node_index);

static bool build_node_is_body(const cparse_Node *nodes, const u32 *parents, u32 node_index) {
    cparse_Node_Kind next_kind = cparse_node_kind(nodes[node_index + 1]);
    cparse_Node_Kind kind = cparse_node_kind(nodes[node_index]);
    bool is_body = kind == cparse_Node_BLOCK;
    switch (cparse_node_kind(nodes[parents[node_index]])) {
        case cparse_Node_DO: is_body = next_kind == cparse_Node_LOOP_STEP; break;
        case cparse_Node_FOR: case cparse_Node_WHILE: is_body = node_index + 1 == parents[node_index]; break;
        case cparse_Node_IF: {
            bool is_else_if = kind == cparse_Node_IF && cparse_node_kind(nodes[node_index - nodes[node_index].subtree_size]) == cparse_Node_ELSE;
            is_body = kind != cparse_Node_IF_CONDITION && kind != cparse_Node_ELSE && next_kind != cparse_Node_IF_CONDITION && !is_else_if;
        } break;
        default: break;
    }
    return is_body;
}

static u32 build_node_dereferenced(const cparse_Parser *parser, u32 node_index) {
    bool is_dereference = true;
    for (u32 inner_number = 0; is_dereference && inner_number < CPARSE_PARSER_DEPTH_MAX; inner_number += 1) {
        is_dereference = cparse_node_is(parser, node_index, cparse_Node_PREFIX, '*');
        node_index -= is_dereference;
    }
    return node_index;
}

static bool build_node_is_place(const cparse_Parser *parser, u32 node_index) {
    cparse_Node_Kind kind = cparse_node_kind(parser->nodes[node_index]);
    bool is_dereference = cparse_node_is(parser, node_index, cparse_Node_PREFIX, '*');
    return is_dereference || kind == cparse_Node_INDEX || kind == cparse_Node_MEMBER || kind == cparse_Node_NAME;
}

static bool build_parameter_can_change(const cparse_Types *types, u32 parameter_type_index) {
    cparse_Type parameter = types->types[parameter_type_index];
    bool is_pointer = false;
    bool is_constant = false;
    if (cparse_type_kind(parameter) != cparse_Node_ELLIPSIS) {
        cparse_Type type = cparse_type_plain(types, cparse_type_inner_type_index(parameter));
        is_pointer = cparse_type_kind(type) == cparse_Node_POINTER;
        is_constant = is_pointer && cparse_type_kind(types->types[cparse_type_skip(types, cparse_type_inner_type_index(type), CPARSE_TYPE_TYPEDEF)]) == cparse_Node_CONST;
    }
    return is_pointer && !is_constant;
}

static Build_Effect build_effect(const cparse_Parser *parser, u32 node_index) {
    Build_Effect effect = Build_Effect_NONE;
    switch (cparse_node_kind(parser->nodes[node_index])) {
        case cparse_Node_CALL: {
            const cparse_Types *types = &parser->symbols->types;
            cparse_Type function = cparse_called_function_type(parser, node_index);
            bool is_known = cparse_type_kind(function) == cparse_Node_FUNCTION;
            bool has_parameter = false;
            u32 parameter_number = 0;
            for (u32 parameter_index = is_known ? function.detail : 0; parameter_index != 0 && parameter_number < types->type_count; parameter_index = types->types[parameter_index].detail) {
                parameter_number += 1;
                has_parameter = cparse_type_kind(types->types[cparse_type_inner_type_index(types->types[parameter_index])]) != cparse_Node_VOID;
                if (build_parameter_can_change(types, parameter_index)) effect = Build_Effect_CHANGES_ARGUMENTS;
            }
            assert(parameter_number < types->type_count);
            if (is_known && !has_parameter) effect = Build_Effect_UNKNOWN;
        } break;
        case cparse_Node_INFIX: case cparse_Node_PREFIX: switch (cparse_node_token_kind(parser, node_index)) {
            case '=': case cparse_Token_BIT_AND_ASSIGN: case cparse_Token_BIT_OR_ASSIGN: case cparse_Token_DIVIDE_ASSIGN: case cparse_Token_LEFT_SHIFT_ASSIGN:
            case cparse_Token_MINUS_ASSIGN: case cparse_Token_MINUS_MINUS: case cparse_Token_MODULO_ASSIGN: case cparse_Token_MULTIPLY_ASSIGN: case cparse_Token_PLUS_ASSIGN:
            case cparse_Token_PLUS_PLUS: case cparse_Token_RIGHT_SHIFT_ASSIGN: case cparse_Token_XOR_ASSIGN: effect = Build_Effect_SETS; break;
            default: break;
        } break;
        case cparse_Node_POSTFIX: effect = Build_Effect_SETS; break;
        default: break;
    }
    return effect;
}

static bool build_is_word_character(char character) {
    bool is_digit = '0' <= character && character <= '9';
    char lower = (char)(character | 32);
    bool is_letter = 'a' <= lower && lower <= 'z';
    return character == '_' || is_digit || is_letter;
}

static u32 build_place_root_index(const cparse_Parser *parser, u32 place_index) {
    const cparse_Node *nodes = parser->nodes;
    u32 root_index = place_index;
    bool has_inner = true;
    for (u32 inner_number = 0; has_inner && inner_number < place_index; inner_number += 1) {
        cparse_Node_Kind kind = cparse_node_kind(nodes[root_index]);
        bool is_dereference = cparse_node_is(parser, root_index, cparse_Node_PREFIX, '*');
        has_inner = is_dereference || kind == cparse_Node_INDEX || kind == cparse_Node_MEMBER;
        if (kind == cparse_Node_INDEX) root_index -= nodes[root_index - 1].subtree_size;
        if (has_inner) root_index -= 1;
    }
    return root_index;
}

static u32 build_place_whole(const cparse_Parser *parser, const u32 *parents, u32 place_index) {
    const cparse_Types *types = &parser->symbols->types;
    bool searching = true;
    u32 node_count = parser->node_count;
    for (u32 outer_number = 0; searching && outer_number < node_count; outer_number += 1) {
        bool is_pointer = cparse_type_kind(cparse_type_plain(types, cparse_node_type_index(parser, place_index))) == cparse_Node_POINTER;
        u32 outer_index = parents[place_index];
        cparse_Node_Kind outer_kind = cparse_node_kind(parser->nodes[outer_index]);
        bool is_indexed = outer_kind == cparse_Node_INDEX && place_index != outer_index - 1;
        bool is_part = outer_kind == cparse_Node_MEMBER || is_indexed;
        searching = !is_pointer && is_part;
        if (searching) place_index = outer_index;
    }
    return place_index;
}
static u32 build_pointer_base(const cparse_Parser *parser, u32 place_index);
static bool build_pointer_expression_is_same(const cparse_Parser *parser, u32 node_index_a, u32 node_index_b);
static bool build_pointer_is_inside(const cparse_Parser *parser, u32 path_index, u32 place_index);

static bool build_place_is_shared(const cparse_Parser *parser, const bool *is_pointed_to_from_symbol_index, u32 place_index) {
    bool is_shared = build_pointer_base(parser, place_index) != 0;
    if (!is_shared) {
        u32 root_index = build_place_root_index(parser, place_index);
        const cparse_Symbols *symbols = parser->symbols;
        u32 symbol_index = cparse_node_kind(parser->nodes[root_index]) == cparse_Node_NAME ? symbols->symbol_or_type_index_from_node_index[root_index] : 0;
        bool is_variable = symbol_index != 0 && symbols->symbols[symbol_index].kind == cparse_Symbol_VARIABLE;
        if (is_variable) {
            const cparse_Types *types = &symbols->types;
            cparse_Type type = types->types[cparse_type_skip(types, symbols->symbols[symbol_index].data.type_index, CPARSE_TYPE_TYPEDEF)];
            u32 array_number = 0;
            while (cparse_type_kind(type) == cparse_Node_ARRAY && array_number < types->type_count) {
                array_number += 1;
                type = types->types[cparse_type_skip(types, cparse_type_inner_type_index(type), CPARSE_TYPE_TYPEDEF)];
            }
            assert(array_number < types->type_count);
            bool is_constant = cparse_type_kind(type) == cparse_Node_CONST;
            bool is_reachable = symbols->symbols[symbol_index].is_global || is_pointed_to_from_symbol_index[symbol_index];
            is_shared = !is_constant && is_reachable;
        }
    }
    return is_shared;
}

static bool build_effect_can_change(const cparse_Parser *parser, const u32 *parents, const bool *is_pointed_to_from_symbol_index, u32 effect_index, u32 value_first_index, u32 value_end_index) {
    const cparse_Types *types = &parser->symbols->types;
    const cparse_Node *nodes = parser->nodes;
    Build_Effect effect = build_effect(parser, effect_index);
    bool can_change = false;
    for (u32 read_index = value_first_index; effect != 0 && !can_change && read_index < value_end_index; read_index += 1) {
        bool is_read = false;
        bool is_shared = false;
        if (build_node_is_place(parser, read_index)) {
            u32 whole_index = build_place_whole(parser, parents, read_index);
            bool is_address = cparse_node_is(parser, parents[whole_index], cparse_Node_PREFIX, '&');
            u32 user_index = parents[is_address ? parents[whole_index] : whole_index];
            u32 cast_number = 0;
            while (cparse_node_kind(nodes[user_index]) == cparse_Node_CAST && cast_number < parser->node_count) {
                cast_number += 1;
                user_index = parents[user_index];
            }
            assert(cast_number < parser->node_count);

            bool is_whole = read_index == whole_index;
            u32 type_index = cparse_node_type_index(parser, read_index);
            cparse_Node_Kind type_kind = cparse_type_kind(cparse_type_plain(types, type_index));
            bool reads_value = !is_address && type_kind != cparse_Node_ARRAY;
            bool is_passed = cparse_node_kind(nodes[user_index]) == cparse_Node_CALL;
            bool whole_is_read = is_passed || reads_value;
            is_read = is_whole ? whole_is_read : type_kind == cparse_Node_POINTER;
            is_shared = is_read && build_place_is_shared(parser, is_pointed_to_from_symbol_index, read_index);
            if (is_read && is_whole && is_passed) is_shared = is_shared || cparse_type_has_pointer(parser->symbols, type_index);
        }

        if (is_read) switch (effect) {
            case Build_Effect_CHANGES_ARGUMENTS: {
                cparse_Type function = cparse_called_function_type(parser, effect_index);
                u32 parameter_count = 0;
                for (u32 other_index = function.detail; other_index != 0 && parameter_count < types->type_count; other_index = types->types[other_index].detail) parameter_count += 1;
                assert(parameter_count < types->type_count);
                u32 argument_position = cparse_node_child_count(nodes, effect_index) - 1;
                u32 parameter_position = parameter_count;
                u32 parameter_index = function.detail;
                for (u32 argument_index = effect_index; argument_position > 0 && !can_change && cparse_node_child_previous(nodes, effect_index, &argument_index); argument_position -= 1) {
                    bool is_named = argument_position <= parameter_position;
                    u32 skip_count = is_named ? parameter_position - argument_position : 0;
                    for (u32 i = 0; i < skip_count; i += 1) {
                        parameter_index = types->types[parameter_index].detail;
                        parameter_position -= 1;
                    }
                    if (is_named && build_parameter_can_change(types, parameter_index)) {
                        u32 passed_index = argument_index;
                        while (passed_index > 0 && cparse_node_kind(nodes[passed_index]) == cparse_Node_CAST) passed_index -= 1;
                        if (cparse_node_is(parser, passed_index, cparse_Node_PREFIX, '&')) passed_index -= 1;
                        bool is_own_place = build_node_is_place(parser, passed_index) && !build_place_is_shared(parser, is_pointed_to_from_symbol_index, passed_index) && !cparse_type_has_pointer(parser->symbols, cparse_node_type_index(parser, passed_index));
                        can_change = is_shared && !is_own_place;
                        for (u32 place_index = argument_index + 1 - nodes[argument_index].subtree_size; !can_change && place_index <= argument_index; place_index += 1) if (build_node_is_place(parser, place_index)) {
                            bool is_array = cparse_type_kind(cparse_type_plain(types, cparse_node_type_index(parser, place_index))) == cparse_Node_ARRAY;
                            bool is_given = is_array || cparse_node_is(parser, parents[place_index], cparse_Node_PREFIX, '&');
                            if (is_given) can_change = build_pointer_is_inside(parser, read_index, place_index) || build_pointer_is_inside(parser, place_index, read_index);
                        }
                    }
                }
            } break;
            case Build_Effect_SETS: {
                bool is_infix = cparse_node_kind(nodes[effect_index]) == cparse_Node_INFIX;
                u32 set_index = is_infix ? effect_index - 1 - nodes[effect_index - 1].subtree_size : effect_index - 1;
                can_change = build_pointer_is_inside(parser, read_index, set_index) || build_pointer_is_inside(parser, set_index, read_index);
                if (is_shared) can_change = can_change || build_place_is_shared(parser, is_pointed_to_from_symbol_index, set_index);
            } break;
            case Build_Effect_UNKNOWN: can_change = is_shared; break;
            default: break;
        }
    }
    return can_change;
}

static bool build_token_is_written_after(const cparse_Parser *parser, u32 token_index_before, u32 token_index) {
    cparse_Location before = cparse_token_location(parser, token_index_before);
    cparse_Location location = cparse_token_location(parser, token_index);
    return location.buffer_index == before.buffer_index && location.byte_index > before.byte_index;
}

static bool build_type_is_called_by_os(const cparse_Types *types, const bool *is_called_by_os_from_identifier_index, u32 type_index) {
    enum { SKIPPED = CPARSE_TYPE_QUALIFIERS | cparse_type_flag(cparse_Node_POINTER) };
    bool is_called_by_os = false;
    bool searching = true;
    u32 type_count = types->type_count;
    for (u32 type_number = 0; searching && type_number < type_count; type_number += 1) {
        cparse_Type type = types->types[cparse_type_skip(types, type_index, SKIPPED)];
        searching = cparse_type_kind(type) == cparse_Node_NAMED_TYPE;
        if (searching) {
            is_called_by_os = is_called_by_os_from_identifier_index[type.detail];
            searching = !is_called_by_os;
            type_index = cparse_type_inner_type_index(type);
        }
    }
    return is_called_by_os;
}

static u32 build_skipped_code_name_find(const cparse_Parser *parser, u32 token_index_before, u32 token_index_after, String name) {
    cparse_Location after = cparse_token_location(parser, token_index_after);
    const char *text = parser->lexer->buffers[after.buffer_index];
    bool is_written_after = build_token_is_written_after(parser, token_index_before, token_index_after);
    cparse_Location before = cparse_token_location(parser, token_index_before);
    u64 at = before.byte_index;
    while (is_written_after && at < after.byte_index && text[at] != '#') at += 1;
    bool may_have_directive = is_written_after && at < after.byte_index;
    if (may_have_directive) at = before.byte_index + base_string_from_cparse_string(cparse_token_string_at(parser, token_index_before)).count;

    u32 name_byte_index = 0;
    bool has_directive = false;
    bool line_is_empty = false;
    while (may_have_directive && at < after.byte_index) {
        char character = text[at];
        u64 end = at + 1;
        if (character == '/' && text[at + 1] == '/') {
            while (end < after.byte_index && text[end] != '\n') end += 1;
        } else if (character == '/' && text[at + 1] == '*') {
            end += 1;
            bool comment_ends = false;
            for (; end < after.byte_index && !comment_ends; end += 1) comment_ends = text[end] == '*' && text[end + 1] == '/';
            end += 1;
        } else if (build_is_word_character(character)) {
            while (end < after.byte_index && build_is_word_character(text[end])) end += 1;
            String word = { .data = &text[at], .count = end - at };
            bool is_name = has_directive && string_equals(word, name) && text[at - 1] != '.' && text[at - 1] != '>';
            if (is_name && name_byte_index == 0) name_byte_index = (u32)at;
        }
        bool starts_directive = character == '#' && line_is_empty;
        has_directive = has_directive || starts_directive;
        bool is_blank = character == ' ' || character == '\t' || character == '\r';
        bool stays_empty = line_is_empty && is_blank;
        line_is_empty = character == '\n' || stays_empty;
        u64 size_after_first = end - at - 1;
        at += 1;
        at += size_after_first;
    }
    return name_byte_index;
}

static u32 build_pointer_add(Build_Pointers *pointers, u32 node_index) {
    u32 pointer_index = build_pointer_find(pointers, node_index);
    if (pointer_index == pointers->count) {
        ensure(pointers->count < BUILD_POINTER_COUNT_MAX);
        pointers->node_indices[pointer_index] = node_index;
        pointers->count += 1;

        const cparse_Node *nodes = pointers->parser->nodes;
        bool is_declarator = cparse_node_kind(nodes[node_index]) == cparse_Node_DECLARATOR;
        u32 part_count = is_declarator ? 1 : nodes[node_index].subtree_size;
        for (u32 part = 0; part < part_count; part += 1) if (is_declarator || cparse_node_kind(nodes[node_index - part]) == cparse_Node_NAME) {
            u32 symbol_index = pointers->parser->symbols->symbol_or_type_index_from_node_index[node_index - part];
            pointers->is_known_from_symbol_index[symbol_index] = true;
            pointers->symbol_bits[pointer_index] |= (u64)1 << (symbol_index % 64);
        }
    }
    return pointer_index;
}

static u64 build_pointer_origins(const Build_Pointers *pointers, u32 node_index);
static u64 build_pointer_field_bit(const cparse_Parser *parser, u32 node_index);
static bool build_pointer_outlives_function(const Build_Pointers *pointers, u32 node_index);

static void build_pointer_flow_changed(Build_Pointers *pointers) {
    pointers->flow_version_last += 1;
    pointers->flow.version = pointers->flow_version_last;
}

static void build_pointer_assign(Build_Pointers *pointers, u32 node_index, u64 origins) {
    Build_Pointer *states = pointers->flow.pointers;
    u32 same_index = build_pointer_find(pointers, node_index);

    const cparse_Node *nodes = pointers->parser->nodes;
    bool is_simple = cparse_node_kind(nodes[node_index]) == cparse_Node_NAME || cparse_node_kind(nodes[node_index]) == cparse_Node_DECLARATOR;
    bool can_change = !is_simple || pointers->is_known_from_symbol_index[pointers->parser->symbols->symbol_or_type_index_from_node_index[node_index]];
    u32 first_node_index = is_simple ? node_index : node_index + 1 - nodes[node_index].subtree_size;
    cparse_Node_Kind first_kind = cparse_node_kind(nodes[first_node_index]);
    bool starts_with_symbol = first_kind == cparse_Node_NAME || first_kind == cparse_Node_DECLARATOR;
    u64 symbol_bit = starts_with_symbol ? (u64)1 << (pointers->parser->symbols->symbol_or_type_index_from_node_index[first_node_index] % 64) : 0;
    u32 size_changed = cparse_node_kind(nodes[node_index]) == cparse_Node_DECLARATOR ? 1 : nodes[node_index].subtree_size;
    u32 pointer_count = pointers->count;
    for (u32 i = 0; can_change && i < pointer_count; i += 1) if ((pointers->symbol_bits[i] & symbol_bit) == symbol_bit) {
        u32 path_index = pointers->node_indices[i];
        bool is_declarator = cparse_node_kind(nodes[path_index]) == cparse_Node_DECLARATOR;
        u32 part_count = is_declarator ? 1 : nodes[path_index].subtree_size;
        bool changes = i == same_index;
        for (u32 part = 1; part < part_count && !changes; part += 1) if (nodes[path_index - part].subtree_size == size_changed) changes = build_pointer_expression_is_same(pointers->parser, path_index - part, node_index);
        if (changes) {
            bool contains_changed = build_pointer_is_inside(pointers->parser, path_index, node_index);
            Build_Pointer before = states[i];
            states[i] = (Build_Pointer){0};
            build_pointer_flow_changed(pointers);
            if (!contains_changed) {
                states[i].outliving_origins = before.outliving_origins;
                states[i].outliving_owner_origins = before.outliving_owner_origins;
                states[i].outliving_invalid_token_index = before.outliving_invalid_token_index;
            }
            if (i < BUILD_POINTER_ORIGIN_COUNT_MAX) for (u32 other = 0; other < pointer_count; other += 1) {
                states[other].origins &= ~((u64)1 << i);
                states[other].outliving_origins &= ~((u64)1 << i);
                states[other].outliving_owner_origins &= ~((u64)1 << i);
            }
        }
    }

    u32 object_index = cparse_node_kind(nodes[node_index]) == cparse_Node_MEMBER ? build_pointer_find(pointers, node_index - 1) : pointers->count;
    u64 field_bit = object_index < pointers->count ? build_pointer_field_bit(pointers->parser, node_index) : 0;
    if (field_bit != 0) {
        const cparse_Symbols *symbols = pointers->parser->symbols;
        cparse_Type object = cparse_type_plain(&symbols->types, cparse_node_type_index(pointers->parser, node_index - 1));
        cparse_Struct found = symbols->structs[object.detail];
        states[object_index].replaced_fields |= field_bit;
        build_pointer_flow_changed(pointers);

        bool all_are_replaced = true;
        for (u32 i = 0; i < found.field_count; i += 1) if (cparse_type_has_pointer(symbols, symbols->fields[found.first_field_index + i].type_index)) {
            all_are_replaced = all_are_replaced && i < 64 && !!(states[object_index].replaced_fields & ((u64)1 << (i % 64)));
        }
        if (all_are_replaced) states[object_index] = (Build_Pointer){ .replaced_fields = states[object_index].replaced_fields };
    }

    if (same_index < pointers->count) {
        states[same_index].origins = origins;
        build_pointer_flow_changed(pointers);
        if (build_pointer_outlives_function(pointers, node_index)) {
            u32 base_index = build_pointer_base(pointers->parser, node_index);
            u64 owner_origins = base_index != 0 ? build_pointer_origins(pointers, base_index) : 0;
            states[same_index].outliving_origins = origins & ~owner_origins;
            states[same_index].outliving_owner_origins = owner_origins;
        }
    }
}

static bool build_pointer_expression_is_same(const cparse_Parser *parser, u32 node_index_a, u32 node_index_b) {
    const u32 *symbol_indices = parser->symbols->symbol_or_type_index_from_node_index;

    const cparse_Node *nodes = parser->nodes;
    bool b_is_declarator = cparse_node_kind(nodes[node_index_b]) == cparse_Node_DECLARATOR;
    bool a_is_declarator = cparse_node_kind(nodes[node_index_a]) == cparse_Node_DECLARATOR;
    u32 count = a_is_declarator ? 1 : nodes[node_index_a].subtree_size;
    bool is_same = count == (b_is_declarator ? 1 : nodes[node_index_b].subtree_size);
    for (u32 i = 0; i < count && is_same; i += 1) {
        cparse_Node a = nodes[node_index_a - i];
        cparse_Node_Kind kind_a = a_is_declarator ? cparse_Node_NAME : cparse_node_kind(a);
        cparse_Node b = nodes[node_index_b - i];
        cparse_Node_Kind kind_b = b_is_declarator ? cparse_Node_NAME : cparse_node_kind(b);
        is_same = kind_a == kind_b;
        if (kind_a == cparse_Node_NAME) is_same = is_same && symbol_indices[node_index_a - i] == symbol_indices[node_index_b - i];
        else if (is_same) {
            String text_a = base_string_from_cparse_string(cparse_token_string_at(parser, cparse_node_token_index(a)));
            String text_b = base_string_from_cparse_string(cparse_token_string_at(parser, cparse_node_token_index(b)));
            is_same = string_equals(text_a, text_b);
        }
    }
    return is_same;
}

static u32 build_pointer_find(const Build_Pointers *pointers, u32 node_index) {
    cparse_Node_Kind kind = cparse_node_kind(pointers->parser->nodes[node_index]);
    bool is_place = kind == cparse_Node_DECLARATOR || build_node_is_place(pointers->parser, node_index);
    u32 first_node_index = kind == cparse_Node_DECLARATOR ? node_index : node_index + 1 - pointers->parser->nodes[node_index].subtree_size;
    cparse_Node_Kind first_kind = cparse_node_kind(pointers->parser->nodes[first_node_index]);
    bool first_has_symbol = first_kind == cparse_Node_NAME || first_kind == cparse_Node_DECLARATOR;
    bool starts_with_symbol = is_place && first_has_symbol;
    bool can_be_known = starts_with_symbol && pointers->is_known_from_symbol_index[pointers->parser->symbols->symbol_or_type_index_from_node_index[first_node_index]];
    u32 result = can_be_known ? 0 : pointers->count;
    bool is_remembered = can_be_known && pointers->found_from_node_index != 0 && pointers->found_from_node_index[node_index] != 0;
    if (is_remembered) result = pointers->found_from_node_index[node_index] - 1u;
    u64 symbol_bit = can_be_known ? (u64)1 << (pointers->parser->symbols->symbol_or_type_index_from_node_index[first_node_index] % 64) : 0;
    bool searching = !is_remembered && can_be_known;
    u32 pointer_count = pointers->count;
    for (u32 i = 0; i < pointer_count && searching; i += 1) {
        searching = !(pointers->symbol_bits[i] & symbol_bit) || !build_pointer_expression_is_same(pointers->parser, pointers->node_indices[i], node_index);
        result = searching ? pointer_count : i;
    }
    if (can_be_known && pointers->found_from_node_index != 0) pointers->found_from_node_index[node_index] = (u16)(result + 1);
    return result;
}

static Build_Pointer_Flow build_pointer_flow_copy(Build_Pointers *pointers) {
    ensure(pointers->flow_count < pointers->flow_capacity);
    Build_Pointer_Flow copy = { .pointers = &pointers->saved_pointers[(u64)pointers->flow_count * pointers->count], .version = pointers->flow.version, .is_unreachable = pointers->flow.is_unreachable };
    pointers->flow_count += 1;
    memcpy(copy.pointers, pointers->flow.pointers, pointers->count * sizeof(Build_Pointer));
    return copy;
}

static void build_pointer_flow_join(Build_Pointers *pointers, Build_Pointer_Flow *flow, Build_Pointer_Flow other) {
    bool may_differ = flow->version != other.version && !other.is_unreachable;
    u32 pointer_count = pointers->count;
    if (may_differ && flow->is_unreachable) memcpy(flow->pointers, other.pointers, pointer_count * sizeof(Build_Pointer));
    for (u32 i = 0; i < pointer_count && may_differ && !flow->is_unreachable; i += 1) {
        Build_Pointer *a = &flow->pointers[i];
        const Build_Pointer *b = &other.pointers[i];
        bool origins_are_same = a->origins == b->origins && a->outliving_origins == b->outliving_origins && a->outliving_owner_origins == b->outliving_owner_origins;
        bool is_same = origins_are_same && a->replaced_fields == b->replaced_fields && a->outliving_invalid_token_index == b->outliving_invalid_token_index && a->invalid_token_index == b->invalid_token_index;
        if (!is_same) {
            a->origins |= b->origins;
            a->replaced_fields &= b->replaced_fields;
            a->outliving_origins |= b->outliving_origins;
            a->outliving_owner_origins |= b->outliving_owner_origins;
            a->outliving_invalid_token_index = MAX(a->outliving_invalid_token_index, b->outliving_invalid_token_index);
            a->invalid_token_index = MAX(a->invalid_token_index, b->invalid_token_index);
        }
    }
    if (may_differ) {
        pointers->flow_version_last += 1;
        flow->version = flow->is_unreachable ? other.version : pointers->flow_version_last;
    }
    flow->is_unreachable = flow->is_unreachable && other.is_unreachable;
}

static u32 build_pointer_base(const cparse_Parser *parser, u32 place_index) {
    const cparse_Symbols *symbols = parser->symbols;
    const cparse_Node *nodes = parser->nodes;
    u32 base_index = 0;
    bool has_inner = true;
    u32 inner_number_max = place_index;
    for (u32 inner_number = 0; has_inner && base_index == 0 && inner_number <= inner_number_max; inner_number += 1) {
        cparse_Node_Kind kind = cparse_node_kind(nodes[place_index]);
        u32 inner_index = place_index - 1;
        if (kind == cparse_Node_INDEX) inner_index -= nodes[inner_index].subtree_size;

        bool is_dereference = cparse_node_is(parser, place_index, cparse_Node_PREFIX, '*');
        has_inner = is_dereference || kind == cparse_Node_INDEX || kind == cparse_Node_MEMBER;
        u32 inner_type_index = has_inner ? cparse_type_skip(&symbols->types, cparse_node_type_index(parser, inner_index), CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS) : 0;
        if (cparse_type_kind(symbols->types.types[inner_type_index]) == cparse_Node_POINTER) base_index = inner_index;
        place_index = inner_index;
    }
    return base_index;
}

static Build_Reach build_place_reach(const cparse_Parser *parser, const Build_Reach *reach_from_symbol_index, u32 place_index) {
    u32 pointer_base_index = build_pointer_base(parser, place_index);
    bool goes_through_pointer = pointer_base_index != 0;
    Build_Reach reach = goes_through_pointer ? Build_Reach_ANYWHERE : Build_Reach_LOCAL;
    u32 root_index = build_place_root_index(parser, place_index);
    u32 symbol_index = cparse_node_kind(parser->nodes[root_index]) == cparse_Node_NAME ? parser->symbols->symbol_or_type_index_from_node_index[root_index] : 0;
    cparse_Symbol symbol = parser->symbols->symbols[symbol_index];
    bool is_variable = symbol_index != 0 && symbol.kind == cparse_Symbol_VARIABLE;
    if (is_variable) {
        bool goes_through_two_pointers = goes_through_pointer && build_pointer_base(parser, pointer_base_index) != 0;
        Build_Reach root_reach = symbol.is_global ? Build_Reach_ANYWHERE : reach_from_symbol_index[symbol_index];
        if (root_reach == Build_Reach_ANYWHERE) reach = Build_Reach_ANYWHERE;
        else if (root_reach == Build_Reach_ARGUMENTS && goes_through_pointer && !goes_through_two_pointers) reach = Build_Reach_ARGUMENTS;
    }
    return reach;
}

static u32 build_pointer_invalidated_node(const Build_Pointers *pointers, u32 call_node_index, bool *owner_stays) {
    const cparse_Node *nodes = pointers->parser->nodes;
    u32 called_identifier_index = cparse_token_identifier_index(pointers->parser, cparse_node_token_index(nodes[call_node_index]) - 1);

    u32 result = 0;
    bool takes_struct_pointer = false;
    for (u64 i = 0; i < pointers->invalidation_count; i += 1) if (pointers->invalidations[i].function_identifier_index == called_identifier_index) {
        u32 argument_count = cparse_node_child_count(nodes, call_node_index) - 1;
        u32 argument_position = argument_count;
        for (u32 child_index = call_node_index; argument_position > pointers->invalidations[i].parameter_index && cparse_node_child_previous(nodes, call_node_index, &child_index);) {
            argument_position -= 1;
            result = child_index;
        }

        const cparse_Types *types = &pointers->parser->symbols->types;
        cparse_Type function = cparse_called_function_type(pointers->parser, call_node_index);
        u32 parameter_type_index = cparse_type_kind(function) == cparse_Node_FUNCTION ? function.detail : 0;
        for (u32 position = argument_count; position > pointers->invalidations[i].parameter_index + 1; position -= 1) parameter_type_index = types->types[parameter_type_index].detail;
        cparse_Type parameter = cparse_type_plain(types, cparse_type_inner_type_index(types->types[parameter_type_index]));
        cparse_Type pointed_to = cparse_type_plain(types, cparse_type_inner_type_index(parameter));
        takes_struct_pointer = cparse_type_kind(parameter) == cparse_Node_POINTER && cparse_type_kind(pointed_to) == cparse_Node_STRUCT;
    }
    while (result > 0 && cparse_node_kind(nodes[result]) == cparse_Node_CAST) result -= 1;
    bool is_address = cparse_node_is(pointers->parser, result, cparse_Node_PREFIX, '&');
    result -= is_address;
    *owner_stays = is_address || takes_struct_pointer;

    cparse_Node_Kind kind = cparse_node_kind(nodes[result]);
    bool can_be_known = kind == cparse_Node_NAME || kind == cparse_Node_MEMBER || kind == cparse_Node_INDEX;
    return can_be_known ? result : 0;
}

static u64 build_pointer_field_bit(const cparse_Parser *parser, u32 node_index) {
    enum { FIELD_COUNT_MAX = 64 };
    u64 result = 0;
    if (cparse_node_kind(parser->nodes[node_index]) == cparse_Node_MEMBER) {
        const cparse_Symbols *symbols = parser->symbols;
        cparse_Type object = cparse_type_plain(&symbols->types, cparse_node_type_index(parser, node_index - 1));
        if (cparse_type_kind(object) == cparse_Node_STRUCT) {
            cparse_Struct found = symbols->structs[object.detail];
            u32 position = cparse_member_field_index(parser, node_index) - found.first_field_index;
            if (position < found.field_count && position < FIELD_COUNT_MAX) result = (u64)1 << position;
        }
    }
    return result;
}

static bool build_pointer_is_inside(const cparse_Parser *parser, u32 path_index, u32 place_index) {
    const cparse_Node *nodes = parser->nodes;
    bool is_inside = build_pointer_expression_is_same(parser, path_index, place_index);
    if (cparse_node_kind(nodes[path_index]) != cparse_Node_DECLARATOR) {
        u32 base_index = build_pointer_base(parser, path_index);
        bool has_inner = true;
        u32 inner_number_max = path_index;
        for (u32 inner_number = 0; has_inner && !is_inside && inner_number <= inner_number_max; inner_number += 1) {
            cparse_Node_Kind kind = cparse_node_kind(nodes[path_index]);
            has_inner = kind == cparse_Node_INDEX || kind == cparse_Node_MEMBER;
            if (has_inner) path_index -= kind == cparse_Node_INDEX ? 1 + nodes[path_index - 1].subtree_size : 1;
            has_inner = has_inner && path_index != base_index;
            is_inside = has_inner && build_pointer_expression_is_same(parser, path_index, place_index);
        }
    }
    return is_inside;
}

static u64 build_pointer_origins(const Build_Pointers *pointers, u32 node_index) {

    const cparse_Parser *parser = pointers->parser;
    const cparse_Node *nodes = parser->nodes;
    const cparse_Symbols *symbols = parser->symbols;
    pointers->adds_origins_from_node_index[node_index] = true;
    u64 origins = 0;
    u32 first_part_index = node_index + 1 - nodes[node_index].subtree_size;
    for (u32 part_end_index = node_index + 1; part_end_index > first_part_index; part_end_index -= 1) if (pointers->adds_origins_from_node_index[part_end_index - 1]) {
        u32 part_index = part_end_index - 1;
        pointers->adds_origins_from_node_index[part_index] = false;
        cparse_Node node = nodes[part_index];
        cparse_Node_Kind kind = cparse_node_kind(node);
        bool is_list = kind == cparse_Node_COMPOUND_LITERAL || kind == cparse_Node_INITIALIZER || kind == cparse_Node_INITIALIZER_LIST;

        u32 type_index = is_list ? 0 : cparse_node_type_index(parser, part_index);
        cparse_Node_Kind type_kind = cparse_type_kind(cparse_type_plain(&symbols->types, type_index));
        bool can_have_origins = is_list || type_kind == cparse_Node_ARRAY || type_kind == cparse_Node_POINTER || type_kind == cparse_Node_STRUCT || type_kind == cparse_Node_UNION;
        if (type_kind == cparse_Node_STRUCT || type_kind == cparse_Node_UNION) can_have_origins = cparse_type_has_pointer(symbols, type_index);

        u32 pointer_index = can_have_origins ? build_pointer_find(pointers, part_index) : pointers->count;
        if (pointer_index < pointers->count) {
            origins |= pointers->flow.pointers[pointer_index].origins;
            u64 own_origin = pointer_index < BUILD_POINTER_ORIGIN_COUNT_MAX ? (u64)1 << pointer_index : 0;
            if (type_kind != cparse_Node_POINTER || !(pointers->owner_origins & own_origin)) origins |= own_origin;
        }
        bool type_has_fields = type_kind == cparse_Node_STRUCT || type_kind == cparse_Node_UNION;
        bool is_place = kind == cparse_Node_NAME || kind == cparse_Node_INDEX || kind == cparse_Node_MEMBER;
        bool can_hold_paths = type_has_fields && is_place;
        u64 symbol_bit = 0;
        if (can_hold_paths) {
            u32 first_node_index = part_index + 1 - node.subtree_size;
            bool starts_with_symbol = cparse_node_kind(nodes[first_node_index]) == cparse_Node_NAME;
            u32 symbol_index = starts_with_symbol ? symbols->symbol_or_type_index_from_node_index[first_node_index] : 0;
            can_hold_paths = starts_with_symbol && pointers->is_known_from_symbol_index[symbol_index];
            symbol_bit = (u64)1 << (symbol_index % 64);
        }
        for (u32 i = 0; can_hold_paths && i < pointers->count; i += 1) {
            bool has_origins = pointers->flow.pointers[i].origins != 0 && !!(pointers->symbol_bits[i] & symbol_bit);
            if (has_origins && i != pointer_index && build_pointer_is_inside(parser, pointers->node_indices[i], part_index)) origins |= pointers->flow.pointers[i].origins;
        }

        cparse_Token_Kind token_kind = cparse_node_token_kind(parser, part_index);
        bool takes_address = kind == cparse_Node_PREFIX && token_kind == '&';
        bool is_inner_place = kind == cparse_Node_INDEX || kind == cparse_Node_MEMBER;
        bool is_inner_array = type_kind == cparse_Node_ARRAY && is_inner_place;
        bool is_place_in_memory = takes_address || is_inner_array;
        if (!can_have_origins) {
        } else if (is_place_in_memory) {
            u32 base_index = build_pointer_base(parser, part_index - takes_address);
            if (base_index != 0) pointers->adds_origins_from_node_index[base_index] = true;
        } else if (kind == cparse_Node_MEMBER) {
            bool object_is_pointer = cparse_type_kind(cparse_type_plain(&symbols->types, cparse_node_type_index(parser, part_index - 1))) == cparse_Node_POINTER;
            u32 owner_index = object_is_pointer ? build_pointer_find(pointers, part_index - 1) : pointers->count;
            if (owner_index < pointers->count && owner_index < BUILD_POINTER_ORIGIN_COUNT_MAX) origins |= pointers->owner_origins & ((u64)1 << owner_index);
            u32 object_index = object_is_pointer ? pointers->count : build_pointer_find(pointers, part_index - 1);
            bool is_replaced = object_index < pointers->count && pointers->flow.pointers[object_index].replaced_fields != 0 && !!(pointers->flow.pointers[object_index].replaced_fields & build_pointer_field_bit(parser, part_index));
            if (!object_is_pointer && !is_replaced) pointers->adds_origins_from_node_index[part_index - 1] = true;
        } else {
            bool owner_stays = false;
            u32 invalidated_node_index = kind == cparse_Node_CALL ? build_pointer_invalidated_node(pointers, part_index, &owner_stays) : 0;

            u32 copied_argument_count = 0;
            cparse_Type function = kind == cparse_Node_CALL ? cparse_called_function_type(parser, part_index) : (cparse_Type){0};
            cparse_Type last_parameter = symbols->types.types[cparse_type_kind(function) == cparse_Node_FUNCTION ? function.detail : 0];
            if (cparse_type_kind(last_parameter) == cparse_Node_ELLIPSIS) {
                u32 named_parameter_count = 0;
                for (u32 i = last_parameter.detail; i != 0 && named_parameter_count < symbols->types.type_count; i = symbols->types.types[i].detail) named_parameter_count += 1;
                assert(named_parameter_count < symbols->types.type_count);
                copied_argument_count = cparse_node_child_count(nodes, part_index) - 1 - named_parameter_count;
            }
            u32 parameter_type_index = cparse_type_kind(function) == cparse_Node_FUNCTION ? function.detail : 0;
            if (cparse_type_kind(last_parameter) == cparse_Node_ELLIPSIS) parameter_type_index = last_parameter.detail;
            cparse_Type result_type = cparse_type_plain(&symbols->types, type_index);
            bool result_can_change = type_kind == cparse_Node_POINTER && cparse_type_kind(symbols->types.types[cparse_type_skip(&symbols->types, cparse_type_inner_type_index(result_type), CPARSE_TYPE_TYPEDEF)]) != cparse_Node_CONST;

            bool steps_by_one = token_kind == cparse_Token_PLUS_PLUS || token_kind == cparse_Token_MINUS_MINUS;
            bool is_step_before = kind == cparse_Node_PREFIX && steps_by_one;
            bool is_step = kind == cparse_Node_POSTFIX || is_step_before;
            bool gives_last = token_kind == ',' || token_kind == '=';
            bool is_infix_of_last = kind == cparse_Node_INFIX && gives_last;
            bool takes_last = kind == cparse_Node_CAST || is_step || is_infix_of_last;
            bool takes_all = is_list || kind == cparse_Node_CALL || kind == cparse_Node_INFIX || kind == cparse_Node_TERNARY;
            bool has_child = takes_last || takes_all;
            u32 child_count_max = nodes[part_index].subtree_size - 1;
            for (u32 i = 0, child_index = part_index; i < child_count_max && has_child && cparse_node_child_previous(nodes, part_index, &child_index); i += 1) {
                bool is_copied = copied_argument_count > 0;
                if (is_copied) copied_argument_count -= 1;
                else if (parameter_type_index != 0) {
                    cparse_Type parameter = cparse_type_plain(&symbols->types, cparse_type_inner_type_index(symbols->types.types[parameter_type_index]));
                    bool is_pointer = cparse_type_kind(parameter) == cparse_Node_POINTER;
                    bool is_constant = is_pointer && cparse_type_kind(symbols->types.types[cparse_type_skip(&symbols->types, cparse_type_inner_type_index(parameter), CPARSE_TYPE_TYPEDEF)]) == cparse_Node_CONST;
                    is_copied = result_can_change && is_constant;
                    parameter_type_index = symbols->types.types[parameter_type_index].detail;
                }
                bool is_invalidated = invalidated_node_index != 0 && invalidated_node_index <= child_index && child_index - nodes[child_index].subtree_size < invalidated_node_index;
                if (!is_invalidated && !is_copied) pointers->adds_origins_from_node_index[child_index] = true;

                bool is_address = cparse_node_is(parser, child_index, cparse_Node_PREFIX, '&');
                u32 argument_index = kind == cparse_Node_CALL && !is_copied ? build_pointer_find(pointers, child_index - is_address) : pointers->count;
                if (argument_index < pointers->count && argument_index < BUILD_POINTER_ORIGIN_COUNT_MAX) origins |= pointers->owner_origins & ((u64)1 << argument_index);
                has_child = !takes_last;
            }
        }
    }
    return origins;
}

static bool build_pointer_outlives_function(const Build_Pointers *pointers, u32 node_index) {
    const cparse_Parser *parser = pointers->parser;
    bool is_declarator = cparse_node_kind(parser->nodes[node_index]) == cparse_Node_DECLARATOR;
    u32 first_node_index = is_declarator ? node_index : node_index + 1 - parser->nodes[node_index].subtree_size;
    u32 symbol_index = parser->symbols->symbol_or_type_index_from_node_index[first_node_index];
    u32 base_index = is_declarator ? 0 : build_pointer_base(parser, node_index);
    bool base_is_name = base_index != 0 && cparse_node_kind(parser->nodes[base_index]) == cparse_Node_NAME;
    bool base_is_to_local = base_is_name && pointers->can_point_to_local_from_symbol_index[symbol_index] && !pointers->can_point_elsewhere_from_symbol_index[symbol_index];
    bool is_static = pointers->is_static_from_symbol_index[symbol_index];
    bool is_global = parser->symbols->symbols[symbol_index].is_global;
    bool outlives_function = is_global || is_static;
    return base_index == 0 ? outlives_function : !base_is_to_local;
}

static void build_report(Build_Reports *reports, const cparse_Lexer *lexer, cparse_Location location, const char *format, ...) {
    String start = build_error_start_text(reports->arena, lexer, location);
    va_list arguments;
    va_start(arguments, format);
    String_Builder message = {0};
    string_builder_print_(reports->arena, &message, format, arguments);
    va_end(arguments);

    reports->items = arena_array_reserve(reports->arena, reports->items, reports->count, &reports->capacity, reports->count + 1);
    reports->items[reports->count] = (Build_Report){
        .order = reports->order,
        .text = string_print(reports->arena, "%S%S", start, (String){ .data = message.data, .count = message.count }),
    };
    reports->count += 1;
}

static void build_pointers_check_outliving(Build_Pointers *pointers) {
    const cparse_Parser *parser = pointers->parser;
    u32 pointer_count = pointers->count;
    for (u32 i = 0; i < pointer_count && !pointers->flow.is_unreachable; i += 1) {
        u32 invalid_token_index = pointers->flow.pointers[i].outliving_invalid_token_index;
        u32 token_index = cparse_node_token_index(parser->nodes[pointers->node_indices[i]]);
        for (u32 report_index = 0; report_index < pointers->report_count; report_index += 1) if (pointers->reported_token_indices[report_index] == token_index) invalid_token_index = 0;
        if (invalid_token_index != 0 && pointers->report_count < BUILD_POINTER_REPORT_COUNT_MAX) {
            pointers->reported_token_indices[pointers->report_count] = token_index;
            pointers->report_count += 1;

            u32 name_index = pointers->node_indices[i];
            cparse_Node_Kind kind = cparse_node_kind(parser->nodes[name_index]);
            u32 inner_number_max = name_index;
            bool is_inside = true;
            for (u32 inner_number = 0; inner_number < inner_number_max && is_inside; inner_number += 1) {
                is_inside = kind == cparse_Node_INDEX || kind == cparse_Node_PREFIX;
                if (is_inside) {
                    name_index -= kind == cparse_Node_INDEX ? 1 + parser->nodes[name_index - 1].subtree_size : 1;
                    kind = cparse_node_kind(parser->nodes[name_index]);
                }
            }
            String function = base_string_from_cparse_string(cparse_token_string_at(parser, invalid_token_index - 1));
            while (function.count > 1 && function.data[function.count - 1] == '_') function.count -= 1;
            String name = base_string_from_cparse_string(cparse_token_string_at(parser, cparse_node_token_index(parser->nodes[name_index])));
            build_report(pointers->reports, parser->lexer, cparse_token_use_location(parser, invalid_token_index), "`%S` makes `%S` invalid. Set it again before returning, or set it to 0\n", function, name);
        }
    }
}

static String build_shader_cast_text(Arena *arena, Build_Shader_Language language, String type_name, String value) {
    bool is_hlsl = language == Build_Shader_Language_HLSL;
    return string_print(arena, is_hlsl ? "((%S)(%S))" : "%S(%S)", type_name, value);
}

static String build_shader_construct_text(Arena *arena, Build_Shader_Language language, String type_name, String values) {
    bool is_hlsl = language == Build_Shader_Language_HLSL;
    String text = {0};
    if (is_hlsl && string_equals(values, S("0"))) text = build_shader_cast_text(arena, language, type_name, values);
    else {
        bool is_struct = string_starts_with(type_name, S("c_"));
        text = string_print(arena, is_hlsl && is_struct ? "make_%S(%S)" : "%S(%S)", type_name, values);
    }
    return text;
}

static String build_shader_texture_name(Build_Shader_Language language, const cparse_Types *types, const u32 texture_identifier_indices[Build_Shader_Texture_COUNT], u32 type_index) {
    cparse_Type type = types->types[cparse_type_skip(types, type_index, CPARSE_TYPE_QUALIFIERS)];
    String name = {0};
    for (Build_Shader_Texture i = 0; i < Build_Shader_Texture_COUNT && cparse_type_kind(type) == cparse_Node_NAMED_TYPE; i += 1) {
        if (type.detail == texture_identifier_indices[i]) name = string_from_cstring(build_shader_texture_names[language][i]);
    }
    return name;
}

static String build_shader_type_name(Build_Shader_Language language, const u32 vector_type_indices[Build_Shader_Vector_COUNT], u32 type_index) {
    String name = {0};
    switch (type_index) {
        case (u32)cparse_Node_BOOL: name = S("bool"); break;
        case (u32)cparse_Node_FLOAT: name = S("float"); break;
        case (u32)cparse_Node_INT: name = S("int"); break;
        case (u32)cparse_Node_INT_UNSIGNED: name = S("uint"); break;
        case (u32)cparse_Node_VOID: name = S("void"); break;
        default: {
            for (Build_Shader_Vector i = 0; i < Build_Shader_Vector_COUNT; i += 1) {
                if (vector_type_indices[i] == type_index) {
                    static const char *vector_names[Build_Shader_Language_COUNT][Build_Shader_Vector_COUNT] = {
                        [Build_Shader_Language_GLSL] = {
                            [Build_Shader_Vector_M3] = "mat3",
                            [Build_Shader_Vector_M4] = "mat4",
                            [Build_Shader_Vector_V2] = "vec2",
                            [Build_Shader_Vector_V2_I32] = "ivec2",
                            [Build_Shader_Vector_V2_U32] = "uvec2",
                            [Build_Shader_Vector_V3] = "vec3",
                            [Build_Shader_Vector_V4] = "vec4",
                            [Build_Shader_Vector_V4_I32] = "ivec4",
                            [Build_Shader_Vector_V4_U32] = "uvec4",
                        },
                        [Build_Shader_Language_HLSL] = {
                            [Build_Shader_Vector_M3] = "float3x3",
                            [Build_Shader_Vector_M4] = "float4x4",
                            [Build_Shader_Vector_V2] = "float2",
                            [Build_Shader_Vector_V2_I32] = "int2",
                            [Build_Shader_Vector_V2_U32] = "uint2",
                            [Build_Shader_Vector_V3] = "float3",
                            [Build_Shader_Vector_V4] = "float4",
                            [Build_Shader_Vector_V4_I32] = "int4",
                            [Build_Shader_Vector_V4_U32] = "uint4",
                        },
                    };

                    name = string_from_cstring(vector_names[language][i]);
                }
            }
        } break;
    }
    return name;
}

typedef struct {
    u64 first;
    u64 last;
} Build_Value_Range;

static String build_enum_values_absent(Arena *arena, const cparse_Parser *parser, const u16 *number_type_index_from_symbol_index, u32 enum_type_index, const Build_Value_Range *present, u32 present_count, u64 value_max) {
    enum { SHOWN_COUNT_MAX = 4 };
    String_Builder absent = {0};
    u32 absent_count = 0;
    const cparse_Symbols *symbols = parser->symbols;
    for (u32 part = 0; part < 2; part += 1) {
        u32 symbol_index_first = part == 0 ? 1 : symbols->symbol_capacity - symbols->local_symbol_count;
        u32 symbol_index_end = part == 0 ? symbols->file_symbol_count : symbols->symbol_capacity;
        for (u32 symbol_index = symbol_index_first; symbol_index < symbol_index_end; symbol_index += 1) if (number_type_index_from_symbol_index[symbol_index] == enum_type_index) {
            cparse_Symbol symbol = symbols->symbols[symbol_index];
            u64 value = (u64)symbol.data.enum_value;
            bool is_absent = symbol.kind == cparse_Symbol_ENUM_CONSTANT && value <= value_max;
            for (u32 range_index = 0; is_absent && range_index < present_count; range_index += 1) is_absent = value < present[range_index].first || value > present[range_index].last;
            if (is_absent && absent_count < SHOWN_COUNT_MAX) {
                string_builder_print(arena, &absent, "%s`%S`", absent_count == 0 ? "" : ", ", base_string_from_cparse_string(cparse_identifier_string(parser->lexer, symbol.identifier_index)));
            }
            absent_count += is_absent;
        }
    }
    if (absent_count > SHOWN_COUNT_MAX) string_builder_print(arena, &absent, " and %u more", absent_count - SHOWN_COUNT_MAX);
    return string_builder_string(absent);
}

static bool build_shader_type_is_number(cparse_Node_Kind type_kind) {
    bool is_number = false;
    switch (type_kind) {
        case cparse_Node_BOOL:
        case cparse_Node_DOUBLE:
        case cparse_Node_FLOAT:
        case cparse_Node_INT:
        case cparse_Node_INT_UNSIGNED: is_number = true; break;
        default: break;
    }
    return is_number;
}

static String build_cparse_error_text(Arena *arena, cparse_Error error) {
    String text = {0};
    if (error.kind == cparse_Error_TOKEN_MISSING) {
        switch (error.expected_token_kind) {
            case cparse_Token_IDENTIFIER: text = S("expected a name"); break;
            case cparse_Token_WHILE: text = S("expected `while`"); break;
            default: text = string_print(arena, "expected `%c`", error.expected_token_kind); break;
        }
    } else {
        static const char *texts[cparse_Error_COUNT] = {
            [cparse_Error_NONE] = 0,
            [cparse_Error_BRACKET_NOT_CLOSED] = "this bracket is never closed",
            [cparse_Error_BUFFERS_FULL] = "too many files; define `CPARSE_BUFFER_COUNT_MAX` to a larger number",
            [cparse_Error_CHARACTER_NOT_CLOSED] = "character constant has no closing quote after one character",
            [cparse_Error_CHARACTER_UNEXPECTED] = "unexpected character",
            [cparse_Error_CODE_TOO_DEEP] = "code is nested too deeply; define `CPARSE_PARSER_DEPTH_MAX` to a larger number",
            [cparse_Error_COMMENT_NOT_CLOSED] = "block comment has no closing `*/`",
            [cparse_Error_CONDITION_ANSWER_MISSING] = "`NAME(...)` in `#if` condition is not a macro; define `CPARSE_ANSWER` and set `answer_user_data` in `cparse_Lexer` to give its value",
            [cparse_Error_CONDITION_COLON_MISSING] = "`?` has no `:` in `#if` condition",
            [cparse_Error_CONDITION_COLON_UNEXPECTED] = "`:` has no `?` in `#if` condition",
            [cparse_Error_CONDITION_DEFINED_INVALID] = "expected `defined NAME` or `defined(NAME)`",
            [cparse_Error_CONDITION_DIVISION_BY_ZERO] = "division by zero in `#if`",
            [cparse_Error_CONDITION_NUMBER_TOO_LARGE] = "number in `#if` is too large",
            [cparse_Error_CONDITION_OPERAND_MISSING] = "expected a number, a name or `(` in `#if` condition",
            [cparse_Error_CONDITION_OPERATOR_MISSING] = "expected an operator in `#if` condition",
            [cparse_Error_CONDITION_PARENTHESIS_NOT_CLOSED] = "`(` has no closing `)` in `#if` condition",
            [cparse_Error_CONDITION_PARENTHESIS_NOT_OPENED] = "`)` has no opening `(` in `#if` condition",
            [cparse_Error_CONDITION_SHIFT_INVALID] = "shift in `#if` is negative or larger than 63",
            [cparse_Error_CONDITION_TOO_DEEP] = "`#if` condition is nested too deeply",
            [cparse_Error_DECLARATION_MISSING] = "expected a declaration",
            [cparse_Error_DIRECTIVE_NAME_MISSING] = "expected a directive name after `#`",
            [cparse_Error_DIRECTIVE_UNKNOWN] = "unknown preprocessor directive",
            [cparse_Error_ELSE_REPEATED] = "`#elif` or `#else` after `#else`",
            [cparse_Error_ESCAPE_INVALID] = "invalid escape sequence",
            [cparse_Error_EXPANSION_STACK_FULL] = "files and macros are nested too deeply; define `CPARSE_EXPANSION_STACK_DEPTH` to a larger number",
            [cparse_Error_EXPANSION_TOO_LONG] = "macros expand to too many tokens; define `CPARSE_EXPANSION_ROUND_COUNT_MAX` to a larger number",
            [cparse_Error_EXPRESSION_MISSING] = "expected an expression",
            [cparse_Error_FILE_TOO_LARGE] = "this file is too large; the limit is 16 MB",
            [cparse_Error_FUNCTION_RETURN_INVALID] = "a function cannot return a function or an array",
            [cparse_Error_GENERATED_TEXT_FULL] = "text generated by macros is too long; give `cparse_init` more memory",
            [cparse_Error_IDENTIFIERS_FULL] = "identifier table is full; give `cparse_init` more memory",
            [cparse_Error_IF_MISSING] = "`#elif`, `#else` or `#endif` has no `#if`",
            [cparse_Error_IF_NOT_CLOSED] = "`#if` has no `#endif`",
            [cparse_Error_IF_TOO_DEEP] = "more than 64 nested `#if`s in one file",
            [cparse_Error_INITIALIZER_NAME_UNKNOWN] = "the type of this list has no such field or index",
            [cparse_Error_INITIALIZER_RANGE_UNSUPPORTED] = "an index range can only be the last index, and its value must set whole elements",
            [cparse_Error_INITIALIZER_VALUE_EXTRA] = "this list has more values than its type",
            [cparse_Error_MACRO_ARGUMENTS_CONTAIN_DIRECTIVE] = "preprocessor directive inside macro arguments",
            [cparse_Error_MACRO_ARGUMENTS_FULL] = "macro arguments are too long; give `cparse_init` more memory",
            [cparse_Error_MACRO_ARGUMENTS_NOT_CLOSED] = "macro arguments have no closing `)`",
            [cparse_Error_MACRO_ARGUMENT_COUNT_WRONG] = "wrong number of macro arguments",
            [cparse_Error_MACRO_NAME_MISSING] = "expected a macro name",
            [cparse_Error_MACRO_PARAMETER_MISSING] = "`#` in a macro must be followed by a parameter",
            [cparse_Error_MACRO_PASTE_INVALID] = "`##` in a macro does not make one valid token",
            [cparse_Error_NAME_OR_BODY_MISSING] = "expected a name or `{`",
            [cparse_Error_NODES_FULL] = "too many nodes; give the parser a larger `node_capacity`",
            [cparse_Error_NUMBER_DIGITS_MISSING] = "expected digits after the number prefix",
            [cparse_Error_NUMBER_DIGIT_INVALID] = "digit is not valid in the base of this number",
            [cparse_Error_NUMBER_EXPONENT_MISSING] = "expected digits in the exponent",
            [cparse_Error_NUMBER_SUFFIX_INVALID] = "number has an invalid suffix",
            [cparse_Error_PRAGMA_MACRO_INVALID] = "expected `(\"NAME\")` after `#pragma push_macro` or `#pragma pop_macro`",
            [cparse_Error_PRAGMA_PACK_INVALID] = "expected `(push, 1)`, `(pop)`, `(1)` or `()` after `#pragma pack`; the number must be 1, 2, 4, 8 or 16, and at most 32 pushes can be open",
            [cparse_Error_SAVED_MACROS_FULL] = "too many macros saved with `#pragma push_macro`; give `cparse_init` more memory",
            [cparse_Error_STRING_NOT_CLOSED] = "string has no closing quote before the end of the line",
            [cparse_Error_SYMBOLS_FULL] = "symbol table is full; give `cparse_symbols_init` more memory",
            [cparse_Error_TOKENS_END_MISSING] = "the tokens stop before the end of the file",
            [cparse_Error_TOKENS_FULL] = "too many tokens for one parser",
            [cparse_Error_TOKEN_MISSING] = 0,
            [cparse_Error_TYPES_FULL] = "type table is full; give `cparse_types_init` or `cparse_symbols_init` more memory",
            [cparse_Error_TYPE_INVALID] = "these words do not make a type",
            [cparse_Error_TYPE_MISSING] = "expected a type",
        };

        assert(texts[error.kind] != 0);
        text = string_from_cstring(texts[error.kind]);
    }
    return text;
}

typedef struct {
    bool applies;
    const char *name;
    const char *argument;
    const char *value;
} Build_Compiler_Answer;

typedef struct {
    String path;
    String contents;
    u32 folder_index;
    u32 pass_when_read;
    bool is_included_once;
} Build_Source_File;

enum { BUILD_SOURCE_FOLDER_COUNT_MAX = 64 };

typedef struct {
    Arena *arena;

    const Build_Compiler_Answer *compiler_answers;
    u64 compiler_answer_count;
    String_Builder generated_code;

    Build_Source_File *files;
    u64 file_count;
    u64 file_capacity;

    const char *folders[BUILD_SOURCE_FOLDER_COUNT_MAX];
    u32 folder_count;
    bool has_clang_folders;
    bool has_windows_folders;
    bool system_folders_are_known;
    bool writes_checks;
    bool has_undefined_name;
} Build_Source;

static u64 build_source_current_file_index(const Build_Source *source, const cparse_Lexer *lexer) {
    const char *path = lexer->paths[cparse_location_current(lexer).buffer_index].start;

    u64 file_index = source->file_count;
    while (file_index > 0 && source->files[file_index].path.data != path) file_index -= 1;
    return file_index;
}

static u64 build_source_file_find(META(invalidates) Build_Source *source, const cparse_Lexer *lexer, cparse_String operand, bool search_after_current_folder) {
    Arena *arena = source->arena;
    bool include_ok = false;
    cparse_Include include = cparse_include_operand(operand, &include_ok);
    String name = base_string_from_cparse_string(include.path);

    source->files = arena_array_reserve(arena, source->files, source->file_count + 1, &source->file_capacity, source->file_count + 2);

    bool must_find_system_folders = include.is_system && !source->system_folders_are_known;
    if (must_find_system_folders) {
        if (BASE_OS != BASE_OS_WINDOWS) panic("TODO(felix): Find the system header folders on this OS.");

        String variables[2] = {0};
        if (source->has_clang_folders) variables[0] = os_environment_variable(arena, "PATH");
        if (source->has_windows_folders) variables[1] = os_environment_variable(arena, "INCLUDE");

        for (u64 i = 0; i < COUNT_OF(variables); i += 1) {
            bool is_path = i == 0;
            String left = variables[i];
            u64 variable_size = left.count;
            for (u64 folder_number = 0; folder_number < variable_size && left.count > 0; folder_number += 1) {
                u64 count = 0;
                while (count < left.count && left.data[count] != ';') count += 1;
                String folder = string_range(left, 0, count);
                left = string_range(left, MIN(count + 1, left.count), left.count);

                const char *found = 0;
                if (!is_path && folder.count > 0) found = cstring_print(arena, "%S\\", folder);

                bool has_clang = is_path && folder.count > 0 && fs_exists(cstring_print(arena, "%S\\clang.exe", folder));
                if (has_clang) {
                    fs_Folder_Iterator it = fs_folder_iterator(cstring_print(arena, "%S\\..\\lib\\clang", folder), 0);
                    for (u32 entry_number = 0; entry_number < BUILD_FOLDER_ENTRY_COUNT_MAX && fs_folder_iterate(&it); entry_number += 1) found = cstring_print(arena, "%S\\..\\lib\\clang\\%s\\include\\", folder, it.info.name);
                    fs_folder_iterator_end(&it);
                    left.count = 0;
                }

                if (found != 0) {
                    assert(source->folder_count < BUILD_SOURCE_FOLDER_COUNT_MAX);
                    source->folders[source->folder_count] = found;
                    source->folder_count += 1;
                }
            }
        }
        source->system_folders_are_known = true;
    }

    u64 current_file_index = build_source_current_file_index(source, lexer);
    String current_folder = S("src/");
    u32 first_folder_index = 0;
    if (current_file_index != 0) {
        const Build_Source_File *current = &source->files[current_file_index];
        u64 folder_end = current->path.count;
        while (folder_end > 0 && current->path.data[folder_end - 1] != '/' && current->path.data[folder_end - 1] != '\\') folder_end -= 1;
        current_folder = string_range(current->path, 0, folder_end);
        if (search_after_current_folder) first_folder_index = current->folder_index + 1;
    }

    u64 found_index = 0;
    bool searches_current_folder = !include.is_system && !search_after_current_folder;
    u32 folder_count = source->folder_count;
    for (u32 i = searches_current_folder ? 0 : first_folder_index + 1; include_ok && found_index == 0 && i <= folder_count; i += 1) {
        bool is_current_folder = i == 0;
        u32 folder_index = is_current_folder ? 0 : i - 1;
        if (is_current_folder && current_file_index != 0) folder_index = source->files[current_file_index].folder_index;
        String folder = is_current_folder ? current_folder : string_from_cstring(source->folders[folder_index]);
        String path = string_print(arena, "%S%S", folder, name);

        for (u64 file_index = 1; file_index <= source->file_count && found_index == 0; file_index += 1) {
            if (string_equals(source->files[file_index].path, path)) found_index = file_index;
        }

        if (found_index == 0) {
            bool read_ok = false;
            String contents = os_read_entire_file(arena, cstring_from_string(arena, path), &read_ok);
            if (read_ok) {
                source->file_count += 1;
                found_index = source->file_count;
                source->files[found_index] = (Build_Source_File){ .path = path, .contents = contents, .folder_index = folder_index };
            }
        }
    }

    return found_index;
}

static bool build_rules_apply(String path) {
    bool result = string_starts_with(path, S("src"));
    for (u64 i = 0; i < path.count; i += 1) result = result && !string_starts_with(string_range(path, i, path.count), S("third_party"));
    return result;
}

static long long build_source_answer(void *user_data, const cparse_Lexer *lexer, cparse_String name, cparse_String argument) {

    String name_string = base_string_from_cparse_string(name);
    bool has_argument = argument.start != 0;
    bool is_undefined = !has_argument && !string_equals(name_string, S("defined"));
    bool rules_apply = is_undefined && build_rules_apply(base_string_from_cparse_string(lexer->paths[cparse_location_current(lexer).buffer_index]));
    Build_Source *source = user_data;
    String argument_string = has_argument ? base_string_from_cparse_string(argument) : (String){0};
    if (rules_apply) {
        build_log_error(lexer, "`%S` is not defined here. Define it as 0 or 1", name_string);
        source->has_undefined_name = true;
    }
    bool is_include_next = string_equals(name_string, S("__has_include_next"));
    bool is_file_question = is_include_next || string_equals(name_string, S("__has_include"));
    bool asks_for_file = has_argument && is_file_question;
    i64 value = 0;
    if (asks_for_file) value = build_source_file_find(source, lexer, argument, is_include_next) != 0;

    for (u64 i = 0; has_argument && i < source->compiler_answer_count; i += 1) {
        Build_Compiler_Answer answer = source->compiler_answers[i];
        bool matches = answer.applies && answer.argument != 0 && string_equals(string_from_cstring(answer.name), name_string) && string_equals(string_from_cstring(answer.argument), argument_string);
        if (matches) value = int_from_string_base(string_from_cstring(answer.value), 10);
    }

    bool is_system_file = !is_include_next && string_starts_with(argument_string, S("<"));
    bool compiler_can_check = !asks_for_file || is_system_file;
    bool writes_check = source->writes_checks && compiler_can_check;
    if (writes_check) {
        String_Builder *generated_code = &source->generated_code;
        const char *question = has_argument ? cstring_print(source->arena, "%S(%S)", name_string, argument_string) : cstring_print(source->arena, "defined(%S)", name_string);
        string_builder_print(source->arena, generated_code, "#if %s != %lld\n    #error the metaprogram thinks `%s` is %lld\n#endif\n", question, value, question, value);
    }

    return value;
}

// https://learn.microsoft.com/en-us/windows/win32/api/d3dcommon/nn-d3dcommon-id3d10blob
typedef struct ID3DBlob {
    struct {
        void *QueryInterface;
        void *AddRef;
        void *Release;
        void *(*GetBufferPointer)(struct ID3DBlob *);
        size_t (*GetBufferSize)(struct ID3DBlob *);
    } *lpVtbl;
} ID3DBlob;

typedef struct {
    const char *name;
    const char *target;
    String text;
    String bytecode;
    String error;
} Build_HLSL_Stage;

typedef struct {
    Build_HLSL_Stage *stages;
    u32 stage_count;
    volatile u32 stage_started_count;
    long (*D3DCompile)(const void *source, size_t source_size, const char *source_name, const void *defines, void *include, const char *entry_point, const char *target, unsigned flags1, unsigned flags2, ID3DBlob **code, ID3DBlob **error_messages);
    long (*D3DStripShader)(const void *bytecode, size_t bytecode_size, unsigned strip_flags, ID3DBlob **stripped);
} Build_HLSL;

static Thread_Result build_hlsl_compile(void *thread) {
    Build_HLSL *hlsl = thread_entry_start(thread);
    u32 stage_index = atomic_add_u32(&hlsl->stage_started_count, 1);
    u32 stage_count = hlsl->stage_count;
    for (u32 round = 0; round < stage_count && stage_index < stage_count; round += 1) {
        enum { D3DCOMPILE_ENABLE_STRICTNESS = 1 << 11, D3DCOMPILE_OPTIMIZATION_LEVEL3 = 1 << 15 };
        ID3DBlob *code = 0;
        ID3DBlob *messages = 0;
        Build_HLSL_Stage *stage = &hlsl->stages[stage_index];
        long result = hlsl->D3DCompile(stage->text.data, size_t_from_u64(stage->text.count), stage->name, 0, 0, "main", stage->target, D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &messages);

        enum { D3DCOMPILER_STRIP_REFLECTION_DATA = 1 << 0, D3DCOMPILER_STRIP_DEBUG_INFO = 1 << 1, D3DCOMPILER_STRIP_TEST_BLOBS = 1 << 2, D3DCOMPILER_STRIP_PRIVATE_DATA = 1 << 3 };
        ID3DBlob *stripped = 0;
        bool compile_ok = result >= 0;
        if (compile_ok) {
            unsigned strip_flags = D3DCOMPILER_STRIP_REFLECTION_DATA | D3DCOMPILER_STRIP_DEBUG_INFO | D3DCOMPILER_STRIP_TEST_BLOBS | D3DCOMPILER_STRIP_PRIVATE_DATA;
            result = hlsl->D3DStripShader(code->lpVtbl->GetBufferPointer(code), code->lpVtbl->GetBufferSize(code), strip_flags, &stripped);
        }

        bool strip_ok = result >= 0;
        if (strip_ok) stage->bytecode = (String){ .data = stripped->lpVtbl->GetBufferPointer(stripped), .count = stripped->lpVtbl->GetBufferSize(stripped) };
        else if (!compile_ok && messages != 0) stage->error = string_from_cstring(messages->lpVtbl->GetBufferPointer(messages));
        else stage->error = S("d3dcompiler failed without a message\n");

        stage_index = atomic_add_u32(&hlsl->stage_started_count, 1);
    }
    return thread_entry_finish(thread);
}

typedef struct {
    String condition;
    String group_condition;
    u32 buffer_index;
    u32 directive_byte_index;
    u32 first_byte_index;
    u32 end_byte_index;
    u32 group_index;
    u32 number_in_group;
    bool is_else;
    bool tests_definition;
    bool tests_value;
    bool differs_between_builds;
} Build_Preprocessor_Branch;

static bool build_declaration_may_be_absent(const Build_Preprocessor_Branch *branches, const u32 *first_branch_index_from_buffer_index, const cparse_Location *include_location_from_buffer_index, u32 buffer_count, cparse_Location group, cparse_Location declaration) {
    bool may_be_absent = false;
    bool is_included = true;
    for (u32 include_number = 0; include_number < buffer_count && is_included && !may_be_absent; include_number += 1) {
        u32 branch_end = first_branch_index_from_buffer_index[declaration.buffer_index + 1];
        for (u32 branch_index = first_branch_index_from_buffer_index[declaration.buffer_index]; branch_index < branch_end && !may_be_absent; branch_index += 1) {
            Build_Preprocessor_Branch branch = branches[branch_index];
            bool is_around_declaration = branch.first_byte_index <= declaration.byte_index && declaration.byte_index < branch.end_byte_index;
            if (is_around_declaration && branch.differs_between_builds) {
                bool is_around_group = false;
                bool has_around = true;
                cparse_Location around = group;
                for (u32 around_number = 0; around_number < buffer_count && has_around && !is_around_group; around_number += 1) {
                    u32 other_end = first_branch_index_from_buffer_index[around.buffer_index + 1];
                    for (u32 other_index = first_branch_index_from_buffer_index[around.buffer_index]; other_index < other_end; other_index += 1) {
                        Build_Preprocessor_Branch other = branches[other_index];
                        bool contains_group = other.first_byte_index <= around.byte_index && around.byte_index < other.end_byte_index;
                        bool is_same = contains_group && other.is_else == branch.is_else && string_equals(other.condition, branch.condition);
                        if (branch.is_else) is_same = is_same && other.number_in_group == branch.number_in_group && string_equals(other.group_condition, branch.group_condition);
                        is_around_group = is_around_group || is_same;
                    }
                    has_around = around.buffer_index != 0;
                    around = include_location_from_buffer_index[around.buffer_index];
                }
                may_be_absent = !is_around_group;
            }
        }
        declaration = include_location_from_buffer_index[declaration.buffer_index];
        is_included = declaration.buffer_index != 0;
    }
    return may_be_absent;
}

typedef enum {
    Build_Meta_ALLOCATES,
    Build_Meta_ALLOW_FLOAT_EQUALITY,
    Build_Meta_ALLOW_IGNORED_RESULT,
    Build_Meta_APPLIES_TO,
    Build_Meta_CALLED_BY_OS,
    Build_Meta_CLOSED_BY,
    Build_Meta_COMPACT,
    Build_Meta_COMPILE_AND_LINK_FLAG,
    Build_Meta_COMPILE_FLAG,
    Build_Meta_EMBED,
    Build_Meta_FLAT,
    Build_Meta_INDISTINCT,
    Build_Meta_INVALIDATES,
    Build_Meta_LINK,
    Build_Meta_LINK_FLAG,
    Build_Meta_LINK_LIBC,
    Build_Meta_MAY_NEVER_END,
    Build_Meta_NEVER_RETURNS,
    Build_Meta_PARTIAL,
    Build_Meta_SHADER_CODE,
    Build_Meta_SHADER_FRAGMENT,
    Build_Meta_SHADER_LANGUAGE,
    Build_Meta_SHADER_VERTEX,
    Build_Meta_SUBSYSTEM,
    Build_Meta_UNINITIALISED,

    Build_Meta_COUNT,
} Build_Meta;

typedef struct {
    u32 token_index;
    u32 applies_to_identifier_index;
    u32 value_identifier_index;
    Build_Meta meta;
    bool is_used;
    cparse_Location location;
} Build_Mark;

typedef struct {
    u32 first_token_index;
    u32 end_token_index;
} Build_Shader_Code;

static u32 build_marked_identifier_index(const cparse_Parser *parser, u32 marked_token_index) {
    const cparse_Node *nodes = parser->nodes;
    u32 result = 0;
    u32 node_count = parser->node_count;
    for (u32 i = 0; result == 0 && i < node_count; i += 1) {
        cparse_Node_Kind kind = cparse_node_kind(nodes[i]);
        bool is_declaration = kind == cparse_Node_DECLARATION || kind == cparse_Node_FUNCTION_DEFINITION;
        bool is_marked = is_declaration && cparse_node_token_index(nodes[i]) == marked_token_index;
        u32 declarator_index = 0;
        u32 child_count_max = nodes[i].subtree_size - 1;
        for (u32 child_number = 0, child_index = i; child_number < child_count_max && is_marked && cparse_node_child_previous(nodes, i, &child_index); child_number += 1) if (cparse_node_kind(nodes[child_index]) == cparse_Node_DECLARATOR) declarator_index = child_index;
        if (declarator_index != 0) result = cparse_token_identifier_index(parser, cparse_node_token_index(nodes[declarator_index]));
    }
    return result;
}

typedef struct {
    String name;
    String contents;
} Build_Embedded_File;

typedef struct {
    const char *library;
    u32 token_index;
    cparse_Location end_location;
    u32 first_function_index;
    u32 function_count;
} Build_Link;

enum { BUILD_SHADER_FUNCTION_CHOICE_COUNT_MAX = 4 };
typedef struct {
    String declared_name;
    String chosen_name;
} Build_Shader_Function_Choice;

typedef struct {
    String name;
    String function_names[Build_Shader_Stage_COUNT];
    Build_Shader_Function_Choice function_choices[BUILD_SHADER_FUNCTION_CHOICE_COUNT_MAX];
    u32 function_choice_count;
    String texts[Build_Shader_Stage_COUNT];
    GPU_Shader data;
    u32 token_index;
    cparse_Location location;
} Build_Shader;

typedef struct {
    u32 token_index;
    u32 struct_index;
    u32 first_field_index;
    cparse_Location location;
} Build_Shader_Flat;

enum {
    BUILD_LEXED_TOKEN_COUNT_MIN = 2048,
    BUILD_SYMBOLS_MEMORY_SIZE = 2 * CPARSE_SYMBOLS_MEMORY_SIZE_DEFAULT,
    BUILD_LEXED_COUNT_MAX = CPARSE_NODE_TOKEN_INDEX_MAX / BUILD_LEXED_TOKEN_COUNT_MIN + 2,
    BUILD_PARSED_COUNT_MAX = 2 * BUILD_LEXED_COUNT_MAX,
    BUILD_PROGRESS_FINISHED = 1 << 0,
    BUILD_PROGRESS_COUNT_SHIFT = 1,
};

typedef enum {
    Build_Known_Name_M3 = 0,
    Build_Known_Name_M4,
    Build_Known_Name_V2,
    Build_Known_Name_V2_I32,
    Build_Known_Name_V2_U32,
    Build_Known_Name_V3,
    Build_Known_Name_V4,
    Build_Known_Name_V4_I32,
    Build_Known_Name_V4_U32,
    Build_Known_Name_SHADER_INPUT,
    Build_Known_Name_SHADER,
    Build_Known_Name_STRING,
    Build_Known_Name_TEXTURE,
    Build_Known_Name_TEXTURE_UNSIGNED,
    Build_Known_Name_COUNT,
} Build_Known_Name;

typedef struct {
    const cparse_Token *tokens;
    const cparse_Token_Source *token_sources;
    const cparse_Macro_Use *macro_uses;
    const Build_Mark *marks;
    const Build_Link *links;
    const Build_Shader *shaders;
    const Build_Shader_Flat *shader_flats;
    const Build_Shader_Code *shader_codes;
    u32 token_count;
    u32 macro_use_count;
    u32 mark_count;
    u32 link_count;
    u32 shader_count;
    u32 shader_flat_count;
    u32 shader_code_count;
    Build_Shader_Language shader_language;
    u32 known_name_identifier_indices[Build_Known_Name_COUNT];
} Build_Lexed;

typedef struct {
    Arena *arena;
    Build_Source *source;
    cparse_Lexer lexer;
    cparse_Lexer *read_lexer;
    u32 pass_count;
    u32 pass_count_max;
    u32 target_os;
    bool link_crt;
    bool link_crt_default;
    bool subsystem_is_windows;
    bool subsystem_is_windows_default;

    Build_Arguments compiler_extra_flags;
    Build_Arguments linker_extra_flags;
    Build_Embedded_File *files_to_embed;
    u64 files_to_embed_count;
    u64 files_to_embed_capacity;
    String *source_files;
    u64 source_file_count;
    u64 source_file_capacity;
    cparse_Token *tokens;
    cparse_Token_Source *token_sources;
    u64 token_capacity;
    bool link_crt_from_meta;
    bool subsystem_is_windows_from_meta;
    bool settings_changed;
    Build_Shader_Language shader_language;
    bool shader_language_is_known;
    bool reads_only_settings;
    u64 compiler_extra_flag_count_known;
    bool parse_ok;
    bool rules_apply_from_buffer_index[CPARSE_BUFFER_COUNT_MAX];
    cparse_Location include_location_from_buffer_index[CPARSE_BUFFER_COUNT_MAX];

    Build_Lexed *snapshots;
    volatile u32 progress;
} Build_Lexing;

static Build_Lexed build_lexed_wait(Build_Lexing *lexing, u32 token_index) {
    Build_Lexed result = {0};
    bool waiting = true;
    META(may_never_end)
    while (waiting) {
        u32 progress = atomic_load_u32(&lexing->progress);
        u32 snapshot_count = progress >> BUILD_PROGRESS_COUNT_SHIFT;
        if (snapshot_count > 0) result = lexing->snapshots[snapshot_count - 1];
        waiting = result.token_count <= token_index && !(progress & BUILD_PROGRESS_FINISHED);
        if (waiting) thread_address_wait_while_equal(&lexing->progress, progress);
    }
    return result;
}

typedef struct {
    u32 index;
    cparse_Struct value;
} Build_Struct_Change;

typedef struct {
    u32 index;
    cparse_Symbol value;
} Build_Symbol_Change;

typedef struct {
    cparse_Node *nodes;
    u32 *symbol_or_type_index_from_node_index;
    cparse_Symbol *local_symbols;
    Build_Struct_Change *struct_changes;
    Build_Symbol_Change *symbol_changes;
    u32 node_count;
    u32 local_symbol_count;
    u32 struct_change_count;
    u32 symbol_change_count;
    u32 end_token_index;
    u32 field_count;
    u32 file_symbol_count;
    u32 struct_count;
    u32 type_count;
} Build_Declaration;

typedef struct {
    const Build_Declaration *declarations;
    const Build_Lexed *lexed;
    u32 declaration_count;
} Build_Parsed;

typedef struct {
    Arena *arena;
    Build_Lexing *lexing;
    cparse_Parser parser;
    cparse_Symbols symbols;
    const Build_Lexed *lexed;
    Build_Parsed *snapshots;
    volatile u32 progress;
} Build_Parsing;

typedef struct {
    Build_Parsing *parsing;
    Build_Parsed parsed;
    u32 snapshots_read_count;
    u32 declarations_read_count;
} Build_Declaration_Reader;

static bool build_declaration_next(Build_Declaration_Reader *reader, cparse_Parser *parser) {
    bool needs_snapshot = reader->declarations_read_count == reader->parsed.declaration_count;
    bool has_declaration = !needs_snapshot;
    if (needs_snapshot) {
        Build_Parsing *parsing = reader->parsing;
        u32 progress = atomic_load_u32(&parsing->progress);
        META(may_never_end)
        while (progress >> BUILD_PROGRESS_COUNT_SHIFT == reader->snapshots_read_count && !(progress & BUILD_PROGRESS_FINISHED)) {
            thread_address_wait_while_equal(&parsing->progress, progress);
            progress = atomic_load_u32(&parsing->progress);
        }
        has_declaration = progress >> BUILD_PROGRESS_COUNT_SHIFT > reader->snapshots_read_count;
        if (has_declaration) {
            reader->parsed = parsing->snapshots[reader->snapshots_read_count];
            reader->snapshots_read_count += 1;
            reader->declarations_read_count = 0;
        }
        if (!has_declaration) {
            reader->parsed = (Build_Parsed){ .lexed = parsing->lexed };
            parser->error = parsing->parser.error;
            parser->nodes = parsing->parser.nodes;
            parser->token_index = parsing->parser.token_index;
        }
        const Build_Lexed *lexed = reader->parsed.lexed;
        parser->tokens = lexed->tokens;
        parser->token_sources = lexed->token_sources;
        parser->token_count = lexed->token_count;
        parser->macro_uses = lexed->macro_uses;
        parser->macro_use_count = lexed->macro_use_count;
    }

    if (has_declaration) {
        Build_Declaration declaration = reader->parsed.declarations[reader->declarations_read_count];
        reader->declarations_read_count += 1;
        parser->nodes = declaration.nodes;
        parser->node_count = declaration.node_count;
        parser->nodes_read = 0;
        parser->token_index = declaration.end_token_index;

        cparse_Symbols *symbols = parser->symbols;
        for (u32 i = 0; i < declaration.symbol_change_count; i += 1) {
            Build_Symbol_Change change = declaration.symbol_changes[i];
            symbols->symbols[change.index] = change.value;
            bool is_new = change.index >= symbols->file_symbol_count;
            if (is_new) symbols->symbol_index_from_identifier_index[change.value.identifier_index] = change.index;
        }
        for (u32 i = 0; i < declaration.struct_change_count; i += 1) symbols->structs[declaration.struct_changes[i].index] = declaration.struct_changes[i].value;
        memcpy(symbols->symbols + symbols->symbol_capacity - declaration.local_symbol_count, declaration.local_symbols, declaration.local_symbol_count * sizeof(cparse_Symbol));
        symbols->symbol_or_type_index_from_node_index = declaration.symbol_or_type_index_from_node_index;
        symbols->field_count = declaration.field_count;
        symbols->file_symbol_count = declaration.file_symbol_count;
        symbols->local_symbol_count = declaration.local_symbol_count;
        symbols->struct_count = declaration.struct_count;
        symbols->types.type_count = declaration.type_count;
    }
    return has_declaration;
}

static cparse_Symbols build_declaration_reader_symbols(Arena *arena, const cparse_Lexer *lexer, const cparse_Symbols *symbols_before_parsing) {
    cparse_Symbols symbols = *symbols_before_parsing;
    symbols.symbols = arena_make(arena, symbols.symbol_capacity, cparse_Symbol);
    symbols.structs = arena_make(arena, symbols.struct_capacity, cparse_Struct);
    symbols.symbol_index_from_identifier_index = arena_make(arena, lexer->identifier_capacity, u32);
    symbols.field_count = 1;
    symbols.file_symbol_count = 1;
    symbols.struct_count = 1;
    return symbols;
}

static Thread_Result build_parse(void *thread) {
    Build_Parsing *parsing = thread_entry_start(thread);
    cparse_Parser *parser = &parsing->parser;
    cparse_Symbols *symbols = &parsing->symbols;
    Arena *arena = parsing->arena;
    const Build_Lexed *lexed = arena_make(arena, 1, Build_Lexed);
    Build_Declaration *declarations = 0;
    u32 declaration_count = 0;
    u64 declaration_capacity = 0;
    Build_Struct_Change *struct_changes = 0;
    u64 struct_change_capacity = 0;
    Build_Symbol_Change *symbol_changes = 0;
    u64 symbol_change_capacity = 0;
    u32 snapshot_count = 0;
    u32 published_token_index = 0;
    bool parses = true;
    for (u32 parsed_declaration_number = 0; parses && parsed_declaration_number < CPARSE_NODE_TOKEN_INDEX_MAX; parsed_declaration_number += 1) {
        if (parser->token_index >= lexed->token_count) {
            Build_Lexed next_lexed = build_lexed_wait(parsing->lexing, parser->token_index);
            lexed = arena_push(arena, &next_lexed, sizeof next_lexed);
            parser->tokens = lexed->tokens;
            parser->token_sources = lexed->token_sources;
            parser->token_count = lexed->token_count;
            parser->macro_uses = lexed->macro_uses;
            parser->macro_use_count = lexed->macro_use_count;
        }

        u32 file_symbol_count_before = symbols->file_symbol_count;
        u32 struct_count_before = symbols->struct_count;
        parser->node_count = 0;
        parses = parser->token_index < lexed->token_count && cparse_parse(parser);

        if (parses) {
            u32 node_count = parser->node_count;
            struct_changes = arena_array_reserve(arena, struct_changes, 0, &struct_change_capacity, (u64)symbols->struct_count - struct_count_before + node_count);
            symbol_changes = arena_array_reserve(arena, symbol_changes, 0, &symbol_change_capacity, (u64)symbols->file_symbol_count - file_symbol_count_before + node_count);
            u32 struct_count = symbols->struct_count;
            u32 struct_change_count = 0;
            for (u32 i = struct_count_before; i < struct_count; i += 1) {
                struct_changes[struct_change_count] = (Build_Struct_Change){ .index = i, .value = symbols->structs[i] };
                struct_change_count += 1;
            }
            u32 file_symbol_count = symbols->file_symbol_count;
            u32 symbol_change_count = 0;
            for (u32 i = file_symbol_count_before; i < file_symbol_count; i += 1) {
                symbol_changes[symbol_change_count] = (Build_Symbol_Change){ .index = i, .value = symbols->symbols[i] };
                symbol_change_count += 1;
            }
            for (u32 i = 0; i < node_count; i += 1) {
                u32 symbol_or_type_index = symbols->symbol_or_type_index_from_node_index[i];
                cparse_Node node = parser->nodes[i];
                cparse_Node_Kind kind = cparse_node_kind(node);
                bool is_enum = kind == cparse_Node_ENUM;
                bool is_tag = is_enum || kind == cparse_Node_STRUCT || kind == cparse_Node_UNION;
                u32 struct_index = is_tag ? symbols->types.types[symbol_or_type_index].detail : 0;
                bool struct_may_change = struct_index != 0 && struct_index < struct_count_before;
                if (struct_may_change) {
                    struct_changes[struct_change_count] = (Build_Struct_Change){ .index = struct_index, .value = symbols->structs[struct_index] };
                    struct_change_count += 1;
                }

                u32 symbol_index = kind == cparse_Node_DECLARATOR ? symbol_or_type_index : 0;
                if (is_enum) symbol_index = cparse_symbol_index(symbols, cparse_token_identifier_index(parser, cparse_node_token_index(node)), true);
                bool symbol_may_change = symbol_index != 0 && symbol_index < file_symbol_count_before;
                if (symbol_may_change) {
                    symbol_changes[symbol_change_count] = (Build_Symbol_Change){ .index = symbol_index, .value = symbols->symbols[symbol_index] };
                    symbol_change_count += 1;
                }
            }

            const cparse_Symbol *local_symbols = symbols->symbols + symbols->symbol_capacity - symbols->local_symbol_count;
            declarations = arena_array_reserve(arena, declarations, declaration_count, &declaration_capacity, (u64)declaration_count + 1);
            declarations[declaration_count] = (Build_Declaration){
                .nodes = arena_push(arena, parser->nodes, node_count * sizeof(cparse_Node)),
                .symbol_or_type_index_from_node_index = arena_push(arena, symbols->symbol_or_type_index_from_node_index, node_count * sizeof(u32)),
                .local_symbols = arena_push(arena, local_symbols, symbols->local_symbol_count * sizeof(cparse_Symbol)),
                .struct_changes = arena_push(arena, struct_changes, struct_change_count * sizeof(Build_Struct_Change)),
                .symbol_changes = arena_push(arena, symbol_changes, symbol_change_count * sizeof(Build_Symbol_Change)),
                .node_count = node_count,
                .local_symbol_count = symbols->local_symbol_count,
                .struct_change_count = struct_change_count,
                .symbol_change_count = symbol_change_count,
                .end_token_index = parser->token_index,
                .field_count = symbols->field_count,
                .file_symbol_count = symbols->file_symbol_count,
                .struct_count = symbols->struct_count,
                .type_count = symbols->types.type_count,
            };
            declaration_count += 1;
        }

        bool must_wait = parser->token_index >= lexed->token_count;
        bool has_enough_tokens = parser->token_index >= published_token_index + BUILD_LEXED_TOKEN_COUNT_MIN;
        bool must_publish = !parses || must_wait || has_enough_tokens;
        if (must_publish && declaration_count > 0) {
            assert(snapshot_count < BUILD_PARSED_COUNT_MAX);
            parsing->snapshots[snapshot_count] = (Build_Parsed){
                .declarations = arena_push(arena, declarations, declaration_count * sizeof(Build_Declaration)),
                .lexed = lexed,
                .declaration_count = declaration_count,
            };
            snapshot_count += 1;
            declaration_count = 0;
            published_token_index = parser->token_index;
            atomic_store_u32(&parsing->progress, snapshot_count << BUILD_PROGRESS_COUNT_SHIFT);
            thread_address_wake_all(&parsing->progress);
        }
    }

    parsing->lexed = lexed;
    atomic_store_u32(&parsing->progress, snapshot_count << BUILD_PROGRESS_COUNT_SHIFT | BUILD_PROGRESS_FINISHED);
    thread_address_wake_all(&parsing->progress);
    return thread_entry_finish(thread);
}

typedef struct {
    Build_Parsing *parsing;
    cparse_Symbols symbols_before_parsing;
    const bool *rules_apply_from_buffer_index;
    volatile u32 declaration_count_taken;
    volatile u32 function_count_taken;
} Build_Function_Rules;

typedef struct {
    Build_Function_Rules *rules;
    Arena *arena;
    Build_Mark *marks;
    u64 mark_count;
    const Build_Shader_Code *shader_codes;
    u32 shader_code_count;
    Build_Reports *reports;
    Thread thread;
    bool is_on_thread;
} Build_Function_Rules_Lane;

typedef struct {
    u64 value;
    u64 bits_max;
    u8 bit_count;
    u8 bit_count_in_small;
    cparse_Node_Kind kind;
    bool may_be_negative;
    bool may_be_negative_in_small;
    bool is_constant;
    bool is_zero;
    bool is_never_zero;
} Build_Number_Range;

static u8 build_bit_count(u64 value) {
    u8 bit_count = 0;
    while (value != 0) {
        value /= 2;
        bit_count += 1;
    }
    return bit_count;
}

typedef struct {
    u64 digits;
    int exponent;
    int power;
    bool digits_fit;
    bool is_hexadecimal;
} Build_Float_Text;

static Build_Float_Text build_float_text_read(String text) {
    bool is_x = text.count > 1 && text.data[1] == 'x';
    Build_Float_Text result = { .digits_fit = true, .is_hexadecimal = is_x || string_starts_with(text, S("0X")) };
    int digit_count = 0;
    int written_exponent = 0;
    bool is_after_point = false;
    bool is_after_exponent = false;
    bool exponent_is_negative = false;
    for (u64 i = 0; i < text.count && !result.is_hexadecimal; i += 1) {
        enum { WRITTEN_EXPONENT_MAX = 100000 };
        char character = text.data[i];
        bool is_digit = '0' <= character && character <= '9';
        int digit = is_digit ? character - '0' : 0;
        if (is_digit && is_after_exponent) written_exponent = MIN(written_exponent * 10 + digit, WRITTEN_EXPONENT_MAX);
        if (is_digit && !is_after_exponent) {
            static const u64 DIGITS_MAX = ((u64)-1 - 9) / 10;
            result.digits_fit = result.digits_fit && result.digits <= DIGITS_MAX;
            if (result.digits_fit) result.digits = result.digits * 10 + (u64)digit;
            digit_count += result.digits != 0;
            result.exponent -= is_after_point;
        }
        is_after_point = is_after_point || character == '.';
        is_after_exponent = is_after_exponent || character == 'e' || character == 'E';
        exponent_is_negative = exponent_is_negative || character == '-';
    }
    result.exponent += exponent_is_negative ? -written_exponent : written_exponent;
    result.power = digit_count - 1 + result.exponent;
    return result;
}

static bool build_float_text_fits(String text, u32 bit_count) {
    Build_Float_Text number = build_float_text_read(text);
    u64 digits = number.digits;
    int exponent = number.exponent;
    while (digits != 0 && digits % 10 == 0) {
        digits /= 10;
        exponent += 1;
    }
    while (digits != 0 && digits % 5 == 0 && exponent < 0) {
        digits /= 5;
        exponent += 1;
    }
    bool fits = number.digits_fit;
    while (digits != 0 && exponent > 0 && fits) {
        fits = digits <= (u64)-1 / 5;
        digits *= 5;
        exponent -= 1;
    }
    while (digits != 0 && digits % 2 == 0) digits /= 2;
    bool is_exact = fits && exponent == 0 && digits >> bit_count == 0;
    return number.is_hexadecimal || digits == 0 || is_exact;
}

static bool build_kind_is_character(cparse_Node_Kind kind) {
    return kind == cparse_Node_CHAR || kind == cparse_Node_CHAR_SIGNED || kind == cparse_Node_CHAR_UNSIGNED;
}

static bool build_kind_is_float(cparse_Node_Kind kind) {
    return cparse_Node_FLOAT <= kind && kind <= cparse_Node_LONG_DOUBLE;
}

static String build_node_text(const cparse_Parser *parser, u32 node_index) {
    return base_string_from_cparse_string(cparse_token_string_at(parser, cparse_node_token_index(parser->nodes[node_index])));
}

static cparse_Type build_node_type(const cparse_Parser *parser, u32 node_index) {
    return cparse_type_plain(&parser->symbols->types, cparse_node_type_index(parser, node_index));
}

static const char *build_conversion_problem(cparse_Parser *parser, const Build_Number_Range *range_from_node_index, const Build_Number_Range *range_from_kind, u32 value_index, u32 target_type_index) {
    const cparse_Symbols *symbols = parser->symbols;
    Build_Number_Range target = range_from_kind[(u32)cparse__type_arithmetic_kind(symbols, target_type_index)];
    Build_Number_Range value = range_from_node_index[value_index];

    const cparse_Types *types = &symbols->types;
    cparse_Type target_type = cparse_type_plain(types, target_type_index);
    cparse_Type value_type = build_node_type(parser, value_index);
    bool one_is_enum = cparse_type_kind(target_type) == cparse_Node_ENUM || cparse_type_kind(value_type) == cparse_Node_ENUM;
    bool both_are_numbers = target.kind != 0 && value.kind != 0 && !one_is_enum;
    bool target_is_float = build_kind_is_float(target.kind);
    bool value_is_float = build_kind_is_float(value.kind);
    const char *problem = 0;

    if (target.kind == cparse_Node_BOOL) {
        if (value.is_never_zero) problem = "this address is never 0, so the `bool` is always true";
    } else if (both_are_numbers && value_is_float) {
        bool loses_precision = value.bit_count > target.bit_count;
        if (loses_precision && target_is_float) {
            bool is_sign = cparse_node_is(parser, value_index, cparse_Node_PREFIX, '-');
            u32 literal_index = value_index - is_sign;
            bool is_literal = cparse_node_kind(parser->nodes[literal_index]) == cparse_Node_LITERAL;
            String text = is_literal ? build_node_text(parser, literal_index) : (String){0};
            loses_precision = !is_literal || !build_float_text_fits(text, target.bit_count);
        }
        if (!target_is_float) problem = "this drops the part after the point. Cast if you mean it";
        else if (loses_precision) problem = "this `double` gets rounded to a `float`. Write `f` after the number, or cast if you mean it";
    } else if (both_are_numbers && target_is_float) {
        u32 bit_count = value.bit_count;
        if (value.is_constant && value.value != 0) {
            u64 magnitude = value.may_be_negative ? 0 - value.value : value.value;
            for (u32 halving_count = 0; halving_count < value.bit_count && magnitude % 2 == 0; halving_count += 1) magnitude /= 2;
            bit_count = build_bit_count(magnitude);
        }
        if (bit_count > target.bit_count) problem = "this number can be too large for a `float` to hold exactly. Cast if you mean it";
    } else if (both_are_numbers) {
        enum { INT_BIT_COUNT = 31 };
        bool is_small = target.bit_count < INT_BIT_COUNT && !value.is_constant;
        u32 bit_count = is_small ? value.bit_count_in_small : value.bit_count;
        bool may_be_negative = is_small ? value.may_be_negative_in_small : value.may_be_negative;
        bool loses_sign = may_be_negative && !target.may_be_negative;
        if (bit_count > target.bit_count) problem = value.is_constant ? "this number doesn't fit in its new type" : "this can be too large for its new type. Cast if you mean it";
        else if (loses_sign) problem = value.is_constant ? "this number is negative, but its new type can't be" : "this can be negative, but its new type can't. Cast if you mean it";
    } else if (cparse_type_kind(target_type) == cparse_Node_POINTER) {

        enum { UNSIGNED = (int)cparse_Node_INT_UNSIGNED - (int)cparse_Node_INT };
        cparse_Type target_inner = cparse_type_plain(types, cparse_type_inner_type_index(target_type));
        cparse_Node_Kind target_inner_kind = cparse_type_kind(target_inner);
        bool target_is_whole_number = cparse_Node_CHAR_SIGNED <= target_inner_kind && target_inner_kind <= cparse_Node_INT128_UNSIGNED;
        cparse_Node_Kind value_kind = cparse_type_kind(value_type);
        bool value_is_address = value_kind == cparse_Node_POINTER || value_kind == cparse_Node_ARRAY;
        cparse_Type value_inner = value_is_address ? cparse_type_plain(types, cparse_type_inner_type_index(value_type)) : value_type;
        cparse_Node_Kind value_inner_kind = cparse_type_kind(value_inner);
        bool differs_in_sign = target_is_whole_number && ((u32)target_inner_kind ^ (u32)value_inner_kind) == UNSIGNED;
        bool characters_differ = build_kind_is_character(target_inner_kind) && build_kind_is_character(value_inner_kind) && target_inner_kind != value_inner_kind;
        bool signs_differ = differs_in_sign || characters_differ;
        bool changes_sign = value_is_address && signs_differ;

        bool is_literal = cparse_node_kind(parser->nodes[value_index]) == cparse_Node_LITERAL && cparse_node_token_kind(parser, value_index) >= cparse_Token_INTEGER;
        bool is_zero = is_literal && value.is_zero;
        if (value.kind != 0 && !is_zero) problem = "this number is not a pointer. Use `0` for no pointer";
        else if (changes_sign) problem = "these pointers differ in signedness. Cast if you mean it";
        else if (target_inner_kind == cparse_Node_VOID && value_inner_kind == cparse_Node_FUNCTION) problem = "a pointer to a function doesn't always fit in a `void *`. Use a pointer to a function";
        else if (target_inner_kind == cparse_Node_FUNCTION && value_inner_kind == cparse_Node_VOID) problem = "a `void *` can't always hold a function. Cast if you mean it";
    }
    return problem;
}

static bool build_token_is_from_macro(const cparse_Parser *parser, u32 token_index) {
    cparse_Location written = cparse_token_location(parser, token_index);
    cparse_Location used = cparse_token_use_location(parser, token_index);
    return written.buffer_index != used.buffer_index || written.byte_index != used.byte_index;
}

static void build_report_problem(Build_Function_Rules_Lane *lane, const cparse_Parser *parser, u32 token_index, const char *problem) {
    bool must_report = problem != 0 && lane->rules->rules_apply_from_buffer_index[cparse_token_location(parser, token_index).buffer_index];
    for (u32 i = 0; must_report && i < lane->shader_code_count; i += 1) must_report = token_index < lane->shader_codes[i].first_token_index || lane->shader_codes[i].end_token_index <= token_index;
    if (must_report) build_report(lane->reports, parser->lexer, cparse_token_use_location(parser, token_index), "%s\n", problem);
}

static void build_report_conversion(Build_Function_Rules_Lane *lane, cparse_Parser *parser, const Build_Number_Range *range_from_node_index, const Build_Number_Range *range_from_kind, u32 value_index, u32 target_type_index) {
    build_report_problem(lane, parser, cparse_node_token_index(parser->nodes[value_index]), build_conversion_problem(parser, range_from_node_index, range_from_kind, value_index, target_type_index));
}

static u32 build_line_start(const char *text, u32 byte_index) {
    while (byte_index > 0 && text[byte_index - 1] != '\n') byte_index -= 1;
    return byte_index;
}

static u32 build_node_first_token_index(const cparse_Node *nodes, u32 node_index) {
    u32 token_index = cparse_node_token_index(nodes[node_index]);
    for (u32 i = node_index + 1 - nodes[node_index].subtree_size; i < node_index; i += 1) token_index = MIN(token_index, cparse_node_token_index(nodes[i]));
    return token_index;
}

static u32 *build_parents(Arena *arena, const cparse_Node *nodes, u32 node_count) {
    u32 *parents = arena_make(arena, node_count, u32);
    u32 ancestor_index = node_count - 1;
    for (u32 i = node_count - 1; i > 0;) {
        i -= 1;
        u32 ancestor_number = 0;
        while (i < ancestor_index + 1 - nodes[ancestor_index].subtree_size && ancestor_number < node_count) {
            ancestor_number += 1;
            ancestor_index = parents[ancestor_index];
        }
        assert(ancestor_number < node_count);
        parents[i] = ancestor_index;
        ancestor_index = i;
    }
    return parents;
}

static bool build_token_is_comparison(cparse_Token_Kind kind) {
    bool is_equality = kind == cparse_Token_EQUALITY_CHECK || kind == cparse_Token_NOT_EQUALS;
    return is_equality || kind == '<' || kind == '>' || kind == cparse_Token_LESS_THAN_OR_EQUAL || kind == cparse_Token_GREATER_THAN_OR_EQUAL;
}

static cparse_Type build_type_pointed_to(const cparse_Types *types, cparse_Type type) {
    return cparse_type_kind(type) == cparse_Node_POINTER ? cparse_type_plain(types, cparse_type_inner_type_index(type)) : type;
}

static Thread_Result build_function_rules_check(void *thread) {
    Build_Function_Rules_Lane *lane = thread_entry_start(thread);
    Build_Function_Rules *rules = lane->rules;
    Build_Declaration_Reader reader = { .parsing = rules->parsing };
    const cparse_Lexer *lexer = rules->parsing->parser.lexer;
    cparse_Symbols symbols = build_declaration_reader_symbols(lane->arena, lexer, &rules->symbols_before_parsing);
    u32 *local_index_from_symbol_index = arena_make(lane->arena, symbols.symbol_capacity, u32);
    bool *is_pointed_to_from_symbol_index = arena_make(lane->arena, symbols.symbol_capacity, bool);
    bool *is_array_parameter_from_symbol_index = arena_make(lane->arena, symbols.symbol_capacity, bool);
    bool *is_static_from_symbol_index = arena_make(lane->arena, symbols.symbol_capacity, bool);
    u32 *read_count_from_symbol_index = arena_make(lane->arena, symbols.symbol_capacity, u32);
    u32 *switch_type_index_from_depth = arena_make(lane->arena, CPARSE_PARSER_DEPTH_MAX, u32);

    Build_Number_Range *range_from_kind = arena_make(lane->arena, (u32)cparse_Node__VALUE_COUNT, Build_Number_Range);
    for (u32 type_index = (u32)CPARSE_NODE_BASIC_TYPE_FIRST; type_index < (u32)cparse_Node__VALUE_COUNT; type_index += 1) {
        enum { FLOAT_BIT_COUNT = 24, DOUBLE_BIT_COUNT = 53, WHOLE_NUMBER_BIT_COUNT_MAX = 64, BYTE_BIT_COUNT = 8 };
        u64 full_size = cparse_type_layout(&symbols, type_index).size;
        u32 size = (u32)MIN(full_size, 8);
        cparse_Node_Kind kind = (cparse_Node_Kind)type_index;
        bool is_signed = kind == cparse_Node_CHAR || kind <= cparse_Node_INT128;
        u32 bit_count = size * BYTE_BIT_COUNT - is_signed;
        if (kind == cparse_Node_BOOL) bit_count = 1;
        bool is_float = build_kind_is_float(kind);
        if (kind == cparse_Node_FLOAT) bit_count = FLOAT_BIT_COUNT;
        else if (is_float) bit_count = DOUBLE_BIT_COUNT;
        bool fits = is_float || full_size <= 8;
        bool is_number = size != 0 && fits && kind != cparse_Node_VOID;
        if (is_number) range_from_kind[type_index] = (Build_Number_Range){
            .bits_max = (u64)-1 >> (WHOLE_NUMBER_BIT_COUNT_MAX - bit_count),
            .bit_count = (u8)bit_count,
            .bit_count_in_small = (u8)bit_count,
            .kind = kind,
            .may_be_negative = is_float || is_signed,
            .may_be_negative_in_small = is_float || is_signed,
        };
    }

    typedef struct {
        u32 node_index;
        u32 type_index;
    } Build_Typed_List;
    u32 declaration_number = 0;
    u32 function_number = 0;
    bool parsing = true;
    u32 switch_depth = 0;
    Build_Invalidation *invalidations = 0;
    u64 invalidation_count = 0;
    u64 invalidation_capacity = 0;
    Build_Mark *marks = 0;
    u64 mark_count = 0;
    u64 mark_capacity = 0;
    cparse_Parser parser = { .lexer = lexer, .symbols = &symbols };
    for (u32 parsed_declaration_number = 0; parsing && parsed_declaration_number < CPARSE_NODE_TOKEN_INDEX_MAX; parsed_declaration_number += 1) {
        u32 struct_count_before = symbols.struct_count;
        parsing = build_declaration_next(&reader, &parser);
        const cparse_Node *nodes = parser.nodes;
        Build_Lexed lexed = *reader.parsed.lexed;
        lane->shader_codes = lexed.shader_codes;
        lane->shader_code_count = lexed.shader_code_count;

        for (; mark_count < lexed.mark_count && lexed.marks[mark_count].token_index < parser.token_index; mark_count += 1) {
            marks = arena_array_reserve(lane->arena, marks, mark_count, &mark_capacity, mark_count + 1);
            marks[mark_count] = lexed.marks[mark_count];
            if (marks[mark_count].applies_to_identifier_index == 0) marks[mark_count].applies_to_identifier_index = build_marked_identifier_index(&parser, marks[mark_count].token_index);
        }

        bool has_unused_invalidates = false;
        for (u64 i = 0; i < mark_count; i += 1) {
            bool is_unused_invalidates = marks[i].meta == Build_Meta_INVALIDATES && !marks[i].is_used;
            has_unused_invalidates = has_unused_invalidates || is_unused_invalidates;
        }
        u32 parsed_node_count = parsing ? parser.node_count : 0;
        for (u32 node_index = 0; has_unused_invalidates && node_index < parsed_node_count; node_index += 1) if (cparse_node_kind(nodes[node_index]) == cparse_Node_PARAMETER) {
            u32 token_index = cparse_node_token_index(nodes[node_index]);
                bool has_name = cparse_node_kind(nodes[node_index - 1]) == cparse_Node_DECLARATOR;
                u32 name_identifier_index = has_name ? cparse_token_identifier_index(&parser, cparse_node_token_index(nodes[node_index - 1])) : 0;
                for (u64 i = 0; i < mark_count; i += 1) if (marks[i].meta == Build_Meta_INVALIDATES && !marks[i].is_used) {
                    bool is_right_before = marks[i].value_identifier_index == 0 && marks[i].token_index == token_index;
                    bool is_named = has_name && marks[i].value_identifier_index == name_identifier_index;
                    bool may_be_marked = is_right_before || is_named;
                    u32 function_index = 0;
                    for (u32 other_index = node_index + 1; may_be_marked && function_index == 0 && other_index < parser.node_count; other_index += 1) {
                        bool is_around = cparse_node_kind(nodes[other_index]) == cparse_Node_DECLARATOR && other_index - nodes[other_index].subtree_size < node_index;
                        if (is_around) function_index = other_index;
                    }
                    u32 function_identifier_index = 0;
                    if (function_index != 0) function_identifier_index = cparse_token_identifier_index(&parser, cparse_node_token_index(nodes[function_index]));
                    bool is_marked = is_right_before && function_identifier_index != 0;
                    if (is_named) is_marked = function_identifier_index != 0 && function_identifier_index == marks[i].applies_to_identifier_index;
                    if (is_marked) {
                        marks[i].is_used = true;
                        u32 parameter_position = 0;
                        for (u32 other_index = function_index + 1 - nodes[function_index].subtree_size; other_index < node_index; other_index += 1) parameter_position += cparse_node_kind(nodes[other_index]) == cparse_Node_PARAMETER;
                        invalidations = arena_array_reserve(lane->arena, invalidations, invalidation_count, &invalidation_capacity, invalidation_count + 1);
                        invalidations[invalidation_count] = (Build_Invalidation){ .function_identifier_index = function_identifier_index, .parameter_index = parameter_position };
                        invalidation_count += 1;
                    }
                }
        }

        u32 node_index = parsed_node_count > 0 ? parsed_node_count - 1 : 0;
        cparse_Node node = nodes[node_index];
        u32 token_index = cparse_node_token_index(node);
        bool rules_apply_to_declaration = parsed_node_count > 0 && rules->rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index];
        bool declaration_is_taken_here = rules_apply_to_declaration && atomic_compare_exchange_u32(&rules->declaration_count_taken, declaration_number, declaration_number + 1) == declaration_number;
        declaration_number += rules_apply_to_declaration;
        if (declaration_is_taken_here) {
            Scratch scratch = scratch_begin(lane->arena);
            lane->reports->order = parser.token_index * Build_Report_Group_COUNT + Build_Report_Group_DECLARATION;

            u32 *parents = build_parents(scratch.arena, nodes, parsed_node_count);
            u32 *local_indices = arena_make(scratch.arena, parsed_node_count, u32);
            u32 local_index_count = 0;
            Build_Number_Range *ranges = arena_make(scratch.arena, parsed_node_count, Build_Number_Range);
            u32 *children = arena_make(scratch.arena, parsed_node_count, u32);
            Build_Typed_List *lists = 0;
            u64 list_capacity = 0;
            cparse_Initializer_Value *list_values = 0;
            u64 list_value_capacity = 0;
            u32 return_type_index = 0;
            u32 function_token_index = 0;

            bool is_definition = cparse_node_kind(node) == cparse_Node_FUNCTION_DEFINITION;
            for (u32 i = 0; i < parsed_node_count; i += 1) {
                u32 part_token_index = cparse_node_token_index(nodes[i]);
                cparse_Token_Kind token_kind = cparse_token_kind(parser.tokens[part_token_index]);
                u32 symbol_or_type_index = symbols.symbol_or_type_index_from_node_index[i];
                cparse_Node_Kind kind = cparse_node_kind(nodes[i]);
                bool is_expression = cparse_Node_NAME <= kind && kind <= cparse_Node_STATEMENT_EXPRESSION && kind != cparse_Node_GENERIC_CASE;
                u32 type_index = is_expression ? cparse_node_type_index(&parser, i) : 0;
                cparse_Type type = cparse_type_plain(&symbols.types, type_index);
                u32 parent_index = parents[i];
                cparse_Node_Kind parent_kind = cparse_node_kind(nodes[parent_index]);
                cparse_Token_Kind parent_token_kind = cparse_node_token_kind(&parser, parent_index);
                bool parent_is_sizeof = parent_kind == cparse_Node_PREFIX && parent_token_kind == cparse_Token_SIZEOF;
                Build_Number_Range range = range_from_kind[is_expression ? (u32)cparse__type_arithmetic_kind(&symbols, type_index) : 0];
                bool is_float = build_kind_is_float(range.kind);
                bool may_be_constant = false;
                bool is_truth_value = false;
                const char *problem = 0;

                switch (kind) {
                    case cparse_Node_LITERAL: {
                        bool is_string = cparse_Token_STRING <= token_kind && token_kind <= cparse_Token__STRING_LAST;
                        may_be_constant = !is_string && !is_float;
                        range.is_never_zero = is_string;
                        String text = base_string_from_cparse_string(cparse_token_string_at(&parser, part_token_index));
                        bool is_escaped = false;
                        for (u64 at = 0; is_string && at + 2 < text.count; at += 1) {
                            char next = text.data[at + 1];
                            char character = text.data[at];
                            bool is_escape = character == '\\' && !is_escaped;
                            if (is_escape && next == 'x') {
                                u64 digit_count = 0;
                                while (at + 2 + digit_count < text.count && cparse__digit_value(text.data[at + 2 + digit_count]) < 16) digit_count += 1;
                                enum { BYTE_DIGIT_COUNT = 2 };
                                if (digit_count > BYTE_DIGIT_COUNT) problem = "this `\\x` has more than 2 digits, so it doesn't fit in a byte. Split the string after the byte";
                            }
                            if (character == '?' && !is_escaped && next == '?' && string_has(S("=/'()!<>-"), (String){ .data = &text.data[at + 2], .count = 1 }).ok) problem = "this is a trigraph. Write one `?` as `\\?`";
                            is_escaped = is_escape;
                        }
                        bool is_base_2 = token_kind >= cparse_Token_INTEGER && ((u32)token_kind & (u32)cparse_Token_Flag_BASE_MASK) == (u32)cparse_Token_Flag_BASE_2;
                        if (is_base_2) problem = "C11 has no base 2 numbers. Write it in base 16";

                        Build_Float_Text number = is_float ? build_float_text_read(text) : (Build_Float_Text){0};
                        if (number.digits != 0) {
                            enum { FLOAT_POWER_MAX = 38, FLOAT_POWER_MIN = -45, DOUBLE_POWER_MAX = 308, DOUBLE_POWER_MIN = -324 };
                            bool is_single = range.kind == cparse_Node_FLOAT;
                            if (number.power > (is_single ? FLOAT_POWER_MAX : DOUBLE_POWER_MAX)) problem = "this number is too large for its type, so it becomes infinity";
                            else if (number.power < (is_single ? FLOAT_POWER_MIN : DOUBLE_POWER_MIN)) problem = "this number is too small for its type, so it becomes 0";
                        }
                    } break;
                    case cparse_Node_NAME: {
                        cparse_Symbol symbol = symbols.symbols[symbol_or_type_index];
                        may_be_constant = symbol.kind == cparse_Symbol_ENUM_CONSTANT;
                        range.is_never_zero = symbol.kind == cparse_Symbol_FUNCTION || cparse_type_kind(type) == cparse_Node_ARRAY;

                        u32 place_index = i;
                        bool searching = true;
                        for (u32 outer_number = 0; searching && outer_number < parsed_node_count; outer_number += 1) {
                            u32 outer_index = parents[place_index];
                            bool is_array = cparse_type_kind(build_node_type(&parser, place_index)) == cparse_Node_ARRAY;
                            bool is_array_part = cparse_node_kind(nodes[outer_index]) == cparse_Node_INDEX && place_index != outer_index - 1 && is_array;
                            bool is_field = cparse_node_kind(nodes[outer_index]) == cparse_Node_MEMBER && cparse_token_kind(parser.tokens[cparse_node_token_index(nodes[outer_index]) - 1]) == '.';
                            searching = is_array_part || is_field;
                            if (searching) place_index = outer_index;
                        }
                        u32 set_index = parents[place_index];
                        bool is_left = cparse_node_kind(nodes[set_index]) != cparse_Node_INFIX || place_index != set_index - 1;
                        bool is_set = is_left && build_effect(&parser, set_index) == Build_Effect_SETS && cparse_node_kind(nodes[set_index]) != cparse_Node_CALL;
                        cparse_Node_Kind set_parent_kind = cparse_node_kind(nodes[parents[set_index]]);
                        bool drops_value = set_parent_kind == cparse_Node_STATEMENT || set_parent_kind == cparse_Node_FOR;
                        bool is_only_set = is_set && drops_value;
                        read_count_from_symbol_index[symbol_or_type_index] += !is_only_set;
                    } break;
                    case cparse_Node_PREFIX: {
                        u32 operand_index = i - 1;
                        Build_Number_Range operand = ranges[operand_index];
                        cparse_Node_Kind operand_kind = cparse_node_kind(nodes[operand_index]);
                        switch (token_kind) {
                            case '+': may_be_constant = operand.is_constant; break;
                            case cparse_Token_EXTENSION: range = operand; break;
                            case '-': {
                                may_be_constant = operand.is_constant;
                                bool stays_signed = range.may_be_negative && !is_float;
                                if (stays_signed) {
                                    range.bit_count = MIN(range.bit_count, operand.bit_count);
                                    range.bit_count_in_small = range.bit_count;
                                }
                            } break;
                            case '~': {
                                may_be_constant = operand.is_constant;
                                if (operand.kind == cparse_Node_BOOL) problem = "`~` on a `bool` is never 0. Use `!`";
                            } break;
                            case '!': {
                                may_be_constant = operand.is_constant;
                                is_truth_value = true;
                                if (operand.is_never_zero) problem = "this address is never 0, so this is always false";
                            } break;
                            case '&': {
                                range.is_never_zero = operand_kind == cparse_Node_NAME;
                                bool is_place = operand_kind == cparse_Node_NAME || operand_kind == cparse_Node_MEMBER || operand_kind == cparse_Node_INDEX;
                                if (operand_kind == cparse_Node_MEMBER && is_place) {
                                    cparse_Type owner = build_type_pointed_to(&symbols.types, build_node_type(&parser, operand_index - 1));
                                    cparse_Struct owner_struct = symbols.structs[cparse_type_kind(owner) == cparse_Node_STRUCT ? owner.detail : 0];
                                    bool owner_is_known = owner_struct.alignment != 0;
                                    cparse_Field field = symbols.fields[cparse_member_field_index(&parser, operand_index)];
                                    u32 field_alignment = cparse_type_layout(&symbols, field.type_index).alignment;
                                    bool is_packed = owner_is_known && field_alignment > owner_struct.alignment;
                                    bool is_unknown = !owner_is_known && owner_struct.field_count > 0 && field_alignment > 1;
                                    if (is_packed || is_unknown) problem = "this field may not be aligned, because its struct is packed. Copy the value instead of taking its address";
                                }
                            } break;
                            case '*': {
                                bool is_null = operand_kind == cparse_Node_CAST && ranges[operand_index - 1].is_zero;
                                if (is_null && !parent_is_sizeof && parent_kind != cparse_Node_TYPEOF) problem = "this reads address 0. Use `builtin_unreachable` or `breakpoint`";
                            } break;
                            case cparse_Token_SIZEOF: {
                                may_be_constant = true;
                                cparse_Node_Kind measured_kind = cparse_type_kind(build_node_type(&parser, operand_index));
                                bool moves_pointer = operand_kind == cparse_Node_INFIX && measured_kind == cparse_Node_POINTER;
                                u32 measured_symbol_index = operand_kind == cparse_Node_NAME ? symbols.symbol_or_type_index_from_node_index[operand_index] : 0;
                                if (measured_kind == cparse_Node_VOID || measured_kind == cparse_Node_FUNCTION) problem = "this has no size";
                                else if (moves_pointer) problem = "this is the size of a pointer, not of the array";
                                else if (measured_symbol_index != 0 && is_array_parameter_from_symbol_index[measured_symbol_index]) problem = "a parameter is never an array, so this is the size of a pointer";
                            } break;
                            case cparse_Token_ALIGNOF: may_be_constant = true; break;
                            default: break;
                        }
                    } break;
                    case cparse_Node_POSTFIX: break;
                    case cparse_Node_CAST: {
                        u32 value_index = i - 1;
                        Build_Number_Range value = ranges[value_index];
                        may_be_constant = value.is_constant;
                        bool value_is_whole_number = value.kind != 0 && !build_kind_is_float(value.kind);
                        bool keeps_value = value_is_whole_number && !value.may_be_negative && range.kind != 0 && !is_float && value.bit_count <= range.bit_count;
                        if (keeps_value) {
                            range.bits_max = value.bits_max;
                            range.bit_count = value.bit_count;
                            range.bit_count_in_small = value.bit_count;
                            range.may_be_negative = false;
                            range.may_be_negative_in_small = false;
                        }

                        cparse_Type value_type = build_node_type(&parser, value_index);
                        bool both_are_functions = cparse_type_kind(build_type_pointed_to(&symbols.types, type)) == cparse_Node_FUNCTION && cparse_type_kind(build_type_pointed_to(&symbols.types, value_type)) == cparse_Node_FUNCTION;
                        if (both_are_functions) {
                            u32 function_type_indices[] = { cparse_type_inner_type_index(type), cparse_type_kind(value_type) == cparse_Node_POINTER ? cparse_type_inner_type_index(value_type) : cparse_node_type_index(&parser, value_index) };
                            bool is_same = symbols.types.types[function_type_indices[0]].type_index_without_typedefs == symbols.types.types[function_type_indices[1]].type_index_without_typedefs;
                            for (u32 side = 0; side < COUNT_OF(function_type_indices); side += 1) {
                                cparse_Type function = cparse_type_plain(&symbols.types, function_type_indices[side]);
                                cparse_Type parameter = symbols.types.types[function.detail];
                                bool has_no_parameter = parameter.detail == 0 && cparse_type_kind(cparse_type_plain(&symbols.types, cparse_type_inner_type_index(parameter))) == cparse_Node_VOID;
                                bool returns_nothing = cparse_type_kind(cparse_type_plain(&symbols.types, cparse_type_inner_type_index(function))) == cparse_Node_VOID;
                                bool is_any_function = has_no_parameter && returns_nothing;
                                is_same = is_same || is_any_function;
                            }
                            if (!is_same) problem = "these functions have different parameters or results, so a call through this pointer breaks. Change the function";
                        }
                    } break;
                    case cparse_Node_INDEX: {
                        u32 index_index = i - 1;
                        Build_Number_Range index = ranges[index_index];
                        u32 array_index = index_index - nodes[index_index].subtree_size;
                        cparse_Type array = build_node_type(&parser, array_index);
                        bool is_known_count = cparse_type_kind(array) == cparse_Node_ARRAY && array.detail <= CPARSE_ARRAY_COUNT_MAX;
                        bool only_takes_address = parent_kind == cparse_Node_PREFIX && parent_token_kind == '&';
                        bool is_outside = index.is_constant && is_known_count && index.value >= (u64)array.detail + only_takes_address;
                        if (index.kind == cparse_Node_CHAR) problem = "a `char` can be negative. Cast the index to an unsigned type";
                        else if (is_outside && !parent_is_sizeof) problem = "this index is outside the array";
                    } break;
                    case cparse_Node_CALL: {
                        cparse_Type function = cparse_called_function_type(&parser, i);
                        bool is_known = cparse_type_kind(function) == cparse_Node_FUNCTION;
                        u32 last_parameter_type_index = is_known ? function.detail : 0;
                        if (cparse_type_kind(symbols.types.types[last_parameter_type_index]) == cparse_Node_ELLIPSIS) last_parameter_type_index = symbols.types.types[last_parameter_type_index].detail;
                        u32 parameter_count = 0;
                        for (u32 parameter_index = last_parameter_type_index; parameter_index != 0 && parameter_count < symbols.types.type_count; parameter_index = symbols.types.types[parameter_index].detail) parameter_count += 1;

                        u32 child_count = cparse_node_children(nodes, i, children, parsed_node_count);
                        u32 parameter_type_index = last_parameter_type_index;
                        for (u32 argument_number = MIN(child_count - 1, parameter_count); argument_number > 0; argument_number -= 1) {
                            if (child_count - 1 >= parameter_count) {
                                cparse_Type parameter = symbols.types.types[parameter_type_index];
                                u32 argument_index = children[argument_number];
                                build_report_conversion(lane, &parser, ranges, range_from_kind, argument_index, cparse_type_inner_type_index(parameter));
                                parameter_type_index = parameter.detail;
                            }
                        }

                        enum { FILL_DESTINATION = 1, FILL_VALUE, FILL_SIZE, FILL_CHILD_COUNT };
                        String name = build_node_text(&parser, children[0]);
                        bool is_memset = child_count == FILL_CHILD_COUNT && string_equals(name, S("memset"));
                        bool names_memory_function = string_equals(name, S("memcpy")) || string_equals(name, S("memmove")) || string_equals(name, S("memcmp"));
                        bool uses_two_pointers = child_count == FILL_CHILD_COUNT && names_memory_function;
                        bool is_memory_call = is_memset || uses_two_pointers;
                        if (is_memory_call) {
                            u32 pointer_count = is_memset ? 1 : 2;
                            bool has_null = false;
                            for (u32 argument_number = FILL_DESTINATION; argument_number <= pointer_count; argument_number += 1) {
                                has_null = has_null || ranges[children[argument_number]].is_zero;
                            }
                            u32 size_index = children[FILL_SIZE];
                            bool is_sizeof = cparse_node_is(&parser, size_index, cparse_Node_PREFIX, cparse_Token_SIZEOF);
                            u32 measured_type_index = is_sizeof ? cparse_node_type_index(&parser, size_index - 1) : 0;
                            bool measures_pointer = cparse_type_kind(cparse_type_plain(&symbols.types, measured_type_index)) == cparse_Node_POINTER;
                            cparse_Type destination = build_node_type(&parser, children[FILL_DESTINATION]);
                            u32 pointed_type_index = cparse_type_kind(destination) == cparse_Node_POINTER ? cparse_type_inner_type_index(destination) : 0;
                            cparse_Node_Kind pointed_kind = cparse_type_kind(cparse_type_plain(&symbols.types, pointed_type_index));
                            bool fills_pointers = pointed_kind == cparse_Node_POINTER || pointed_kind == cparse_Node_VOID || pointed_type_index == 0;
                            if (has_null) problem = "this function can't take address 0";
                            else if (ranges[size_index].is_zero) problem = "this size is 0. Did you swap the arguments?";
                            else if (measures_pointer && !fills_pointers) problem = "this is the size of the pointer, not of what it points to";
                        }
                    } break;
                    case cparse_Node_COMPOUND_LITERAL: case cparse_Node_INITIALIZER: {

                        bool is_variable = kind == cparse_Node_INITIALIZER;
                        u32 variable_index = i - nodes[i].subtree_size;
                        u32 variable_symbol_index = is_variable ? symbols.symbol_or_type_index_from_node_index[variable_index] : 0;
                        for (u32 part_index = i - 1; is_variable && variable_symbol_index != 0 && part_index > variable_index; part_index -= 1) {
                            bool is_same = cparse_node_kind(nodes[part_index]) == cparse_Node_NAME && symbols.symbol_or_type_index_from_node_index[part_index] == variable_symbol_index;
                            bool is_measured = false;
                            for (u32 outer_index = part_index + 1; is_same && !is_measured && outer_index < i; outer_index += 1) {
                                bool is_around = outer_index - nodes[outer_index].subtree_size < part_index;
                                is_measured = is_around && cparse_node_is(&parser, outer_index, cparse_Node_PREFIX, cparse_Token_SIZEOF);
                            }
                            bool is_address = cparse_node_is(&parser, parents[part_index], cparse_Node_PREFIX, '&');
                            if (is_same && !is_measured && !is_address) problem = "this variable is read before it has a value";
                        }

                        u32 variable_type_index = is_variable ? symbols.symbols[variable_symbol_index].data.type_index : symbol_or_type_index;
                        cparse_Type variable_type = cparse_type_plain(&symbols.types, variable_type_index);
                        u32 value_index = i - 1;
                        bool is_list = cparse_node_kind(nodes[value_index]) == cparse_Node_INITIALIZER_LIST;
                        bool is_string = !is_list && cparse_type_kind(variable_type) == cparse_Node_ARRAY;
                        cparse_Type value_type = cparse_type_plain(&symbols.types, is_string ? cparse_node_type_index(&parser, value_index) : 0);
                        bool is_cut = cparse_type_kind(value_type) == cparse_Node_ARRAY && variable_type.detail < value_type.detail;
                        if (is_cut) problem = "this string doesn't fit with its 0 at the end";
                        if (!is_list) build_report_conversion(lane, &parser, ranges, range_from_kind, value_index, variable_type_index);

                        u32 list_count = 0;
                        if (is_list) {
                            lists = arena_array_reserve(scratch.arena, lists, 0, &list_capacity, 1);
                            lists[0] = (Build_Typed_List){ .node_index = value_index, .type_index = variable_type_index };
                            list_count = 1;
                        }
                        for (u32 list_number = 0; list_number < parsed_node_count && list_count > 0; list_number += 1) {
                            list_count -= 1;
                            Build_Typed_List list = lists[list_count];
                            u32 list_token_index = cparse_node_token_index(nodes[list.node_index]);
                            u32 child_count = cparse_node_child_count(nodes, list.node_index);
                            cparse_Type list_type = cparse_type_plain(&symbols.types, list.type_index);
                            list_values = arena_array_reserve(scratch.arena, list_values, 0, &list_value_capacity, (u64)child_count + 1);
                            u32 value_count = cparse_initializer_list_values(&parser, list.node_index, list.type_index, list_values);

                            if (value_count == 0) build_report_problem(lane, &parser, list_token_index, "C11 has no empty braces. Write `{0}`");
                            Build_Number_Range first = value_count == 1 ? ranges[list_values[0].value_node_index] : (Build_Number_Range){0};
                            bool is_all_zero = first.is_zero && list_values[0].designator_node_index == 0;

                            bool has_designator = false;
                            bool has_unbraced = false;
                            u32 string_count = 0;
                            u32 joined_string_count = 0;
                            u32 joined_string_token_index = 0;
                            u32 offset_end = 0;
                            for (u32 value_number = 0; value_number < value_count; value_number += 1) {
                                cparse_Initializer_Value value = list_values[value_number];
                                has_designator = has_designator || value.designator_node_index != 0;
                                bool is_unbraced = !has_designator && !value.sets_whole_position;
                                has_unbraced = has_unbraced || is_unbraced;

                                if (value.error_kind == 0) {
                                    bool may_repeat = value_number > 0 && value.offset < offset_end;
                                    bool is_repeated = false;
                                    for (u32 other_number = 0; may_repeat && other_number < value_number; other_number += 1) {
                                        cparse_Initializer_Value other = list_values[other_number];
                                        bool is_same_place = other.error_kind == 0 && other.offset == value.offset && other.position == value.position;
                                        is_repeated = is_repeated || is_same_place;
                                    }
                                    u32 value_token_index = cparse_node_token_index(nodes[value.value_node_index]);
                                    if (is_repeated) build_report_problem(lane, &parser, value_token_index, "this replaces a value set above it. Delete one of them");
                                    offset_end = MAX(offset_end, value.offset + 1);

                                    bool is_inner_list = cparse_node_kind(nodes[value.value_node_index]) == cparse_Node_INITIALIZER_LIST;
                                    if (is_inner_list) {
                                        lists = arena_array_reserve(scratch.arena, lists, list_count, &list_capacity, (u64)list_count + 1);
                                        lists[list_count] = (Build_Typed_List){ .node_index = value.value_node_index, .type_index = value.type_index };
                                        list_count += 1;
                                    } else {
                                        build_report_conversion(lane, &parser, ranges, range_from_kind, value.value_node_index, value.type_index);
                                    }

                                    cparse_Token_Kind value_token_kind = cparse_token_kind(parser.tokens[value_token_index]);
                                    bool value_is_string = !is_inner_list && cparse_Token_STRING <= value_token_kind && value_token_kind <= cparse_Token__STRING_LAST;
                                    cparse_Token_Kind next_kind = cparse_token_kind(parser.tokens[value_token_index + 1]);
                                    bool is_joined = value_is_string && cparse_Token_STRING <= next_kind && next_kind <= cparse_Token__STRING_LAST;
                                    is_joined = is_joined && !build_token_is_from_macro(&parser, value_token_index) && !build_token_is_from_macro(&parser, value_token_index + 1);
                                    string_count += value_is_string;
                                    joined_string_count += is_joined;
                                    if (is_joined) joined_string_token_index = value_token_index;
                                }
                            }

                            enum { STRING_COUNT_MIN = 3 };
                            bool is_struct = cparse_type_kind(list_type) == cparse_Node_STRUCT;
                            u32 field_count = is_struct ? symbols.structs[list_type.detail].field_count : 0;
                            if (has_unbraced && !is_all_zero) build_report_problem(lane, &parser, list_token_index, "put braces around the values of the inner struct or array");
                            bool misses_fields = value_count > 0 && !has_designator && !is_all_zero && !has_unbraced && value_count < field_count;
                            if (misses_fields) build_report_problem(lane, &parser, list_token_index, "this leaves out the last fields. Give them values, or name the fields it sets");
                            bool may_miss_comma = cparse_type_kind(list_type) == cparse_Node_ARRAY && string_count >= STRING_COUNT_MIN && joined_string_count == 1;
                            if (may_miss_comma) build_report_problem(lane, &parser, joined_string_token_index, "these strings get joined. Is there a comma missing?");
                        }
                    } break;
                    case cparse_Node_TERNARY: {
                        u32 right_index = i - 1;
                        u32 left_index = right_index - nodes[right_index].subtree_size - 1;
                        bool has_middle = cparse_node_kind(nodes[left_index]) != cparse_Node_TERNARY_CONDITION;
                        if (!has_middle) problem = "C11 has no `?:`. Write the value between `?` and `:`";
                        else {
                            Build_Number_Range left = ranges[left_index];
                            Build_Number_Range right = ranges[right_index];
                            Build_Number_Range condition = ranges[left_index - nodes[left_index].subtree_size - 1];
                            may_be_constant = left.is_constant && right.is_constant && condition.is_constant;
                            bool both_are_numbers = left.kind != 0 && right.kind != 0;
                            if (both_are_numbers) {
                                build_report_conversion(lane, &parser, ranges, range_from_kind, left_index, type_index);
                                build_report_conversion(lane, &parser, ranges, range_from_kind, right_index, type_index);
                            }
                            if (both_are_numbers && !is_float) {
                                range.bits_max &= left.bits_max | right.bits_max;
                                range.bit_count = MIN(range.bit_count, MAX(left.bit_count, right.bit_count));
                                range.bit_count_in_small = MIN(range.bit_count, MAX(left.bit_count_in_small, right.bit_count_in_small));
                                bool side_may_be_negative = left.may_be_negative || right.may_be_negative;
                                range.may_be_negative = range.may_be_negative && side_may_be_negative;
                                bool side_may_be_negative_in_small = left.may_be_negative_in_small || right.may_be_negative_in_small;
                                range.may_be_negative_in_small = range.may_be_negative && side_may_be_negative_in_small;
                                range.is_never_zero = left.is_constant && right.is_constant && left.value != 0 && right.value != 0;
                            }
                        }
                    } break;
                    case cparse_Node_INFIX: {

                        bool is_comma = token_kind == ',';
                        bool is_logic = token_kind == cparse_Token_AND || token_kind == cparse_Token_OR;
                        u32 right_index = i - 1;
                        u32 left_index = right_index - nodes[right_index].subtree_size - is_logic;
                        Build_Number_Range left = ranges[left_index];
                        Build_Number_Range right = ranges[right_index];
                        bool both_are_constant = left.is_constant && right.is_constant;
                        bool sets_left = build_effect(&parser, i) == Build_Effect_SETS;
                        may_be_constant = both_are_constant && !sets_left && !is_comma;

                        bool is_comparison = build_token_is_comparison(token_kind);
                        is_truth_value = is_comparison || is_logic;
                        for (u32 side = 0; side < 2; side += 1) {
                            u32 inner_index = side == 0 ? left_index : right_index;
                            bool inner_is_not = side == 0 && cparse_node_is(&parser, inner_index, cparse_Node_PREFIX, '!');
                            bool inner_is_infix = cparse_node_kind(nodes[inner_index]) == cparse_Node_INFIX;
                            cparse_Token_Kind inner_kind = cparse_node_token_kind(&parser, inner_index);
                            bool inner_is_sum = inner_kind == '+' || inner_kind == '-';
                            bool inner_adds = inner_is_infix && inner_is_sum;
                            bool inner_is_and = inner_is_infix && inner_kind == '&';
                            bool inner_compares = inner_is_infix && build_token_is_comparison(inner_kind);
                            bool is_unclear = false;
                            switch (token_kind) {
                                case '&': is_unclear = inner_compares || inner_adds || inner_is_not; break;
                                case '^': is_unclear = inner_compares || inner_adds || inner_is_and; break;
                                case '|': is_unclear = inner_compares || inner_adds || inner_is_and || cparse_node_is(&parser, inner_index, cparse_Node_INFIX, '^'); break;
                                case cparse_Token_LEFT_SHIFT: case cparse_Token_RIGHT_SHIFT: is_unclear = inner_adds; break;
                                default: {
                                    bool inner_changes_result = inner_compares || inner_is_not;
                                    is_unclear = is_comparison && inner_changes_result;
                                } break;
                            }
                            if (is_unclear) {
                                int depth = 0;
                                u32 inner_token_index = cparse_node_token_index(nodes[inner_index]);
                                u32 between_end = MAX(inner_token_index, part_token_index);
                                for (u32 between_index = MIN(inner_token_index, part_token_index) + 1; between_index < between_end; between_index += 1) {
                                    cparse_Token_Kind between_kind = cparse_token_kind(parser.tokens[between_index]);
                                    depth += between_kind == '(' || between_kind == '[' || between_kind == '{';
                                    depth -= between_kind == ')' || between_kind == ']' || between_kind == '}';
                                }
                                bool is_grouped = depth != 0;
                                if (!is_grouped) problem = inner_is_not ? "`!` applies only to the left side here. Add parentheses" : "add parentheses to show which operator goes first";
                            }
                        }

                        cparse_Node_Kind common_kind = cparse__arithmetic_type_common(symbols.target, left.kind, right.kind);
                        bool common_is_float = build_kind_is_float(common_kind);
                        bool is_same = nodes[left_index].subtree_size == nodes[right_index].subtree_size && !common_is_float && !both_are_constant;
                        bool sides_should_differ = is_comparison || is_logic || token_kind == '=' || token_kind == '-' || token_kind == '/' || token_kind == '&' || token_kind == '|' || token_kind == '^';
                        is_same = is_same && sides_should_differ;
                        for (u32 part = 0; is_same && part < nodes[left_index].subtree_size; part += 1) {
                            u32 left_part = left_index - part;
                            u32 right_part = right_index - part;
                            is_same = cparse_node_kind(nodes[left_part]) == cparse_node_kind(nodes[right_part]) && cparse_node_kind(nodes[left_part]) != cparse_Node_CALL;
                            String left_text = build_node_text(&parser, left_part);
                            is_same = is_same && string_equals(left_text, build_node_text(&parser, right_part));
                            is_same = is_same && build_effect(&parser, left_part) == Build_Effect_NONE;
                        }
                        bool is_assignment = token_kind == '=';
                        if (is_same) problem = is_assignment ? "this sets a variable to itself" : "both sides are the same";

                        u32 left_type_index = cparse_node_type_index(&parser, left_index);
                        cparse_Type left_type = cparse_type_plain(&symbols.types, left_type_index);
                        u32 right_type_index = cparse_node_type_index(&parser, right_index);
                        cparse_Type right_type = cparse_type_plain(&symbols.types, right_type_index);
                        Build_Number_Range common = range_from_kind[(u32)common_kind];
                        bool both_are_numbers = left.kind != 0 && right.kind != 0;
                        bool is_left_shift = token_kind == cparse_Token_LEFT_SHIFT || token_kind == cparse_Token_LEFT_SHIFT_ASSIGN;
                        bool is_shift = is_left_shift || token_kind == cparse_Token_RIGHT_SHIFT || token_kind == cparse_Token_RIGHT_SHIFT_ASSIGN;
                        if (is_assignment) {
                            problem = problem != 0 ? problem : build_conversion_problem(&parser, ranges, range_from_kind, right_index, left_type_index);
                            u32 value_token_index = part_token_index + 1;
                            cparse_Token_Kind value_token_kind = cparse_token_kind(parser.tokens[value_token_index]);
                            bool is_sign = value_token_kind == '-' || value_token_kind == '+' || value_token_kind == '*' || value_token_kind == '&' || value_token_kind == '!';
                            cparse_Location equals_location = cparse_token_location(&parser, part_token_index);
                            cparse_Location value_location = cparse_token_location(&parser, value_token_index);
                            bool is_joined = is_sign && equals_location.buffer_index == value_location.buffer_index && equals_location.byte_index + 1 == value_location.byte_index;
                            if (is_joined && parser.lexer->buffers[value_location.buffer_index][value_location.byte_index + 1] == ' ') problem = "is the operator the wrong way around? Put a space after `=` if not";
                        } else if (sets_left && !is_shift && both_are_numbers) {
                            problem = problem != 0 ? problem : build_conversion_problem(&parser, ranges, range_from_kind, right_index, left_type_index);
                        } else if (both_are_numbers && !is_shift && !is_logic && !is_comma && !both_are_constant) {
                            build_report_conversion(lane, &parser, ranges, range_from_kind, left_index, (u32)common_kind);
                            build_report_conversion(lane, &parser, ranges, range_from_kind, right_index, (u32)common_kind);
                        }

                        bool is_value_nested = parent_kind == cparse_Node_INFIX && build_effect(&parser, parent_index) == Build_Effect_SETS;
                        bool is_in_comma = parent_kind == cparse_Node_INFIX && parent_token_kind == ',';
                        bool is_step = parent_kind == cparse_Node_STATEMENT || parent_kind == cparse_Node_FOR || parent_kind == cparse_Node_CAST || is_in_comma;
                        if (is_assignment && !is_value_nested && !is_step) problem = "don't assign inside an expression. Put it on its own line";

                        if (is_comma) {
                            bool drops_value = build_effect(&parser, left_index) == Build_Effect_NONE && cparse_node_kind(nodes[left_index]) != cparse_Node_CALL;
                            bool is_discarded = cparse_type_kind(left_type) == cparse_Node_VOID;
                            if (drops_value && !is_discarded) problem = "the value before this comma is never used";
                            range = right;
                            range.is_constant = false;
                            range.is_zero = false;
                        }

                        bool is_equality = token_kind == cparse_Token_EQUALITY_CHECK || token_kind == cparse_Token_NOT_EQUALS;
                        bool compares_float = is_equality && common_is_float;
                        for (u32 side = 0; side < 2 && compares_float; side += 1) {
                            u32 literal_index = side == 0 ? left_index : right_index;
                            literal_index -= cparse_node_is(&parser, literal_index, cparse_Node_PREFIX, '-');
                            bool is_literal = cparse_node_kind(nodes[literal_index]) == cparse_Node_LITERAL && ranges[literal_index].kind >= cparse_Node_FLOAT;
                            compares_float = !is_literal || !build_float_text_fits(build_node_text(&parser, literal_index), common.bit_count);
                        }
                        u32 function_identifier_index = compares_float && function_token_index != 0 ? cparse_token_identifier_index(&parser, function_token_index) : 0;
                        for (u64 mark_index = 0; function_identifier_index != 0 && mark_index < mark_count; mark_index += 1) {
                            bool allows = marks[mark_index].meta == Build_Meta_ALLOW_FLOAT_EQUALITY && marks[mark_index].applies_to_identifier_index == function_identifier_index;
                            if (allows) compares_float = false;
                        }
                        if (compares_float) problem = "`float`s are rarely equal. Compare their distance, or use `<` or `>`. Use `META(allow_float_equality)` if the function must compare exactly";

                        bool left_is_pointer = cparse_type_kind(left_type) == cparse_Node_POINTER || cparse_type_kind(left_type) == cparse_Node_ARRAY;
                        bool left_is_string = cparse_node_kind(nodes[left_index]) == cparse_Node_LITERAL && left_is_pointer;
                        bool right_is_pointer = cparse_type_kind(right_type) == cparse_Node_POINTER || cparse_type_kind(right_type) == cparse_Node_ARRAY;
                        bool right_is_string = cparse_node_kind(nodes[right_index]) == cparse_Node_LITERAL && right_is_pointer;
                                                bool both_are_whole_numbers = both_are_numbers && !common_is_float;
                        if (is_comparison) {
                            for (u32 side = 0; side < 2 && !common.may_be_negative && both_are_whole_numbers; side += 1) {
                                u32 side_index = side == 0 ? left_index : right_index;
                                Build_Number_Range side_type = range_from_kind[(u32)ranges[side_index].kind];
                                bool may_overflow = cparse_node_is(&parser, side_index, cparse_Node_INFIX, '+') || cparse_node_is(&parser, side_index, cparse_Node_INFIX, '*');
                                bool is_signed_sum = may_overflow && side_type.may_be_negative && !ranges[side_index].is_constant && !ranges[side_index].may_be_negative;
                                if (is_signed_sum) problem = "this compares an `int` with an unsigned number. Cast it to the unsigned type";
                            }
                            u32 zero_index = left.is_zero ? left_index : right_index;
                            cparse_Node_Kind address_kind = cparse_type_kind(left.is_zero ? right_type : left_type);
                            bool has_address = address_kind == cparse_Node_POINTER || address_kind == cparse_Node_ARRAY || address_kind == cparse_Node_FUNCTION;
                            bool compares_with_zero = ranges[zero_index].is_zero && has_address;
                            bool compares_address = compares_with_zero && ranges[left.is_zero ? right_index : left_index].is_never_zero;
                            bool both_are_arrays = cparse_type_kind(left_type) == cparse_Node_ARRAY && cparse_type_kind(right_type) == cparse_Node_ARRAY;
                            if (left_is_string || right_is_string) problem = "this compares addresses, not text. Use `string_equals`";
                            else if (both_are_arrays) problem = "this compares the addresses of two arrays, not their values";
                            else if (compares_address) problem = "this address is never 0, so the result is always the same";
                            else if (compares_with_zero && !is_equality) problem = "every pointer is above 0. Use `!=`";
                            else if (compares_with_zero && cparse_node_token_kind(&parser, zero_index) == cparse_Token_CHARACTER) problem = "this compares a pointer with a character. Dereference it, or use `0`";

                            cparse_Type constant_other_type = left.is_constant ? right_type : left_type;
                            bool has_one_constant = left.is_constant != right.is_constant;
                            bool can_check = has_one_constant && both_are_whole_numbers && cparse_type_kind(constant_other_type) != cparse_Node_ENUM;
                            if (can_check) {
                                Build_Number_Range value = left.is_constant ? right : left;
                                Build_Number_Range constant = left.is_constant ? left : right;
                                bool is_below = constant.may_be_negative;
                                if (constant.may_be_negative && value.may_be_negative) is_below = constant.bit_count > value.bit_count && 0 - constant.value != (u64)1 << value.bit_count;
                                u32 value_index = left.is_constant ? right_index : left_index;
                                bool always_has_bits = false;
                                if (cparse_node_is(&parser, value_index, cparse_Node_INFIX, '|')) {
                                    Build_Number_Range set_bits = ranges[value_index - 1];
                                    if (!set_bits.is_constant) set_bits = ranges[value_index - 1 - nodes[value_index - 1].subtree_size];
                                    always_has_bits = set_bits.is_constant && !!(set_bits.value & ~constant.value);
                                }
                                bool is_above = !constant.may_be_negative && constant.value > value.bits_max;
                                bool never_has_bits = !value.may_be_negative && !constant.may_be_negative && !!(constant.value & ~value.bits_max);
                                bool bits_never_match = never_has_bits || always_has_bits;
                                bool is_never_equal = is_equality && bits_never_match;
                                bool is_always_same = is_below || is_above || is_never_equal;
                                bool is_lowest = !value.may_be_negative && constant.is_zero;
                                bool splits_at_lowest = token_kind == '<' || token_kind == cparse_Token_GREATER_THAN_OR_EQUAL;
                                bool asks_lowest = !is_equality && splits_at_lowest == right.is_constant;
                                bool lowest_is_same = is_lowest && asks_lowest;
                                bool is_highest = value.bit_count < common.bit_count && !constant.may_be_negative && constant.value == value.bits_max;
                                bool asks_highest = !is_equality && !asks_lowest;
                                bool highest_is_same = is_highest && asks_highest;
                                is_always_same = is_always_same || lowest_is_same || highest_is_same;
                                if (is_always_same) problem = "this can't be anything else, so the result is always the same";
                            }
                        }

                        if (is_logic) {
                            for (u32 side = 0; side < 2; side += 1) {
                                Build_Number_Range value = side == 0 ? left : right;
                                bool is_message = side == 1 && right_is_string;
                                if (value.is_constant && value.value > 1) problem = "this number is always true here. Did you mean `&` or `|`?";
                                else if (value.is_never_zero && !is_message) problem = "this is never 0, so it's always true";
                            }
                            bool both_compare = cparse_node_is(&parser, left_index, cparse_Node_INFIX, cparse_Token_NOT_EQUALS) && cparse_node_is(&parser, right_index, cparse_Node_INFIX, cparse_Token_NOT_EQUALS);
                            bool is_always_true = token_kind == cparse_Token_OR && both_compare;
                            bool both_equal = cparse_node_is(&parser, left_index, cparse_Node_INFIX, cparse_Token_EQUALITY_CHECK) && cparse_node_is(&parser, right_index, cparse_Node_INFIX, cparse_Token_EQUALITY_CHECK);
                            bool is_always_false = token_kind == cparse_Token_AND && both_equal;
                            bool may_be_always_same = is_always_true || is_always_false;
                            if (may_be_always_same) {
                                Build_Number_Range left_constant = ranges[left_index - 1];
                                Build_Number_Range right_constant = ranges[right_index - 1];
                                may_be_always_same = left_constant.is_constant && right_constant.is_constant && left_constant.value != right_constant.value;
                                u32 left_value_index = left_index - 1 - nodes[left_index - 1].subtree_size;
                                u32 right_value_index = right_index - 1 - nodes[right_index - 1].subtree_size;
                                may_be_always_same = may_be_always_same && build_pointer_expression_is_same(&parser, left_value_index, right_value_index);
                            }
                            if (may_be_always_same) problem = both_compare ? "one of these is always true. Did you mean `&&`?" : "these can't both be true. Did you mean `||`?";
                        }

                        bool is_add = token_kind == '+' || token_kind == cparse_Token_PLUS_ASSIGN;
                        bool is_subtract = token_kind == '-' || token_kind == cparse_Token_MINUS_ASSIGN;
                        bool moves_pointer = is_add || is_subtract;
                        bool side_is_pointer = left_is_pointer || right_is_pointer;
                        if (moves_pointer && side_is_pointer) {
                            cparse_Type pointer = left_is_pointer ? left_type : right_type;
                            cparse_Node_Kind pointed_kind = cparse_type_kind(cparse_type_plain(&symbols.types, cparse_type_inner_type_index(pointer)));
                            bool left_is_null = cparse_node_kind(nodes[left_index]) == cparse_Node_CAST && ranges[left_index - 1].is_zero;
                            bool right_is_null = cparse_node_kind(nodes[right_index]) == cparse_Node_CAST && right_is_pointer && ranges[right_index - 1].is_zero;
                            u32 moved_by_index = left_is_pointer ? right_index : left_index;
                            bool moves_by_character = cparse_node_kind(nodes[moved_by_index]) == cparse_Node_LITERAL && cparse_node_token_kind(&parser, moved_by_index) == cparse_Token_CHARACTER;
                            if (pointed_kind == cparse_Node_VOID || pointed_kind == cparse_Node_FUNCTION) problem = "C11 can't move a `void *`. Cast it to `u8 *`";
                            else if (left_is_null || right_is_null) problem = "don't do maths with address 0";
                            else if (left_is_string || right_is_string) problem = "`+` doesn't join strings. It moves the pointer";
                            else if (moves_by_character) problem = "this moves the pointer by the number of the character. It doesn't add the character";
                        }

                        bool side_is_function = cparse_type_kind(left_type) == cparse_Node_FUNCTION || cparse_type_kind(right_type) == cparse_Node_FUNCTION;
                        bool moves_function = moves_pointer && side_is_function;
                        if (moves_function) problem = "a function has no next element";
                        bool is_power = token_kind == '^' && cparse_node_kind(nodes[left_index]) == cparse_Node_LITERAL && cparse_node_kind(nodes[right_index]) == cparse_Node_LITERAL;
                        bool left_is_common_base = left.value == 2 || left.value == 10;
                        if (is_power && left_is_common_base) problem = "`^` is not a power. It flips bits";
                        bool is_divide = token_kind == '/' || token_kind == cparse_Token_DIVIDE_ASSIGN;
                        bool is_modulo = token_kind == '%' || token_kind == cparse_Token_MODULO_ASSIGN;
                        bool divides = is_divide || is_modulo;
                        if (divides && right.is_zero) problem = "this divides by 0";

                        bool measures_twice = is_divide && cparse_node_is(&parser, left_index, cparse_Node_PREFIX, cparse_Token_SIZEOF) && cparse_node_is(&parser, right_index, cparse_Node_PREFIX, cparse_Token_SIZEOF);
                        if (measures_twice) {
                            u32 part_type_index = symbols.types.types[cparse_node_type_index(&parser, right_index - 1)].plain_type_index;
                            u32 part_number = 0;
                            cparse_Type whole = build_node_type(&parser, left_index - 1);
                            bool is_pointer = cparse_type_kind(whole) == cparse_Node_POINTER;
                            bool part_is_inside = cparse_type_kind(whole) != cparse_Node_ARRAY && !is_pointer;
                            while (cparse_type_kind(whole) == cparse_Node_ARRAY && !part_is_inside && part_number < symbols.types.type_count) {
                                part_number += 1;
                                part_is_inside = symbols.types.types[cparse_type_inner_type_index(whole)].plain_type_index == part_type_index;
                                whole = cparse_type_plain(&symbols.types, cparse_type_inner_type_index(whole));
                            }
                            if (is_pointer) problem = "this divides the size of a pointer. It doesn't count an array";
                            else if (!part_is_inside) problem = "this array has elements of another type, so this is not its count";
                        }

                        if (is_shift && both_are_numbers) {
                            Build_Number_Range shifted = range_from_kind[(u32)cparse__arithmetic_type_common(symbols.target, left.kind, left.kind)];
                            u32 width = (u32)shifted.bit_count + shifted.may_be_negative;
                            bool is_too_far = right.is_constant && !right.may_be_negative && right.value >= width;
                            bool loses_bits = both_are_constant && is_left_shift && shifted.may_be_negative && !is_too_far && left.bit_count + right.value > width;
                            if (right.is_constant && right.may_be_negative) problem = "this shifts by a negative count";
                            else if (is_too_far) problem = "this shifts by more bits than the type has";
                            else if (left.is_constant && left.may_be_negative && is_left_shift) problem = "a left shift of a negative number is not defined. Multiply instead";
                            else if (loses_bits) problem = "this shifts bits out of the type";
                        }

                        bool may_overflow = may_be_constant && both_are_whole_numbers && common.may_be_negative && !is_comparison && !is_logic && !is_shift;
                        if (may_overflow) {
                            u64 left_size = left.may_be_negative ? 0 - left.value : left.value;
                            u64 right_size = right.may_be_negative ? 0 - right.value : right.value;
                            bool overflows = false;
                            if (token_kind == '*') {
                                bool result_is_negative = left.may_be_negative != right.may_be_negative;
                                u64 size_max = common.bits_max + result_is_negative;
                                overflows = left_size != 0 && right_size > size_max / left_size;
                            }
                            bool subtracts = token_kind == '-';
                            bool right_adds_negative = subtracts != right.may_be_negative;
                            bool is_sum = token_kind == '+' || subtracts;
                            bool grows = is_sum && left.may_be_negative == right_adds_negative;
                            if (grows) overflows = left_size + right_size > common.bits_max + left.may_be_negative || left_size + right_size < left_size;
                            if (overflows) problem = "this number doesn't fit in its type. Make one side a larger type first";
                        }

                        if (both_are_whole_numbers && !sets_left && !is_comma) {
                            bool both_are_never_negative = !left.may_be_negative && !right.may_be_negative;
                            switch (token_kind) {
                                case '&': {
                                    for (u32 side = 0; side < 2; side += 1) {
                                        Build_Number_Range value = side == 0 ? left : right;
                                        if (!value.may_be_negative) {
                                            range.bits_max &= value.bits_max;
                                            range.bit_count = MIN(range.bit_count, value.bit_count);
                                            range.may_be_negative = false;
                                        }
                                    }
                                } break;
                                case '|': case '^': {
                                    if (both_are_never_negative) range.bits_max = left.bits_max | right.bits_max;
                                    range.may_be_negative = range.may_be_negative && !both_are_never_negative;
                                    range.bit_count = MIN(range.bit_count, MAX(left.bit_count, right.bit_count));
                                } break;
                                case cparse_Token_RIGHT_SHIFT: {
                                    range.may_be_negative = range.may_be_negative && left.may_be_negative;
                                    u32 dropped_bit_count = right.is_constant ? (u32)MIN(right.value, left.bit_count) : 0;
                                    range.bit_count = (u8)(left.bit_count - dropped_bit_count);
                                    enum { BIT_COUNT_MAX = 64 };
                                    if (!range.may_be_negative) range.bits_max = dropped_bit_count < BIT_COUNT_MAX ? left.bits_max >> dropped_bit_count : 0;
                                } break;
                                case '+': case '-': case '*': {
                                    u64 left_max = left.bits_max;
                                    u64 right_max = right.bits_max;
                                    bool fits = token_kind == '*' ? left_max == 0 || right_max <= (u64)-1 / left_max : left_max + right_max >= left_max;
                                    u64 result_max = token_kind == '*' ? left_max * right_max : left_max + right_max;
                                    bool only_grows = both_are_never_negative && token_kind != '-';
                                    bool lower_end_fits = only_grows || range.may_be_negative;
                                    bool stays_in_type = fits && build_bit_count(result_max) < range.bit_count && lower_end_fits;
                                    if (stays_in_type) {
                                        range.bit_count = build_bit_count(result_max);
                                        range.bits_max = ((u64)1 << range.bit_count) - 1;
                                    }
                                    range.may_be_negative = range.may_be_negative && !only_grows;
                                } break;
                                case '/': case '%': {
                                    enum { BIT_COUNT_MAX = 64 };
                                    range.may_be_negative = range.may_be_negative && !both_are_never_negative;
                                    u64 result_max = MIN(range.bits_max, left.bits_max);
                                    bool limits = is_modulo && !right.may_be_negative;
                                    if (limits) result_max = MIN(result_max, right.is_constant && !right.is_zero ? right.value - 1 : right.bits_max);
                                    bool divides_known = !is_modulo && right.is_constant && !right.may_be_negative && !right.is_zero;
                                    if (divides_known) result_max /= right.value;
                                    range.bit_count = build_bit_count(result_max);
                                    range.bits_max = range.bit_count == 0 ? 0 : (u64)-1 >> (BIT_COUNT_MAX - range.bit_count);
                                } break;
                                default: break;
                            }
                            u32 int_bit_count = range_from_kind[(u32)cparse_Node_INT].bit_count;
                            bool can_wrap_back = token_kind == '+' || token_kind == '-' || token_kind == '*';
                            bool is_promoted = can_wrap_back && left.bit_count < int_bit_count && right.bit_count < int_bit_count;
                            range.bit_count_in_small = is_promoted ? MAX(left.bit_count_in_small, right.bit_count_in_small) : range.bit_count;
                            range.may_be_negative_in_small = is_promoted ? !both_are_never_negative : range.may_be_negative;
                        }
                    } break;
                    case cparse_Node_STATEMENT_EXPRESSION: {
                        bool is_marked = parent_kind == cparse_Node_PREFIX && parent_token_kind == cparse_Token_EXTENSION;
                        if (!is_marked) problem = "C11 has no `({ })`. Use a function";
                    } break;
                    case cparse_Node_STATEMENT: {
                        u32 value_index = i - 1;
                        cparse_Node_Kind value_kind = cparse_node_kind(nodes[value_index]);
                        bool is_silent = value_kind == cparse_Node_NAME || value_kind == cparse_Node_LITERAL || value_kind == cparse_Node_MEMBER || value_kind == cparse_Node_INDEX || value_kind == cparse_Node_CAST;
                        cparse_Token_Kind value_token_kind = cparse_node_token_kind(&parser, value_index);
                        bool is_silent_operator = value_kind == cparse_Node_INFIX || value_kind == cparse_Node_PREFIX;
                        bool operator_is_silent = is_silent_operator && build_effect(&parser, value_index) != Build_Effect_SETS && value_token_kind != ',' && value_token_kind != cparse_Token_EXTENSION;
                        is_silent = is_silent || operator_is_silent;
                        bool has_value = nodes[i].subtree_size > 1;
                        bool is_discarded = has_value && cparse_type_kind(build_node_type(&parser, value_index)) == cparse_Node_VOID;
                        bool is_last_in_expression = i + 2 < parsed_node_count && cparse_node_kind(nodes[i + 2]) == cparse_Node_STATEMENT_EXPRESSION;
                        if (has_value && is_silent && !is_discarded && !is_last_in_expression) problem = "this does nothing with its value. Delete it, or use the value";
                    } break;
                    case cparse_Node_IF_CONDITION: case cparse_Node_LOOP_CONDITION: case cparse_Node_TERNARY_CONDITION: {
                        cparse_Node_Kind condition_kind = cparse_node_kind(nodes[i - 1]);
                        bool has_condition = i > 0 && cparse_Node_NAME <= condition_kind && condition_kind <= cparse_Node_STATEMENT_EXPRESSION;
                        bool is_shift = cparse_node_is(&parser, i - 1, cparse_Node_INFIX, cparse_Token_LEFT_SHIFT);
                        if (has_condition && ranges[i - 1].is_never_zero) problem = "this is never 0, so it's always true";
                        else if (has_condition && is_shift) problem = "this shifts where a truth value is expected. Did you mean `<`? Compare with 0 if not";

                        bool may_have_extra = has_condition && kind != cparse_Node_TERNARY_CONDITION && cparse_token_kind(parser.tokens[part_token_index + 1]) == '(' && cparse_token_kind(parser.tokens[part_token_index + 2]) == '(';
                        if (may_have_extra && !build_token_is_from_macro(&parser, part_token_index + 2)) {
                            u32 depth = 1;
                            u32 close_index = part_token_index + 2;
                            for (u32 token_number = 0; depth > 0 && token_number < parser.token_count - part_token_index - 3; token_number += 1) {
                                close_index += 1;
                                cparse_Token_Kind close_kind = cparse_token_kind(parser.tokens[close_index]);
                                depth += close_kind == '(';
                                depth -= close_kind == ')';
                            }
                            if (cparse_token_kind(parser.tokens[close_index + 1]) == ')') problem = "delete the extra parentheses around this condition";
                        }
                    } break;
                    case cparse_Node_EMPTY: {
                        bool is_in_loop = parent_kind == cparse_Node_FOR || parent_kind == cparse_Node_WHILE;
                        bool is_loop_body = is_in_loop && i + 1 == parent_index;
                        bool is_body = is_loop_body || parent_kind == cparse_Node_IF || parent_kind == cparse_Node_DO;
                        bool is_after_label = parent_kind == cparse_Node_BLOCK && cparse_node_kind(nodes[i - 1]) == cparse_Node_LABEL;
                        if (i == node_index) problem = "delete this `;`. There is no statement here";
                        else if (is_body && !is_after_label) problem = "is this `;` a mistake? Write `{ }` for an empty body";
                    } break;
                    case cparse_Node_IF: case cparse_Node_FOR: case cparse_Node_WHILE: {
                        u32 body_index = i - 1;
                        cparse_Node_Kind body_kind = cparse_node_kind(nodes[body_index]);
                        bool has_next = i + 1 < parsed_node_count && parent_kind == cparse_Node_BLOCK && i + 1 != parent_index;
                        if (has_next && body_kind != cparse_Node_BLOCK && body_kind != cparse_Node_EMPTY) {
                            u32 next_index = i + 1;
                            while (next_index < parent_index && parents[next_index] != parent_index) next_index += 1;
                            cparse_Location body_location = cparse_token_use_location(&parser, build_node_first_token_index(nodes, body_index));
                            u32 next_first_token_index = build_node_first_token_index(nodes, next_index);
                            cparse_Location next_location = cparse_token_use_location(&parser, next_first_token_index);
                            cparse_Location start_location = cparse_token_use_location(&parser, part_token_index);
                            bool is_same_file = body_location.buffer_index == next_location.buffer_index && start_location.buffer_index == next_location.buffer_index;
                            bool is_same_macro = is_same_file && body_location.byte_index == next_location.byte_index && start_location.byte_index != next_location.byte_index;
                            if (is_same_macro) problem = "only the first statement of this macro belongs to the body. Add braces";
                            else if (is_same_file && body_location.byte_index < next_location.byte_index) {
                                const char *text = parser.lexer->buffers[next_location.buffer_index];
                                u32 start_line_start = build_line_start(text, start_location.byte_index);
                                u32 start_column = 0;
                                while (start_line_start + start_column < start_location.byte_index && text[start_line_start + start_column] == ' ') start_column += 1;
                                u32 line_start = build_line_start(text, next_location.byte_index);
                                u32 body_line_start = build_line_start(text, body_location.byte_index);
                                bool is_on_same_line = line_start == body_line_start && start_line_start == body_line_start && start_line_start + start_column == start_location.byte_index;
                                u32 next_column = next_location.byte_index - line_start;
                                bool is_indented = body_line_start != start_line_start && next_column == body_location.byte_index - body_line_start && next_column > start_column;
                                if (is_on_same_line || is_indented) build_report_problem(lane, &parser, next_first_token_index, "this looks like part of the body above, but it isn't. Add braces, or move it");
                            }
                        }

                        bool may_step_twice = kind == cparse_Node_FOR && body_kind == cparse_Node_BLOCK && cparse_node_kind(nodes[body_index - 1]) == cparse_Node_STATEMENT;
                        if (may_step_twice) {
                            enum { STEP = 0, LAST, SIDE_COUNT };
                            u32 set_indices[SIDE_COUNT] = { [STEP] = body_index - nodes[body_index].subtree_size, [LAST] = body_index - 2 };
                            bool has_step = cparse_node_kind(nodes[set_indices[STEP]]) == cparse_Node_LOOP_STEP;
                            set_indices[STEP] -= has_step;
                            u32 set_symbol_indices[SIDE_COUNT] = {0};
                            for (u32 side = 0; side < SIDE_COUNT && has_step; side += 1) {
                                u32 set_index = set_indices[side];
                                u32 place_index = set_index - 1;
                                if (cparse_node_kind(nodes[set_index]) == cparse_Node_INFIX) place_index -= nodes[place_index].subtree_size;
                                bool is_step = cparse_node_kind(nodes[set_index]) != cparse_Node_CALL && !cparse_node_is(&parser, set_index, cparse_Node_INFIX, '=') && build_effect(&parser, set_index) == Build_Effect_SETS;
                                if (is_step && cparse_node_kind(nodes[place_index]) == cparse_Node_NAME) set_symbol_indices[side] = symbols.symbol_or_type_index_from_node_index[place_index];
                            }
                            bool steps_twice = set_symbol_indices[STEP] != 0 && set_symbol_indices[STEP] == set_symbol_indices[LAST];
                            if (steps_twice) problem = "this loop steps the same variable twice, in the `for` and at the end of the body";
                        }
                    } break;
                    case cparse_Node_ELSE: {
                        u32 inner_if_index = i - 1;
                        bool has_inner_if = cparse_node_kind(nodes[inner_if_index]) == cparse_Node_IF;
                        if (has_inner_if) problem = "it's unclear which `if` this `else` belongs to. Add braces";
                    } break;
                    case cparse_Node_LABEL: problem = "a label needs `goto`. Delete it"; break;
                    case cparse_Node_SWITCH: {
                        u32 body_index = i - 1;
                        bool has_block = cparse_node_kind(nodes[body_index]) == cparse_Node_BLOCK;
                        u32 child_count = has_block ? cparse_node_children(nodes, body_index, children, parsed_node_count) : 0;
                        bool has_default = false;
                        for (u32 child_number = 1; child_number < child_count; child_number += 1) {
                            u32 child_index = children[child_number];
                            cparse_Node_Kind child_kind = cparse_node_kind(nodes[child_index]);
                            has_default = has_default || child_kind == cparse_Node_DEFAULT;
                            u32 child_token_index = cparse_node_token_index(nodes[child_index]);
                            u32 previous_index = children[child_number - 1];
                            cparse_Node_Kind previous_kind = cparse_node_kind(nodes[previous_index]);
                            bool is_label = child_kind == cparse_Node_CASE || child_kind == cparse_Node_DEFAULT;
                            if (is_label) {
                                u32 last_index = previous_index;
                                bool searching = true;
                                for (u32 depth = 0; searching && depth < CPARSE_PARSER_DEPTH_MAX; depth += 1) {
                                    cparse_Node_Kind last_kind = cparse_node_kind(nodes[last_index]);
                                    bool is_block = last_kind == cparse_Node_BLOCK && nodes[last_index].subtree_size > 1;
                                    bool is_do = last_kind == cparse_Node_DO;
                                    searching = is_block || is_do;
                                    if (is_block) last_index -= 1;
                                    if (is_do) {
                                        u32 step_index = last_index;
                                        while (step_index > 0 && cparse_node_kind(nodes[step_index]) != cparse_Node_LOOP_STEP) step_index -= 1;
                                        last_index = step_index - 1;
                                    }
                                }
                                cparse_Node_Kind last_kind = cparse_node_kind(nodes[last_index]);
                                bool ends = last_kind == cparse_Node_BREAK || last_kind == cparse_Node_RETURN || last_kind == cparse_Node_CONTINUE || last_kind == cparse_Node_GOTO;
                                ends = ends || last_kind == cparse_Node_BLOCK_OPEN || last_kind == cparse_Node_CASE || last_kind == cparse_Node_DEFAULT;
                                if (last_kind == cparse_Node_STATEMENT && nodes[last_index].subtree_size > 1) {
                                    String name = build_node_text(&parser, last_index + 1 - nodes[last_index].subtree_size);
                                    ends = ends || string_equals(name, S("__builtin_unreachable")) || string_equals(name, S("os_abort"));
                                }
                                if (!ends) build_report_problem(lane, &parser, child_token_index, "the `case` above runs into this one. Add a `break`");
                            } else if (previous_kind == cparse_Node_BLOCK_OPEN) build_report_problem(lane, &parser, child_token_index, "this never runs, because it's above the first `case`");
                            bool follows_label = previous_kind == cparse_Node_CASE || previous_kind == cparse_Node_DEFAULT;
                            bool declares_after_label = child_kind == cparse_Node_DECLARATION && follows_label;
                            if (declares_after_label) build_report_problem(lane, &parser, child_token_index, "C11 can't declare right after a `case`. Add braces");
                        }
                        if (!has_default) problem = "this `switch` has no `default`";
                    } break;
                    case cparse_Node_SWITCH_OPEN: {
                        ensure(switch_depth < CPARSE_PARSER_DEPTH_MAX);
                        switch_type_index_from_depth[switch_depth] = cparse_node_type_index(&parser, i - 1);
                        switch_depth += 1;
                        if (ranges[i - 1].kind == cparse_Node_BOOL) problem = "don't `switch` on a `bool`. Use `if`";
                    } break;
                    case cparse_Node_CASE: {
                        u32 child_count = cparse_node_child_count(nodes, i);
                        bool is_range = child_count > 1;
                        if (is_range) problem = "C11 has no `case` range. Use `if`";
                        else if (switch_depth > 0) {
                            Build_Number_Range switched = range_from_kind[(u32)cparse__type_arithmetic_kind(&symbols, switch_type_index_from_depth[switch_depth - 1])];
                            Build_Number_Range value = ranges[i - 1];
                            bool is_below = value.may_be_negative && !switched.may_be_negative;
                            bool does_not_fit = value.bit_count > switched.bit_count || is_below;
                            bool is_outside = value.is_constant && switched.kind != 0 && does_not_fit;
                            if (is_outside) problem = "the value of this `switch` can't be this number";
                        }
                    } break;
                    case cparse_Node_RETURN: {
                        bool has_value = nodes[i].subtree_size > 1;
                        bool returns_void = cparse_type_kind(cparse_type_plain(&symbols.types, return_type_index)) == cparse_Node_VOID;
                        if (has_value && returns_void) problem = "this function returns nothing. Put the call on its own line";
                        else if (has_value) {
                            u32 value_index = i - 1;
                            problem = build_conversion_problem(&parser, ranges, range_from_kind, value_index, return_type_index);
                            u32 place_index = value_index;
                            for (u32 cast_number = 0; cast_number < nodes[i].subtree_size && cparse_node_kind(nodes[place_index]) == cparse_Node_CAST; cast_number += 1) place_index -= 1;
                            bool takes_address = cparse_node_is(&parser, place_index, cparse_Node_PREFIX, '&');
                            place_index -= takes_address;
                            bool is_array = cparse_type_kind(build_node_type(&parser, place_index)) == cparse_Node_ARRAY;
                            u32 root_index = takes_address || is_array ? build_place_root_index(&parser, place_index) : 0;
                            bool is_in_local = root_index != 0 && cparse_node_kind(nodes[root_index]) == cparse_Node_NAME;
                            for (u32 part_index = root_index; is_in_local && part_index < place_index; part_index += 1) {
                                is_in_local = cparse_type_kind(build_node_type(&parser, part_index)) != cparse_Node_POINTER || parents[part_index] == i || cparse_node_kind(nodes[part_index]) == cparse_Node_LITERAL;
                            }
                            u32 local_symbol_index = is_in_local ? symbols.symbol_or_type_index_from_node_index[root_index] : 0;
                            cparse_Symbol local = symbols.symbols[local_symbol_index];
                            bool is_local = local.kind == cparse_Symbol_VARIABLE && !local.is_global && !local.is_at_file_scope && !is_static_from_symbol_index[local_symbol_index];
                            bool is_literal = root_index != 0 && cparse_node_kind(nodes[root_index]) == cparse_Node_COMPOUND_LITERAL;
                            if (is_local || is_literal) problem = "this memory is gone after the function returns";
                        }
                    } break;
                    case cparse_Node_FUNCTION: {
                        bool has_no_parameters = nodes[i].subtree_size == 2;
                        if (has_no_parameters) problem = "`()` turns off the checks of the arguments. Write `(void)`";
                        cparse_Node_Kind result_kind = cparse_type_kind(symbols.types.types[cparse_type_inner_type_index(symbols.types.types[symbol_or_type_index])]);
                        if (result_kind == cparse_Node_CONST || result_kind == cparse_Node_VOLATILE) problem = "`const` does nothing on a returned value. Delete it";
                    } break;
                    case cparse_Node_PARAMETER: {
                        u32 first_index = i + 1 - nodes[i].subtree_size;
                        bool is_type_name = cparse_node_kind(nodes[first_index]) == cparse_Node_NAMED_TYPE;
                        u32 identifier_index = is_type_name ? cparse_token_identifier_index(&parser, cparse_node_token_index(nodes[first_index])) : 0;
                        bool is_unknown = is_type_name && symbols.symbols[cparse_symbol_index(&symbols, identifier_index, false)].kind != cparse_Symbol_TYPEDEF;
                        if (is_unknown) problem = "there is no type with this name";
                    } break;
                    case cparse_Node_ARRAY: {
                        u32 count = symbols.types.types[symbol_or_type_index].detail;
                        if (count == 0) problem = "C11 has no array of 0 elements";
                    } break;
                    case cparse_Node_BIT_FIELD: problem = "don't use bit fields. Their layout differs between compilers. Use masks and shifts"; break;
                    case cparse_Node_DECLARATION: {
                        bool is_in_struct = parent_kind == cparse_Node_STRUCT || parent_kind == cparse_Node_UNION;
                        bool is_field = parent_index > i && is_in_struct;
                        cparse_Node_Kind only_kind = nodes[i].subtree_size == 2 ? cparse_node_kind(nodes[i - 1]) : cparse_Node_ERROR;
                        bool names_struct = only_kind == cparse_Node_STRUCT || only_kind == cparse_Node_UNION || only_kind == cparse_Node_NAMED_TYPE;
                        if (is_field && names_struct) problem = "this adds no field. Give it a name";
                    } break;
                    case cparse_Node_CONST: case cparse_Node_VOLATILE: {
                        if (i > 0 && cparse_node_kind(nodes[i - 1]) == kind) problem = "this word is written twice";
                    } break;
                    case cparse_Node_SPECIFIER: {
                        bool follows_type = false;
                        for (u32 sibling_index = i + 1; sibling_index < parent_index && cparse_node_kind(nodes[sibling_index]) != cparse_Node_DECLARATOR; sibling_index += 1) {
                            bool is_type = parents[sibling_index] == parent_index && cparse_node_kind(nodes[sibling_index]) != cparse_Node_SPECIFIER;
                            bool is_type_before = is_type && cparse_node_token_index(nodes[sibling_index]) < part_token_index;
                            follows_type = follows_type || is_type_before;
                        }
                        if (follows_type) problem = "put this word before the type";
                        if (token_kind == cparse_Token_NORETURN && is_definition) problem = "the compiler doesn't check that this never returns. Use `META(never_returns)`";
                        bool is_static = false;
                        for (u32 sibling_index = parent_index + 1 - nodes[parent_index].subtree_size; token_kind == cparse_Token_INLINE && sibling_index < parent_index; sibling_index += 1) {
                            bool is_static_here = parents[sibling_index] == parent_index && cparse_node_is(&parser, sibling_index, cparse_Node_SPECIFIER, cparse_Token_STATIC);
                            is_static = is_static || is_static_here;
                        }
                        if (token_kind == cparse_Token_INLINE && !is_static) problem = "`inline` without `static` may leave the function undefined. Add `static`";
                    } break;
                    case cparse_Node_ENUM: case cparse_Node_STRUCT: case cparse_Node_UNION: {
                        bool is_new = symbols.types.types[symbol_or_type_index].detail >= struct_count_before;
                        for (u32 earlier_index = 0; is_new && earlier_index < i; earlier_index += 1) {
                            bool is_open = cparse_node_kind(nodes[earlier_index]) == cparse_Node_BODY_OPEN;
                            is_new = !is_open || symbols.symbol_or_type_index_from_node_index[earlier_index] != symbol_or_type_index;
                        }
                        cparse_Struct found = symbols.structs[symbols.types.types[symbol_or_type_index].detail];
                        bool has_body = nodes[i].subtree_size > 1;
                        bool is_forward_enum = kind == cparse_Node_ENUM && !has_body && found.alignment == 0;
                        bool is_empty = kind != cparse_Node_ENUM && has_body && cparse_node_kind(nodes[i - 1]) == cparse_Node_BODY_OPEN;
                        if (is_forward_enum) problem = "C11 can't use an `enum` before its values are known";
                        else if (is_empty) problem = "C11 has no struct without fields";
                        else if (parent_kind == cparse_Node_PARAMETER && is_new && !is_definition) problem = "this struct exists only inside this parameter list. Declare it above";
                    } break;
                    case cparse_Node_ENUMERATOR: {
                        bool has_value = nodes[i].subtree_size > 1;
                        Build_Number_Range value = has_value ? ranges[i - 1] : (Build_Number_Range){0};
                        if (value.is_constant && value.bit_count > range_from_kind[(u32)cparse_Node_INT].bit_count) problem = "an enum value must fit in an `int`. Use a `static const`";
                    } break;
                    case cparse_Node_DECLARATOR: {
                        cparse_Symbol symbol = symbols.symbols[symbol_or_type_index];
                        read_count_from_symbol_index[symbol_or_type_index] = 0;
                        is_array_parameter_from_symbol_index[symbol_or_type_index] = parent_kind == cparse_Node_PARAMETER && nodes[i].subtree_size > 1 && cparse_node_kind(nodes[i - 1]) == cparse_Node_ARRAY;
                        bool is_first_function = is_definition && parent_index == node_index && symbol.kind == cparse_Symbol_FUNCTION;
                        if (is_first_function) {
                            return_type_index = cparse_type_inner_type_index(cparse_type_plain(&symbols.types, symbol.data.type_index));
                            function_token_index = part_token_index;
                        }

                        bool is_static = false;
                        bool is_extern = false;
                        bool is_inline = false;
                        for (u32 sibling_index = parent_index + 1 - nodes[parent_index].subtree_size; sibling_index < i && cparse_node_kind(nodes[sibling_index]) == cparse_Node_SPECIFIER; sibling_index += 1) {
                            cparse_Token_Kind specifier = cparse_node_token_kind(&parser, sibling_index);
                            is_static = is_static || specifier == cparse_Token_STATIC;
                            is_extern = is_extern || specifier == cparse_Token_EXTERN;
                            is_inline = is_inline || specifier == cparse_Token_INLINE;
                        }
                        is_static_from_symbol_index[symbol_or_type_index] = is_static;

                        cparse_Type declared = cparse_type_plain(&symbols.types, symbol.data.type_index);
                        bool is_array = symbol.kind == cparse_Symbol_VARIABLE && cparse_type_kind(declared) == cparse_Node_ARRAY;
                        bool has_no_count = is_array && declared.detail == CPARSE_ARRAY_COUNT_NONE && nodes[i].subtree_size > 1;
                        bool has_initialiser = parent_kind == cparse_Node_DECLARATION && cparse_node_kind(nodes[i + 1]) != cparse_Node_DECLARATOR && i + 1 != parent_index;
                        bool count_is_unknown = is_array && declared.detail == CPARSE_ARRAY_COUNT_UNKNOWN && !symbol.is_at_file_scope && !is_static && !has_initialiser && parent_kind == cparse_Node_DECLARATION;
                        if (is_extern && has_initialiser) problem = "`extern` with a value defines the variable. Delete one of them";
                        else if (has_no_count && !is_extern && !has_initialiser && parent_kind == cparse_Node_DECLARATION && symbol.is_at_file_scope) problem = "this array has no count";
                        else if (count_is_unknown) problem = "the count of an array on the stack must be known when compiling";

                        cparse_Symbol hidden = symbols.symbols[symbol.hidden_symbol_index];
                        bool is_parameter = is_definition && parent_kind == cparse_Node_PARAMETER && parents[parents[parents[parent_index]]] == node_index;
                        bool is_declared_here = is_parameter || parent_kind == cparse_Node_DECLARATION;
                        bool is_local = symbol_or_type_index != 0 && !symbol.is_at_file_scope && !symbol.is_global && is_declared_here;
                        bool must_be_read = symbol.kind == cparse_Symbol_VARIABLE || symbol.kind == cparse_Symbol_TYPEDEF;
                        if (is_local && must_be_read) {
                            local_indices[local_index_count] = i;
                            local_index_count += 1;
                        }
                        bool is_joined_name = cparse_token_source_buffer_index(parser.token_sources[part_token_index]) == cparse__BUFFER_INDEX_GENERATED_TEXT;
                        bool hides = is_local && symbol.kind == cparse_Symbol_VARIABLE && !is_joined_name && symbol.identifier_index != 0 && symbol.hidden_symbol_index != 0 && hidden.kind == cparse_Symbol_VARIABLE && hidden.identifier_index == symbol.identifier_index;
                        if (hides) problem = "this hides another variable with the same name. Rename one";
                    } break;
                    default: break;
                }
                bool sets = kind != cparse_Node_CALL && build_effect(&parser, i) == Build_Effect_SETS;
                if (sets) {
                    u32 place_index = i - 1;
                    if (kind == cparse_Node_INFIX) place_index -= nodes[place_index].subtree_size;
                    cparse_Type place_type = symbols.types.types[symbols.types.types[cparse_node_type_index(&parser, place_index)].type_index_without_typedefs];
                    if (cparse_type_kind(place_type) == cparse_Node_CONST) problem = "this is `const`, so it can't change";

                    u32 whole_index = i;
                    u32 symbol_index = cparse_node_kind(nodes[place_index]) == cparse_Node_NAME ? symbols.symbol_or_type_index_from_node_index[place_index] : 0;
                    bool searching = symbol_index != 0;
                    for (u32 depth = 0; searching && depth < parsed_node_count; depth += 1) {
                        u32 outer_index = parents[whole_index];
                        cparse_Node_Kind outer_kind = cparse_node_kind(nodes[outer_index]);
                        cparse_Token_Kind outer_token_kind = cparse_node_token_kind(&parser, outer_index);
                        bool operator_orders = outer_token_kind == cparse_Token_AND || outer_token_kind == cparse_Token_OR || outer_token_kind == ',';
                        bool is_ordered = outer_kind == cparse_Node_INFIX && operator_orders;
                        bool outer_is_expression = cparse_Node_NAME <= outer_kind && outer_kind < cparse_Node_STATEMENT_EXPRESSION;
                        searching = outer_is_expression && !is_ordered && outer_kind != cparse_Node_TERNARY;
                        if (searching) whole_index = outer_index;
                    }
                    u32 own_first_index = i + 1 - nodes[i].subtree_size;
                    bool is_used_unordered = false;
                    for (u32 part_index = whole_index + 1 - nodes[whole_index].subtree_size; !is_used_unordered && symbol_index != 0 && part_index < whole_index; part_index += 1) {
                        bool is_outside = part_index < own_first_index || part_index > i;
                        bool is_same = cparse_node_kind(nodes[part_index]) == cparse_Node_NAME && symbols.symbol_or_type_index_from_node_index[part_index] == symbol_index;
                        bool is_measured = cparse_node_is(&parser, parents[part_index], cparse_Node_PREFIX, cparse_Token_SIZEOF);
                        is_used_unordered = is_outside && is_same && !is_measured;
                    }
                    if (is_used_unordered) build_report_problem(lane, &parser, part_token_index, "this changes a variable that the same expression uses, and the order is not defined. Split it");
                }
                switch_depth -= kind == cparse_Node_SWITCH;

                if (is_truth_value) range = (Build_Number_Range){ .bits_max = 1, .bit_count = 1, .bit_count_in_small = 1, .kind = range.kind };
                if (may_be_constant) {
                    cparse_Constant constant = cparse_constant_value(&parser, i);
                    if (!constant.is_known) range = (Build_Number_Range){0};
                    else {
                        range.is_constant = true;
                        range.is_zero = constant.bits == 0;
                        range.value = constant.bits;
                        range.may_be_negative = !constant.is_unsigned && (i64)constant.bits < 0;
                        range.may_be_negative_in_small = range.may_be_negative;
                        range.bits_max = range.may_be_negative ? ~constant.bits : constant.bits;
                        range.bit_count = build_bit_count(range.bits_max);
                        range.bit_count_in_small = range.bit_count;
                    }
                }
                ranges[i] = range;
                build_report_problem(lane, &parser, part_token_index, problem);
            }

            for (u32 local_number = 0; local_number < local_index_count; local_number += 1) {
                u32 declarator_index = local_indices[local_number];
                u32 symbol_index = symbols.symbol_or_type_index_from_node_index[declarator_index];
                cparse_Symbol symbol = symbols.symbols[symbol_index];
                bool is_read = read_count_from_symbol_index[symbol_index] > 0;
                for (u32 part_index = parents[declarator_index] + 1; !is_read && part_index < parsed_node_count; part_index += 1) {
                    cparse_Node_Kind part_kind = cparse_node_kind(nodes[part_index]);
                    bool names_type = part_kind == cparse_Node_NAMED_TYPE && symbol.kind == cparse_Symbol_TYPEDEF;
                    is_read = names_type && cparse_token_identifier_index(&parser, cparse_node_token_index(nodes[part_index])) == symbol.identifier_index;
                    cparse_Token_Kind asm_kind = 0;
                    for (u32 asm_token_index = cparse_node_token_index(nodes[part_index]); part_kind == cparse_Node_ASM && asm_token_index < parser.token_count && !is_read && asm_kind != ';'; asm_token_index += 1) {
                        asm_kind = cparse_token_kind(parser.tokens[asm_token_index]);
                        is_read = asm_kind == cparse_Token_IDENTIFIER && cparse_token_identifier_index(&parser, asm_token_index) == symbol.identifier_index;
                    }
                }
                if (!is_read) {
                    bool is_parameter = cparse_node_kind(nodes[parents[declarator_index]]) == cparse_Node_PARAMETER;
                    build_report_problem(lane, &parser, cparse_node_token_index(nodes[declarator_index]), is_parameter ? "this parameter is never read. Delete it, or write `(void)name;`" : "this is never read. Delete it");
                }
            }

            if (is_definition) {
                String name = base_string_from_cparse_string(cparse_token_string_at(&parser, function_token_index));
                bool is_main = string_equals(name, S("main"));
                if (is_main && return_type_index != (u32)cparse_Node_INT) build_report_problem(lane, &parser, function_token_index, "`main` must return `int`");

                u32 parenthesis_depth = 0;
                u32 bracket_depth = 0;
                bool is_same = true;
                u32 function_symbol_index = cparse_symbol_index(&symbols, cparse_token_identifier_index(&parser, function_token_index), false);
                u32 declared_token_index = symbols.symbols[function_symbol_index].declaration_token_index;
                bool is_declared_above = function_symbol_index != 0 && declared_token_index != 0 && declared_token_index < function_token_index;
                bool comparing = is_declared_above;
                for (u32 offset = 1; comparing && is_same && function_token_index + offset < parser.token_count; offset += 1) {
                    cparse_Token_Kind token_kind = cparse_token_kind(parser.tokens[function_token_index + offset]);
                    bool kind_is_same = token_kind == cparse_token_kind(parser.tokens[declared_token_index + offset]);
                    if (bracket_depth > 0) {
                        String text = base_string_from_cparse_string(cparse_token_string_at(&parser, function_token_index + offset));
                        String declared_text = base_string_from_cparse_string(cparse_token_string_at(&parser, declared_token_index + offset));
                        is_same = kind_is_same && string_equals(text, declared_text);
                    }
                    parenthesis_depth += token_kind == '(';
                    parenthesis_depth -= token_kind == ')';
                    bracket_depth += token_kind == '[';
                    bracket_depth -= token_kind == ']';
                    comparing = parenthesis_depth > 0 && kind_is_same;
                }
                if (!is_same) build_report_problem(lane, &parser, function_token_index, "an array parameter has another count in the declaration above. Make them the same");
            }
            scratch_end(scratch);
        }

        bool is_function = parsed_node_count > 0 && cparse_node_kind(node) == cparse_Node_FUNCTION_DEFINITION && rules->rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index];
        bool is_taken_here = is_function && atomic_compare_exchange_u32(&rules->function_count_taken, function_number, function_number + 1) == function_number;
        function_number += is_function;
        if (is_taken_here) {
            Scratch scratch = scratch_begin(lane->arena);
            lane->reports->order = parser.token_index * Build_Report_Group_COUNT + Build_Report_Group_FUNCTION;

            bool is_shader_code = false;
            for (u64 i = 0; i < lexed.shader_code_count; i += 1) {
                bool is_inside = lexed.shader_codes[i].first_token_index <= token_index && token_index < lexed.shader_codes[i].end_token_index;
                is_shader_code = is_shader_code || is_inside;
            }

            u32 first_node_index = node_index + 1 - node.subtree_size;
            u32 current_global_identifier_index = 0;
            bool function_invalidates = false;
            u32 local_capacity = 1;
            for (u32 i = first_node_index; i < node_index; i += 1) {
                cparse_Node_Kind kind = cparse_node_kind(nodes[i]);
                local_capacity += kind == cparse_Node_DECLARATOR;
                cparse_Symbol symbol = symbols.symbols[kind == cparse_Node_DECLARATOR ? symbols.symbol_or_type_index_from_node_index[i] : 0];
                if (symbol.is_at_file_scope && symbol.is_global) current_global_identifier_index = symbol.identifier_index;
                u32 callee_identifier_index = kind == cparse_Node_CALL ? cparse_token_identifier_index(&parser, cparse_node_token_index(nodes[i]) - 1) : 0;
                for (u64 invalidation_index = 0; kind == cparse_Node_CALL && invalidation_index < invalidation_count; invalidation_index += 1) {
                    function_invalidates = function_invalidates || invalidations[invalidation_index].function_identifier_index == callee_identifier_index;
                }
            }

            u32 *parents = build_parents(scratch.arena, nodes, parsed_node_count);
            u32 *effect_node_indices = arena_make(scratch.arena, node_index + 1, u32);
            u32 *effect_count_before_node_index = arena_make(scratch.arena, node_index + 1, u32);
            for (u32 i = first_node_index; i < node_index; i += 1) {
                u32 effect_count = effect_count_before_node_index[i];
                effect_node_indices[effect_count] = i;
                effect_count_before_node_index[i + 1] = effect_count + (build_effect(&parser, i) != Build_Effect_NONE);
            }

            Build_Local *locals = arena_make(scratch.arena, local_capacity, Build_Local);
            u32 local_count = 1;
            for (u32 i = first_node_index; i < node_index; i += 1) {
                u32 parent_index = parents[i];
                switch (cparse_node_kind(nodes[i])) {
                    case cparse_Node_DECLARATOR: {
                        u32 symbol_index = symbols.symbol_or_type_index_from_node_index[i];
                        is_pointed_to_from_symbol_index[symbol_index] = false;
                        bool is_local = cparse_node_kind(nodes[parent_index]) == cparse_Node_DECLARATION && symbols.symbols[symbol_index].kind == cparse_Symbol_VARIABLE && !symbols.symbols[symbol_index].is_global;
                        if (is_local) {
                            bool is_static = false;
                            u32 child_count_max = nodes[parent_index].subtree_size - 1;
                            for (u32 child_number = 0, child_index = parent_index; child_number < child_count_max && !is_static && cparse_node_child_previous(nodes, parent_index, &child_index); child_number += 1) {
                                is_static = cparse_node_is(&parser, child_index, cparse_Node_SPECIFIER, cparse_Token_STATIC);
                            }
                            local_index_from_symbol_index[symbol_index] = local_count;
                            locals[local_count] = (Build_Local){ .declarator_index = i, .is_static = is_static };
                            local_count += 1;
                        }
                    } break;
                    case cparse_Node_NAME: {
                        u32 symbol_index = symbols.symbol_or_type_index_from_node_index[i];
                        Build_Local *local = &locals[local_index_from_symbol_index[symbol_index]];
                        u32 declaration_index = parents[local->declarator_index];
                        bool can_be_deeper = local->declarator_index != 0 && i > declaration_index && local->common_body_index < parents[declaration_index];
                        if (can_be_deeper) {
                            if (local->first_use_index == 0) local->first_use_index = i;
                            local->last_use_index = i;
                        }
                        if (symbols.symbols[symbol_index].kind == cparse_Symbol_VARIABLE) {
                            u32 place_index = build_place_whole(&parser, parents, i);
                            bool is_address = cparse_node_is(&parser, parents[place_index], cparse_Node_PREFIX, '&');
                            u32 value_index = is_address ? parents[place_index] : place_index;
                            u32 use_index = i;
                            bool is_kept = false;
                            bool is_array = cparse_type_kind(build_node_type(&parser, place_index)) == cparse_Node_ARRAY;
                            bool is_measured = cparse_node_is(&parser, parents[place_index], cparse_Node_PREFIX, cparse_Token_SIZEOF);
                            bool array_becomes_pointer = is_array && !is_measured;
                            bool searching = is_address || array_becomes_pointer;
                            for (u32 holder_number = 0; searching && holder_number < parsed_node_count; holder_number += 1) {
                                u32 holder_index = parents[value_index];
                                cparse_Node_Kind holder_kind = cparse_node_kind(nodes[holder_index]);
                                switch (holder_kind) {
                                    case cparse_Node_CALL: case cparse_Node_CAST: case cparse_Node_COMPOUND_LITERAL: case cparse_Node_INFIX: case cparse_Node_PREFIX: case cparse_Node_STATEMENT_EXPRESSION: case cparse_Node_TERNARY: {
                                        bool is_set = cparse_node_is(&parser, holder_index, cparse_Node_INFIX, '=') && value_index == holder_index - 1;
                                        u32 type_index = cparse_node_type_index(&parser, holder_index);
                                        bool may_hold_pointer = type_index == 0 || cparse_type_has_pointer(&symbols, type_index);
                                        searching = !is_set && may_hold_pointer;
                                        if (is_set) {
                                            is_kept = true;
                                            u32 set_index = value_index - nodes[value_index].subtree_size;
                                            use_index = build_pointer_base(&parser, set_index) == 0 ? set_index + 1 - nodes[set_index].subtree_size : 0;
                                        }
                                    } break;
                                    case cparse_Node_INITIALIZER: {
                                        bool is_declared = cparse_node_kind(nodes[parents[holder_index]]) == cparse_Node_DECLARATION;
                                        searching = !is_declared;
                                        if (is_declared) {
                                            is_kept = true;
                                            use_index = holder_index - nodes[holder_index].subtree_size;
                                        }
                                    } break;
                                    case cparse_Node_INITIALIZER_LIST: break;
                                    case cparse_Node_RETURN: {
                                        searching = false;
                                        is_kept = true;
                                        use_index = 0;
                                    } break;
                                    default: searching = false; break;
                                }
                                value_index = holder_index;
                            }

                            if (is_kept) is_pointed_to_from_symbol_index[symbol_index] = true;
                            u32 holder_symbol_index = is_kept && use_index != 0 ? symbols.symbol_or_type_index_from_node_index[use_index] : 0;
                            u32 holder_local_index = local_index_from_symbol_index[holder_symbol_index];
                            if (local->is_static) use_index = i;
                            else if (is_kept && holder_local_index != 0 && !locals[holder_local_index].is_static) {
                                cparse_Type holder_type = cparse_type_plain(&symbols.types, symbols.symbols[holder_symbol_index].data.type_index);
                                bool can_point_to_local = true;
                                if (cparse_type_kind(holder_type) == cparse_Node_POINTER) {
                                    u32 pointed_type_index = cparse_type_skip(&symbols.types, cparse_type_inner_type_index(holder_type), CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                    u32 place_type_index = cparse_type_skip(&symbols.types, cparse_node_type_index(&parser, place_index), CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                    cparse_Node_Kind place_kind = cparse_type_kind(symbols.types.types[place_type_index]);
                                    can_point_to_local = pointed_type_index == place_type_index || place_kind == cparse_Node_ARRAY || place_kind == cparse_Node_STRUCT || place_kind == cparse_Node_UNION;
                                    cparse_Node_Kind pointed_kind = cparse_type_kind(symbols.types.types[pointed_type_index]);
                                    can_point_to_local = can_point_to_local || pointed_kind == cparse_Node_VOID || pointed_kind == cparse_Node_CHAR || pointed_kind == cparse_Node_CHAR_UNSIGNED;
                                }
                                use_index = can_point_to_local ? locals[holder_local_index].declarator_index : i;
                            } else if (is_kept) use_index = local->declarator_index;

                            if (can_be_deeper && local->common_body_index == 0) local->common_body_index = parent_index;
                            for (u32 use = 0; can_be_deeper && use < 2; use += 1) {
                                u32 inside_index = use == 0 ? i : use_index;
                                u32 *common = &local->common_body_index;
                                bool is_outside = true;
                                for (u32 outer_number = 0; outer_number < parsed_node_count && is_outside; outer_number += 1) {
                                    is_outside = !build_node_is_body(nodes, parents, *common) || *common < inside_index || inside_index < *common + 1 - nodes[*common].subtree_size;
                                    if (is_outside) *common = parents[*common];
                                }
                            }
                        }
                    } break;
                    default: break;
                }
            }

            bool *progresses = arena_make(scratch.arena, node_index + 1, bool);
            for (u32 loop_index = first_node_index; loop_index < node_index; loop_index += 1) {
                cparse_Node_Kind loop_kind = cparse_node_kind(nodes[loop_index]);
                bool is_loop = loop_kind == cparse_Node_DO || loop_kind == cparse_Node_FOR || loop_kind == cparse_Node_WHILE;
                if (is_loop) {
                    u32 loop_first_index = loop_index + 1 - nodes[loop_index].subtree_size;
                    bool is_loop_open = false;
                    for (u32 i = loop_first_index; i < loop_index && !is_loop_open; i += 1) {
                        is_loop_open = cparse_node_kind(nodes[i]) == cparse_Node_LOOP_OPEN && parents[i] == loop_index;
                        loop_first_index = i;
                    }
                    u32 condition_index = loop_index;
                    if (loop_kind == cparse_Node_DO) condition_index -= 1;
                    else {
                        bool is_loop_condition = false;
                        for (u32 i = loop_index; i > 0 && !is_loop_condition; i -= 1) {
                            is_loop_condition = cparse_node_kind(nodes[i]) == cparse_Node_LOOP_CONDITION && parents[i] == loop_index;
                            condition_index = i;
                        }
                        condition_index -= 1;
                    }

                    bool is_endless = !is_shader_code && cparse_node_kind(nodes[condition_index]) == cparse_Node_EMPTY;
                    cparse_Constant condition_value = cparse_constant_value(&parser, condition_index);
                    bool never_runs = condition_value.is_known && condition_value.bits == 0;
                    bool is_proven = is_endless || never_runs;
                    for (u32 part_index = condition_index + 1 - nodes[condition_index].subtree_size; !is_proven && part_index <= condition_index; part_index += 1) {
                        typedef struct {
                            u32 place_index;
                            bool wants_up;
                            bool is_unsigned;
                        } Moving_Place;

                        enum { MOVING_PLACE_COUNT_MAX = 16 };

                        bool must_hold = cparse_node_kind(nodes[part_index]) != cparse_Node_SHORT_CIRCUIT_LEFT;
                        u32 holder_index = part_index;
                        for (u32 outer_number = 0; outer_number < parsed_node_count && must_hold && holder_index != condition_index; outer_number += 1) {
                            holder_index = parents[holder_index];
                            must_hold = cparse_node_is(&parser, holder_index, cparse_Node_INFIX, cparse_Token_AND);
                        }

                        cparse_Node part = nodes[part_index];
                        bool is_comparison = cparse_node_kind(part) == cparse_Node_INFIX;
                        u32 right_index = is_comparison ? part_index - 1 : 0;
                        cparse_Token_Kind operator_kind = cparse_node_token_kind(&parser, part_index);
                        bool wants_zero = !is_comparison;
                        bool wants_stop_value = !is_comparison;
                        if (is_comparison && operator_kind == cparse_Token_NOT_EQUALS) {
                            cparse_Constant right = cparse_constant_value(&parser, right_index);
                            wants_zero = right.is_known && right.bits == 0;
                            wants_stop_value = right.is_known;
                        }

                        u32 left_index = is_comparison ? right_index - nodes[right_index].subtree_size : part_index;
                        bool is_less = operator_kind == '<' || operator_kind == cparse_Token_LESS_THAN_OR_EQUAL;
                        bool wants_up = is_comparison && is_less;
                        bool is_greater = operator_kind == '>' || operator_kind == cparse_Token_GREATER_THAN_OR_EQUAL;
                        bool wants_down = is_comparison && is_greater;
                        bool has_limit = wants_up || wants_down || wants_stop_value;
                        bool can_prove = must_hold && has_limit;
                        Moving_Place moving_places[MOVING_PLACE_COUNT_MAX] = {0};
                        u32 moving_place_count = 0;
                        for (u32 i = part_index + 1 - part.subtree_size; can_prove && i <= part_index; i += 1) if (build_node_is_place(&parser, i)) {
                            u32 side_index = i;
                            bool is_added = true;
                            bool is_subtracted = false;
                            for (u32 outer_number = 0; outer_number < parsed_node_count && is_added && side_index != left_index && side_index != right_index; outer_number += 1) {
                                cparse_Node outer = nodes[parents[side_index]];
                                cparse_Token_Kind outer_operator = cparse_node_token_kind(&parser, parents[side_index]);
                                bool adds_or_subtracts = outer_operator == '+' || outer_operator == '-';
                                is_added = !wants_stop_value && cparse_node_kind(outer) == cparse_Node_INFIX && adds_or_subtracts;
                                if (outer_operator == '-' && side_index == parents[side_index] - 1) is_subtracted = !is_subtracted;
                                side_index = parents[side_index];
                            }
                            cparse_Node_Kind type_kind = cparse_type_kind(build_node_type(&parser, i));
                            bool is_unsigned = cparse_Node_CHAR_UNSIGNED <= type_kind && type_kind <= cparse_Node_INT128_UNSIGNED;
                            bool is_signed = cparse_Node_CHAR_SIGNED <= type_kind && type_kind <= cparse_Node_INT128;
                            bool is_whole_number = is_unsigned || type_kind == cparse_Node_ENUM || is_signed;
                            bool is_stop_value_type = wants_stop_value && type_kind == cparse_Node_BOOL;
                            bool type_can_move = is_whole_number || is_stop_value_type || type_kind == cparse_Node_POINTER;
                            bool can_move = is_added && type_can_move && moving_place_count < MOVING_PLACE_COUNT_MAX;
                            if (can_move) {
                                bool place_wants_up = ((side_index == left_index) == wants_up) != is_subtracted;
                                moving_places[moving_place_count] = (Moving_Place){ .place_index = i, .wants_up = place_wants_up, .is_unsigned = is_unsigned };
                                moving_place_count += 1;
                            }
                        }
                        can_prove = can_prove && moving_place_count > 0;

                        for (u32 i = loop_first_index; can_prove && i < loop_index; i += 1) {
                            u32 children[8] = {0};
                            bool some_child_progresses = false;
                            u32 child_count = cparse_node_child_count(nodes, i);
                            u32 child_position = child_count;
                            cparse_Node inner = nodes[i];
                            u32 child_count_max = inner.subtree_size - 1;
                            for (u32 child_number = 0, child_index = i; child_number < child_count_max && cparse_node_child_previous(nodes, i, &child_index); child_number += 1) {
                                child_position -= 1;
                                if (child_position < COUNT_OF(children)) children[child_position] = child_index;
                                some_child_progresses = some_child_progresses || progresses[child_index];
                            }

                            bool result = some_child_progresses;
                            cparse_Node_Kind inner_kind = cparse_node_kind(inner);
                            cparse_Token_Kind inner_operator = cparse_token_kind(lexed.tokens[cparse_node_token_index(inner)]);
                            switch (inner_kind) {
                                case cparse_Node_IF: case cparse_Node_TERNARY: {
                                    bool both_sides_progress = child_count > 4 && progresses[children[2]] && progresses[children[4]];
                                    result = progresses[children[0]] || both_sides_progress;
                                } break;
                                case cparse_Node_INFIX: if (inner_operator == cparse_Token_AND || inner_operator == cparse_Token_OR) result = progresses[children[0]]; break;
                                case cparse_Node_WHILE: result = progresses[children[1]]; break;
                                case cparse_Node_DO: result = progresses[children[1]] || progresses[children[3]]; break;
                                case cparse_Node_FOR: result = progresses[children[1]] || progresses[children[3]]; break;
                                case cparse_Node_SWITCH: result = progresses[children[0]]; break;
                                case cparse_Node_RETURN: result = true; break;
                                default: break;
                            }

                            Build_Effect effect = build_effect(&parser, i);
                            bool is_own_change = false;
                            if (effect == Build_Effect_SETS) {
                                bool is_infix = inner_kind == cparse_Node_INFIX;
                                u32 value_index = i - 1;
                                u32 set_index = is_infix ? value_index - nodes[value_index].subtree_size : value_index;
                                for (u32 place = 0; place < moving_place_count && !is_own_change; place += 1) if (build_pointer_expression_is_same(&parser, set_index, moving_places[place].place_index)) {
                                    is_own_change = true;
                                    cparse_Constant amount = { .bits = 1, .is_unsigned = true, .is_known = true };
                                    cparse_Type amount_type = {0};
                                    if (is_infix) {
                                        amount = cparse_constant_value(&parser, value_index);
                                        amount_type = build_node_type(&parser, value_index);
                                    }

                                    u64 lowest = 0;
                                    Moving_Place moving = moving_places[place];
                                    if (moving.place_index == left_index && !wants_stop_value) {
                                        cparse_Constant limit = cparse_constant_value(&parser, right_index);
                                        if (limit.is_known) lowest = limit.bits;
                                    }
                                    if (moving.place_index == left_index && operator_kind != cparse_Token_GREATER_THAN_OR_EQUAL) lowest += 1;
                                    bool goes_to_zero = inner_operator == cparse_Token_DIVIDE_ASSIGN || inner_operator == cparse_Token_RIGHT_SHIFT_ASSIGN;
                                    bool wants_low = wants_zero || !moving.wants_up;
                                    bool reaches_zero = goes_to_zero && wants_low && amount.bits > (inner_operator == cparse_Token_DIVIDE_ASSIGN ? 1u : 0);
                                    if (goes_to_zero && !wants_zero) {
                                        cparse_Constant limit = cparse_constant_value(&parser, right_index);
                                        reaches_zero = reaches_zero && limit.is_known && (i64)limit.bits >= (operator_kind == '>' ? 0 : 1);
                                    }
                                    bool stops = false;
                                    if (inner_operator == '=' && wants_stop_value) {
                                        cparse_Constant stop_value = is_comparison ? cparse_constant_value(&parser, right_index) : (cparse_Constant){ .is_known = true };
                                        stops = amount.is_known && amount.bits == stop_value.bits;
                                    }
                                    bool goes_up = inner_operator == cparse_Token_PLUS_PLUS || inner_operator == cparse_Token_PLUS_ASSIGN;
                                    bool goes_down = inner_operator == cparse_Token_MINUS_MINUS || inner_operator == cparse_Token_MINUS_ASSIGN;
                                    bool is_never_negative = amount.is_known ? (i64)amount.bits >= 0 : cparse_Node_CHAR_UNSIGNED <= cparse_type_kind(amount_type) && cparse_type_kind(amount_type) <= cparse_Node_INT128_UNSIGNED;
                                    bool is_positive = amount.is_known && (i64)amount.bits > 0;
                                    if (inner_operator == '=' && !wants_stop_value) {
                                        u32 sum_index = value_index;
                                        while (sum_index > 0 && cparse_node_kind(nodes[sum_index]) == cparse_Node_CAST) sum_index -= 1;
                                        cparse_Token_Kind sum_operator = cparse_node_token_kind(&parser, sum_index);
                                        bool operator_is_sum = sum_operator == '+' || sum_operator == '-';
                                        bool is_sum = cparse_node_kind(nodes[sum_index]) == cparse_Node_INFIX && operator_is_sum;
                                        if (is_sum) {
                                            u32 before_index = sum_index - 1 - nodes[sum_index - 1].subtree_size;
                                            while (before_index > 0 && cparse_node_kind(nodes[before_index]) == cparse_Node_CAST) before_index -= 1;
                                            bool is_same_place = build_pointer_expression_is_same(&parser, before_index, moving.place_index);
                                            amount = cparse_constant_value(&parser, sum_index - 1);
                                            is_never_negative = is_same_place && amount.is_known && (i64)amount.bits >= 0;
                                            is_positive = is_never_negative && amount.bits > 0;
                                            goes_up = sum_operator == '+';
                                            goes_down = sum_operator == '-';
                                        }
                                    }
                                    bool lands_on_limit = amount.is_known && amount.bits <= lowest;
                                    bool can_wrap = !wants_stop_value && moving.is_unsigned && goes_down && !lands_on_limit;
                                    bool is_whole_step = amount.is_known && amount.bits == 1;
                                    bool is_right_way = wants_stop_value ? (wants_zero && goes_down && moving.is_unsigned && is_whole_step) : moving.wants_up ? goes_up : goes_down;
                                    bool reaches_limit = is_right_way && !can_wrap;
                                    bool gets_closer = reaches_limit || reaches_zero;
                                    bool moves_right = is_never_negative && gets_closer;
                                    can_prove = stops || moves_right;
                                    bool always_moves = stops || is_positive;
                                    bool change_progresses = can_prove && always_moves;
                                    result = result || change_progresses;
                                }
                            }
                            if (effect != Build_Effect_NONE && !is_own_change) {
                                if (!cparse_constant_value(&parser, left_index).is_known) can_prove = !build_effect_can_change(&parser, parents, is_pointed_to_from_symbol_index, i, left_index + 1 - nodes[left_index].subtree_size, left_index + 1);
                                if (can_prove && is_comparison && !cparse_constant_value(&parser, right_index).is_known) can_prove = !build_effect_can_change(&parser, parents, is_pointed_to_from_symbol_index, i, right_index + 1 - nodes[right_index].subtree_size, right_index + 1);
                            }
                            progresses[i] = result;
                        }

                        bool progresses_every_round = false;
                        u32 child_number_max = nodes[loop_index].subtree_size - 1;
                        for (u32 child_number = 0, child_index = loop_index; child_number < child_number_max && can_prove && cparse_node_child_previous(nodes, loop_index, &child_index); child_number += 1) if (child_index > loop_first_index) progresses_every_round = progresses_every_round || progresses[child_index];
                        is_proven = can_prove && progresses_every_round;
                    }

                    // TODO(felix): Disallow calls in a loop that give the same result every time.
                    u32 loop_token_index = cparse_node_token_index(nodes[loop_index]);
                    bool is_marked = false;
                    for (u64 i = 0; !is_proven && i < mark_count; i += 1) if (marks[i].meta == Build_Meta_MAY_NEVER_END) {
                        bool is_right_before = marks[i].applies_to_identifier_index == 0 && marks[i].token_index == loop_token_index;
                        bool is_named = marks[i].applies_to_identifier_index != 0 && marks[i].applies_to_identifier_index == current_global_identifier_index;
                        if (is_right_before || is_named) {
                            marks[i].is_used = true;
                            is_marked = true;
                        }
                    }
                    if (!is_proven && !is_marked) {
                        cparse_Location report_location = cparse_token_use_location(&parser, loop_token_index);
                        build_report(lane->reports, parser.lexer, report_location, "can't prove that this loop ends. Either count toward a limit, or use `META(may_never_end)` if it waits for something, or `for (;;)` if it runs forever\n");
                    }
                }
            }

            for (u32 local_index = 1; local_index < local_count; local_index += 1) {
                Build_Local local = locals[local_index];
                u32 declaration_index = parents[local.declarator_index];
                u32 outer_block_index = parents[declaration_index];
                bool is_used_deeper = local.first_use_index != 0 && cparse_node_kind(nodes[outer_block_index]) == cparse_Node_BLOCK && local.common_body_index < outer_block_index;

                u32 set_block_index = 0;
                if (is_used_deeper) {
                    u32 set_index = parents[local.first_use_index];
                    bool is_set_first = cparse_node_is(&parser, set_index, cparse_Node_INFIX, '=');
                    is_set_first = is_set_first && local.first_use_index == set_index + 1 - nodes[set_index].subtree_size && cparse_node_kind(nodes[parents[set_index]]) == cparse_Node_STATEMENT;
                    u32 symbol_index = symbols.symbol_or_type_index_from_node_index[local.declarator_index];
                    for (u32 i = local.first_use_index + 1; is_set_first && i < set_index; i += 1) is_set_first = cparse_node_kind(nodes[i]) != cparse_Node_NAME || symbols.symbol_or_type_index_from_node_index[i] != symbol_index;
                    if (is_set_first) set_block_index = parents[parents[set_index]];
                }

                u32 inner_index = 0;
                u32 inner_last_index = 0;
                u32 block_number_max = parser.node_count;
                u32 block_number = 0;
                for (u32 i = is_used_deeper ? local.common_body_index : outer_block_index; i != outer_block_index && block_number < block_number_max; i = parents[i]) {
                    block_number += 1;
                    cparse_Node_Kind part_kind = cparse_node_kind(nodes[i]);
                    bool is_loop = part_kind == cparse_Node_DO || part_kind == cparse_Node_FOR || part_kind == cparse_Node_WHILE;
                    if (is_loop && !local.is_static && inner_index != set_block_index) inner_index = 0;

                    bool is_in_switch = part_kind == cparse_Node_BLOCK && cparse_node_kind(nodes[parents[i]]) == cparse_Node_SWITCH;
                    if (inner_index == 0 && is_in_switch) {
                        u32 first_index = local.first_use_index;
                        u32 first_ancestor_number = 0;
                        while (parents[first_index] != i && first_ancestor_number < parser.node_count) {
                            first_ancestor_number += 1;
                            first_index = parents[first_index];
                        }
                        assert(first_ancestor_number < parser.node_count);
                        u32 last_index = local.last_use_index;
                        u32 last_ancestor_number = 0;
                        while (parents[last_index] != i && last_ancestor_number < parser.node_count) {
                            last_ancestor_number += 1;
                            last_index = parents[last_index];
                        }
                        assert(last_ancestor_number < parser.node_count);
                        bool is_one_case = true;
                        u32 child_count_max = nodes[i].subtree_size - 1;
                        for (u32 child_number = 0, child_index = i; child_number < child_count_max && is_one_case && cparse_node_child_previous(nodes, i, &child_index); child_number += 1) {
                            bool is_inside_range = first_index <= child_index && child_index <= last_index;
                            cparse_Node_Kind child_kind = cparse_node_kind(nodes[child_index]);
                            bool is_case = child_kind == cparse_Node_CASE || child_kind == cparse_Node_DEFAULT;
                            is_one_case = !(is_inside_range && is_case);
                        }
                        if (is_one_case) {
                            inner_index = first_index;
                            inner_last_index = last_index;
                        }
                    } else if (inner_index == 0 && build_node_is_body(nodes, parents, i)) {
                        u32 inner_token_index = cparse_node_token_index(nodes[i]);
                        for (u32 k = i + 1 - nodes[i].subtree_size; k < i; k += 1) inner_token_index = MIN(inner_token_index, cparse_node_token_index(nodes[k]));
                        u32 token_indices[2] = { inner_token_index, part_kind != cparse_Node_BLOCK && cparse_node_kind(nodes[parents[i]]) == cparse_Node_IF ? cparse_node_token_index(nodes[parents[i]]) : inner_token_index };
                        bool is_from_macro = false;
                        for (u32 k = 0; k < 2; k += 1) {
                            cparse_Location location = cparse_token_location(&parser, token_indices[k]);
                            cparse_Location use_location = cparse_token_use_location(&parser, token_indices[k]);
                            is_from_macro = is_from_macro || location.buffer_index != use_location.buffer_index || location.byte_index != use_location.byte_index;
                        }
                        if (!is_from_macro) {
                            inner_index = i;
                            inner_last_index = i;
                        }
                    }
                }
                assert(block_number < block_number_max);

                u32 value_end_index = local.declarator_index + 1;
                while (value_end_index < declaration_index && cparse_node_kind(nodes[value_end_index]) != cparse_Node_INITIALIZER && value_end_index - nodes[value_end_index].subtree_size >= local.declarator_index) value_end_index += 1;
                bool has_value = cparse_node_kind(nodes[value_end_index]) == cparse_Node_INITIALIZER && value_end_index - nodes[value_end_index].subtree_size == local.declarator_index;

                bool must_stay = false;
                for (u32 i = local.declarator_index + 1; inner_index != 0 && has_value && !local.is_static && i < value_end_index; i += 1) must_stay = must_stay || build_effect(&parser, i) != 0;

                bool value_is_read = has_value && !local.is_static && inner_index != set_block_index;
                u32 inner_first_index = inner_index + 1 - nodes[inner_index].subtree_size;
                for (u32 i = declaration_index + 1; inner_index != 0 && value_is_read && !must_stay && i < inner_first_index; i += 1) {
                    u32 common_index = parents[i];
                    u32 child_index = i;
                    for (u32 outer_number = 0; outer_number < parsed_node_count && common_index < inner_index; outer_number += 1) {
                        child_index = common_index;
                        common_index = parents[common_index];
                    }
                    Build_Effect effect = build_effect(&parser, i);
                    bool runs_before = effect != 0;
                    if (cparse_node_kind(nodes[common_index]) == cparse_Node_IF) runs_before = runs_before && cparse_node_kind(nodes[child_index + 1]) == cparse_Node_IF_CONDITION;
                    bool is_in_switch = cparse_node_kind(nodes[common_index]) == cparse_Node_BLOCK && cparse_node_kind(nodes[parents[common_index]]) == cparse_Node_SWITCH;
                    u32 child_count_max = nodes[common_index].subtree_size - 1;
                    for (u32 child_number = 0, other_index = common_index; child_number < child_count_max && is_in_switch && cparse_node_child_previous(nodes, common_index, &other_index); child_number += 1) {
                        bool is_break_between = child_index < other_index && other_index < inner_index && cparse_node_kind(nodes[other_index]) == cparse_Node_BREAK;
                        runs_before = runs_before && !is_break_between;
                    }

                    must_stay = runs_before && build_effect_can_change(&parser, parents, is_pointed_to_from_symbol_index, i, local.declarator_index + 1, value_end_index);
                }

                bool can_move = inner_index != 0 && !must_stay;
                if (can_move) {
                    bool has_braces = cparse_node_kind(nodes[inner_index]) == cparse_Node_BLOCK;
                    u32 inner_token_index = cparse_node_token_index(nodes[inner_index]);
                    u32 inner_last_token_index = inner_token_index;
                    for (u32 i = inner_index + 1 - nodes[inner_index].subtree_size; !has_braces && i <= inner_last_index; i += 1) {
                        inner_token_index = MIN(inner_token_index, cparse_node_token_index(nodes[i]));
                        inner_last_token_index = MAX(inner_last_token_index, cparse_node_token_index(nodes[i]));
                    }
                    u32 local_token_index = cparse_node_token_index(nodes[local.declarator_index]);
                    String name = base_string_from_cparse_string(cparse_token_string_at(&parser, local_token_index));

                    bool is_in_skipped_code = false;
                    u32 depth = 1;
                    u32 inner_depth = 0;
                    u32 token_index_before = local_token_index;
                    for (u32 i = local_token_index + 1; i < parser.token_count && depth > 0; i += 1) {
                        bool is_outside = has_braces ? inner_depth == 0 : i <= inner_token_index || inner_last_token_index < i;
                        if (is_outside && !is_in_skipped_code) is_in_skipped_code = build_skipped_code_name_find(&parser, token_index_before, i, name) != 0;
                        if (build_token_is_written_after(&parser, token_index_before, i)) token_index_before = i;

                        cparse_Token_Kind token_kind = cparse_token_kind(lexed.tokens[i]);
                        if (token_kind == '{') depth += 1;
                        bool is_in_braces = inner_depth > 0 || i == inner_token_index;
                        bool is_in_inner = has_braces && is_in_braces;
                        if (token_kind == '{' && is_in_inner) inner_depth += 1;
                        if (token_kind == '}') depth -= 1;
                        if (token_kind == '}' && is_in_inner) inner_depth -= 1;
                    }

                    locals[local_index].is_in_wrong_block = !is_in_skipped_code;
                    if (!is_in_skipped_code) {
                        int column = 0;
                        int line = cparse_location_line(parser.lexer, cparse_token_use_location(&parser, inner_token_index), &column);
                        cparse_Location report_location = cparse_token_use_location(&parser, local_token_index);
                        if (has_braces) build_report(lane->reports, parser.lexer, report_location, "`%S` is only used in the block on line %d. Declare it there\n", name, line);
                        else build_report(lane->reports, parser.lexer, report_location, "`%S` is only used by the statement on line %d. Give it `{ }` and declare it there\n", name, line);
                    }
                }
            }

            for (u32 local_index = 1; local_index < local_count; local_index += 1) {
                Build_Local *local = &locals[local_index];
                u32 declaration_index = parents[local->declarator_index];
                u32 value_end_index = local->declarator_index + 1;
                while (value_end_index < declaration_index && cparse_node_kind(nodes[value_end_index]) != cparse_Node_INITIALIZER && value_end_index - nodes[value_end_index].subtree_size >= local->declarator_index) value_end_index += 1;
                bool has_value = cparse_node_kind(nodes[value_end_index]) == cparse_Node_INITIALIZER && value_end_index - nodes[value_end_index].subtree_size == local->declarator_index;
                u32 block_index = parents[declaration_index];
                local->value_end_index = has_value ? value_end_index : local->declarator_index + 1;

                bool is_changed = false;
                u32 first_use_index = local->first_use_index;
                u32 change_index = declaration_index + 1;
                bool may_be_changed = has_value && !local->is_static && change_index < first_use_index;
                u32 effect_end = may_be_changed ? effect_count_before_node_index[first_use_index] : 0;
                for (u32 i = effect_count_before_node_index[change_index]; !is_changed && i < effect_end; i += 1) {
                    change_index = effect_node_indices[i];
                    is_changed = build_effect_can_change(&parser, parents, is_pointed_to_from_symbol_index, change_index, local->declarator_index + 1, value_end_index);
                }
                local->limit_index = is_changed ? change_index : first_use_index;
                u32 ancestor_number_max = parser.node_count;
                u32 ancestor_number = 0;
                while (local->limit_index != 0 && local->limit_index < block_index && parents[local->limit_index] != block_index && ancestor_number < ancestor_number_max) {
                    ancestor_number += 1;
                    local->limit_index = parents[local->limit_index];
                }
                assert(ancestor_number < ancestor_number_max);
            }

            for (u32 local_index = 1; local_index < local_count; local_index += 1) {
                Build_Local local = locals[local_index];
                u32 declaration_index = parents[local.declarator_index];
                u32 block_index = parents[declaration_index];
                bool must_stay = local.is_in_wrong_block || local.limit_index == 0 || cparse_node_kind(nodes[block_index]) != cparse_Node_BLOCK;
                for (u32 i = local.declarator_index + 1; !local.is_static && i < local.value_end_index; i += 1) must_stay = must_stay || build_effect(&parser, i) != 0;

                u32 other_local_index = local_index + 1;
                u32 crossed_index = 0;
                for (u32 i = declaration_index + 1; !must_stay && crossed_index == 0 && i < local.limit_index; i += 1) if (parents[i] == block_index) {
                    bool can_be_between = false;
                    for (; other_local_index < local_count && locals[other_local_index].declarator_index < i; other_local_index += 1) {
                        Build_Local other = locals[other_local_index];
                        can_be_between = parents[other.declarator_index] == i && other.limit_index <= local.limit_index;
                    }
                    if (!can_be_between) crossed_index = i;
                }

                if (crossed_index != 0) {
                    u32 crossed_last_token_index = 0;
                    for (u32 i = crossed_index + 1 - nodes[crossed_index].subtree_size; i <= crossed_index; i += 1) crossed_last_token_index = MAX(crossed_last_token_index, cparse_node_token_index(nodes[i]));

                    u32 limit_token_index = cparse_node_token_index(nodes[local.limit_index]);
                    for (u32 i = local.limit_index + 1 - nodes[local.limit_index].subtree_size; i < local.limit_index; i += 1) limit_token_index = MIN(limit_token_index, cparse_node_token_index(nodes[i]));
                    cparse_Location limit_location = cparse_token_use_location(&parser, limit_token_index);

                    u32 skipped_token_index = 0;
                    u32 local_token_index = cparse_node_token_index(nodes[local.declarator_index]);
                    String name = base_string_from_cparse_string(cparse_token_string_at(&parser, local_token_index));
                    u32 token_index_before = local_token_index;
                    for (u32 i = local_token_index + 1; skipped_token_index == 0 && i <= limit_token_index; i += 1) {
                        u32 name_byte_index = build_skipped_code_name_find(&parser, token_index_before, i, name);
                        if (name_byte_index != 0) {
                            skipped_token_index = i;
                            limit_location = cparse_token_location(&parser, i);
                            limit_location.byte_index = name_byte_index;
                        }
                        if (build_token_is_written_after(&parser, token_index_before, i)) token_index_before = i;
                    }

                    bool can_cross = skipped_token_index == 0 || skipped_token_index > crossed_last_token_index;
                    if (can_cross) {
                        bool limit_is_use = local.limit_index + 1 - nodes[local.limit_index].subtree_size <= local.first_use_index && local.first_use_index <= local.limit_index;
                        const char *reason = limit_is_use ? "uses it" : "may change what it's calculated from";
                        if (skipped_token_index != 0) reason = "names it, in `#if` code this build skips";
                        int column = 0;
                        int line = cparse_location_line(parser.lexer, limit_location, &column);
                        cparse_Location report_location = cparse_token_use_location(&parser, local_token_index);
                        build_report(lane->reports, parser.lexer, report_location, "declare `%S` lower. Line %d is the first that %s\n", name, line, reason);
                    }
                }
            }
            for (u32 i = 1; i < local_count; i += 1) local_index_from_symbol_index[symbols.symbol_or_type_index_from_node_index[locals[i].declarator_index]] = 0;

            if (function_invalidates) {
                Build_Pointers pointers = {
                    .arena = scratch.arena,
                    .reports = lane->reports,
                    .parser = &parser,
                    .invalidations = invalidations,
                    .invalidation_count = invalidation_count,
                    .node_indices = arena_make(scratch.arena, BUILD_POINTER_COUNT_MAX, u32),
                    .symbol_bits = arena_make(scratch.arena, BUILD_POINTER_COUNT_MAX, u64),
                    .is_known_from_symbol_index = arena_make(scratch.arena, symbols.symbol_capacity, bool),
                    .is_static_from_symbol_index = arena_make(scratch.arena, symbols.symbol_capacity, bool),
                    .can_point_to_local_from_symbol_index = arena_make(scratch.arena, symbols.symbol_capacity, bool),
                    .can_point_elsewhere_from_symbol_index = arena_make(scratch.arena, symbols.symbol_capacity, bool),
                    .adds_origins_from_node_index = arena_make(scratch.arena, node_index + 1, bool),
                    .flow.pointers = arena_make(scratch.arena, BUILD_POINTER_COUNT_MAX, Build_Pointer),
                };
                for (u32 i = first_node_index; i < node_index; i += 1) if (cparse_node_kind(nodes[i]) == cparse_Node_CALL) {
                    bool owner_stays = false;
                    u32 invalidated_node_index = build_pointer_invalidated_node(&pointers, i, &owner_stays);
                    u32 origin_index = invalidated_node_index != 0 ? build_pointer_add(&pointers, invalidated_node_index) : 0;
                    ensure(origin_index < BUILD_POINTER_ORIGIN_COUNT_MAX);
                    if (owner_stays) pointers.owner_origins |= (u64)1 << origin_index;
                }

                for (u32 i = first_node_index; pointers.count > 0 && i < node_index; i += 1) if (cparse_node_kind(nodes[i]) == cparse_Node_DECLARATION) {
                    bool is_static = false;
                    u32 child_count_max = nodes[i].subtree_size - 1;
                    for (u32 child_number = 0, child_index = i; child_number < child_count_max && cparse_node_child_previous(nodes, i, &child_index); child_number += 1) {
                        bool is_static_word = cparse_node_is(&parser, child_index, cparse_Node_SPECIFIER, cparse_Token_STATIC);
                        is_static = is_static || is_static_word;
                    }
                    for (u32 child_number = 0, child_index = i; child_number < child_count_max && is_static && cparse_node_child_previous(nodes, i, &child_index); child_number += 1) {
                        if (cparse_node_kind(nodes[child_index]) == cparse_Node_DECLARATOR) pointers.is_static_from_symbol_index[symbols.symbol_or_type_index_from_node_index[child_index]] = true;
                    }
                }

                enum { ORIGIN_COUNT_MAX = 64 };
                bool origins_change = pointers.count > 0;
                for (u64 round = 0; origins_change && round < (u64)parsed_node_count * ORIGIN_COUNT_MAX; round += 1) {
                    origins_change = false;
                    for (u32 i = first_node_index; i < node_index; i += 1) {
                        cparse_Node_Kind part_kind = cparse_node_kind(nodes[i]);
                        bool is_assignment = cparse_node_is(&parser, i, cparse_Node_INFIX, '=');
                        u32 value_index = i - 1;
                        u32 set_index = is_assignment ? value_index - nodes[value_index].subtree_size : 0;
                        if (part_kind == cparse_Node_DECLARATOR && cparse_node_kind(nodes[i + 1]) != cparse_Node_INITIALIZER) {
                            value_index = i + 1;
                            while (value_index < node_index && cparse_node_kind(nodes[value_index]) != cparse_Node_INITIALIZER && value_index - nodes[value_index].subtree_size >= i) value_index += 1;
                            bool has_value = cparse_node_kind(nodes[value_index]) == cparse_Node_INITIALIZER && value_index - nodes[value_index].subtree_size == i;
                            set_index = has_value ? i : 0;
                        }
                        cparse_Node_Kind set_kind = cparse_node_kind(nodes[set_index]);
                        bool sets_variable = set_kind == cparse_Node_NAME || set_kind == cparse_Node_DECLARATOR;
                        if (set_index != 0 && sets_variable) {
                            u32 pointed_to_index = value_index;
                            bool is_wrapper = true;
                            for (u32 inner_index = value_index; inner_index > 0 && is_wrapper; inner_index -= 1) {
                                is_wrapper = cparse_node_kind(nodes[inner_index]) == cparse_Node_CAST || cparse_node_kind(nodes[inner_index]) == cparse_Node_INITIALIZER;
                                pointed_to_index = inner_index;
                            }
                            cparse_Node_Kind pointed_to_kind = cparse_node_kind(nodes[pointed_to_index]);
                            bool takes_address = cparse_node_is(&parser, pointed_to_index, cparse_Node_PREFIX, '&');
                            bool is_place = takes_address || pointed_to_kind == cparse_Node_NAME || pointed_to_kind == cparse_Node_INDEX || pointed_to_kind == cparse_Node_MEMBER;
                            bool is_array = is_place && !takes_address && cparse_type_kind(build_node_type(&parser, pointed_to_index)) == cparse_Node_ARRAY;
                            bool makes_pointer = takes_address || is_array;
                            bool is_local = makes_pointer && !build_pointer_outlives_function(&pointers, pointed_to_index - takes_address);
                            u32 set_symbol_index = symbols.symbol_or_type_index_from_node_index[set_index];
                            if (is_local) pointers.can_point_to_local_from_symbol_index[set_symbol_index] = true;
                            else if (pointed_to_kind != cparse_Node_LITERAL) pointers.can_point_elsewhere_from_symbol_index[set_symbol_index] = true;
                        }
                        bool set_is_place = set_kind == cparse_Node_DECLARATOR || build_node_is_place(&parser, set_index);
                        bool can_be_known = set_index != 0 && set_is_place;
                        u64 origins = can_be_known ? build_pointer_origins(&pointers, value_index) : 0;
                        if (origins != 0) {
                            Build_Pointer *pointer = &pointers.flow.pointers[build_pointer_add(&pointers, set_index)];
                            origins_change = origins_change || (origins & ~pointer->origins) != 0;
                            pointer->origins |= origins;
                        }
                    }
                }

                u32 pointer_count = pointers.count;
                for (u32 i = 0; i < pointer_count; i += 1) pointers.flow.pointers[i] = (Build_Pointer){0};
                if (pointers.count > 0) {
                    pointers.found_from_node_index = arena_make(scratch.arena, node_index + 1, u16);
                    pointers.known_count_before_node_index = arena_make(scratch.arena, node_index + 1, u32);
                    for (u32 i = first_node_index; i < node_index; i += 1) {
                        cparse_Node_Kind part_kind = cparse_node_kind(nodes[i]);
                        bool is_symbol = part_kind == cparse_Node_NAME || part_kind == cparse_Node_DECLARATOR;
                        bool is_known = is_symbol && pointers.is_known_from_symbol_index[symbols.symbol_or_type_index_from_node_index[i]];
                        is_known = is_known || part_kind == cparse_Node_BREAK || part_kind == cparse_Node_CASE || part_kind == cparse_Node_CONTINUE;
                        is_known = is_known || part_kind == cparse_Node_DEFAULT || part_kind == cparse_Node_RETURN;
                        pointers.known_count_before_node_index[i + 1] = pointers.known_count_before_node_index[i] + is_known;
                    }
                }

                if (pointers.count > 0) {
                    u32 *children_of_all = arena_make(pointers.arena, node_index, u32);
                    u32 *first_child_positions = arena_make(pointers.arena, node_index + 1, u32);
                    u32 *level_depths = arena_make(pointers.arena, node_index, u32);
                    u32 *flow_depths = arena_make(pointers.arena, node_index, u32);
                    u32 child_position = node_index;
                    first_child_positions[node_index] = child_position;
                    u32 level_capacity = 1;
                    for (u32 i = node_index; i > first_node_index;) {
                        i -= 1;
                        u32 flow_depth = flow_depths[i];
                        switch (cparse_node_kind(nodes[i])) {
                            case cparse_Node_DO: case cparse_Node_FOR: case cparse_Node_WHILE: flow_depth += 3; break;
                            case cparse_Node_IF: case cparse_Node_SWITCH: case cparse_Node_TERNARY: flow_depth += 2; break;
                            case cparse_Node_INFIX: flow_depth += 1; break;
                            default: break;
                        }
                        level_capacity = MAX(level_capacity, level_depths[i] + 1);
                        pointers.flow_capacity = MAX(pointers.flow_capacity, flow_depth);
                        u32 child_count_max = nodes[i].subtree_size - 1;
                        for (u32 child_number = 0, child_index = i; child_number < child_count_max && cparse_node_child_previous(nodes, i, &child_index); child_number += 1) {
                            child_position -= 1;
                            children_of_all[child_position] = child_index;
                            level_depths[child_index] = level_depths[i] + 1;
                            flow_depths[child_index] = flow_depth;
                        }
                        first_child_positions[i] = child_position;
                    }

                    pointers.flow_capacity += 2;
                    pointers.saved_pointers = arena_make_(scratch.arena, (size_t)pointers.flow_capacity * pointers.count, sizeof(Build_Pointer), false);
                    pointers.flow_at_break = build_pointer_flow_copy(&pointers);
                    pointers.flow_at_switch = build_pointer_flow_copy(&pointers);

                    enum { STEP_COUNT_MAX = 1 << 30 };
                    Build_Level *levels = arena_make(pointers.arena, level_capacity, Build_Level);
                    u32 level_count = 0;
                    u32 next_index = node_index - 1;
                    bool following = true;
                    for (u32 step_number = 0; following && step_number < STEP_COUNT_MAX; step_number += 1) {
                        bool has_known = next_index != 0 && pointers.known_count_before_node_index[next_index + 1] > pointers.known_count_before_node_index[next_index + 1 - nodes[next_index].subtree_size];
                        cparse_Node_Kind next_kind = cparse_node_kind(nodes[next_index]);
                        bool is_switch_body = level_count > 0 && cparse_node_kind(nodes[levels[level_count - 1].node_index]) == cparse_Node_SWITCH;
                        bool is_reachable = !pointers.flow.is_unreachable || is_switch_body || next_kind == cparse_Node_CASE || next_kind == cparse_Node_DEFAULT;
                        bool enters = has_known && is_reachable;
                        if (enters) {
                            ensure(level_count < level_capacity);
                            levels[level_count] = (Build_Level){ .node_index = next_index, .flow_count_before = pointers.flow_count };
                            level_count += 1;
                        }

                        following = level_count > 0;
                        if (following) {
                            Build_Level *level = &levels[level_count - 1];
                            u32 followed_index = level->node_index;
                            cparse_Node followed = nodes[followed_index];
                            u32 followed_token_index = cparse_node_token_index(followed);
                            cparse_Token_Kind followed_token_kind = cparse_token_kind(lexed.tokens[followed_token_index]);
                            u32 child_count = first_child_positions[followed_index + 1] - first_child_positions[followed_index];
                            const u32 *children = &children_of_all[first_child_positions[followed_index]];
                            Build_Pointer *states = pointers.flow.pointers;
                            u32 step = level->step;
                            level->step += 1;
                            next_index = 0;

                            if (step == 0) {
                                u32 pointer_index = build_pointer_find(&pointers, followed_index);
                                u32 invalid_token_index = pointer_index < pointers.count ? states[pointer_index].invalid_token_index : 0;
                                for (u32 i = 0; i < pointers.report_count; i += 1) if (pointers.reported_token_indices[i] == followed_token_index) invalid_token_index = 0;
                                if (invalid_token_index != 0 && pointers.report_count < BUILD_POINTER_REPORT_COUNT_MAX) {
                                    pointers.reported_token_indices[pointers.report_count] = followed_token_index;
                                    pointers.report_count += 1;

                                    int column = 0;
                                    int line = cparse_location_line(parser.lexer, cparse_token_use_location(&parser, invalid_token_index), &column);
                                    String function = base_string_from_cparse_string(cparse_token_string_at(&parser, invalid_token_index - 1));
                                    while (function.count > 1 && function.data[function.count - 1] == '_') function.count -= 1;
                                    cparse_Location report_location = cparse_token_use_location(&parser, followed_token_index);
                                    String name = base_string_from_cparse_string(cparse_token_string_at(&parser, followed_token_index));
                                    build_report(lane->reports, parser.lexer, report_location, "`%S` may be invalid here, because of `%S` on line %d. Set it again after that call\n", name, function, line);
                                }
                            }

                            cparse_Node_Kind followed_kind = cparse_node_kind(followed);
                            bool is_done = false;
                            switch (followed_kind) {
                                case cparse_Node_NAME: case cparse_Node_INDEX: case cparse_Node_MEMBER: {
                                    if (step == 0) {
                                        u32 object_index = followed_index;
                                        bool reads_plain_member = followed_kind == cparse_Node_MEMBER && !cparse_type_has_pointer(&symbols, cparse_node_type_index(&parser, followed_index));
                                        while (object_index > 0 && reads_plain_member && cparse_node_kind(nodes[object_index]) == cparse_Node_MEMBER) {
                                            object_index -= 1;
                                            u32 object_type_index = cparse_type_skip(&symbols.types, cparse_node_type_index(&parser, object_index), CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                            reads_plain_member = cparse_type_kind(symbols.types.types[object_type_index]) != cparse_Node_POINTER;
                                        }
                                        u32 owner_index = followed_kind == cparse_Node_MEMBER ? build_pointer_find(&pointers, followed_index - 1) : pointers.count;
                                        bool has_replaced = owner_index < pointers.count && states[owner_index].replaced_fields != 0;
                                        bool is_replaced = has_replaced && !!(states[owner_index].replaced_fields & build_pointer_field_bit(&parser, followed_index));
                                        bool reads_named_member = reads_plain_member && cparse_node_kind(nodes[object_index]) == cparse_Node_NAME;
                                        level->follows_children = !is_replaced && !reads_named_member;
                                    }
                                    is_done = !level->follows_children || step == child_count;
                                    if (!is_done) next_index = children[step];
                                } break;
                                case cparse_Node_BREAK: case cparse_Node_CONTINUE: {
                                    build_pointer_flow_join(&pointers, &pointers.flow_at_break, pointers.flow);
                                    pointers.flow.is_unreachable = true;
                                    is_done = true;
                                } break;
                                case cparse_Node_CALL: {
                                    is_done = step == child_count;
                                    if (!is_done) next_index = children[step];
                                    else {
                                        for (u32 i = 1; i < child_count; i += 1) {
                                            bool takes_address = cparse_node_is(&parser, children[i], cparse_Node_PREFIX, '&');
                                            cparse_Node_Kind argument_kind = cparse_node_kind(nodes[children[i]]);
                                            bool is_place = argument_kind == cparse_Node_NAME || argument_kind == cparse_Node_INDEX || argument_kind == cparse_Node_MEMBER;
                                            bool is_array = is_place && cparse_type_kind(build_node_type(&parser, children[i])) == cparse_Node_ARRAY;
                                            bool can_be_set = takes_address || is_array;
                                            for (u32 path = 0; can_be_set && path < pointer_count; path += 1) {
                                                if (states[path].outliving_invalid_token_index != 0 && build_pointer_is_inside(&parser, pointers.node_indices[path], children[i] - takes_address)) {
                                                    states[path].outliving_invalid_token_index = 0;
                                                    build_pointer_flow_changed(&pointers);
                                                }
                                            }
                                        }

                                        bool owner_stays = false;
                                        u32 invalidated_node_index = build_pointer_invalidated_node(&pointers, followed_index, &owner_stays);
                                        u32 origin_index = invalidated_node_index != 0 ? build_pointer_find(&pointers, invalidated_node_index) : pointers.count;
                                        if (origin_index < pointers.count) {
                                            build_pointer_flow_changed(&pointers);
                                            u64 origin = (u64)1 << origin_index;
                                            for (u32 i = 0; i < pointer_count; i += 1) {
                                                if (!!(states[i].origins & origin)) states[i].invalid_token_index = followed_token_index;
                                                if (!!(states[i].outliving_origins & origin)) states[i].outliving_invalid_token_index = followed_token_index;
                                                if (!!(states[i].outliving_owner_origins & origin)) states[i].outliving_invalid_token_index = 0;
                                                states[i].origins &= ~origin;
                                                states[i].outliving_origins &= ~origin;
                                            }
                                            if (!owner_stays) {
                                                states[origin_index].invalid_token_index = followed_token_index;
                                                if (build_pointer_outlives_function(&pointers, invalidated_node_index)) {
                                                    u32 base_index = build_pointer_base(&parser, invalidated_node_index);
                                                    states[origin_index].outliving_owner_origins = base_index != 0 ? build_pointer_origins(&pointers, base_index) : 0;
                                                    states[origin_index].outliving_invalid_token_index = followed_token_index;
                                                }
                                            }
                                        }
                                    }
                                } break;
                                case cparse_Node_CASE: case cparse_Node_DEFAULT: {
                                    build_pointer_flow_join(&pointers, &pointers.flow, pointers.flow_at_switch);
                                    if (followed_kind == cparse_Node_DEFAULT) pointers.switch_has_default = true;
                                    is_done = true;
                                } break;
                                case cparse_Node_DECLARATION: {
                                    bool has_value = step < child_count && cparse_node_kind(nodes[children[step]]) == cparse_Node_INITIALIZER;
                                    bool sets_previous = step > 0 && cparse_node_kind(nodes[children[step - 1]]) == cparse_Node_DECLARATOR;
                                    if (sets_previous && has_value) next_index = children[step];
                                    if (sets_previous && !has_value) build_pointer_assign(&pointers, children[step - 1], 0);
                                    bool sets_to_value = step > 1 && cparse_node_kind(nodes[children[step - 1]]) == cparse_Node_INITIALIZER;
                                    if (sets_to_value) build_pointer_assign(&pointers, children[step - 2], build_pointer_origins(&pointers, children[step - 1]));
                                    is_done = step == child_count;
                                } break;
                                case cparse_Node_DO: case cparse_Node_FOR: case cparse_Node_WHILE: {
                                    enum { DO_BODY = 1, DO_CONDITION = 3, FOR_START = 1, FOR_CONDITION = 3, FOR_STEP = 5, FOR_BODY = 7, WHILE_CONDITION = 1, WHILE_BODY = 3 };
                                    enum { START = 0, END, OUTER_BREAK };
                                    enum { STEP_FIRST = 0, STEP_ENTER, STEP_LOOP, STEP_SECOND, STEP_THIRD, STEP_REPEAT };
                                    bool is_do = followed_kind == cparse_Node_DO;
                                    bool is_for = followed_kind == cparse_Node_FOR;
                                    switch (step) {
                                        case STEP_FIRST: if (is_for) next_index = children[FOR_START]; break;
                                        case STEP_ENTER: {
                                            level->flows[OUTER_BREAK] = pointers.flow_at_break;
                                            pointers.flow_at_break = build_pointer_flow_copy(&pointers);
                                            pointers.flow_at_break.is_unreachable = true;
                                        } break;
                                        case STEP_LOOP: {
                                            level->flows[START] = build_pointer_flow_copy(&pointers);
                                            u32 condition = is_for ? FOR_CONDITION : WHILE_CONDITION;
                                            next_index = children[is_do ? (u32)DO_BODY : condition];
                                        } break;
                                        case STEP_SECOND: {
                                            if (!is_do) level->flows[END] = build_pointer_flow_copy(&pointers);
                                            u32 body = is_for ? FOR_BODY : WHILE_BODY;
                                            next_index = children[is_do ? (u32)DO_CONDITION : body];
                                        } break;
                                        case STEP_THIRD: {
                                            if (is_do) level->flows[END] = build_pointer_flow_copy(&pointers);
                                            if (is_for) next_index = children[FOR_STEP];
                                        } break;
                                        default: {
                                            build_pointer_flow_join(&pointers, &pointers.flow, level->flows[START]);
                                            bool changes = false;
                                            for (u32 i = 0; i < pointers.count && level->flows[START].version != pointers.flow.version; i += 1) {
                                                Build_Pointer before = level->flows[START].pointers[i];
                                                Build_Pointer after = states[i];
                                                changes = changes || before.origins != after.origins || before.invalid_token_index != after.invalid_token_index;
                                                changes = changes || before.outliving_origins != after.outliving_origins || before.outliving_owner_origins != after.outliving_owner_origins;
                                                changes = changes || before.replaced_fields != after.replaced_fields;
                                                changes = changes || before.outliving_invalid_token_index != after.outliving_invalid_token_index;
                                            }
                                            if (changes) {
                                                level->step = STEP_LOOP;
                                                pointers.flow_count = level->flow_count_before + 1;
                                            }
                                            else {
                                                build_pointer_flow_join(&pointers, &level->flows[END], pointers.flow_at_break);
                                                memcpy(states, level->flows[END].pointers, pointers.count * sizeof(Build_Pointer));
                                                pointers.flow.version = level->flows[END].version;
                                                pointers.flow.is_unreachable = level->flows[END].is_unreachable;
                                                pointers.flow_at_break = level->flows[OUTER_BREAK];
                                                is_done = true;
                                            }
                                        } break;
                                    }
                                } break;
                                case cparse_Node_IF: case cparse_Node_TERNARY: {
                                    enum { CONDITION = 0, THEN = 2, ELSE = 4 };
                                    enum { FLOW_OF_ELSE = 0, FLOW_OF_THEN };
                                    enum { STEP_CONDITION = 0, STEP_THEN, STEP_ELSE };
                                    switch (step) {
                                        case STEP_CONDITION: next_index = children[CONDITION]; break;
                                        case STEP_THEN: {
                                            level->flows[FLOW_OF_ELSE] = build_pointer_flow_copy(&pointers);
                                            next_index = children[THEN];
                                        } break;
                                        case STEP_ELSE: {
                                            level->flows[FLOW_OF_THEN] = build_pointer_flow_copy(&pointers);
                                            memcpy(states, level->flows[FLOW_OF_ELSE].pointers, pointers.count * sizeof(Build_Pointer));
                                            pointers.flow.version = level->flows[FLOW_OF_ELSE].version;
                                            pointers.flow.is_unreachable = level->flows[FLOW_OF_ELSE].is_unreachable;
                                            if (child_count > ELSE) next_index = children[ELSE];
                                        } break;
                                        default: {
                                            build_pointer_flow_join(&pointers, &pointers.flow, level->flows[FLOW_OF_THEN]);
                                            is_done = true;
                                        } break;
                                    }
                                } break;
                                case cparse_Node_INFIX: {
                                    enum { LEFT = 0, RIGHT = 1, SHORT_CIRCUIT_RIGHT = 2 };
                                    enum { FLOW_AFTER_LEFT = 0 };
                                    bool is_short_circuit = followed_token_kind == cparse_Token_AND || followed_token_kind == cparse_Token_OR;
                                    if (is_short_circuit) {
                                        enum { STEP_LEFT = 0, STEP_RIGHT };
                                        is_done = step > STEP_RIGHT;
                                        if (step == STEP_LEFT) next_index = children[LEFT];
                                        if (step == STEP_RIGHT) {
                                            level->flows[FLOW_AFTER_LEFT] = build_pointer_flow_copy(&pointers);
                                            next_index = children[SHORT_CIRCUIT_RIGHT];
                                        }
                                        if (is_done) build_pointer_flow_join(&pointers, &pointers.flow, level->flows[FLOW_AFTER_LEFT]);
                                    } else if (followed_token_kind == '=') {
                                        u32 left_index = children[LEFT];
                                        u32 object_index = left_index;
                                        bool object_is_pointer = false;
                                        while (object_index > 0 && cparse_node_kind(nodes[object_index]) == cparse_Node_MEMBER && !object_is_pointer) {
                                            object_index -= 1;
                                            u32 object_type_index = cparse_type_skip(&symbols.types, cparse_node_type_index(&parser, object_index), CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                            object_is_pointer = cparse_type_kind(symbols.types.types[object_type_index]) == cparse_Node_POINTER;
                                        }
                                        bool sets_field_of_variable = !object_is_pointer && cparse_node_kind(nodes[object_index]) == cparse_Node_NAME;
                                        bool is_known = build_pointer_find(&pointers, left_index) < pointers.count;
                                        cparse_Node_Kind left_kind = cparse_node_kind(nodes[left_index]);
                                        bool is_index = left_kind == cparse_Node_INDEX;
                                        if (is_index && is_known) object_index = left_index - 1 - nodes[left_index - 1].subtree_size;
                                        if (left_kind == cparse_Node_PREFIX && is_known) object_index = left_index - 1;
                                        enum { STEP_RIGHT = 0, STEP_LEFT_INDEX, STEP_LEFT_OBJECT };
                                        switch (step) {
                                            case STEP_RIGHT: next_index = children[RIGHT]; break;
                                            case STEP_LEFT_INDEX: if (is_index && is_known) next_index = left_index - 1; break;
                                            case STEP_LEFT_OBJECT: if (!sets_field_of_variable) next_index = object_index; break;
                                            default: {
                                                build_pointer_assign(&pointers, left_index, build_pointer_origins(&pointers, children[RIGHT]));
                                                is_done = true;
                                            } break;
                                        }
                                    } else {
                                        is_done = step == child_count;
                                        if (!is_done) next_index = children[step];
                                    }
                                } break;
                                case cparse_Node_PREFIX: {
                                    if (step == 0) {
                                        u32 inner_index = followed_index - 1;
                                        bool takes_address = followed_token_kind == '&';
                                        u32 address_index = takes_address ? build_pointer_find(&pointers, inner_index) : pointers.count;
                                        if (address_index < pointers.count) {
                                            states[address_index].invalid_token_index = 0;
                                            build_pointer_flow_changed(&pointers);
                                        }
                                        level->follows_children = followed_token_kind != cparse_Token_SIZEOF && followed_token_kind != cparse_Token_ALIGNOF;
                                    }
                                    is_done = !level->follows_children || step == child_count;
                                    if (!is_done) next_index = children[step];
                                } break;
                                case cparse_Node_RETURN: {
                                    is_done = step == child_count;
                                    if (!is_done) next_index = children[step];
                                    else {
                                        build_pointers_check_outliving(&pointers);
                                        pointers.flow.is_unreachable = true;
                                    }
                                } break;
                                case cparse_Node_SWITCH: {
                                    enum { VALUE = 0, BODY = 2 };
                                    enum { OUTER_BREAK = 0, OUTER_SWITCH };
                                    enum { STEP_VALUE = 0, STEP_BODY };
                                    switch (step) {
                                        case STEP_VALUE: next_index = children[VALUE]; break;
                                        case STEP_BODY: {
                                            level->flows[OUTER_BREAK] = pointers.flow_at_break;
                                            level->flows[OUTER_SWITCH] = pointers.flow_at_switch;
                                            level->outer_switch_has_default = pointers.switch_has_default;
                                            pointers.flow_at_switch = build_pointer_flow_copy(&pointers);
                                            pointers.flow_at_break = build_pointer_flow_copy(&pointers);
                                            pointers.flow_at_break.is_unreachable = true;
                                            pointers.flow.is_unreachable = true;
                                            pointers.switch_has_default = false;
                                            next_index = children[BODY];
                                        } break;
                                        default: {
                                            build_pointer_flow_join(&pointers, &pointers.flow, pointers.flow_at_break);
                                            if (!pointers.switch_has_default) build_pointer_flow_join(&pointers, &pointers.flow, pointers.flow_at_switch);
                                            pointers.flow_at_break = level->flows[OUTER_BREAK];
                                            pointers.flow_at_switch = level->flows[OUTER_SWITCH];
                                            pointers.switch_has_default = level->outer_switch_has_default;
                                            is_done = true;
                                        } break;
                                    }
                                } break;
                                default: {
                                    is_done = step == child_count;
                                    if (!is_done) next_index = children[step];
                                } break;
                            }

                            if (is_done) {
                                bool changes_left = false;
                                if (followed_kind == cparse_Node_INFIX) switch (followed_token_kind) {
                                    case cparse_Token_BIT_AND_ASSIGN: case cparse_Token_BIT_OR_ASSIGN: case cparse_Token_DIVIDE_ASSIGN: case cparse_Token_LEFT_SHIFT_ASSIGN:
                                    case cparse_Token_MINUS_ASSIGN: case cparse_Token_MODULO_ASSIGN: case cparse_Token_MULTIPLY_ASSIGN: case cparse_Token_PLUS_ASSIGN:
                                    case cparse_Token_RIGHT_SHIFT_ASSIGN: case cparse_Token_XOR_ASSIGN: changes_left = true; break;
                                    default: break;
                                }
                                bool is_prefix_or_postfix = followed_kind == cparse_Node_PREFIX || followed_kind == cparse_Node_POSTFIX;
                                bool steps_by_one = followed_token_kind == cparse_Token_PLUS_PLUS || followed_token_kind == cparse_Token_MINUS_MINUS;
                                bool changes_number = is_prefix_or_postfix && steps_by_one;
                                if (changes_number || changes_left) {
                                    u32 changed_index = children[0];
                                    build_pointer_assign(&pointers, changed_index, build_pointer_origins(&pointers, changed_index));
                                }
                                pointers.flow_count = level->flow_count_before;
                                level_count -= 1;
                            }
                        }
                    }
                    ensure(!following);
                }
                // TODO(felix): Try disallowing functions from keeping a pointer they were given, unless the parameter has META(kept).
                build_pointers_check_outliving(&pointers);
            }
            scratch_end(scratch);
        }
    }

    lane->marks = marks;
    lane->mark_count = mark_count;
    return thread_entry_finish(thread);
}

typedef struct {
    u32 identifier_index;
    u32 symbol_index;
    u32 user_identifier_index;
    u32 use_count;
    bool is_variable;
    bool calls_itself;
    bool must_stay;
    bool may_move;
} Build_Global;

enum { BUILD_TEXT_PATH_COUNT_MAX = 4096, BUILD_TEXT_EVENT_KIND_SHIFT = 30 };

typedef enum {
    Build_Text_Event_NAME_OUTSIDE_BRACES = 0,
    Build_Text_Event_UNPARSED_USE,
    Build_Text_Event_MACRO_USE,
    Build_Text_Event_USER_END,
} Build_Text_Event;

typedef struct {
    const cparse_Lexer *lexer;
    const String *source_files;
    u64 source_file_count;
    const u8 *const *was_parsed_bits_from_file_index;
    const char **paths;
    u32 **events_from_path_index;
    u32 *event_count_from_path_index;
    u32 path_count;
    volatile u32 path_count_taken;
} Build_Text_Rules;

typedef struct {
    Build_Text_Rules *rules;
    Arena *arena;
    Build_Reports *reports;
    Thread thread;
    bool is_on_thread;
    bool depth_ok;
} Build_Text_Rules_Lane;

static Thread_Result build_text_rules_check(void *thread) {
    Build_Text_Rules_Lane *lane = thread_entry_start(thread);
    Build_Text_Rules *rules = lane->rules;
    u32 *macro_with_parameter_from_identifier_index = arena_make(lane->arena, rules->lexer->identifier_capacity, u32);

    typedef struct {
        u32 indentation;
        bool holds_statements;
    } Text_Brace;

    typedef struct {
        int brace_depth;
        int parenthesis_depth;
        u32 indentation;
        bool is_in_function;
        bool must_have_scopes;
        bool scope_was_opened;
        bool scope_was_closed;
        bool was_reported;
    } Text_If;

    enum { TEXT_DEPTH_MAX = 256 };
    Text_Brace *braces = arena_make(lane->arena, TEXT_DEPTH_MAX, Text_Brace);
    Text_If *ifs = arena_make(lane->arena, TEXT_DEPTH_MAX, Text_If);
    bool *parenthesis_follows_name = arena_make(lane->arena, TEXT_DEPTH_MAX, bool);

    bool depth_ok = true;
    u32 macro_count = 0;
    u32 path_count = rules->path_count;
    u32 path_index = atomic_add_u32(&rules->path_count_taken, 1);
    for (u32 round = 0; round < path_count && path_index < path_count; round += 1) {
        lane->reports->order = path_index;
        const char *path = rules->paths[path_index];

        bool read_ok = false;
        String text = os_read_entire_file(lane->arena, path, &read_ok);

        u64 parsed_file_index = 0;
        while (parsed_file_index < rules->source_file_count && !string_equals(rules->source_files[parsed_file_index], text)) parsed_file_index += 1;
        const u8 *was_parsed_bits = rules->was_parsed_bits_from_file_index[parsed_file_index];

        cparse_Lexer text_lexer = cparse_init(cparse_string_from_base_string(string_from_cstring(path)), cparse_string_from_base_string(text), 0, 0, cparse_Flag_PARSE_COMMENTS);
        int brace_depth = 0;
        int parenthesis_depth = 0;
        int if_depth = 0;
        bool previous_is_name = false;
        bool previous_is_else_or_do = false;
        cparse_Token_Kind previous_kind = 0;
        u32 *events = 0;
        u64 event_count = 0;
        u64 event_capacity = 0;
        for (u64 token_number = 0; token_number <= text.count && read_ok && depth_ok && cparse_lex(&text_lexer); token_number += 1) {
            cparse_Token_Kind kind = cparse_token_kind(text_lexer.token);
            for (u64 comment_number = 0; kind == cparse_Token_COMMENT && comment_number <= text.count; comment_number += 1) {
                String comment = base_string_from_cparse_string(cparse_token_string_current(&text_lexer));
                cparse_Location comment_location = { .buffer_index = 0, .byte_index = cparse_token_byte_index(text_lexer.token) };
                bool is_block = text.data[comment_location.byte_index - 1] == '*';
                bool opens_again = false;
                for (u64 i = 1; is_block && i + 1 < comment.count; i += 1) {
                    bool opens_here = comment.data[i] == '/' && comment.data[i + 1] == '*';
                    opens_again = opens_again || opens_here;
                }
                bool goes_on = !is_block && string_has(comment, S("\n")).ok;
                if (opens_again) build_report(lane->reports, &text_lexer, comment_location, "this comment has `/*` inside. It ends at the first `*/`\n");
                if (goes_on) build_report(lane->reports, &text_lexer, comment_location, "the `\\` at the end of this comment makes the next line a comment too\n");
                bool has_next = cparse_lex(&text_lexer);
                kind = has_next ? cparse_token_kind(text_lexer.token) : cparse_Token_END_OK;
            }
            bool is_directive = cparse_Token_ERROR < kind && kind <= cparse_Token__DIRECTIVE_LAST;
            cparse_Location location = { .buffer_index = 0, .byte_index = cparse_token_byte_index(text_lexer.token) };
            u32 line_indentation = 0;
            if (is_directive || kind == '{') {
                u32 line_start = build_line_start(text.data, location.byte_index);
                while (line_start + line_indentation < text.count && text.data[line_start + line_indentation] == ' ') line_indentation += 1;
            }

            Text_If *innermost_if = &ifs[if_depth];
            bool is_next_branch = kind == cparse_Token_ELIF || kind == cparse_Token_ELSE;
            bool continues_if = if_depth > 0 && is_next_branch;
            bool closes_if = if_depth > 0 && kind == cparse_Token_ENDIF;
            if (continues_if || closes_if) {
                if (continues_if) brace_depth = innermost_if->brace_depth;
                if (continues_if) parenthesis_depth = innermost_if->parenthesis_depth;
                innermost_if->scope_was_opened = false;
                innermost_if->scope_was_closed = false;
            }

            enum { INDENTATION_STEP = 4 };
            u32 indentation = braces[brace_depth].indentation + INDENTATION_STEP;
            bool is_right_inside_if = if_depth > 0 && !continues_if && !closes_if && brace_depth == innermost_if->brace_depth;
            bool is_outside_scope_in_branch = is_right_inside_if && !innermost_if->scope_was_opened;
            if (is_outside_scope_in_branch) indentation += INDENTATION_STEP;
            bool is_in_function = brace_depth > 0 && braces[1].holds_statements;
            if (continues_if || closes_if) {
                is_in_function = innermost_if->is_in_function;
                indentation = innermost_if->indentation;
            }
            if (is_directive && is_in_function && line_indentation != indentation) {
                build_report(lane->reports, &text_lexer, location, "this directive is indented by %u spaces, but the code around it by %u. Indent it like the code\n", line_indentation, indentation);
            }

            bool opens_if = kind == cparse_Token_IF || kind == cparse_Token_IFDEF || kind == cparse_Token_IFNDEF;
            bool is_code = !is_directive || opens_if;
            bool is_code_in_branch = is_right_inside_if && is_code;
            bool opens_scope = kind == '{' && previous_kind <= cparse_Token__DIRECTIVE_LAST;
            bool is_unscoped = !opens_scope || innermost_if->scope_was_closed;
            bool is_outside_scope = is_code_in_branch && innermost_if->must_have_scopes && is_unscoped;
            if (is_outside_scope && !innermost_if->was_reported) {
                innermost_if->was_reported = true;
                build_report(lane->reports, &text_lexer, location, "put the code of this preprocessor branch in `{ }`\n");
            }
            if (is_code_in_branch) innermost_if->scope_was_opened = true;

            if (opens_if) {
                if_depth += 1;
                ifs[if_depth] = (Text_If){
                    .brace_depth = brace_depth,
                    .parenthesis_depth = parenthesis_depth,
                    .indentation = indentation,
                    .is_in_function = is_in_function,
                    .must_have_scopes = is_in_function && braces[brace_depth].holds_statements && parenthesis_depth == 0,
                };
            }
            if_depth -= closes_if;

            if (kind == '(') {
                parenthesis_depth += 1;
                parenthesis_follows_name[parenthesis_depth] = previous_is_name;
            }
            if (kind == ')' && parenthesis_depth > 0) parenthesis_depth -= 1;

            if (kind == '{') {
                bool starts_statement = previous_kind <= cparse_Token__DIRECTIVE_LAST || previous_is_else_or_do;
                starts_statement = starts_statement || previous_kind == '{' || previous_kind == '}' || previous_kind == ';' || previous_kind == ':' || previous_kind == '(';
                bool is_nested_statement = brace_depth > 0 && braces[brace_depth].holds_statements && starts_statement;
                brace_depth += 1;
                bool follows_head = previous_kind == ')' && parenthesis_follows_name[parenthesis_depth + 1];
                bool holds_statements = follows_head || is_nested_statement;
                braces[brace_depth] = (Text_Brace){ .indentation = line_indentation, .holds_statements = holds_statements };
            }
            if (kind == '}' && brace_depth > 0) {
                brace_depth -= 1;
                bool closes_scope = if_depth > 0 && brace_depth == ifs[if_depth].brace_depth;
                if (closes_scope) ifs[if_depth].scope_was_closed = true;
            }
            bool repeats_semicolon = kind == ';' && previous_kind == ';' && brace_depth > 0 && !braces[brace_depth].holds_statements && parenthesis_depth == 0;
            if (repeats_semicolon) build_report(lane->reports, &text_lexer, location, "delete this `;`. There is no field here\n");
            bool ends_user = kind == '}' && brace_depth == 0;
            if (ends_user) {
                events = arena_array_reserve(lane->arena, events, event_count, &event_capacity, event_count + 1);
                events[event_count] = (u32)Build_Text_Event_USER_END << BUILD_TEXT_EVENT_KIND_SHIFT;
                event_count += 1;
            }

            previous_is_else_or_do = false;
            previous_is_name = false;
            if (kind == cparse_Token_IDENTIFIER) {
                cparse_String word = cparse_token_string_current(&text_lexer);
                previous_is_else_or_do = string_equals(base_string_from_cparse_string(word), S("else")) || string_equals(base_string_from_cparse_string(word), S("do"));
                previous_is_name = !string_equals(base_string_from_cparse_string(word), S("return"));

                u32 byte_index = cparse_token_byte_index(text_lexer.token);
                bool was_parsed = was_parsed_bits != 0 && !!(was_parsed_bits[byte_index / 8] & (1u << (byte_index % 8)));
                bool may_be_counted = brace_depth == 0 || !was_parsed;
                bool is_field = previous_kind == '.' || previous_kind == cparse_Token_ARROW;
                bool is_field_in_braces = brace_depth > 0 && is_field;
                bool makes_event = may_be_counted && !is_field_in_braces;
                u32 identifier_index = makes_event ? cparse_identifier_index(rules->lexer, word) : 0;
                if (identifier_index != 0) {
                    events = arena_array_reserve(lane->arena, events, event_count, &event_capacity, event_count + 1);
                    Build_Text_Event event = brace_depth > 0 ? Build_Text_Event_UNPARSED_USE : Build_Text_Event_NAME_OUTSIDE_BRACES;
                    events[event_count] = (u32)event << BUILD_TEXT_EVENT_KIND_SHIFT | identifier_index;
                    event_count += 1;
                }
            }
            previous_kind = kind;
            depth_ok = brace_depth < TEXT_DEPTH_MAX - 1 && parenthesis_depth < TEXT_DEPTH_MAX - 1 && if_depth < TEXT_DEPTH_MAX - 1;

            if (kind == cparse_Token_DEFINE) {
                cparse_String macro = cparse_directive_operand(&text_lexer);
                cparse_Lexer macro_lexer = cparse_init((cparse_String){0}, macro, 0, 0, 0);
                macro_count += 1;
                bool is_in_parameters = macro.start < macro.end && *macro.start == '(';
                cparse_Token_Kind macro_previous_kind = 0;
                bool joins_next = false;
                u64 macro_size = (u64)(macro.end - macro.start);
                for (u64 macro_token_number = 0; macro_token_number <= macro_size && cparse_lex(&macro_lexer); macro_token_number += 1) {
                    cparse_Token_Kind macro_kind = cparse_token_kind(macro_lexer.token);
                    bool is_name = macro_kind == cparse_Token_IDENTIFIER;
                    u32 identifier_index = is_name ? cparse_identifier_index(rules->lexer, cparse_token_string_current(&macro_lexer)) : 0;
                    String word = is_name ? base_string_from_cparse_string(cparse_token_string_current(&macro_lexer)) : (String){0};
                    if (string_equals(word, S("defined"))) build_report(lane->reports, &text_lexer, location, "compilers disagree about `defined` that comes from a macro. Test it in an `#if`, and define this macro as 0 or 1\n");
                    if (joins_next && string_equals(word, S("__VA_ARGS__"))) build_report(lane->reports, &text_lexer, location, "C11 has no `, ##__VA_ARGS__`. Make the last named parameter part of the `...`\n");
                    joins_next = macro_previous_kind == '#' && macro_kind == '#';
                    if (is_in_parameters) macro_with_parameter_from_identifier_index[identifier_index] = macro_count;
                    bool is_field = macro_previous_kind == '.' || macro_previous_kind == cparse_Token_ARROW;
                    bool is_parameter = macro_with_parameter_from_identifier_index[identifier_index] == macro_count;
                    bool is_use = identifier_index != 0 && !is_field && !is_parameter;
                    if (is_use) {
                        events = arena_array_reserve(lane->arena, events, event_count, &event_capacity, event_count + 1);
                        events[event_count] = (u32)Build_Text_Event_MACRO_USE << BUILD_TEXT_EVENT_KIND_SHIFT | identifier_index;
                        event_count += 1;
                    }
                    is_in_parameters = is_in_parameters && macro_kind != ')';
                    macro_previous_kind = macro_kind;
                }
            }
        }
        rules->events_from_path_index[path_index] = events;
        rules->event_count_from_path_index[path_index] = (u32)event_count;
        path_index = atomic_add_u32(&rules->path_count_taken, 1);
    }
    lane->depth_ok = depth_ok;
    return thread_entry_finish(thread);
}

typedef struct {
    cparse_Location location;
    u32 identifier_index;
} Build_Macro_Definition;

typedef struct {
    u32 byte_index;
    int depth_change;
} Build_Conditional_Edge;

typedef struct {
    Arena *arena;
    Build_Lexing *lexing;
    u8 **was_parsed_bits_from_file_index;
    Build_Preprocessor_Branch *branches;
    u32 *first_branch_index_from_buffer_index;
    Build_Conditional_Edge *edges;
    u32 *first_edge_index_from_buffer_index;
    Build_Macro_Definition *definitions;
    u64 definition_count;
    u32 *definition_count_from_identifier_index;
    u32 *switch_definition_count_from_identifier_index;
    bool *is_read_again_from_buffer_index;
    u32 branch_count;
    Build_Text_Rules_Lane *text_rules_lanes;
    u32 text_rules_lane_count;
} Build_Source_Scan;

static Thread_Result build_source_scan(void *thread) {
    Build_Source_Scan *scan = thread_entry_start(thread);
    Build_Lexing *lexing = scan->lexing;
    Build_Lexed lexed = build_lexed_wait(lexing, CPARSE_NODE_TOKEN_INDEX_MAX);
    u64 source_file_count = lexing->source_file_count;
    const cparse_Lexer *lexer = &lexing->lexer;
    u32 source_buffer_count = lexing->parse_ok ? lexer->buffer_count : 0;

    u8 **was_parsed_bits_from_file_index = arena_make(scan->arena, (size_t)source_file_count + 1, u8 *);
    u8 *was_parsed_bits_from_buffer_index[CPARSE_BUFFER_COUNT_MAX] = {0};
    for (u32 buffer_index = 0; buffer_index < source_buffer_count; buffer_index += 1) {
        u64 file_index = lexing->rules_apply_from_buffer_index[buffer_index] ? 0 : source_file_count;
        while (file_index < source_file_count && lexing->source_files[file_index].data != lexer->buffers[buffer_index]) file_index += 1;

        if (file_index < source_file_count) {
            u8 **was_parsed_bits = &was_parsed_bits_from_file_index[file_index];
            if (*was_parsed_bits == 0) *was_parsed_bits = arena_make(scan->arena, (size_t)lexing->source_files[file_index].count / 8 + 1, u8);
            was_parsed_bits_from_buffer_index[buffer_index] = *was_parsed_bits;
        }
    }

    for (u64 token_index = 0; token_index < lexed.token_count; token_index += 1) {
        u8 *was_parsed_bits = was_parsed_bits_from_buffer_index[cparse_token_source_buffer_index(lexed.token_sources[token_index])];
        if (was_parsed_bits != 0) {
            u32 byte_index = cparse_token_byte_index(lexed.tokens[token_index]);
            was_parsed_bits[byte_index / 8] |= (u8)(1u << (byte_index % 8));
        }
    }

    if (lexing->parse_ok) {
        Build_Text_Rules *text_rules = scan->text_rules_lanes[0].rules;
        text_rules->lexer = lexer;
        text_rules->source_files = lexing->source_files;
        text_rules->source_file_count = source_file_count;
        text_rules->was_parsed_bits_from_file_index = (const u8 *const *)was_parsed_bits_from_file_index;
        const char **paths = arena_make(scan->arena, BUILD_TEXT_PATH_COUNT_MAX, const char *);
        u32 path_count = 0;
        fs_Folder_Iterator it = fs_folder_iterator("src", fs_Folder_Iterator_Flag_RECURSIVE);
        for (u32 entry_number = 0; entry_number < BUILD_FOLDER_ENTRY_COUNT_MAX && fs_folder_iterate(&it); entry_number += 1) {
            String path = string_from_cstring(it.info.path);
            String extension = string_cut_last(path, '.').tail;
            bool has_checked_extension = string_equals(extension, S("c")) || string_equals(extension, S("h"));
            bool is_checked_file = !it.info.is_folder && has_checked_extension;
            for (u64 i = 0; i < path.count; i += 1) is_checked_file = is_checked_file && !string_starts_with(string_range(path, i, path.count), S("third_party"));

            if (is_checked_file) {
                ensure(path_count < BUILD_TEXT_PATH_COUNT_MAX);
                paths[path_count] = cstring_print(scan->arena, "%s", it.info.path);
                path_count += 1;
            }
        }
        fs_folder_iterator_end(&it);
        text_rules->paths = paths;
        text_rules->path_count = path_count;
        text_rules->events_from_path_index = arena_make(scan->arena, BUILD_TEXT_PATH_COUNT_MAX, u32 *);
        text_rules->event_count_from_path_index = arena_make(scan->arena, BUILD_TEXT_PATH_COUNT_MAX, u32);

        u32 lane_count = scan->text_rules_lane_count;
        for (u32 i = 0; i < lane_count; i += 1) {
            Build_Text_Rules_Lane *lane = &scan->text_rules_lanes[i];
            lane->is_on_thread = thread_start(&lane->thread, build_text_rules_check, lane);
            if (!lane->is_on_thread) (void)build_text_rules_check(&(Thread){ .data = lane });
        }
    }

    Build_Macro_Definition *definitions = 0;
    u64 definition_count = 0;
    u64 definition_capacity = 0;
    u32 *definition_count_from_identifier_index = arena_make(scan->arena, lexer->identifier_capacity, u32);
    u32 *switch_definition_count_from_identifier_index = arena_make(scan->arena, lexer->identifier_capacity, u32);
    bool *is_read_again_from_buffer_index = arena_make(scan->arena, CPARSE_BUFFER_COUNT_MAX, bool);
    Build_Preprocessor_Branch *branches = arena_make(scan->arena, 1, Build_Preprocessor_Branch);
    u32 branch_count = 1;
    u64 branch_capacity = 1;
    u32 *first_branch_index_from_buffer_index = arena_make(scan->arena, CPARSE_BUFFER_COUNT_MAX + 1, u32);
    Build_Conditional_Edge *edges = 0;
    u64 edge_count = 0;
    u64 edge_capacity = 0;
    u32 *first_edge_index_from_buffer_index = arena_make(scan->arena, CPARSE_BUFFER_COUNT_MAX + 1, u32);

    for (u32 buffer_index = 0; buffer_index < source_buffer_count; buffer_index += 1) {
        first_branch_index_from_buffer_index[buffer_index] = branch_count;
        first_edge_index_from_buffer_index[buffer_index] = (u32)edge_count;
        const char *text = lexer->buffers[buffer_index];
        bool is_source = text != 0 && !string_equals(base_string_from_cparse_string(lexer->paths[buffer_index]), S("<predefined>"));
        for (u32 earlier_index = 0; earlier_index < buffer_index; earlier_index += 1) {
            if (lexer->buffers[earlier_index] == text) is_read_again_from_buffer_index[buffer_index] = true;
        }
        u64 text_size = is_source ? cstring_length(text) : 0;
        cparse_Lexer text_lexer = cparse_init((cparse_String){0}, (cparse_String){ .start = text, .end = text + text_size }, 0, 0, 0);

        enum { OPEN_COUNT_MAX = 64 };
        u32 open_branch_indices[OPEN_COUNT_MAX] = {0};
        u32 open_count = 0;
        for (u64 directive_number = 0; directive_number <= text_size && is_source && cparse_lex_directive(&text_lexer); directive_number += 1) {
            cparse_Token_Kind kind = cparse_token_kind(text_lexer.token);
            bool opens = kind == cparse_Token_IF || kind == cparse_Token_IFDEF || kind == cparse_Token_IFNDEF;
            bool continues = kind == cparse_Token_ELIF || kind == cparse_Token_ELSE;
            bool ends_branch = continues || kind == cparse_Token_ENDIF;

            if (opens || ends_branch) {
                u32 directive_byte_index = cparse_token_byte_index(text_lexer.token);
                while (directive_byte_index > 0 && text[directive_byte_index] != '#') directive_byte_index -= 1;
                String operand = base_string_from_cparse_string(cparse_directive_operand(&text_lexer));

                if (!continues) {
                    edges = arena_array_reserve(scan->arena, edges, edge_count, &edge_capacity, edge_count + 1);
                    edges[edge_count] = (Build_Conditional_Edge){ .byte_index = directive_byte_index, .depth_change = opens ? 1 : -1 };
                    edge_count += 1;
                }

                Build_Preprocessor_Branch previous = {0};
                if (ends_branch) {
                    ensure(open_count > 0);
                    Build_Preprocessor_Branch *ended = &branches[open_branch_indices[open_count - 1]];
                    ended->end_byte_index = directive_byte_index;
                    previous = *ended;
                    open_count -= kind == cparse_Token_ENDIF;
                }

                if (opens || continues) {
                    ensure(open_count < OPEN_COUNT_MAX);
                    open_count += opens;
                    open_branch_indices[open_count - 1] = branch_count;

                    branches = arena_array_reserve(scan->arena, branches, branch_count, &branch_capacity, (u64)branch_count + 1);
                    branches[branch_count] = (Build_Preprocessor_Branch){
                        .condition = operand,
                        .group_condition = opens ? operand : previous.group_condition,
                        .buffer_index = buffer_index,
                        .directive_byte_index = directive_byte_index,
                        .first_byte_index = (u32)(operand.data + operand.count - text),
                        .group_index = opens ? branch_count : previous.group_index,
                        .number_in_group = opens ? 0 : previous.number_in_group + 1,
                        .is_else = kind == cparse_Token_ELSE,
                        .tests_definition = kind == cparse_Token_IFDEF || kind == cparse_Token_IFNDEF,
                    };
                    branch_count += 1;
                }
            }

            if (kind == cparse_Token_DEFINE && !is_read_again_from_buffer_index[buffer_index]) {
                u32 name_start = cparse_token_byte_index(text_lexer.token);
                u32 name_end = name_start;
                while (name_end < text_size && build_character_is_in_name(text[name_end])) name_end += 1;
                String value = base_string_from_cparse_string(cparse_directive_operand(&text_lexer));
                u64 value_start = 0;
                while (value_start < value.count && value.data[value_start] == ' ') value_start += 1;
                value = string_range(value, value_start, value.count);
                char first = value.count > 0 ? value.data[0] : 0;
                bool is_switch = first == '0' || first == '1';
                for (u64 i = 1; i < value.count && value.data[i] != '/'; i += 1) is_switch = is_switch && value.data[i] == ' ';

                u32 identifier_index = cparse_identifier_index(lexer, (cparse_String){ .start = text + name_start, .end = text + name_end });
                definition_count_from_identifier_index[identifier_index] += 1;
                switch_definition_count_from_identifier_index[identifier_index] += is_switch;
                definitions = arena_array_reserve(scan->arena, definitions, definition_count, &definition_capacity, definition_count + 1);
                definitions[definition_count] = (Build_Macro_Definition){ .location = { .buffer_index = buffer_index, .byte_index = name_start }, .identifier_index = identifier_index };
                definition_count += 1;
            }
        }
        ensure(open_count == 0);
    }
    first_branch_index_from_buffer_index[source_buffer_count] = branch_count;
    first_edge_index_from_buffer_index[source_buffer_count] = (u32)edge_count;
    definition_count_from_identifier_index[0] = 0;

    scan->was_parsed_bits_from_file_index = was_parsed_bits_from_file_index;
    scan->branches = branches;
    scan->branch_count = branch_count;
    scan->first_branch_index_from_buffer_index = first_branch_index_from_buffer_index;
    scan->edges = edges;
    scan->first_edge_index_from_buffer_index = first_edge_index_from_buffer_index;
    scan->definitions = definitions;
    scan->definition_count = definition_count;
    scan->definition_count_from_identifier_index = definition_count_from_identifier_index;
    scan->switch_definition_count_from_identifier_index = switch_definition_count_from_identifier_index;
    scan->is_read_again_from_buffer_index = is_read_again_from_buffer_index;

    u32 lane_count = scan->text_rules_lane_count;
    for (u32 i = 0; i < lane_count; i += 1) {
        Build_Text_Rules_Lane *lane = &scan->text_rules_lanes[i];
        if (lane->is_on_thread) thread_join(&lane->thread);
    }
    return thread_entry_finish(thread);
}

static u32 build_reports_print(Build_Reports *reports, u32 reports_count) {
    enum { REPORT_COUNT_MAX = 1 << 20 };
    u32 count = 0;
    bool printing = true;
    for (u32 round = 0; printing && round < REPORT_COUNT_MAX; round += 1) {
        const Build_Report *next = 0;
        u32 next_reports_index = 0;
        for (u32 reports_index = 0; reports_index < reports_count; reports_index += 1) {
            const Build_Reports *found = &reports[reports_index];
            bool has_report = found->printed_count < found->count;
            const Build_Report *report = has_report ? &found->items[found->printed_count] : 0;
            bool is_earlier = has_report;
            if (has_report && next != 0) is_earlier = report->order < next->order;
            if (is_earlier) {
                next = report;
                next_reports_index = reports_index;
            }
        }
        printing = next != 0;
        if (printing) {
            print("%S", next->text);
            reports[next_reports_index].printed_count += 1;
            count += 1;
        }
    }
    return count;
}

typedef enum {
    Build_Meta_Value_NONE = 0,
    Build_Meta_Value_NAME,
    Build_Meta_Value_TEXT,
    Build_Meta_Value_WORD,
} Build_Meta_Value;

enum { BUILD_META_WORD_COUNT = 2 };

#define BUILD_META_SHADER_FORMAT "META(vertex_shader = function_name, fragment_shader = function_name)`; `vertex_shader` is optional, and `declared_function = function_name"
static const struct {
    const char *name;
    const char *format;
    const char *place_if_apart;
    Build_Meta_Value value;
    const char *words[BUILD_META_WORD_COUNT];
} build_metas[Build_Meta_COUNT] = {
    [Build_Meta_ALLOCATES]             = { "allocates", "META(allocates)", "a function", Build_Meta_Value_NONE, {0} },
    [Build_Meta_ALLOW_FLOAT_EQUALITY]  = { "allow_float_equality", "META(allow_float_equality)", "a function", Build_Meta_Value_NONE, {0} },
    [Build_Meta_ALLOW_IGNORED_RESULT]  = { "allow_ignored_result", "META(allow_ignored_result)", "a function", Build_Meta_Value_NONE, {0} },
    [Build_Meta_APPLIES_TO]            = { "applies_to", "META(applies_to = name: ...)", 0, Build_Meta_Value_NAME, {0} },
    [Build_Meta_CALLED_BY_OS]          = { "called_by_os", "META(called_by_os)", "a `typedef` of a function", Build_Meta_Value_NONE, {0} },
    [Build_Meta_CLOSED_BY]             = { "closed_by", "META(closed_by = function_name)", "a function", Build_Meta_Value_NAME, {0} },
    [Build_Meta_COMPACT]               = { "compact", "META(compact)", "the definition of a struct", Build_Meta_Value_NONE, {0} },
    [Build_Meta_COMPILE_AND_LINK_FLAG] = { "compile_and_link_flag", "META(compile_and_link_flag = \"...\")", 0, Build_Meta_Value_TEXT, {0} },
    [Build_Meta_COMPILE_FLAG]          = { "compile_flag", "META(compile_flag = \"...\")", 0, Build_Meta_Value_TEXT, {0} },
    [Build_Meta_EMBED]                 = { "embed", "META(embed = \"path/to/file\")", 0, Build_Meta_Value_TEXT, {0} },
    [Build_Meta_FLAT]                  = { "flat", "META(flat)", 0, Build_Meta_Value_NONE, {0} },
    [Build_Meta_INDISTINCT]            = { "indistinct", "META(indistinct)", "a `typedef` of a number", Build_Meta_Value_NONE, {0} },
    [Build_Meta_INVALIDATES]           = { "invalidates", "META(invalidates)` or `META(invalidates = parameter_name)", "a function", Build_Meta_Value_NAME, {0} },
    [Build_Meta_LINK]                  = { "link", "META(link = \"Library\")", 0, Build_Meta_Value_TEXT, {0} },
    [Build_Meta_LINK_FLAG]             = { "link_flag", "META(link_flag = \"...\")", 0, Build_Meta_Value_TEXT, {0} },
    [Build_Meta_LINK_LIBC]             = { "link_libc", "META(link_libc = false/true)", 0, Build_Meta_Value_WORD, { "false", "true" } },
    [Build_Meta_MAY_NEVER_END]         = { "may_never_end", "META(may_never_end)", "a function with a loop", Build_Meta_Value_NONE, {0} },
    [Build_Meta_NEVER_RETURNS]         = { "never_returns", "META(never_returns)", "a function", Build_Meta_Value_NONE, {0} },
    [Build_Meta_PARTIAL]               = { "partial", "META(partial)", "a table", Build_Meta_Value_NONE, {0} },
    // TODO(felix): META(same_as = slow_function) to check SIMD versions against the plain C ones at build time. Try every input if it fits in 32 bits.
    [Build_Meta_SHADER_CODE]           = { "shader_code", "META(shader_code ...)", 0, Build_Meta_Value_NONE, {0} },
    [Build_Meta_SHADER_FRAGMENT]       = { "fragment_shader", BUILD_META_SHADER_FORMAT, 0, Build_Meta_Value_NAME, {0} },
    [Build_Meta_SHADER_LANGUAGE]       = { "shader_language", "META(shader_language = glsl/hlsl)", 0, Build_Meta_Value_WORD, { [(u32)Build_Shader_Language_GLSL] = "glsl", [(u32)Build_Shader_Language_HLSL] = "hlsl" } },
    [Build_Meta_SHADER_VERTEX]         = { "vertex_shader", BUILD_META_SHADER_FORMAT, 0, Build_Meta_Value_NAME, {0} },
    [Build_Meta_SUBSYSTEM]             = { "subsystem", "META(subsystem = console/windows)", 0, Build_Meta_Value_WORD, { "console", "windows" } },
    [Build_Meta_UNINITIALISED]         = { "uninitialised", "META(uninitialised)", 0, Build_Meta_Value_NONE, {0} },
};
#undef BUILD_META_SHADER_FORMAT

static void *build_array_grow_keeping_old(Arena *arena, void *items, size_t item_size, u64 count, u64 *capacity) {
    void *result = items;
    if (count == *capacity) {
        *capacity = ds_array_grow_capacity(*capacity, count + 1);
        result = arena_make_(arena, size_t_from_u64(*capacity), item_size, false);
        if (count > 0) memcpy(result, items, size_t_from_u64(count) * item_size);
    }
    return result;
}

static Thread_Result build_lex(void *thread) {
    Build_Lexing *lexing = thread_entry_start(thread);
    bool needs_tokens = !lexing->reads_only_settings && lexing->token_capacity == 0;
    if (needs_tokens) {
        enum { TOKEN_CAPACITY_FIRST = 2 * 1024 * 1024 };
        lexing->tokens = arena_make(lexing->arena, TOKEN_CAPACITY_FIRST, cparse_Token);
        lexing->token_sources = arena_make(lexing->arena, TOKEN_CAPACITY_FIRST, cparse_Token_Source);
        lexing->token_capacity = TOKEN_CAPACITY_FIRST;
    }
    u64 token_count = 0;
    u64 published_token_count = 0;
    cparse_Macro_Use *macro_uses = 0;
    u64 macro_use_count = 0;
    u64 macro_use_capacity = 0;
    Build_Mark *marks = 0;
    u64 mark_count = 0;
    u64 mark_capacity = 0;
    Build_Link *links = 0;
    u64 link_count = 0;
    u64 link_capacity = 0;
    Build_Shader *shaders = 0;
    u64 shader_count = 0;
    u64 shader_capacity = 0;
    Build_Shader_Code *shader_codes = 0;
    u64 shader_code_count = 0;
    u64 shader_code_capacity = 0;
    u32 known_name_identifier_indices[Build_Known_Name_COUNT] = {0};
    bool *is_used_from_identifier_index = arena_make(lexing->arena, lexing->lexer.identifier_capacity, bool);
    u32 bracket_depth = 0;
    u32 snapshot_count = 0;
    u32 meta_counts[Build_Meta_COUNT] = {0};
    String meta_name = S("META");
    u32 meta_identifier_index = 0;
    bool settings_changed = false;
    u32 shader_code_parenthesis_depth = 0;
    cparse_Location shader_code_location = {0};
    Build_Shader_Flat *shader_flats = 0;
    u64 shader_flat_count = 0;
    u64 shader_flat_capacity = 0;
    cparse_Location last_macro_use_location = {0};

    cparse_Lexer lexer = lexing->lexer;
    cparse_Lexer *read_lexer = lexing->read_lexer;
    bool reads_only_settings = lexing->reads_only_settings;
    cparse_String text_with_setting = {0};
    u32 pass_count = lexing->pass_count;
    u32 target_os = lexing->target_os;
    bool link_crt = lexing->link_crt;
    bool subsystem_is_windows = lexing->subsystem_is_windows;
    Build_Arguments compiler_extra_flags = lexing->compiler_extra_flags;
    Build_Arguments linker_extra_flags = lexing->linker_extra_flags;
    Build_Embedded_File *files_to_embed = lexing->files_to_embed;
    u64 files_to_embed_count = lexing->files_to_embed_count;
    u64 files_to_embed_capacity = lexing->files_to_embed_capacity;
    String *source_files = lexing->source_files;
    u64 source_file_count = lexing->source_file_count;
    u64 source_file_capacity = lexing->source_file_capacity;
    cparse_Token *tokens = lexing->tokens;
    cparse_Token_Source *token_sources = lexing->token_sources;
    u64 token_capacity = lexing->token_capacity;
    Build_Shader_Language shader_language = lexing->shader_language;
    bool shader_language_is_known = lexing->shader_language_is_known;
    bool link_crt_from_meta = lexing->link_crt_from_meta;
    bool subsystem_is_windows_from_meta = lexing->subsystem_is_windows_from_meta;
    Build_Source *source = lexing->source;
    bool parse_ok = lexing->parse_ok;
    bool reading = parse_ok;
    for (u32 lexed_token_number = 0; reading && lexed_token_number <= CPARSE_NODE_TOKEN_INDEX_MAX; lexed_token_number += 1) {
        static const bool meta_is_read_first[Build_Meta_COUNT] = {
            [Build_Meta_COMPILE_AND_LINK_FLAG] = true,
            [Build_Meta_COMPILE_FLAG] = true,
            [Build_Meta_LINK_LIBC] = true,
            [Build_Meta_SHADER_LANGUAGE] = true,
            [Build_Meta_SUBSYSTEM] = true,
        };
        cparse_Cursor *cursor = &lexer.stack[lexer.depth];
        bool is_in_file = cursor->kind == cparse_Cursor_Kind_FILE && !lexer.has_token_to_read_again;
        bool is_in_text_with_setting = cursor->c >= text_with_setting.start && cursor->c < text_with_setting.end;
        bool can_skip_text = reads_only_settings && is_in_file && !is_in_text_with_setting;
        if (can_skip_text) {
            cparse_String text_to_directive = cparse_text_before_directive(&lexer);
            String text = base_string_from_cparse_string(text_to_directive);
            bool has_setting = false;
            for (u64 word_start = 0; word_start < text.count && !has_setting; word_start += sizeof(u64)) {
                u64 word_end = MIN(word_start + sizeof(u64), text.count);
                u64 word = 0;
                memcpy(&word, text.data + word_start, size_t_from_u64(word_end - word_start));
                static const u64 ONES = 0x0101010101010101;
                u64 difference = word ^ ('M' * ONES);
                static const u64 HIGH_BITS = 0x8080808080808080;
                bool word_has_m = !!((difference - ONES) & ~difference & HIGH_BITS);
                for (u64 i = word_start; word_has_m && i < word_end && !has_setting; i += 1) {
                    bool is_in_meta = text.data[i] == 'M' && string_starts_with(string_range(text, i, text.count), meta_name);
                    bool is_in_quotes = false;
                    bool is_escaped = false;
                    for (u64 at = i; is_in_meta && !has_setting && at < text.count; at += 1) {
                        char character = text.data[at];
                        bool is_quote = character == '"' && !is_escaped;
                        is_escaped = is_in_quotes && character == '\\' && !is_escaped;
                        if (is_quote) is_in_quotes = !is_in_quotes;
                        is_in_meta = is_in_quotes || character != ')';
                        for (Build_Meta meta = 0; !is_in_quotes && meta < Build_Meta_COUNT; meta = (Build_Meta)((u32)meta + 1)) {
                            bool is_setting = meta_is_read_first[meta] && string_starts_with(string_range(text, at, text.count), string_from_cstring(build_metas[meta].name));
                            has_setting = has_setting || is_setting;
                        }
                    }
                }
            }
            if (has_setting) text_with_setting = text_to_directive;
            else cursor->c = text_to_directive.end;
        }

        reading = cparse_lex(&lexer);
        cparse_Token_Kind kind = cparse_token_kind(lexer.token);
        switch (kind) {
            case cparse_Token_IMPORT: case cparse_Token_INCLUDE: case cparse_Token_INCLUDE_NEXT: {
                cparse_String operand = cparse_directive_operand(&lexer);
                u64 file_index = build_source_file_find(source, &lexer, operand, kind == cparse_Token_INCLUDE_NEXT);
                parse_ok = file_index != 0;
                if (!parse_ok) build_log_error(&lexer, "can't find or read %S", base_string_from_cparse_string(operand));

                Build_Source_File *file = parse_ok ? &source->files[file_index] : 0;
                bool is_read_already = parse_ok && file->is_included_once && file->pass_when_read == pass_count;
                bool must_read = parse_ok && !is_read_already;
                if (must_read) {
                    file->is_included_once = file->is_included_once || kind == cparse_Token_IMPORT;
                    file->pass_when_read = pass_count;

                    source_files = arena_array_reserve(lexing->arena, source_files, source_file_count, &source_file_capacity, source_file_count + 1);
                    source_files[source_file_count] = file->contents;
                    source_file_count += 1;

                    lexing->include_location_from_buffer_index[lexer.buffer_count % CPARSE_BUFFER_COUNT_MAX] = cparse_location_current(&lexer);
                    u32 buffer_index = lexer.buffer_count;
                    parse_ok = cparse_push_file(&lexer, cparse_string_from_base_string(file->path), cparse_string_from_base_string(file->contents));
                    if (!parse_ok) build_log_error(&lexer, "%S", build_cparse_error_text(lexing->arena, lexer.error));
                    if (parse_ok) {
                        lexing->rules_apply_from_buffer_index[buffer_index] = build_rules_apply(file->path);
                        read_lexer->buffers[buffer_index] = lexer.buffers[buffer_index];
                        read_lexer->paths[buffer_index] = lexer.paths[buffer_index];
                    }
                }
            } break;
            case cparse_Token_PRAGMA: {
                if (string_equals(base_string_from_cparse_string(cparse_directive_operand(&lexer)), S("once"))) {
                    u64 file_index = build_source_current_file_index(source, &lexer);
                    source->files[file_index].is_included_once = true;
                }
            } break;
            case cparse_Token_ERROR_DIRECTIVE: {
                build_log_error(&lexer, "#error %S", base_string_from_cparse_string(cparse_directive_operand(&lexer)));
                parse_ok = false;
            } break;
            default: break;
        }

        bool token_is_name_from_macro = kind == cparse_Token_IDENTIFIER && lexer.macro_use.end_byte_index != 0;
        bool meta_name_is_unknown = token_is_name_from_macro && meta_identifier_index == 0;
        if (meta_name_is_unknown && string_equals(base_string_from_cparse_token(&lexer), meta_name)) meta_identifier_index = lexer.identifier_index;
        bool token_is_meta = parse_ok && token_is_name_from_macro && lexer.identifier_index == meta_identifier_index;
        bool token_ends_shader_code = shader_code_parenthesis_depth == 1 && kind == ')';
        if (token_ends_shader_code) shader_codes[shader_code_count - 1].end_token_index = (u32)token_count;
        if (shader_code_parenthesis_depth > 0) {
            shader_code_parenthesis_depth += kind == '(';
            shader_code_parenthesis_depth -= kind == ')';
        }

        bool token_is_code = !reads_only_settings && parse_ok && kind > cparse_Token__DIRECTIVE_LAST && !token_is_meta && !token_ends_shader_code;
        if (token_is_code) {
            if (token_count == token_capacity) {
                u64 token_source_capacity = token_capacity;
                token_sources = build_array_grow_keeping_old(lexing->arena, token_sources, sizeof *token_sources, token_count, &token_source_capacity);
                tokens = build_array_grow_keeping_old(lexing->arena, tokens, sizeof *tokens, token_count, &token_capacity);
                assert(token_source_capacity == token_capacity);
            }
            tokens[token_count] = lexer.token;
            token_sources[token_count].bits = lexer.identifier_index << CPARSE_TOKEN_SOURCE_IDENTIFIER_INDEX_SHIFT | lexer.token_buffer_index << CPARSE_TOKEN_SOURCE_PACK_BITS | lexer.pack_bits;

            bool macro_use_changes = lexer.macro_use.location.byte_index != last_macro_use_location.byte_index || lexer.macro_use.location.buffer_index != last_macro_use_location.buffer_index;
            if (macro_use_changes) {
                last_macro_use_location = lexer.macro_use.location;
                macro_uses = build_array_grow_keeping_old(lexing->arena, macro_uses, sizeof *macro_uses, macro_use_count, &macro_use_capacity);
                macro_uses[macro_use_count] = lexer.macro_use;
                macro_uses[macro_use_count].first_token_index = (u32)token_count;
                macro_use_count += 1;
            }
            token_count += 1;

            u32 identifier_index = lexer.identifier_index;
            if (kind == cparse_Token_IDENTIFIER && !is_used_from_identifier_index[identifier_index]) {
                is_used_from_identifier_index[identifier_index] = true;
                if (read_lexer->identifiers[identifier_index].name.bits == 0) read_lexer->identifiers[identifier_index] = lexer.identifiers[identifier_index];
            }

            static const i8 bracket_depth_change_from_kind[256] = { ['('] = 1, ['['] = 1, ['{'] = 1, [')'] = -1, [']'] = -1, ['}'] = -1 };
            i32 bracket_depth_change = bracket_depth_change_from_kind[(u32)kind];
            bracket_depth += (u32)bracket_depth_change;

            bool is_from_macro = lexer.macro_use.end_byte_index != 0;
            if (kind == ',' && !is_from_macro) {
                u32 value_count = cparse_lex_values(&lexer, tokens + token_count, (u32)(token_capacity - token_count));
                u32 value_source_bits = lexer.token_buffer_index << CPARSE_TOKEN_SOURCE_PACK_BITS | lexer.pack_bits;
                for (u32 i = 0; i < value_count; i += 1) token_sources[token_count + i].bits = value_source_bits;
                token_count += value_count;
            }
        }

        if (token_is_meta) {
            enum { META_PAIR_COUNT_MAX = (int)Build_Shader_Stage_COUNT + BUILD_SHADER_FUNCTION_CHOICE_COUNT_MAX };

            parse_ok = build_eat_token(&lexer, '(', "expected `(` after `META`");
            struct {
                String key;
                String value;
                Build_Meta meta;
                u32 word_index;
                cparse_Location location;
            } meta_pairs[META_PAIR_COUNT_MAX] = {0};
            u32 meta_pair_count = 0;
            bool has_pair = parse_ok;
            for (u32 pair_number = 0; has_pair && pair_number <= META_PAIR_COUNT_MAX; pair_number += 1) {
                bool has_space = meta_pair_count < META_PAIR_COUNT_MAX;
                if (!has_space) build_log_error(&lexer, "`META(...)` can have at most %u directives", (u32)META_PAIR_COUNT_MAX);
                parse_ok = has_space && build_eat_token(&lexer, cparse_Token_IDENTIFIER, "expected a directive in `META(...)`");

                Build_Meta meta = 0;
                String key = parse_ok ? base_string_from_cparse_token(&lexer) : (String){0};
                while (meta < Build_Meta_COUNT && !string_equals(key, string_from_cstring(build_metas[meta].name))) meta = (Build_Meta)((u32)meta + 1);
                bool is_shader = meta == Build_Meta_SHADER_FRAGMENT || meta == Build_Meta_SHADER_VERTEX;
                bool first_is_shader = meta_pairs[0].meta == Build_Meta_SHADER_FRAGMENT || meta_pairs[0].meta == Build_Meta_SHADER_VERTEX;
                bool is_in_shader = meta_pair_count > 0 && first_is_shader;
                if (is_in_shader && !is_shader) meta = Build_Meta_COUNT;

                bool is_known = meta < Build_Meta_COUNT;
                bool is_apart = meta_pair_count > 0 && meta_pairs[0].meta == Build_Meta_APPLIES_TO;
                cparse_Location location = cparse_location_current(&lexer);
                if (parse_ok) {
                    parse_ok = false;
                    bool starts_directive = is_shader || meta == Build_Meta_APPLIES_TO || meta == Build_Meta_SHADER_CODE;
                    bool must_be_first = !is_in_shader && starts_directive;
                    if (!is_known && !is_in_shader) build_log_error(&lexer, "there is no `META` directive `%S`", key);
                    else if (is_apart && is_known && build_metas[meta].place_if_apart == 0) build_log_error(&lexer, "`%S` can't be used with `applies_to`", key);
                    else if (must_be_first && meta_pair_count > 0) build_log_error(&lexer, "`%S` must be first in `META(...)`", key);
                    else parse_ok = true;
                }

                bool value_is_optional = is_known && meta == Build_Meta_INVALIDATES && !is_apart;
                if (parse_ok && value_is_optional) (void)cparse_lex(&lexer);
                bool value_is_left_out = value_is_optional && cparse_token_kind(lexer.token) != '=';
                const char *format = is_known ? build_metas[meta].format : build_metas[Build_Meta_SHADER_FRAGMENT].format;
                Build_Meta_Value value_kind = is_known ? build_metas[meta].value : Build_Meta_Value_NAME;
                String value = {0};
                if (parse_ok && value_kind != Build_Meta_Value_NONE && !value_is_left_out) {
                    parse_ok = value_is_optional || build_eat_token(&lexer, '=', "expected `%s`", format);
                    if (parse_ok && value_kind == Build_Meta_Value_WORD) (void)cparse_lex(&lexer);
                    else parse_ok = parse_ok && build_eat_token(&lexer, value_kind == Build_Meta_Value_TEXT ? cparse_Token_STRING : cparse_Token_IDENTIFIER, "expected `%s`", format);
                    if (parse_ok) value = base_string_from_cparse_token(&lexer);

                    bool is_empty = parse_ok && value.count == 0;
                    if (is_empty) build_log_error(&lexer, "the text in `%s` is empty", format);
                    parse_ok = parse_ok && !is_empty;
                }
                if (parse_ok && is_known) meta_counts[meta] += 1;
                u32 word_index = 0;
                if (parse_ok && value_kind == Build_Meta_Value_WORD) {
                    if (meta == Build_Meta_LINK_LIBC && string_equals(value, S("0"))) value = S("false");
                    if (meta == Build_Meta_LINK_LIBC && string_equals(value, S("1"))) value = S("true");
                    while (word_index < BUILD_META_WORD_COUNT && !string_equals(value, string_from_cstring(build_metas[meta].words[word_index]))) word_index += 1;
                    bool word_ok = word_index < BUILD_META_WORD_COUNT;
                    bool is_only = meta_counts[meta] == 1;
                    if (!word_ok) build_log_error(&lexer, "expected `%s`; got '%S'", format, value);
                    else if (!is_only) build_log_error(&lexer, "`%s` can only be set once", build_metas[meta].name);
                    parse_ok = word_ok && is_only;
                }

                if (parse_ok) {
                    meta_pairs[meta_pair_count].key = key;
                    meta_pairs[meta_pair_count].value = value;
                    meta_pairs[meta_pair_count].meta = meta;
                    meta_pairs[meta_pair_count].word_index = word_index;
                    meta_pairs[meta_pair_count].location = location;
                    meta_pair_count += 1;
                }

                has_pair = false;
                if (parse_ok && meta != Build_Meta_SHADER_CODE) {
                    if (!value_is_left_out) (void)cparse_lex(&lexer);
                    bool is_applies_to = meta == Build_Meta_APPLIES_TO;
                    has_pair = cparse_token_kind(lexer.token) == (is_applies_to ? cparse_Token_COLON : cparse_Token_COMMA);
                    bool ends_list = !is_applies_to && cparse_token_kind(lexer.token) == ')';
                    parse_ok = has_pair || ends_list;
                    if (!parse_ok && is_applies_to) build_log_error(&lexer, "expected `:` and a directive after `applies_to = %S`; got '%S'", value, base_string_from_cparse_token(&lexer));
                    else if (!parse_ok) build_log_error(&lexer, "expected `)` to close `%s`; got '%S'", format, base_string_from_cparse_token(&lexer));
                }
            }

            u32 meta_applies_to_identifier_index = 0;
            for (u32 meta_pair_index = 0; parse_ok && meta_pair_index < meta_pair_count; meta_pair_index += 1) {
                bool first_is_shader = meta_pairs[0].meta == Build_Meta_SHADER_FRAGMENT || meta_pairs[0].meta == Build_Meta_SHADER_VERTEX;
                bool belongs_to_first = meta_pair_index > 0 && first_is_shader;
                bool is_read_in_this_run = !reads_only_settings || meta_is_read_first[meta_pairs[meta_pair_index].meta];
                bool is_needed = !belongs_to_first && is_read_in_this_run;
                if (is_needed) {
                    Build_Meta meta = meta_pairs[meta_pair_index].meta;
                    String meta_value = meta_pairs[meta_pair_index].value;
                    u32 meta_word_index = meta_pairs[meta_pair_index].word_index;
                    cparse_Location meta_location = meta_pairs[meta_pair_index].location;
                    switch (meta) {
                        case Build_Meta_ALLOCATES: case Build_Meta_ALLOW_FLOAT_EQUALITY: case Build_Meta_ALLOW_IGNORED_RESULT: case Build_Meta_CALLED_BY_OS: case Build_Meta_CLOSED_BY: case Build_Meta_COMPACT: case Build_Meta_INDISTINCT: case Build_Meta_INVALIDATES: case Build_Meta_MAY_NEVER_END: case Build_Meta_NEVER_RETURNS: case Build_Meta_PARTIAL: case Build_Meta_UNINITIALISED: {
                            u32 value_identifier_index = meta_value.count > 0 ? cparse_identifier_index(&lexer, cparse_string_from_base_string(meta_value)) : 0;
                            u32 named_identifier_indices[] = { meta_applies_to_identifier_index, value_identifier_index };
                            for (u32 i = 0; i < COUNT_OF(named_identifier_indices); i += 1) {
                                u32 identifier_index = named_identifier_indices[i];
                                if (read_lexer->identifiers[identifier_index].name.bits == 0) read_lexer->identifiers[identifier_index] = lexer.identifiers[identifier_index];
                            }
                            marks = build_array_grow_keeping_old(lexing->arena, marks, sizeof *marks, mark_count, &mark_capacity);
                            marks[mark_count] = (Build_Mark){
                                .token_index = (u32)token_count,
                                .applies_to_identifier_index = meta_applies_to_identifier_index,
                                .value_identifier_index = value_identifier_index,
                                .meta = meta,
                                .location = meta_location,
                            };
                            mark_count += 1;
                        } break;
                        case Build_Meta_APPLIES_TO: {
                            meta_applies_to_identifier_index = cparse_identifier_index(&lexer, cparse_string_from_base_string(meta_value));
                            parse_ok = !is_used_from_identifier_index[meta_applies_to_identifier_index];
                            if (!parse_ok) build_log_error(&lexer, "`META(applies_to = %S: ...)` must come before the first use of `%S`", meta_value, meta_value);
                        } break;
                        case Build_Meta_COMPILE_AND_LINK_FLAG: {
                            const char *flag = cstring_from_string(lexing->arena, meta_value);
                            build_push_argument(&compiler_extra_flags, flag);
                            build_push_argument(&linker_extra_flags, flag);
                        } break;
                        case Build_Meta_COMPILE_FLAG: build_push_argument(&compiler_extra_flags, cstring_from_string(lexing->arena, meta_value)); break;
                        case Build_Meta_EMBED: {
                            String contents = os_read_entire_file(lexing->arena, cstring_from_string(lexing->arena, meta_value), &parse_ok);
                            if (!parse_ok) build_log_error(&lexer, "can't read '%S' for `META(embed)`", meta_value);
                            files_to_embed = arena_array_reserve(lexing->arena, files_to_embed, files_to_embed_count, &files_to_embed_capacity, files_to_embed_count + 1);
                            files_to_embed[files_to_embed_count] = (Build_Embedded_File){ .name = meta_value, .contents = contents };
                            files_to_embed_count += 1;
                        } break;
                        case Build_Meta_FLAT: {
                            shader_flats = build_array_grow_keeping_old(lexing->arena, shader_flats, sizeof *shader_flats, shader_flat_count, &shader_flat_capacity);
                            shader_flats[shader_flat_count] = (Build_Shader_Flat){ .token_index = (u32)token_count, .location = meta_location };
                            shader_flat_count += 1;
                        } break;
                        case Build_Meta_LINK: {
                            links = build_array_grow_keeping_old(lexing->arena, links, sizeof *links, link_count, &link_capacity);
                            links[link_count] = (Build_Link){
                                .library = cstring_from_string(lexing->arena, meta_value),
                                .token_index = (u32)token_count,
                                .end_location = { .buffer_index = lexer.token_buffer_index, .byte_index = cparse_token_byte_index(lexer.token) },
                            };
                            link_count += 1;
                        } break;
                        case Build_Meta_LINK_FLAG: build_push_argument(&linker_extra_flags, cstring_from_string(lexing->arena, meta_value)); break;
                        case Build_Meta_LINK_LIBC: {
                            link_crt_from_meta = meta_word_index == 1;
                            parse_ok = !link_crt_from_meta || target_os != BASE_OS_WASM;
                            if (!parse_ok) build_log_error(&lexer, "`META(link_libc = true)` can't work on wasm, which has no libc");
                        } break;
                        case Build_Meta_SHADER_CODE: {
                            parse_ok = shader_code_parenthesis_depth == 0;
                            if (!parse_ok) build_log_error(&lexer, "`META(shader_code ...)` can't contain another `META(shader_code ...)`");
                            shader_code_parenthesis_depth = 1;
                            shader_code_location = meta_location;

                            shader_codes = build_array_grow_keeping_old(lexing->arena, shader_codes, sizeof *shader_codes, shader_code_count, &shader_code_capacity);
                            shader_codes[shader_code_count] = (Build_Shader_Code){ .first_token_index = (u32)token_count };
                            shader_code_count += 1;
                        } break;
                        case Build_Meta_SHADER_FRAGMENT: case Build_Meta_SHADER_VERTEX: {
                            Build_Shader shader = { .location = meta_location, .token_index = (u32)token_count };
                            const char *error = 0;
                            for (u32 pair_index = 0; pair_index < meta_pair_count; pair_index += 1) {
                                String key = meta_pairs[pair_index].key;
                                for (u32 earlier_index = 0; earlier_index < pair_index; earlier_index += 1) if (string_equals(meta_pairs[earlier_index].key, key)) error = "`META(...)` has the same name twice";

                                bool is_stage = false;
                                String value = meta_pairs[pair_index].value;
                                for (Build_Shader_Stage stage = 0; stage < Build_Shader_Stage_COUNT; stage += 1) {
                                    static const Build_Meta stage_metas[Build_Shader_Stage_COUNT] = {
                                        [Build_Shader_Stage_VERTEX] = Build_Meta_SHADER_VERTEX,
                                        [Build_Shader_Stage_FRAGMENT] = Build_Meta_SHADER_FRAGMENT,
                                    };

                                    if (string_equals(key, string_from_cstring(build_metas[stage_metas[stage]].name))) {
                                        is_stage = true;
                                        shader.function_names[stage] = value;
                                    }
                                }

                                bool has_space = shader.function_choice_count < BUILD_SHADER_FUNCTION_CHOICE_COUNT_MAX;
                                if (!is_stage && !has_space) error = "a shader chooses too many functions; raise BUILD_SHADER_FUNCTION_CHOICE_COUNT_MAX";
                                if (!is_stage && has_space) {
                                    shader.function_choices[shader.function_choice_count] = (Build_Shader_Function_Choice){ .declared_name = key, .chosen_name = value };
                                    shader.function_choice_count += 1;
                                }
                            }
                            if (error == 0 && shader.function_names[Build_Shader_Stage_FRAGMENT].count == 0) error = "a shader needs `fragment_shader = function_name`";
                            parse_ok = error == 0;
                            if (!parse_ok) build_log_error(&lexer, "%s", error);

                            shaders = build_array_grow_keeping_old(lexing->arena, shaders, sizeof *shaders, shader_count, &shader_capacity);
                            shaders[shader_count] = shader;
                            shader_count += 1;
                        } break;
                        case Build_Meta_SHADER_LANGUAGE: {
                            shader_language = (Build_Shader_Language)meta_word_index;
                            shader_language_is_known = true;
                        } break;
                        case Build_Meta_SUBSYSTEM: subsystem_is_windows_from_meta = meta_word_index == 1; break;
                        case Build_Meta_COUNT: default: unreachable;
                    }
                }
            }
        }

        settings_changed = link_crt_from_meta != link_crt || subsystem_is_windows_from_meta != subsystem_is_windows;
        parse_ok = parse_ok && !source->has_undefined_name;
        reading = reading && parse_ok && !settings_changed;

        bool may_publish = kind == ';' || kind == cparse_Token_END_OK;
        if (may_publish) {
            bool declaration_has_ended = kind == ';' && bracket_depth == 0;
            bool has_enough_tokens = token_count >= published_token_count + BUILD_LEXED_TOKEN_COUNT_MIN;
            bool must_publish = declaration_has_ended && has_enough_tokens;
            if (kind == cparse_Token_END_OK) must_publish = true;
            bool shader_code_can_be_read = shader_code_count == 0 || shader_language_is_known;
            bool can_publish = parse_ok && !settings_changed && token_is_code && shader_code_can_be_read && shader_code_parenthesis_depth == 0;
            if (can_publish && must_publish) {
                published_token_count = token_count;
                lexing->snapshots[snapshot_count] = (Build_Lexed){
                    .tokens = tokens,
                    .token_sources = token_sources,
                    .macro_uses = macro_uses,
                    .marks = marks,
                    .links = links,
                    .shaders = shaders,
                    .shader_flats = shader_flats,
                    .shader_codes = shader_codes,
                    .token_count = (u32)token_count,
                    .macro_use_count = (u32)macro_use_count,
                    .mark_count = (u32)mark_count,
                    .link_count = (u32)link_count,
                    .shader_count = (u32)shader_count,
                    .shader_flat_count = (u32)shader_flat_count,
                    .shader_code_count = (u32)shader_code_count,
                    .shader_language = shader_language,
                };
                for (Build_Known_Name i = 0; i < Build_Known_Name_COUNT; i = (Build_Known_Name)((u32)i + 1)) {
                    if (known_name_identifier_indices[i] == 0) {
                        static const char *known_names[Build_Known_Name_COUNT] = {
                            [Build_Known_Name_M3] = "M3",
                            [Build_Known_Name_M4] = "M4",
                            [Build_Known_Name_V2] = "V2",
                            [Build_Known_Name_V2_I32] = "V2_i32",
                            [Build_Known_Name_V2_U32] = "V2_u32",
                            [Build_Known_Name_V3] = "V3",
                            [Build_Known_Name_V4] = "V4",
                            [Build_Known_Name_V4_I32] = "V4_i32",
                            [Build_Known_Name_V4_U32] = "V4_u32",
                            [Build_Known_Name_SHADER_INPUT] = "GPU_Shader_Input",
                            [Build_Known_Name_SHADER] = "GPU_Shader",
                            [Build_Known_Name_STRING] = "String",
                            [Build_Known_Name_TEXTURE] = "GPU_Texture_Id",
                            [Build_Known_Name_TEXTURE_UNSIGNED] = "GPU_Texture_Unsigned_Id",
                        };
                        known_name_identifier_indices[i] = cparse_identifier_index(&lexer, cparse_string_from_base_string(string_from_cstring(known_names[i])));
                    }
                }
                memcpy(lexing->snapshots[snapshot_count].known_name_identifier_indices, known_name_identifier_indices, sizeof known_name_identifier_indices);
                snapshot_count += 1;
                atomic_store_u32(&lexing->progress, snapshot_count << BUILD_PROGRESS_COUNT_SHIFT);
                thread_address_wake_all(&lexing->progress);
            }
        }
    }
    ensure(!reading);

    bool lexing_failed = parse_ok && !settings_changed && cparse_token_kind(lexer.token) != cparse_Token_END_OK;
    if (lexing_failed) {
        build_log_error(&lexer, "%S", build_cparse_error_text(lexing->arena, lexer.error));
        parse_ok = false;
    }

    bool shader_code_not_closed = parse_ok && !settings_changed && shader_code_parenthesis_depth > 0;
    if (shader_code_not_closed) {
        build_log_error_start(&lexer, shader_code_location);
        print("expected `)` to close `META(shader_code ...)`\n");
        parse_ok = false;
    }

    bool read_everything = parse_ok && !settings_changed;
    if (read_everything && meta_counts[Build_Meta_LINK_LIBC] == 0) link_crt_from_meta = lexing->link_crt_default;
    if (read_everything && meta_counts[Build_Meta_SUBSYSTEM] == 0) subsystem_is_windows_from_meta = lexing->subsystem_is_windows_default;
    settings_changed = link_crt_from_meta != link_crt || subsystem_is_windows_from_meta != subsystem_is_windows;

    if (parse_ok && settings_changed && reads_only_settings && pass_count == lexing->pass_count_max) {
        build_log_error(&lexer, "`META(link_libc)` or `META(subsystem)` is inside an `#if` that depends on it. Move it out");
        parse_ok = false;
    }

    bool compile_settings_changed = settings_changed || compiler_extra_flags.count != lexing->compiler_extra_flag_count_known;
    bool compile_started_with_other_settings = !reads_only_settings && parse_ok && compile_settings_changed;
    if (compile_started_with_other_settings) {
        build_log_error(&lexer, "a macro makes a `META(...)` that changes how the program is compiled. Write it without the macro");
        parse_ok = false;
    }

    bool shader_language_missing = !reads_only_settings && parse_ok && !settings_changed && shader_count > 0 && meta_counts[Build_Meta_SHADER_LANGUAGE] == 0;
    if (shader_language_missing) {
        build_log_error_start(&lexer, shaders[0].location);
        print("shaders need `META(shader_language = glsl/hlsl)` in the platform file\n");
        parse_ok = false;
    }

    lexing->lexer = lexer;
    lexing->compiler_extra_flags = compiler_extra_flags;
    lexing->linker_extra_flags = linker_extra_flags;
    lexing->files_to_embed = files_to_embed;
    lexing->files_to_embed_count = files_to_embed_count;
    lexing->files_to_embed_capacity = files_to_embed_capacity;
    lexing->source_files = source_files;
    lexing->source_file_count = source_file_count;
    lexing->source_file_capacity = source_file_capacity;
    lexing->tokens = tokens;
    lexing->token_sources = token_sources;
    lexing->token_capacity = token_capacity;
    lexing->link_crt_from_meta = link_crt_from_meta;
    lexing->subsystem_is_windows_from_meta = subsystem_is_windows_from_meta;
    lexing->shader_language = shader_language;
    lexing->shader_language_is_known = shader_language_is_known;
    lexing->settings_changed = settings_changed;
    lexing->parse_ok = parse_ok;
    atomic_store_u32(&lexing->progress, snapshot_count << BUILD_PROGRESS_COUNT_SHIFT | BUILD_PROGRESS_FINISHED);
    thread_address_wake_all(&lexing->progress);
    return thread_entry_finish(thread);
}

static u32 build_default_everything(Arena *scratch_arena, const char *program_name, const Build_Options *options) {
    enum {
        LANE_COUNT = 4,
        LANE_ARENA_SIZE = 32 * 1024 * 1024,
        LEXING_ARENA_SIZE = 128 * 1024 * 1024,
        PARSING_ARENA_SIZE = 128 * 1024 * 1024,
        REPORT_ARENA_SIZE = 1024 * 1024,
        SCAN_ARENA_SIZE = 16 * 1024 * 1024,
        TEXT_ARENA_SIZE = 16 * 1024 * 1024,
        REPORTS_COUNT = 1 + LANE_COUNT,
        THREAD_ARENA_COUNT = 3 + LANE_COUNT + REPORTS_COUNT + 2 * LANE_COUNT,
    };
    Arena lexing_arena = {0};
    Arena scan_arena = {0};
    Arena parsing_arena = {0};
    arena_Need thread_arena_needs[THREAD_ARENA_COUNT] = { { &lexing_arena, LEXING_ARENA_SIZE }, { &scan_arena, SCAN_ARENA_SIZE }, { &parsing_arena, PARSING_ARENA_SIZE } };
    Arena lane_arenas[LANE_COUNT] = {0};
    for (u32 i = 0; i < LANE_COUNT; i += 1) thread_arena_needs[3 + i] = (arena_Need){ &lane_arenas[i], LANE_ARENA_SIZE };
    Arena report_arenas[REPORTS_COUNT] = {0};
    for (u32 i = 0; i < REPORTS_COUNT; i += 1) thread_arena_needs[3 + LANE_COUNT + i] = (arena_Need){ &report_arenas[i], REPORT_ARENA_SIZE };
    Arena text_arenas[LANE_COUNT] = {0};
    for (u32 i = 0; i < LANE_COUNT; i += 1) thread_arena_needs[3 + LANE_COUNT + REPORTS_COUNT + i] = (arena_Need){ &text_arenas[i], TEXT_ARENA_SIZE };
    Arena text_report_arenas[LANE_COUNT] = {0};
    for (u32 i = 0; i < LANE_COUNT; i += 1) thread_arena_needs[3 + LANE_COUNT + REPORTS_COUNT + LANE_COUNT + i] = (arena_Need){ &text_report_arenas[i], REPORT_ARENA_SIZE };
    bool thread_memory_ok = arenas_grow(thread_arena_needs, THREAD_ARENA_COUNT);
    ensure(thread_memory_ok);

    Scratch scratch = scratch_begin(scratch_arena);

    u64 argument_count = 0;
    const char **arguments = os_get_arguments(scratch.arena, &argument_count);

    #if BASE_OS == BASE_OS_WINDOWS || BASE_OS == BASE_OS_LINUX
    {
        char executable_path[4096] = {0};
        bool executable_path_ok = fs_executable_path(executable_path, sizeof executable_path);
        String_Cut executable_path_parts = string_cut_last(string_from_cstring(executable_path), FS_PATH_SEPARATOR);
        String executable_folder = executable_path_parts.head;

        const char *build_source_path = cstring_print(scratch.arena, "%S%cbuild.c", executable_folder, FS_PATH_SEPARATOR);
        const char *base_folder_path = cstring_print(scratch.arena, "%S%csrc%cbase", executable_folder, FS_PATH_SEPARATOR, FS_PATH_SEPARATOR);

        fs_File_Info executable_info = {0};
        bool executable_info_ok = executable_path_ok && fs_file_info(executable_path, &executable_info);

        fs_File_Info build_source_info = {0};
        bool build_source_ok = executable_info_ok && fs_file_info(build_source_path, &build_source_info);
        u64 newest_source_time = build_source_info.modification_time;
        const char *newest_source_path = build_source_path;

        bool base_folder_ok = false;
        if (build_source_ok) {
            fs_Folder_Iterator it = fs_folder_iterator(base_folder_path, fs_Folder_Iterator_Flag_RECURSIVE);
            for (u32 entry_number = 0; entry_number < BUILD_FOLDER_ENTRY_COUNT_MAX && fs_folder_iterate(&it); entry_number += 1) {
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
        if (!out_of_date) {
            print("info: reusing '%s'\n", executable_path);
        } else {
            print("info: rebuilding '%s' because '%s' is newer\n", executable_path, newest_source_path);

            String executable_name = executable_path_parts.tail;
            String_Cut executable_name_parts = string_cut_last(executable_name, '.');
            const char *executable_folder_cstring = cstring_from_string(scratch.arena, executable_folder);
            const char *old_executable_path = cstring_print(scratch.arena, "%S%c%S.old.%S", executable_folder, FS_PATH_SEPARATOR, executable_name_parts.head, executable_name_parts.tail);

            bool renamed = fs_rename(executable_path, old_executable_path);
            if (!renamed) log_error("can't rename '%s' to '%s'", executable_path, old_executable_path);

            const char *compile[] = {
                #if BASE_OS == BASE_OS_WINDOWS
                    "cl", "-nologo", "-FC", "-diagnostics:column", "-std:c11", "-Oi", "build.c", "-Z7", "-MTd", "-DBUILD_DEBUG", "-DWINDOWS_SUBSYSTEM=WINDOWS_SUBSYSTEM_CONSOLE", "-Isrc",
                    "-link", "-subsystem:console", "-incremental:no", "-entry:entrypoint", "Kernel32.lib", "Ntdll.lib", "Synchronization.lib", cstring_print(scratch.arena, "-Fe:%S", executable_name),
                #else
                    "cc", "-std=c11", "-nostdinc", "-g", "-ffunction-sections", "-DBUILD_DEBUG", "-Isrc", "build.c", "-Wl,--gc-sections", "-o", cstring_from_string(scratch.arena, executable_name),
                #endif
                0,
            };
            const char *compile_with_tcc[] = { "tcc", "-std=c11", "-nostdinc", "-g", "-DBUILD_DEBUG", "-Isrc", "build.c", "-o", cstring_from_string(scratch.arena, executable_name), 0 };
            bool uses_tcc = false;
            if (BASE_OS == BASE_OS_LINUX) {
                const char *query[] = { "tcc", "-dumpversion", 0 };
                uses_tcc = os_process_run(scratch.arena, query, 0, OS_Process_Flag_CAPTURE_OUTPUT | OS_Process_Flag_CAPTURE_ERRORS).exit_code == 0;
            }

            OS_Process_Flags compile_flags = OS_Process_Flag_PRINT_COMMAND_BEFORE_RUNNING | OS_Process_Flag_PRINT_EXIT_CODE | OS_Process_Flag_PRINT_EXECUTION_TIME;
            u32 rebuild_exit_code = renamed ? os_process_run(scratch.arena, uses_tcc ? compile_with_tcc : compile, executable_folder_cstring, compile_flags).exit_code : 1;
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
                u64 rerun_argument_count = argument_count;
                for (u64 i = 1; i < rerun_argument_count; i += 1) rerun_arguments[i] = arguments[i];
                rebuild_exit_code = os_process_run(scratch.arena, rerun_arguments, 0, 0).exit_code;
            }

            os_exit((int)rebuild_exit_code);
        }
    }
    #else
    {
        (void)arguments;
        (void)argument_count;
    }
    #endif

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

    Build_Compiler compiler = Build_Compiler_COUNT;
    Build_Mode build_mode = Build_Mode_DEBUG;
    bool is_single_threaded = false;
    for (u64 i = 0; i < argument_count; i += 1) {
        if (cstring_equals(arguments[i], "clang")) compiler = Build_Compiler_CLANG;
        if (cstring_equals(arguments[i], "gcc")) compiler = Build_Compiler_GCC;
        if (cstring_equals(arguments[i], "tcc")) compiler = Build_Compiler_TCC;
        if (cstring_equals(arguments[i], "msvc")) compiler = Build_Compiler_MSVC;
        if (cstring_equals(arguments[i], "release")) build_mode = Build_Mode_RELEASE;
        if (cstring_equals(arguments[i], "single_thread")) is_single_threaded = true;
    }

    bool compiler_is_chosen = compiler != Build_Compiler_COUNT;
    bool tcc_may_be_default = !compiler_is_chosen && target_os == BASE_OS_LINUX && build_mode == Build_Mode_DEBUG;
    const char *tcc_version_macro = 0;
    if (tcc_may_be_default || compiler == Build_Compiler_TCC) {
        const char *query[] = { "tcc", "-dumpversion", 0 };
        OS_Process_Result result = os_process_run(scratch.arena, query, 0, OS_Process_Flag_CAPTURE_OUTPUT | OS_Process_Flag_CAPTURE_ERRORS);
        enum { TCC_VERSION_PART_COUNT = 3 };
        i64 version = 0;
        String version_left = result.output;
        for (u32 i = 0; i < TCC_VERSION_PART_COUNT; i += 1) {
            u64 digit_count = 0;
            while (digit_count < version_left.count && version_left.data[digit_count] >= '0' && version_left.data[digit_count] <= '9') digit_count += 1;
            version = version * 100 + int_from_string_base(string_range(version_left, 0, digit_count), 10);
            version_left = string_range(version_left, MIN(digit_count + 1, version_left.count), version_left.count);
        }
        bool tcc_is_on_path = result.exit_code == 0 && version > 0;
        if (tcc_is_on_path) tcc_version_macro = cstring_print(scratch.arena, "%lld", version);
        if (!tcc_is_on_path && compiler_is_chosen) {
            log_error("can't get the version of tcc; is it on PATH?");
            os_exit(1);
        }
    }
    if (!compiler_is_chosen) {
        static const Build_Compiler build_default_compiler[BASE_OS_COUNT] = {
            [BASE_OS_WINDOWS]       = Build_Compiler_MSVC,
            [BASE_OS_MACOS]         = Build_Compiler_CLANG,
            [BASE_OS_IOS_DEVICE]    = Build_Compiler_CLANG,
            [BASE_OS_IOS_SIMULATOR] = Build_Compiler_CLANG,
            [BASE_OS_LINUX]         = Build_Compiler_GCC,
            [BASE_OS_WASM]          = Build_Compiler_CLANG,
        };
        compiler = tcc_version_macro != 0 ? Build_Compiler_TCC : build_default_compiler[target_os];
    }

    if (compiler == Build_Compiler_TCC && build_mode == Build_Mode_RELEASE) {
        log_error("tcc does not optimise; use gcc or clang for release");
        os_exit(1);
    }

    bool compiler_supports_target = true;
    if (compiler == Build_Compiler_MSVC) compiler_supports_target = target_os == BASE_OS_WINDOWS;
    if (compiler == Build_Compiler_GCC || compiler == Build_Compiler_TCC) compiler_supports_target = target_os == BASE_OS_LINUX;
    if (!compiler_supports_target) {
        static const char *build_compiler_name[Build_Compiler_COUNT] = {
            [Build_Compiler_MSVC] = "msvc",
            [Build_Compiler_CLANG] = "clang",
            [Build_Compiler_GCC] = "gcc",
            [Build_Compiler_TCC] = "tcc",
        };
        log_error("%s can only build for %s; use clang", build_compiler_name[compiler], compiler == Build_Compiler_MSVC ? "windows" : "linux");
        os_exit(1);
    }

    String gcc_major_version = {0};
    bool gcc_has_feature_macros = false;
    if (compiler == Build_Compiler_GCC) {
        const char *query[] = { "gcc", "-dumpversion", 0 };
        OS_Process_Result result = os_process_run(scratch.arena, query, 0, OS_Process_Flag_CAPTURE_OUTPUT);
        u64 digit_count = 0;
        while (digit_count < result.output.count && result.output.data[digit_count] >= '0' && result.output.data[digit_count] <= '9') digit_count += 1;
        gcc_major_version = string_range(result.output, 0, digit_count);
        bool version_ok = result.exit_code == 0 && digit_count > 0;
        if (!version_ok) {
            log_error("can't get the version of gcc; is it on PATH?");
            os_exit(1);
        }

        enum { GCC_VERSION_WITH_HAS_FEATURE = 14 };
        gcc_has_feature_macros = int_from_string_base(gcc_major_version, 10) >= GCC_VERSION_WITH_HAS_FEATURE;
    }

    const char *build_folder = "build";
    bool build_folder_ok = fs_exists(build_folder);
    if (!build_folder_ok) {
        build_folder_ok = fs_make_folder(build_folder);
        if (!build_folder_ok) log_error("can't create folder '%s'", build_folder);
    }

    bool ok = false;
    String code = os_read_entire_file(scratch.arena, &c_file_path[3], &ok);
    assert(ok);

    const char *icon_path = cstring_print(scratch.arena, "%sbase%cplaceholder_app_icon.svg", &source_folder[3], path_separator);
    if (options != 0 && options->icon_path != 0) icon_path = options->icon_path;
    bool icon_ok = false;
    String icon_svg = os_read_entire_file(scratch.arena, icon_path, &icon_ok);
    if (!icon_ok) {
        log_error("can't read icon '%s'", icon_path);
        os_exit(1);
    }

    _Static_assert(CPARSE_BUFFER_COUNT_MAX <= 1 << 16, "buffer index must fit in u16");

    Build_Source source = { .arena = &lexing_arena, .files = arena_make(&lexing_arena, 1, Build_Source_File), .file_capacity = 1 };
    source.folders[0] = cstring_print(scratch.arena, "deps%c", path_separator);
    source.folders[1] = &source_folder[3];
    source.folders[2] = "";
    source.folder_count = 3;
    source.writes_checks = true;
    source.has_clang_folders = compiler == Build_Compiler_CLANG;
    source.has_windows_folders = target_os == BASE_OS_WINDOWS;

    enum { BUILD_PASS_COUNT_MAX = 4 };
    f64 time_at_parse_start = time_relative_timestamp();

    void *lexer_memory = arena_make_(scratch.arena, CPARSE_MEMORY_SIZE_DEFAULT / sizeof(u64), sizeof(u64), false);

    Build_Lexing *lexing = arena_make(scratch.arena, 1, Build_Lexing);
    lexing->arena = &lexing_arena;
    lexing->source = &source;
    lexing->target_os = target_os;
    lexing->snapshots = arena_make_(&lexing_arena, BUILD_LEXED_COUNT_MAX, sizeof(Build_Lexed), false);
    Build_Shader *shaders = 0;
    u64 shader_count = 0;
    Build_Arguments link_libraries = {0};
    Build_Shader_Language shader_language = 0;
    u64 shader_reached_count = 0;
    bool link_crt_default = !!(target_os & BASE_OS_ANY_APPLE);
    bool link_crt = link_crt_default;
    bool subsystem_is_windows_default = true;
    bool subsystem_is_windows = subsystem_is_windows_default;
    static const char *build_object_extension[BASE_OS_COUNT] = {
        [BASE_OS_WINDOWS]       = "obj",
        [BASE_OS_MACOS]         = "o",
        [BASE_OS_IOS_DEVICE]    = "o",
        [BASE_OS_IOS_SIMULATOR] = "o",
        [BASE_OS_LINUX]         = "o",
        [BASE_OS_WASM]          = "o",
    };
    const char *object_extension = build_object_extension[target_os];
    const char *main_object_path = cstring_print(scratch.arena, "main.%s", object_extension);
    OS_Process_Flags process_flags =
        OS_Process_Flag_PRINT_COMMAND_BEFORE_RUNNING |
        OS_Process_Flag_PRINT_EXIT_CODE |
        OS_Process_Flag_PRINT_EXECUTION_TIME;

    OS_Process compile_process = {0};
    bool settings_are_known = false;
    u32 pass_count = 0;
    bool parse_ok = build_folder_ok;
    bool parsing = parse_ok;
    while (parsing && pass_count <= BUILD_PASS_COUNT_MAX) {
        pass_count += 1;

        bool reads_only_settings = !settings_are_known;
        if (!reads_only_settings) time_at_parse_start = time_relative_timestamp();
        source.writes_checks = reads_only_settings;
        lexing->reads_only_settings = reads_only_settings;
        lexing->compiler_extra_flag_count_known = lexing->compiler_extra_flags.count;
        lexing->compiler_extra_flags = (Build_Arguments){0};
        lexing->linker_extra_flags = (Build_Arguments){0};
        lexing->files_to_embed_count = 0;
        shaders = 0;
        shader_count = 0;
        u8 arch = BASE_ARCH;
        if (target_os == BASE_OS_WASM) arch = BASE_ARCH_WASM32;
        if (target_os == BASE_OS_IOS_DEVICE) arch = BASE_ARCH_ARM64;
        bool is_x64 = arch == BASE_ARCH_X86_64;
        bool is_arm64 = arch == BASE_ARCH_ARM64;
        bool is_windows = target_os == BASE_OS_WINDOWS;
        bool is_wasm = target_os == BASE_OS_WASM;
        bool is_apple = !!(target_os & BASE_OS_ANY_APPLE);
        bool is_linux = target_os == BASE_OS_LINUX;
        bool is_clang = compiler == Build_Compiler_CLANG;
        bool is_gcc = compiler == Build_Compiler_GCC;
        bool is_gnu = is_clang || is_gcc;
        bool is_tcc = compiler == Build_Compiler_TCC;
        bool is_gnu_or_tcc = is_gnu || is_tcc;
        bool is_msvc = compiler == Build_Compiler_MSVC;
        bool has_feature_macros = is_clang || gcc_has_feature_macros;
        bool use_asan = link_crt && build_mode == Build_Mode_DEBUG;

        #define BUILD_VALUE_AS_STRING(value) STRINGIFY(value)
        Build_Compiler_Answer compiler_answers[] = {
            { true, "BUILD_DEBUG", 0, build_mode == Build_Mode_DEBUG ? "1" : "0" },
            { true, "BUILD_HAS_METAPROGRAM", 0, "1" },
            { true, "LINK_CRT", 0, link_crt ? "1" : "0" },

            { is_windows, "_WIN32", 0, "1" },
            { is_windows, "_WIN64", 0, "1" },
            { is_windows, "_MSC_VER", 0, BUILD_VALUE_AS_STRING(_MSC_VER) },
            { is_windows && is_x64, "_M_X64", 0, "100" },
            { is_windows && is_x64, "_M_AMD64", 0, "100" },
            { is_windows && is_arm64, "_M_ARM64", 0, "1" },
            { !is_msvc && !is_windows, "__STDC__", 0, "1" },
            { true, "__STDC_VERSION__", 0, "201112L" },
            { is_clang, "__clang__", 0, "1" },
            { is_clang && !is_windows, "__GNUC__", 0, "4" },
            { is_gcc, "__GNUC__", 0, cstring_from_string(scratch.arena, gcc_major_version) },
            { is_gnu_or_tcc && is_x64, "__x86_64__", 0, "1" },
            { is_tcc, "__TINYC__", 0, tcc_version_macro },
            { is_gnu && is_arm64, "__aarch64__", 0, "1" },
            { is_wasm, "__wasm__", 0, "1" },
            { is_wasm, "__wasm32__", 0, "1" },
            { is_wasm, "__wasm_simd128__", 0, "1" },
            { is_wasm && !is_single_threaded, "__wasm_atomics__", 0, "1" },
            { is_gnu && is_x64, "__SSE__", 0, "1" },
            { is_gnu && is_x64, "__SSE2__", 0, "1" },
            { is_gnu && is_arm64, "__ARM_NEON", 0, "1" },
            { is_clang && is_windows, "__LDBL_MANT_DIG__", 0, "53" },
            { is_linux && is_gnu && is_x64, "__LDBL_MANT_DIG__", 0, "64" },
            { is_gcc && is_x64, "__DEC64_MANT_DIG__", 0, "16" },
            { is_gcc && is_x64, "__DECIMAL_BID_FORMAT__", 0, "1" },
            { is_wasm, "__LDBL_MANT_DIG__", 0, "113" },
            { is_windows, "_MSC_EXTENSIONS", 0, "1" },
            { is_windows, "_MSC_FULL_VER", 0, BUILD_VALUE_AS_STRING(_MSC_FULL_VER) },
            { is_windows, "_INTEGRAL_MAX_BITS", 0, "64" },
            { is_clang && is_windows, "_MSVC_CONSTEXPR_ATTRIBUTE", 0, "1" },
            { is_gnu && !is_windows, "__STRICT_ANSI__", 0, "1" },
            { is_gnu_or_tcc, "__STDC_HOSTED__", 0, "1" },
            { is_gnu, "__INT_WIDTH__", 0, "32" },
            { is_gnu, "__SHRT_WIDTH__", 0, "16" },
            { is_gnu, "defined", "__INT8_TYPE__", "1" },
            { is_gnu, "defined", "__INT16_TYPE__", "1" },
            { is_gnu_or_tcc, "defined", "__INT32_TYPE__", "1" },
            { is_gnu_or_tcc, "defined", "__INT64_TYPE__", "1" },
            { is_clang && is_windows, "__WCHAR_MAX__", 0, "65535" },
            { is_wasm, "__WCHAR_MAX__", 0, "2147483647" },
            { is_clang && is_windows, "__WINT_UNSIGNED__", 0, "1" },
            { is_gnu && is_x64, "__MMX__", 0, "1" },
            { is_gnu && is_x64, "__FXSR__", 0, "1" },
            { is_gnu, "__has_builtin", "__builtin_offsetof", "1" },
            { is_gnu, "__has_builtin", "__builtin_nanf", "1" },
            { has_feature_macros, "__has_extension", "gnu_asm", "1" },
            { is_apple, "__APPLE__", 0, "1" },
            { is_apple, "__MACH__", 0, "1" },
            { is_linux, "__linux__", 0, "1" },
            { is_linux && is_gnu, "__gnu_linux__", 0, "1" },
            { is_msvc, "_MT", 0, "1" },
            { is_msvc && build_mode == Build_Mode_DEBUG, "_DEBUG", 0, "1" },
            { is_msvc && use_asan, "__SANITIZE_ADDRESS__", 0, "1" },

            { is_gnu_or_tcc, "defined", "__has_attribute", "1" },
            { is_gnu_or_tcc, "defined", "__has_builtin", "1" },
            { has_feature_macros || is_tcc, "defined", "__has_feature", "1" },
            { true, "defined", "__has_include", "1" },
            { has_feature_macros && use_asan, "__has_feature", "address_sanitizer", "1" },
            { is_gnu, "__has_attribute", "always_inline", "1" },
            { is_clang, "__has_attribute", "fallthrough", "1" },
            { is_gcc, "__has_attribute", "fallthrough", "202311" },
            { is_gnu, "__has_attribute", "noinline", "1" },
            { is_apple, "__has_builtin", "__is_target_os", "1" },
            { is_apple, "__has_builtin", "__is_target_environment", "1" },
            { !!(target_os & BASE_OS_ANY_IOS), "__is_target_os", "ios", "1" },
            { target_os == BASE_OS_IOS_SIMULATOR, "__is_target_environment", "simulator", "1" },
        };
        #undef BUILD_VALUE_AS_STRING

        source.compiler_answers = compiler_answers;
        source.compiler_answer_count = COUNT_OF(compiler_answers);
        source.generated_code = (String_Builder){0};

        String_Builder predefines = {0};
        for (u64 i = 0; i < COUNT_OF(compiler_answers); i += 1) {
            Build_Compiler_Answer answer = compiler_answers[i];
            bool is_macro = answer.applies && answer.argument == 0;
            if (is_macro) {
                string_builder_print(scratch.arena, &predefines, "#define %s %s\n", answer.name, answer.value);
                string_builder_print(source.arena, &source.generated_code, "#if !defined(%s) || %s != %s\n    #error the metaprogram thinks `%s` is defined as %s\n#endif\n", answer.name, answer.name, answer.value, answer.name, answer.value);
            }
        }
        string_builder_print(scratch.arena, &predefines, "#define BASE_APP_NAME \"%s\"\n", program_name);
        if (is_windows) string_builder_print(scratch.arena, &predefines, "#define WINDOWS_SUBSYSTEM %s\n", subsystem_is_windows ? "WINDOWS_SUBSYSTEM_WINDOWS" : "WINDOWS_SUBSYSTEM_CONSOLE");
        if (is_gnu_or_tcc) {
            char *size_type = is_windows ? "unsigned long long" : "unsigned long";
            string_builder_print(scratch.arena, &predefines, "#define __SIZE_TYPE__ %s\n", size_type);
            string_builder_print(source.arena, &source.generated_code, "_Static_assert(__builtin_types_compatible_p(__SIZE_TYPE__, %s), \"the metaprogram thinks `__SIZE_TYPE__` is `%s`\");\n", size_type, size_type);
        }
        string_builder_print(scratch.arena, &predefines, "#define META META\n");

        lexing->source_files = arena_array_reserve(&lexing_arena, lexing->source_files, 0, &lexing->source_file_capacity, 1);
        lexing->source_files[0] = code;
        lexing->source_file_count = 1;

        cparse_Lexer lexer = cparse_init(cparse_string_from_base_string(string_from_cstring(&c_file_path[3])), cparse_string_from_base_string(code), lexer_memory, CPARSE_MEMORY_SIZE_DEFAULT, 0);
        lexer.answer_user_data = &source;
        parse_ok = cparse_push_file(&lexer, cparse_string_from_base_string(S("<predefined>")), cparse_string_from_base_string((String){ .data = predefines.data, .count = predefines.count }));

        lexing->lexer = lexer;
        lexing->read_lexer = &lexer;
        lexing->pass_count = pass_count;
        lexing->pass_count_max = BUILD_PASS_COUNT_MAX;
        lexing->link_crt = link_crt;
        lexing->link_crt_default = link_crt_default;
        lexing->link_crt_from_meta = link_crt;
        lexing->subsystem_is_windows = subsystem_is_windows;
        lexing->subsystem_is_windows_default = subsystem_is_windows_default;
        lexing->subsystem_is_windows_from_meta = subsystem_is_windows;
        lexing->parse_ok = parse_ok;
        lexing->progress = 0;
        bool *rules_apply_from_buffer_index = lexing->rules_apply_from_buffer_index;
        u32 first_buffer_count = lexer.buffer_count;
        for (u32 i = 0; i < first_buffer_count; i += 1) rules_apply_from_buffer_index[i] = build_rules_apply(base_string_from_cparse_string(lexer.paths[i]));
        cparse_Identifier *read_identifiers = arena_make(&lexing_arena, lexer.identifier_capacity, cparse_Identifier);
        memcpy(read_identifiers, lexer.identifiers, lexer.identifier_capacity * sizeof(cparse_Identifier));
        lexer.identifiers = read_identifiers;

        if (reads_only_settings) {
            (void)build_lex(&(Thread){ .data = lexing });
            parse_ok = lexing->parse_ok;
            settings_are_known = parse_ok && !lexing->settings_changed;
            if (settings_are_known) parse_ok = os_write_entire_file(cstring_print(scratch.arena, "%s/meta.generated.c", build_folder), source.generated_code.data, source.generated_code.count);

            bool can_compile = settings_are_known && parse_ok;
            if (can_compile) {
                print("Reading settings took %.2lf seconds.\n", time_seconds_between_relative_timestamps(time_at_parse_start, time_relative_timestamp()));

                // TODO(felix): should be handled by metaprogram
                const char *include_paths[] = {
                    cstring_print(scratch.arena, "-I%s", dependency_folder),
                    cstring_print(scratch.arena, "-I%s", source_folder),
                    cstring_print(scratch.arena, "-I..%c", path_separator),
                    0,
                };

                Build_Arguments compile = {0};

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
                    [Build_Compiler_GCC] = {
                        "gcc",
                        "-c",
                        "-std=c11",
                        "-fmax-errors=1",
                        "-pedantic",
                        "-fno-strict-aliasing",
                        0,
                    },
                    [Build_Compiler_TCC] = {
                        "tcc",
                        "-c",
                        "-std=c11",
                        0,
                    },
                };
                build_push_arguments(&compile, build_compiler_initial_command[compiler]);

                build_push_arguments(&compile, lexing->compiler_extra_flags.items);

                // TODO(felix): should be handled by reading META() annotations
                if (target_os == BASE_OS_WASM) {
                    assert(compiler == Build_Compiler_CLANG);

                    const char *clang_wasm_flags[BUILD_FLAGS_MAX] = {
                        "--target=wasm32",
                        "-msimd128",
                        "-mbulk-memory",
                        0,
                    };

                    build_push_arguments(&compile, clang_wasm_flags);
                    if (!is_single_threaded) build_push_argument(&compile, "-matomics");
                }

                if (target_os == BASE_OS_LINUX) {
                    build_push_argument(&compile, "-nostdinc");
                    if (compiler == Build_Compiler_CLANG) build_push_argument(&compile, "-Wno-unused-command-line-argument");
                }

                build_push_arguments(&compile, include_paths);
                build_push_argument(&compile, link_crt ? "-DLINK_CRT=1" : "-DLINK_CRT=0");
                build_push_argument(&compile, cstring_print(scratch.arena, "-DBASE_APP_NAME=\"%s\"", program_name));
                if (target_os == BASE_OS_WINDOWS) {
                    build_push_argument(&compile, subsystem_is_windows ? "-DWINDOWS_SUBSYSTEM=WINDOWS_SUBSYSTEM_WINDOWS" : "-DWINDOWS_SUBSYSTEM=WINDOWS_SUBSYSTEM_CONSOLE");
                }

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
                    [Build_Compiler_GCC] = {
                        "-Wall",
                        "-Werror",
                        "-Wextra",
                        "-Wshadow",
                        "-Wconversion",
                        "-Wswitch-default",
                        "-Wundef",
                        "-Wshift-overflow",
                        0,
                    },
                    [Build_Compiler_TCC] = { "-Wall", "-Werror", 0 },
                };

                build_push_arguments(&compile, build_compiler_extra_errors[compiler]);
                static const char *build_compiler_disabled_errors[Build_Compiler_COUNT][BUILD_FLAGS_MAX] = {
                    [Build_Compiler_MSVC] = {
                        "-wd4127", // conditional expression is constant
                        "-wd4210", // function declared inside a function
                    },
                    [Build_Compiler_CLANG] = {
                        "-Wno-dollar-in-identifier-extension", // for raddbg_type_view
                        "-Wno-unused-function",
                        "-Wno-assume",
                        "-Wno-deprecated-declarations",
                        "-Wno-overlength-strings",
                    },
                    [Build_Compiler_GCC] = {
                        "-Wno-unused-function",
                        "-Wno-missing-braces",
                        "-Wno-deprecated-declarations",
                        "-Wno-overlength-strings",
                    },
                    [Build_Compiler_TCC] = { 0 },
                };
                build_push_arguments(&compile, build_compiler_disabled_errors[compiler]);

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
                        [Build_Compiler_GCC] = {
                            "-g3",
                            "-ffunction-sections",
                            "-fsanitize=undefined",
                            "-fsanitize-trap",
                            "-O0",
                            0,
                        },
                        [Build_Compiler_TCC] = { "-g", 0 },
                    },
                    [Build_Mode_RELEASE] = {
                        [Build_Compiler_MSVC]  = { "-MT", "-O2", 0 },
                        [Build_Compiler_CLANG] = { "-O3", 0 },
                        [Build_Compiler_GCC]   = { "-O3", 0 },
                        [Build_Compiler_TCC]   = { 0 },
                    },
                };
                build_push_arguments(&compile, build_compiler_mode_flags[build_mode][compiler]);
                build_push_argument(&compile, build_mode == Build_Mode_DEBUG ? "-DBUILD_DEBUG=1" : "-DBUILD_DEBUG=0");
                build_push_argument(&compile, "-DBUILD_HAS_METAPROGRAM=1");
                if (use_asan) build_push_argument(&compile, "-fsanitize=address");
                if (!is_msvc) build_push_argument(&compile, "-include");
                build_push_argument(&compile, is_msvc ? "-FIbuild/meta.generated.c" : "build/meta.generated.c");

                bool delete_pdb_first_because_msvc_incremental_is_broken = (target_os == BASE_OS_WINDOWS && compiler == Build_Compiler_MSVC);
                if (delete_pdb_first_because_msvc_incremental_is_broken) {
                    String object_path = string_from_cstring(main_object_path);
                    String object_basename = string_cut_last(object_path, '.').head;
                    object_basename = string_cut_last(object_basename, path_separator).tail;

                    const char *pdb_file = cstring_print(scratch.arena, "%S.pdb", object_basename);
                    if (fs_exists(pdb_file)) {
                        bool pdb_ok = fs_remove_file(pdb_file);
                        if (!pdb_ok) log_internal("warning: can't delete the old PDB '%s'", pdb_file);
                    }
                }

                build_push_argument(&compile, c_file_path);

                static const char *build_compiler_out[Build_Compiler_COUNT] = {
                    [Build_Compiler_MSVC] = "-Fo:",
                    [Build_Compiler_CLANG] = "-o",
                    [Build_Compiler_GCC] = "-o",
                    [Build_Compiler_TCC] = "-o",
                };
                const char *output = cstring_print(scratch.arena, "%s%s", build_compiler_out[compiler], main_object_path);
                build_push_argument(&compile, output);

                compile_process = os_process_start(scratch.arena, compile.items, build_folder, process_flags | OS_Process_Flag_CAPTURE_OUTPUT | OS_Process_Flag_CAPTURE_ERRORS);
                parse_ok = compile_process.is_started;
            }
        }

        bool parses = parse_ok && !reads_only_settings;
        Thread lexing_thread = { .data = lexing };
        bool lexing_is_on_thread = parses && thread_start(&lexing_thread, build_lex, lexing);
        bool must_lex_here = parses && !lexing_is_on_thread;
        if (must_lex_here) (void)build_lex(&(Thread){ .data = lexing });

        if (parses) {
            enum { NODE_CAPACITY = 128 * 1024 };
            void *symbols_memory = arena_make_(scratch.arena, BUILD_SYMBOLS_MEMORY_SIZE / sizeof(u64), sizeof(u64), false);
            arena_clear(&parsing_arena);
            bool target_is_windows = target_os == BASE_OS_WINDOWS;
            bool long_is_32_bit = target_is_windows || target_os == BASE_OS_WASM;
            bool is_apple_arm64 = is_apple && is_arm64;
            cparse_Target target = {
                .long_size = long_is_32_bit ? 4 : 8,
                .long_double_size = target_is_windows || is_apple_arm64 ? 8 : 16,
                .pointer_size = target_os == BASE_OS_WASM ? 4 : 8,
                .size_type = target_is_windows ? cparse_Node_LONG_LONG_UNSIGNED : cparse_Node_LONG_UNSIGNED,
                .wide_character_type = target_is_windows ? cparse_Node_SHORT_UNSIGNED : cparse_Node_INT,
                .enums_are_always_int = target_is_windows,
                .long_long_literals_are_always_signed = target_is_windows,
            };
            Build_Parsing declaration_parsing = {
                .arena = &parsing_arena,
                .lexing = lexing,
                .symbols = cparse_symbols_init(&lexer, NODE_CAPACITY, symbols_memory, BUILD_SYMBOLS_MEMORY_SIZE, target),
                .parser = {
                    .lexer = &lexer,
                    .nodes = arena_make(&parsing_arena, NODE_CAPACITY, cparse_Node),
                    .node_capacity = NODE_CAPACITY,
                },
                .snapshots = arena_make(&parsing_arena, BUILD_PARSED_COUNT_MAX, Build_Parsed),
            };
            declaration_parsing.parser.symbols = &declaration_parsing.symbols;
            cparse_Symbols symbols = build_declaration_reader_symbols(scratch.arena, &lexer, &declaration_parsing.symbols);
            Thread parsing_thread = { .data = &declaration_parsing };
            bool parsing_is_on_thread = thread_start(&parsing_thread, build_parse, &declaration_parsing);
            if (!parsing_is_on_thread) (void)build_parse(&(Thread){ .data = &declaration_parsing });

            typedef struct {
                u32 from_identifier_index;
                u32 to_identifier_index;
                u32 token_index;
                bool is_removed;
            } Build_Call;

            typedef struct {
                u32 from_identifier_index;
                u32 to_identifier_index;
            } Build_Mention;

            Build_Global *globals = arena_make(scratch.arena, 1, Build_Global);
            u32 *global_index_from_identifier_index = arena_make(scratch.arena, lexer.identifier_capacity, u32);

            typedef struct {
                u32 identifier_index;
                u32 value_max;
                u64 characters[2];
                bool is_enum;
                bool is_bit_set;
            } Build_Number_Type;

            Build_Number_Type *number_types = arena_make(scratch.arena, BUILD_NUMBER_TYPE_FIRST_DISTINCT, Build_Number_Type);
            u16 *number_type_index_from_identifier_index = arena_make(scratch.arena, lexer.identifier_capacity, u16);

            typedef struct {
                u16 number_type_index;
                u16 inner_index_types_index;
            } Build_Index_Types;

            enum { INDEX_TYPES_NONE = 0, INDEX_TYPES_CALLED_BEFORE_KNOWN, INDEX_TYPES_FIRST };
            Build_Index_Types *index_types = arena_make(scratch.arena, INDEX_TYPES_FIRST, Build_Index_Types);
            u16 *index_types_index_from_field_index = arena_make(scratch.arena, symbols.field_capacity, u16);
            u16 *number_type_or_index_types_index_from_symbol_index = arena_make(scratch.arena, symbols.symbol_capacity, u16);
            bool *is_called_by_os_from_identifier_index = arena_make(scratch.arena, lexer.identifier_capacity, bool);

            typedef struct {
                u32 function_symbol_index;
                u32 parameter_index;
                u32 index_types_index;
            } Build_Parameter_Index_Types;

            typedef struct {
                u16 number_type_index;
                u16 index_types_index;
            } Build_Node_Number;
            Build_Node_Number *number_from_node_index = arena_make_(scratch.arena, NODE_CAPACITY, sizeof(Build_Node_Number), false);

            typedef struct {
                u32 node_index;
                u32 number_type_index;
                u32 type_index;
            } Build_Conversion;

            typedef struct {
                u32 identifier_index;
                u32 token_index;
                bool is_allowed;
            } Build_Function_Name;

            typedef struct {
                u32 node_index;
                u32 type_index;
                u32 index_types_index;
                u32 variable_identifier_index;
            } Build_List;

            u16 *number_type_index_from_switch_depth = arena_make(scratch.arena, CPARSE_PARSER_DEPTH_MAX, u16);

            typedef struct {
                String head;
                String parameters;
                String body;
                String main_parameters;
                String main_values;
                String return_type_name;
                String parameter_type_names[Build_Shader_Parameter_COUNT];
                bool is_function;
                bool has_texture;
                u32 token_index;
                u32 type_index;
                u32 first_use_index;
                u32 use_count;
                u32 use_count_of_parameters;
                u32 parameter_type_indices[Build_Shader_Parameter_COUNT];
                u32 return_type_index;
                u32 function_type_index;
                u32 uv_token_index;
                u32 arguments_whole_token_index;
                u32 parameter_unknown_token_index;
            } Build_Shader_Definition;

            Build_Shader_Definition *shader_definitions = arena_make(scratch.arena, 1, Build_Shader_Definition);

            u32 *shader_definition_index_from_identifier_index = arena_make(scratch.arena, lexer.identifier_capacity, u32);

            arena_clear(&scan_arena);
            Build_Text_Rules text_rules = {0};
            Build_Reports text_reports[LANE_COUNT] = {0};
            Build_Text_Rules_Lane text_rules_lanes[LANE_COUNT] = {0};
            for (u32 i = 0; i < LANE_COUNT; i += 1) {
                arena_clear(&text_arenas[i]);
                arena_clear(&text_report_arenas[i]);
                text_reports[i].arena = &text_report_arenas[i];
                text_rules_lanes[i] = (Build_Text_Rules_Lane){ .rules = &text_rules, .arena = &text_arenas[i], .reports = &text_reports[i] };
            }
            Build_Source_Scan source_scan = { .arena = &scan_arena, .lexing = lexing, .text_rules_lanes = text_rules_lanes, .text_rules_lane_count = LANE_COUNT };
            Thread source_scan_thread = {0};
            bool source_scan_is_on_thread = thread_start(&source_scan_thread, build_source_scan, &source_scan);
            if (!source_scan_is_on_thread) (void)build_source_scan(&(Thread){ .data = &source_scan });

            Build_Reports reports[REPORTS_COUNT] = {0};
            for (u32 i = 0; i < REPORTS_COUNT; i += 1) {
                arena_clear(&report_arenas[i]);
                reports[i].arena = &report_arenas[i];
            }
            Build_Function_Rules function_rules = {
                .parsing = &declaration_parsing,
                .symbols_before_parsing = symbols,
                .rules_apply_from_buffer_index = rules_apply_from_buffer_index,
            };
            Build_Function_Rules_Lane function_rules_lanes[LANE_COUNT] = {0};
            for (u32 i = 0; i < LANE_COUNT; i += 1) {
                Build_Function_Rules_Lane *lane = &function_rules_lanes[i];
                lane->rules = &function_rules;
                arena_clear(&lane_arenas[i]);
                lane->arena = &lane_arenas[i];
                lane->reports = &reports[1 + i];
                lane->is_on_thread = thread_start(&lane->thread, build_function_rules_check, lane);
                if (!lane->is_on_thread) (void)build_function_rules_check(&(Thread){ .data = lane });
            }

            typedef struct {
                cparse_Location start;
                cparse_Location end;
            } Build_Function_Text;

            u32 first_token_index_of_declaration = 0;
            bool *is_builtin_from_identifier_index = arena_make(scratch.arena, lexer.identifier_capacity, bool);

            static const char *shader_parameter_names[Build_Shader_Parameter_COUNT] = {
                [Build_Shader_Parameter_ARGUMENTS] = "arguments",
                [Build_Shader_Parameter_INSTANCE] = "instance",
                [Build_Shader_Parameter_VARYINGS] = "varyings",
                [Build_Shader_Parameter_VERTEX] = "vertex",
            };
            Build_Call *calls = 0;
            u64 call_count = 0;
            u64 call_capacity = 0;
            Build_Step *steps = 0;
            u64 step_count = 0;
            u64 step_capacity = 0;
            Build_Function_Steps *function_steps = 0;
            u64 function_steps_count = 0;
            u64 function_steps_capacity = 0;
            Build_Reach *reach_from_symbol_index = arena_make(scratch.arena, symbols.symbol_capacity, Build_Reach);
            Build_Mention *mentions = 0;
            u64 mention_count = 0;
            u64 mention_capacity = 0;
            u32 global_count = 1;
            u64 global_capacity = 1;
            u32 number_type_count = BUILD_NUMBER_TYPE_FIRST_DISTINCT;
            u64 number_type_capacity = BUILD_NUMBER_TYPE_FIRST_DISTINCT;
            u32 number_type_index_of_previous_declaration = 0;
            u32 index_types_count = INDEX_TYPES_FIRST;
            u64 index_types_capacity = INDEX_TYPES_FIRST;
            Build_Parameter_Index_Types *parameter_index_types = 0;
            u64 parameter_index_types_count = 0;
            u64 parameter_index_types_capacity = 0;
            Build_Conversion *conversions = 0;
            u64 conversion_capacity = 0;
            Build_Function_Name *function_names = 0;
            u64 function_name_count = 0;
            u64 function_name_capacity = 0;
            Build_List *lists = 0;
            u64 list_capacity = 0;
            cparse_Initializer_Value *list_values = 0;
            u64 list_value_capacity = 0;
            u32 switch_depth = 0;
            u32 current_function_symbol_index = 0;
            u32 *linked_functions = 0;
            u64 linked_function_count = 0;
            u64 linked_function_capacity = 0;
            u64 shader_definition_count = 1;
            u64 shader_definition_capacity = 1;
            u32 *shader_uses = 0;
            u64 shader_use_count = 0;
            u64 shader_use_capacity = 0;
            u64 shader_first_use_index = 0;
            u32 shader_texture_identifier_indices[Build_Shader_Texture_COUNT] = {0};
            u32 shader_input_type_index = 0;
            u32 shader_vector_type_indices[Build_Shader_Vector_COUNT] = {0};
            Build_Shader_Definition shader_function = {0};
            u64 shader_index = 0;
            u64 shader_code_index = 0;
            u64 shader_code_started_count = 0;
            u32 shader_scope_depth = 0;
            u32 shader_first_local_symbol_index = 0;
            cparse_Location shader_line_location = {0};
            int shader_line = 0;
            const char *shader_error = 0;
            u32 shader_error_token_index = 0;
            u32 last_token_index = 0;
            u32 first_token_index_after_ended_links = 0;
            Build_Effect_In_Macro *effects_in_macros = 0;
            u64 effect_in_macro_count = 0;
            u64 effect_in_macro_capacity = 0;
            u32 macro_use_index = 0;
            Build_Mark *marks = 0;
            u64 mark_count = 0;
            u64 mark_capacity = 0;
            u32 called_by_os_unknown_count = 0;
            bool *allows_ignored_result_from_identifier_index = arena_make(scratch.arena, lexer.identifier_capacity, bool);
            bool *is_closed_by_name_from_identifier_index = arena_make(scratch.arena, lexer.identifier_capacity, bool);
            u64 *compact_mark_indices = 0;
            u64 compact_mark_count = 0;
            u64 compact_mark_capacity = 0;
            u64 *called_by_os_mark_indices = 0;
            u64 called_by_os_mark_count = 0;
            u64 called_by_os_mark_capacity = 0;
            Build_Shader_Flat *shader_flats = 0;
            u64 shader_flat_count = 0;
            u64 shader_flat_capacity = 0;
            Build_Link *links = 0;
            u64 link_count = 0;
            u64 link_capacity = 0;
            u64 shader_capacity = 0;
            bool *shader_is_matrix_from_node_index = 0;
            String *shader_text_from_node_index = 0;
            Build_Function_Text *function_texts = 0;
            u64 function_text_count = 0;
            u64 function_text_capacity = 0;
            bool declarations_remain = true;
            Build_Declaration_Reader reader = { .parsing = &declaration_parsing };
            cparse_Parser parser = { .lexer = &lexer, .symbols = &symbols };
            for (u64 parsed_declaration_number = 0; declarations_remain && parsed_declaration_number < CPARSE_NODE_TOKEN_INDEX_MAX; parsed_declaration_number += 1) {
                declarations_remain = build_declaration_next(&reader, &parser);
                Build_Lexed lexed = *reader.parsed.lexed;
                shader_language = lexed.shader_language;
                shader_texture_identifier_indices[Build_Shader_Texture_FLOAT] = lexed.known_name_identifier_indices[Build_Known_Name_TEXTURE];
                shader_texture_identifier_indices[Build_Shader_Texture_UNSIGNED] = lexed.known_name_identifier_indices[Build_Known_Name_TEXTURE_UNSIGNED];

                u32 marks_end_token_index = declarations_remain ? parser.token_index : CPARSE_NODE_TOKEN_INDEX_MAX;
                reports[0].order = parser.token_index * Build_Report_Group_COUNT + Build_Report_Group_PROGRAM;

                const cparse_Node *nodes = parser.nodes;
                for (; mark_count < lexed.mark_count && lexed.marks[mark_count].token_index < marks_end_token_index; mark_count += 1) {
                    marks = arena_array_reserve(scratch.arena, marks, mark_count, &mark_capacity, mark_count + 1);
                    marks[mark_count] = lexed.marks[mark_count];
                    Build_Mark *mark = &marks[mark_count];
                    if (mark->applies_to_identifier_index == 0) mark->applies_to_identifier_index = build_marked_identifier_index(&parser, mark->token_index);
                    called_by_os_unknown_count += mark->meta == Build_Meta_CALLED_BY_OS;
                    if (mark->meta == Build_Meta_ALLOW_IGNORED_RESULT) allows_ignored_result_from_identifier_index[mark->applies_to_identifier_index] = true;
                    if (mark->meta == Build_Meta_CLOSED_BY) {
                        is_closed_by_name_from_identifier_index[mark->applies_to_identifier_index] = true;
                        is_closed_by_name_from_identifier_index[mark->value_identifier_index] = true;
                    }
                    if (mark->meta == Build_Meta_CALLED_BY_OS) {
                        called_by_os_mark_indices = arena_array_reserve(scratch.arena, called_by_os_mark_indices, called_by_os_mark_count, &called_by_os_mark_capacity, called_by_os_mark_count + 1);
                        called_by_os_mark_indices[called_by_os_mark_count] = mark_count;
                        called_by_os_mark_count += 1;
                    }
                    if (mark->meta == Build_Meta_COMPACT) {
                        compact_mark_indices = arena_array_reserve(scratch.arena, compact_mark_indices, compact_mark_count, &compact_mark_capacity, compact_mark_count + 1);
                        compact_mark_indices[compact_mark_count] = mark_count;
                        compact_mark_count += 1;
                    }
                }
                for (u64 i = 0; called_by_os_unknown_count > 0 && i < called_by_os_mark_count; i += 1) if (!marks[called_by_os_mark_indices[i]].is_used) {
                    Build_Mark *mark = &marks[called_by_os_mark_indices[i]];
                    cparse_Symbol marked = symbols.symbols[cparse_symbol_index(&symbols, mark->applies_to_identifier_index, false)];
                    cparse_Type named = cparse_type_plain(&symbols.types, marked.kind == cparse_Symbol_TYPEDEF ? marked.data.type_index : 0);
                    if (cparse_type_kind(named) == cparse_Node_POINTER) named = cparse_type_plain(&symbols.types, cparse_type_inner_type_index(named));
                    mark->is_used = cparse_type_kind(named) == cparse_Node_FUNCTION;
                    is_called_by_os_from_identifier_index[mark->applies_to_identifier_index] = mark->is_used;
                    called_by_os_unknown_count -= mark->is_used;
                }
                for (; link_count < lexed.link_count && lexed.links[link_count].token_index < marks_end_token_index; link_count += 1) {
                    links = arena_array_reserve(scratch.arena, links, link_count, &link_capacity, link_count + 1);
                    links[link_count] = lexed.links[link_count];
                }
                for (; shader_count < lexed.shader_count && lexed.shaders[shader_count].token_index < marks_end_token_index; shader_count += 1) {
                    shaders = arena_array_reserve(scratch.arena, shaders, shader_count, &shader_capacity, shader_count + 1);
                    shaders[shader_count] = lexed.shaders[shader_count];
                }
                for (; shader_flat_count < lexed.shader_flat_count && lexed.shader_flats[shader_flat_count].token_index < marks_end_token_index; shader_flat_count += 1) {
                    shader_flats = arena_array_reserve(scratch.arena, shader_flats, shader_flat_count, &shader_flat_capacity, shader_flat_count + 1);
                    shader_flats[shader_flat_count] = lexed.shader_flats[shader_flat_count];
                }

                bool rules_apply_to_declaration = declarations_remain && rules_apply_from_buffer_index[cparse_token_location(&parser, parser.token_index - 1).buffer_index];
                if (!rules_apply_to_declaration) number_type_index_of_previous_declaration = 0;

                u32 current_global_identifier_index = 0;
                bool is_extern = false;
                // TODO(felix): Typecheck in the metaprogram.
                const cparse_Token *tokens = lexed.tokens;
                const cparse_Token_Source *token_sources = lexed.token_sources;
                const cparse_Macro_Use *macro_uses = lexed.macro_uses;
                bool is_hlsl = shader_language == Build_Shader_Language_HLSL;
                u32 parsed_node_count = declarations_remain ? parser.node_count : 0;
                for (u32 node_number = 0; node_number < parsed_node_count && cparse_next_node(&parser); node_number += 1) {
                    u32 node_index = parser.node_index;
                    cparse_Node node = nodes[node_index];

                    last_token_index = MAX(last_token_index, cparse_node_token_index(node));
                    cparse_Node_Kind kind = cparse_node_kind(node);
                    bool is_statement = cparse_Node_BLOCK <= kind && kind <= cparse_Node_ASM;
                    if (is_statement) first_token_index_after_ended_links = last_token_index + 1;

                    u32 token_index = cparse_node_token_index(node);
                    while (shader_code_index < lexed.shader_code_count && token_index >= lexed.shader_codes[shader_code_index].end_token_index) {
                        shader_code_index += 1;
                        shader_first_local_symbol_index = 0;
                    }

                    bool is_shader_code = shader_code_index < lexed.shader_code_count && token_index >= lexed.shader_codes[shader_code_index].first_token_index;
                    bool starts_shader_code = is_shader_code && shader_code_started_count <= shader_code_index;
                    u32 symbol_or_type_index = symbols.symbol_or_type_index_from_node_index[node_index];
                    if (starts_shader_code) {
                        shader_code_started_count = shader_code_index + 1;
                        if (shader_text_from_node_index == 0) {
                            shader_is_matrix_from_node_index = arena_make_(scratch.arena, NODE_CAPACITY, sizeof(bool), false);
                            shader_text_from_node_index = arena_make_(scratch.arena, NODE_CAPACITY, sizeof(String), false);
                        }
                        for (Build_Known_Name i = 0; i <= Build_Known_Name_SHADER_INPUT; i = (Build_Known_Name)((u32)i + 1)) {
                            u32 identifier_index = lexed.known_name_identifier_indices[i];
                            cparse_Symbol symbol = symbols.symbols[cparse_symbol_index(&symbols, identifier_index, false)];
                            u32 type_index = symbol.kind == cparse_Symbol_TYPEDEF ? symbols.types.types[symbol.data.type_index].type_index_without_typedefs : 0;
                            if (i < Build_Known_Name_SHADER_INPUT) shader_vector_type_indices[(Build_Shader_Vector)i] = type_index;
                            else shader_input_type_index = type_index;
                        }
                    }

                    if (is_shader_code) {
                        u32 node_type_index = symbols.types.types[cparse_node_type_index(&parser, node_index)].type_index_without_typedefs;
                        bool is_matrix_type = node_type_index == shader_vector_type_indices[Build_Shader_Vector_M3] || node_type_index == shader_vector_type_indices[Build_Shader_Vector_M4];

                        u32 child_count = cparse_node_child_count(nodes, node_index);
                        cparse_Token_Kind token_kind = cparse_token_kind(tokens[token_index]);
                        String token = base_string_from_cparse_string(cparse_token_string_at(&parser, token_index));
                        u32 *children = arena_make(scratch.arena, child_count + 1, u32);
                        String *child_texts = arena_make(scratch.arena, child_count + 1, String);
                        (void)cparse_node_children(nodes, node_index, children, child_count);
                        for (u32 i = 0; i < child_count; i += 1) child_texts[i] = shader_text_from_node_index[children[i]];

                        String text = {0};
                        const char *error = 0;
                        u32 error_token_index = token_index;
                        bool is_matrix = node_type_index != 0 && is_matrix_type;
                        switch (kind) {
                            case cparse_Node_BLOCK_OPEN: case cparse_Node_BODY_OPEN: shader_scope_depth += 1; break;
                            case cparse_Node_DESIGNATOR_INDEX:
                            case cparse_Node_DESIGNATOR_MEMBER:
                            case cparse_Node_ELSE:
                            case cparse_Node_ENUMERATOR:
                            case cparse_Node_IF_CONDITION:
                            case cparse_Node_INITIALIZER_LIST:
                            case cparse_Node_LOOP_CONDITION:
                            case cparse_Node_LOOP_OPEN:
                            case cparse_Node_LOOP_STEP:
                            case cparse_Node_PARAMETERS_OPEN:
                            case cparse_Node_SHORT_CIRCUIT_LEFT:
                            case cparse_Node_STATIC_ASSERT:
                            case cparse_Node_SWITCH_OPEN:
                            case cparse_Node_TERNARY_CONDITION:
                            case cparse_Node_TERNARY_LEFT: break;

                            case cparse_Node_BOOL: text = S("bool"); break;
                            case cparse_Node_CONST: text = S("const"); break;
                            case cparse_Node_FLOAT: text = S("float"); break;
                            case cparse_Node_INT: text = S("int"); break;
                            case cparse_Node_INT_UNSIGNED: text = S("uint"); break;
                            case cparse_Node_VOID: text = S("void"); break;
                            case cparse_Node_NAMED_TYPE: {
                                text = build_shader_texture_name(shader_language, &symbols.types, shader_texture_identifier_indices, symbol_or_type_index);
                                u32 type_index = symbols.types.types[symbol_or_type_index].type_index_without_typedefs;
                                if (text.count == 0) text = build_shader_type_name(shader_language, shader_vector_type_indices, type_index);

                                cparse_Type type = symbols.types.types[type_index];
                                bool is_struct = cparse_type_kind(type) == cparse_Node_STRUCT;
                                if (text.count == 0 && is_struct) {
                                    text = string_print(scratch.arena, "c_%S", token);
                                    u32 *definition_index = &shader_definition_index_from_identifier_index[cparse_token_identifier_index(&parser, token_index)];
                                    if (*definition_index == 0) {
                                        String_Builder builder = {0};
                                        cparse_Struct c_struct = symbols.structs[type.detail];
                                        string_builder_print(scratch.arena, &builder, "{\n");
                                        bool has_texture = false;
                                        for (u32 i = 0; i < c_struct.field_count; i += 1) {
                                            cparse_Field field = symbols.fields[c_struct.first_field_index + i];
                                            cparse_Type field_type = symbols.types.types[symbols.types.types[field.type_index].type_index_without_typedefs];
                                            bool is_array = cparse_type_kind(field_type) == cparse_Node_ARRAY;
                                            u32 element_type_index = symbols.types.types[is_array ? cparse_type_inner_type_index(field_type) : field.type_index].type_index_without_typedefs;
                                            String type_name = build_shader_type_name(shader_language, shader_vector_type_indices, element_type_index);
                                            String field_name = base_string_from_cparse_string(cparse_identifier_string(&lexer, field.identifier_index));
                                            if (type_name.count == 0) error = cstring_print(scratch.arena, "shader code can't use this struct, because of the type of its field `%S`", field_name);
                                            has_texture = has_texture || build_shader_texture_name(shader_language, &symbols.types, shader_texture_identifier_indices, field.type_index).count > 0;

                                            bool is_padding_array = is_array && string_starts_with(field_name, S("padding"));
                                            for (u32 padding_index = 0; padding_index < field_type.detail && is_padding_array; padding_index += 1) {
                                                string_builder_print(scratch.arena, &builder, "%S c_%S_%u;\n", type_name, field_name, padding_index);
                                            }
                                            if (is_array && !is_padding_array) string_builder_print(scratch.arena, &builder, "%S c_%S[%u];\n", type_name, field_name, field_type.detail);
                                            if (!is_array) string_builder_print(scratch.arena, &builder, "%S c_%S;\n", type_name, field_name);
                                        }
                                        string_builder_print(scratch.arena, &builder, "}");

                                        bool has_reserved_name = string_has(text, S("__")).ok || string_has(string_builder_string(builder), S("__")).ok;
                                        if (has_reserved_name) error = "shader code can't use this struct, because its name or a field's name starts with `_` or has `__`";

                                        *definition_index = (u32)shader_definition_count;
                                        shader_definitions = arena_array_reserve(scratch.arena, shader_definitions, shader_definition_count, &shader_definition_capacity, shader_definition_count + 1);
                                        shader_definitions[shader_definition_count] = (Build_Shader_Definition){
                                            .head = string_print(scratch.arena, "struct %S", text),
                                            .body = string_builder_string(builder),
                                            .has_texture = has_texture,
                                            .token_index = token_index,
                                            .type_index = type_index,
                                        };
                                        shader_definition_count += 1;
                                    }

                                    bool is_other_struct = shader_definitions[*definition_index].type_index != type_index;
                                    if (is_other_struct) error = "shader code already uses this name for something else";

                                    shader_uses = arena_array_reserve(scratch.arena, shader_uses, shader_use_count, &shader_use_capacity, shader_use_count + 1);
                                    shader_uses[shader_use_count] = *definition_index;
                                    shader_use_count += 1;
                                }
                                if (text.count == 0) error = "shader code has no such type. Use f32, i32, u32, bool, a vector or a matrix";
                            } break;

                            case cparse_Node_ARRAY: text = child_count > 0 ? string_print(scratch.arena, "[%S]", child_texts[0]) : S("[]"); break;
                            case cparse_Node_CALL: {
                                String function = child_texts[0];
                                bool keeps_matrix = string_equals(function, S("inverse")) || string_equals(function, S("transpose"));
                                if (keeps_matrix && child_count > 1) is_matrix = shader_is_matrix_from_node_index[children[1]];

                                static const char *hlsl_names[][2] = {
                                    { "dFdx", "ddx" },
                                    { "dFdy", "ddy" },
                                    { "floatBitsToInt", "asint" },
                                    { "floatBitsToUint", "asuint" },
                                    { "fract", "frac" },
                                    { "intBitsToFloat", "asfloat" },
                                    { "inversesqrt", "rsqrt" },
                                    { "mix", "lerp" },
                                    { "textureSize", "gpu_texture_size" },
                                    { "uintBitsToFloat", "asfloat" },
                                };
                                for (u64 i = 0; i < COUNT_OF(hlsl_names) && is_hlsl; i += 1) {
                                    bool is_same = string_equals(child_texts[0], string_from_cstring(hlsl_names[i][0]));
                                    if (is_same) function = string_from_cstring(hlsl_names[i][1]);
                                }
                                u32 call_argument_count = child_count - 1;
                                bool is_atan_of_two = call_argument_count == 2 && string_equals(function, S("atan"));
                                if (is_hlsl && is_atan_of_two) function = S("atan2");

                                String_Builder builder = {0};
                                string_builder_print(scratch.arena, &builder, "%S(", function);
                                for (u32 i = 1; i < child_count; i += 1) string_builder_print(scratch.arena, &builder, "%s%S", i > 1 ? ", " : "", child_texts[i]);
                                string_builder_print(scratch.arena, &builder, ")");
                                text = string_builder_string(builder);

                                static const char *hlsl_operators[][2] = {
                                    { "equal", "==" },
                                    { "greaterThan", ">" },
                                    { "greaterThanEqual", ">=" },
                                    { "lessThan", "<" },
                                    { "lessThanEqual", "<=" },
                                    { "notEqual", "!=" },
                                };
                                for (u64 i = 0; i < COUNT_OF(hlsl_operators) && is_hlsl && call_argument_count == 2; i += 1) {
                                    bool is_same = string_equals(function, string_from_cstring(hlsl_operators[i][0]));
                                    if (is_same) text = string_print(scratch.arena, "(%S %s %S)", child_texts[1], hlsl_operators[i][1], child_texts[2]);
                                }
                                bool is_texel_fetch = call_argument_count == 3 && string_equals(function, S("texelFetch"));
                                bool is_texture = call_argument_count == 2 && string_equals(function, S("texture"));
                                bool is_unpack_half = call_argument_count == 1 && string_equals(function, S("unpackHalf2x16"));
                                if (is_hlsl && is_texel_fetch) text = string_print(scratch.arena, "%S.image.Load(int3(%S, %S))", child_texts[1], child_texts[2], child_texts[3]);
                                if (is_hlsl && is_texture) text = string_print(scratch.arena, "%S.image.Sample(%S.image_sampler, %S)", child_texts[1], child_texts[1], child_texts[2]);
                                if (is_hlsl && is_unpack_half) text = string_print(scratch.arena, "f16tof32(%S >> uint2(0, 16))", child_texts[1]);
                            } break;
                            case cparse_Node_CAST: {
                                u32 value_type_index = symbols.types.types[cparse_node_type_index(&parser, children[1])].type_index_without_typedefs;
                                bool value_is_number = build_shader_type_is_number(cparse_type_kind(symbols.types.types[value_type_index]));
                                if (is_matrix && value_is_number) error = "a number can't be cast to a matrix: write all the values in braces";
                                text = build_shader_cast_text(scratch.arena, shader_language, child_texts[0], child_texts[1]);
                            } break;
                            case cparse_Node_COMPOUND_LITERAL: case cparse_Node_INITIALIZER: {
                                u32 list_node_index = node_index - 1;
                                bool is_list = cparse_node_kind(nodes[list_node_index]) == cparse_Node_INITIALIZER_LIST;
                                if (!is_list) text = child_texts[0];
                                else {
                                    u32 list_type_index = symbol_or_type_index;
                                    if (kind == cparse_Node_INITIALIZER) list_type_index = cparse_node_type_index(&parser, node_index - node.subtree_size);
                                    list_type_index = cparse_type_skip(&symbols.types, symbols.types.types[list_type_index].type_index_without_typedefs, CPARSE_TYPE_QUALIFIERS);
                                    cparse_Type list_type = symbols.types.types[list_type_index];

                                    bool is_struct = cparse_type_kind(list_type) == cparse_Node_STRUCT;
                                    cparse_Struct list_struct = symbols.structs[is_struct ? list_type.detail : 0];
                                    u32 slot_count = is_struct ? list_struct.field_count : 1;
                                    bool is_array = cparse_type_kind(list_type) == cparse_Node_ARRAY && list_type.detail <= CPARSE_ARRAY_COUNT_MAX;
                                    if (is_array) slot_count = list_type.detail;
                                    bool is_union = cparse_type_kind(list_type) == cparse_Node_UNION;
                                    bool has_fields = is_struct || is_union;
                                    bool is_vector = has_fields && build_shader_type_name(shader_language, shader_vector_type_indices, list_type_index).count > 0;
                                    String *slot_texts = arena_make(scratch.arena, slot_count + 1, String);

                                    cparse_Initializer_Value *values = arena_make(scratch.arena, cparse_node_child_count(nodes, list_node_index) + 1, cparse_Initializer_Value);
                                    u32 value_count = cparse_initializer_list_values(&parser, list_node_index, list_type_index, values);

                                    bool has_named_value = false;
                                    for (u32 i = 0; i < value_count; i += 1) has_named_value = has_named_value || values[i].designator_node_index != 0;
                                    bool is_only_zero = value_count == 1 && !has_named_value && string_equals(shader_text_from_node_index[values[0].value_node_index], S("0"));
                                    bool is_zero = value_count == 0 || is_only_zero;
                                    bool is_number = !is_struct && !is_array;
                                    bool has_no_slots = is_vector || is_number;
                                    bool is_in_written_order = !has_named_value && !is_zero && has_no_slots;

                                    String_Builder in_written_order = {0};
                                    for (u32 i = 0; i < value_count && !is_zero && error == 0; i += 1) {
                                        cparse_Initializer_Value value = values[i];
                                        String value_text = shader_text_from_node_index[value.value_node_index];
                                        string_builder_print(scratch.arena, &in_written_order, "%s%S", i > 0 ? ", " : "", value_text);

                                        bool is_inner_list = cparse_node_kind(nodes[value.value_node_index]) == cparse_Node_INITIALIZER_LIST;
                                        if (is_inner_list) error = "write the type of this list, like `(V2){ ... }`";
                                        else if (!is_in_written_order) {
                                            if (value.error_kind != 0) error = cstring_from_string(scratch.arena, build_cparse_error_text(scratch.arena, (cparse_Error){ .kind = value.error_kind }));
                                            else if (!value.sets_whole_position || is_union) error = "in shader code, each value must set a whole field: write `.field = (V2){ ... }`";
                                            for (u32 slot = value.position; slot < value.position + value.repeat_count && error == 0; slot += 1) {
                                                if (slot_texts[slot].count > 0) error = "this value is set twice";
                                                slot_texts[slot] = value_text;
                                            }
                                        }
                                        bool points_at_name = value.error_kind != 0 && value.designator_node_index != 0;
                                        error_token_index = cparse_node_token_index(nodes[points_at_name ? value.designator_node_index : value.value_node_index]);
                                    }

                                    bool has_many_slots = is_array && slot_count > 1;
                                    bool has_many_parts = is_vector || has_many_slots;
                                    bool sets_only_first = value_count == 1 && !has_named_value && !is_zero && has_many_parts;
                                    if (sets_only_first && error == 0) error = "in C, one value in braces sets only the first component: write `(V3)value` to set them all";
                                    if (error == 0) error_token_index = token_index;

                                    String_Builder builder = {0};
                                    if (is_in_written_order) string_builder_print(scratch.arena, &builder, "%S", string_builder_string(in_written_order));
                                    else if (is_vector && is_zero) string_builder_print(scratch.arena, &builder, "0");
                                    else for (u32 i = 0; i < slot_count && error == 0; i += 1) {
                                        u32 slot_type_index = is_struct ? symbols.fields[list_struct.first_field_index + i].type_index : list_type_index;
                                        if (is_array) slot_type_index = cparse_type_inner_type_index(list_type);
                                        bool is_texture = build_shader_texture_name(shader_language, &symbols.types, shader_texture_identifier_indices, slot_type_index).count > 0;
                                        if (is_texture) error = "shader code can't make a struct that has a texture";

                                        String value = slot_texts[i];
                                        if (value.count == 0) {
                                            u32 plain_type_index = cparse_type_skip(&symbols.types, symbols.types.types[slot_type_index].type_index_without_typedefs, CPARSE_TYPE_QUALIFIERS);
                                            String type_name = build_shader_type_name(shader_language, shader_vector_type_indices, plain_type_index);
                                            value = build_shader_construct_text(scratch.arena, shader_language, type_name, S("0"));
                                            if (type_name.count == 0) error = "in shader code, a field that is a struct or an array must have a value";
                                        }
                                        string_builder_print(scratch.arena, &builder, "%s%S", i > 0 ? ", " : "", value);
                                    }

                                    text = string_builder_string(builder);
                                    if (kind == cparse_Node_COMPOUND_LITERAL) {
                                        if (is_array && error == 0) error = "shader code can only list the values of an array where the array is declared";
                                        text = build_shader_construct_text(scratch.arena, shader_language, child_texts[0], text);
                                    }
                                }
                            } break;
                            case cparse_Node_INDEX: text = string_print(scratch.arena, "%S[%S]", child_texts[0], child_texts[1]); break;
                            case cparse_Node_INFIX: {
                                bool is_assignment = false;
                                switch (token_kind) {
                                    case cparse_Token_EQUALS:
                                    case cparse_Token_BIT_AND_ASSIGN:
                                    case cparse_Token_BIT_OR_ASSIGN:
                                    case cparse_Token_DIVIDE_ASSIGN:
                                    case cparse_Token_MINUS_ASSIGN:
                                    case cparse_Token_MODULO_ASSIGN:
                                    case cparse_Token_MULTIPLY_ASSIGN:
                                    case cparse_Token_PLUS_ASSIGN:
                                    case cparse_Token_XOR_ASSIGN: is_assignment = true; break;
                                    default: break;
                                }

                                bool is_shift = token_kind == cparse_Token_LEFT_SHIFT || token_kind == cparse_Token_RIGHT_SHIFT || token_kind == cparse_Token_LEFT_SHIFT_ASSIGN || token_kind == cparse_Token_RIGHT_SHIFT_ASSIGN;
                                bool is_logical = token_kind == cparse_Token_AND || token_kind == cparse_Token_OR;
                                bool converts = !is_shift && !is_logical;
                                String left = child_texts[0];
                                String right = child_texts[child_count - 1];
                                u32 left_type_index = symbols.types.types[cparse_node_type_index(&parser, children[0])].type_index_without_typedefs;
                                cparse_Node_Kind left_type_kind = cparse_type_kind(symbols.types.types[left_type_index]);
                                u32 right_type_index = symbols.types.types[cparse_node_type_index(&parser, children[child_count - 1])].type_index_without_typedefs;
                                cparse_Node_Kind right_type_kind = cparse_type_kind(symbols.types.types[right_type_index]);
                                bool left_is_unsigned = left_type_kind == cparse_Node_INT_UNSIGNED && right_type_kind == cparse_Node_INT;
                                if (converts && left_is_unsigned) right = string_print(scratch.arena, "uint(%S)", right);
                                bool right_is_unsigned = left_type_kind == cparse_Node_INT && right_type_kind == cparse_Node_INT_UNSIGNED;
                                if (converts && right_is_unsigned && is_assignment) right = string_print(scratch.arena, "int(%S)", right);
                                if (converts && right_is_unsigned && !is_assignment) left = string_print(scratch.arena, "uint(%S)", left);
                                text = string_print(scratch.arena, "(%S %S %S)", left, token, right);

                                bool left_is_number = build_shader_type_is_number(left_type_kind);
                                bool right_is_number = build_shader_type_is_number(right_type_kind);
                                bool left_is_matrix = shader_is_matrix_from_node_index[children[0]];
                                bool right_is_matrix = shader_is_matrix_from_node_index[children[child_count - 1]];
                                bool has_matrix = left_is_matrix || right_is_matrix;
                                switch (token_kind) {
                                    case '*': {
                                        bool both_are_matrices = left_is_matrix && right_is_matrix;
                                        bool scales_left = left_is_matrix && right_is_number;
                                        bool scales_right = left_is_number && right_is_matrix;
                                        is_matrix = both_are_matrices || scales_left || scales_right;
                                        if (is_hlsl && has_matrix) text = string_print(scratch.arena, "mul(%S, %S)", right, left);
                                    } break;
                                    case '+': case '-': case '/': is_matrix = has_matrix; break;
                                    case cparse_Token_MULTIPLY_ASSIGN: {
                                        if (is_hlsl && has_matrix) text = string_print(scratch.arena, "(%S = mul(%S, %S))", left, right, left);
                                    } break;
                                    case cparse_Token_EQUALITY_CHECK: case cparse_Token_NOT_EQUALS: {
                                        bool compares_numbers = left_is_number || right_is_number;
                                        if (is_hlsl && !compares_numbers) text = string_print(scratch.arena, "%s%S", token_kind == cparse_Token_EQUALITY_CHECK ? "all" : "any", text);
                                    } break;
                                    default: break;
                                }
                            } break;
                            case cparse_Node_LITERAL: {
                                bool is_float = token_kind == cparse_Token_FLOAT || token_kind == cparse_Token_FLOAT_SUFFIX_FLOAT;
                                bool is_integer = token_kind >= cparse_Token_INTEGER;
                                if (is_float || is_integer) {
                                    bool is_unsigned = is_integer && !!((cparse_Token_Flags)token_kind & cparse_Token_Flag_SUFFIX_UNSIGNED);
                                    text = string_print(scratch.arena, "%S%s", token, is_unsigned ? "u" : "");
                                } else error = "shader code can only have numbers here";
                            } break;
                            case cparse_Node_MEMBER: {
                                u32 owner_type_index = symbols.types.types[cparse_node_type_index(&parser, children[0])].type_index_without_typedefs;

                                cparse_Type owner_type = symbols.types.types[owner_type_index];
                                bool is_vector = build_shader_type_name(shader_language, shader_vector_type_indices, owner_type_index).count > 0;
                                text = string_print(scratch.arena, "%S.%S", child_texts[0], token);
                                bool is_shader_input = owner_type_index != 0 && owner_type_index == shader_input_type_index;
                                bool is_struct = !is_vector && !is_shader_input && cparse_type_kind(owner_type) == cparse_Node_STRUCT;
                                if (is_struct) text = string_print(scratch.arena, "%S.c_%S", child_texts[0], token);
                                if (is_shader_input) text = string_print(scratch.arena, "gpu_%S", token);
                                if (is_shader_input && string_equals(token, S("uv"))) shader_function.uv_token_index = token_index;

                                cparse_Struct owner_struct = symbols.structs[is_struct ? owner_type.detail : 0];
                                u32 member_identifier_index = cparse_token_identifier_index(&parser, token_index);
                                u32 texture_slot = 0;
                                for (u32 i = 0; i < owner_struct.field_count; i += 1) {
                                    cparse_Field field = symbols.fields[owner_struct.first_field_index + i];
                                    bool is_texture = build_shader_texture_name(shader_language, &symbols.types, shader_texture_identifier_indices, field.type_index).count > 0;
                                    if (is_texture && field.identifier_index == member_identifier_index) text = string_print(scratch.arena, GPU_SHADER_TEXTURE_NAME_FORMAT, texture_slot);
                                    texture_slot += is_texture;
                                }

                                bool is_arrow = cparse_token_kind(tokens[token_index - 1]) == cparse_Token_ARROW;
                                if (is_arrow) error = "shader code can't have pointers";
                            } break;
                            case cparse_Node_NAME: {
                                text = token;

                                cparse_Symbol symbol = symbols.symbols[symbol_or_type_index];
                                u32 definition_index = shader_definition_index_from_identifier_index[symbol.identifier_index];
                                bool is_called = cparse_token_kind(tokens[token_index + 1]) == '(';
                                if (definition_index != 0) {
                                    shader_uses = arena_array_reserve(scratch.arena, shader_uses, shader_use_count, &shader_use_capacity, shader_use_count + 1);
                                    shader_uses[shader_use_count] = definition_index;
                                    shader_use_count += 1;
                                }

                                bool is_local_in_shader = symbol_or_type_index != 0 && !symbol.is_at_file_scope && symbol_or_type_index <= shader_first_local_symbol_index;
                                bool is_declared_in_shader = is_local_in_shader || definition_index != 0;
                                if (is_declared_in_shader) text = string_print(scratch.arena, "c_%S", token);
                                bool is_whole = is_local_in_shader && cparse_token_kind(tokens[token_index + 1]) != '.';
                                bool is_whole_arguments = is_whole && string_equals(token, S("arguments"));
                                if (is_whole_arguments && shader_function.arguments_whole_token_index == 0) shader_function.arguments_whole_token_index = token_index;

                                String c_function_prefixes[] = { S("__builtin_"), S("calc_") };
                                for (u64 i = 0; i < COUNT_OF(c_function_prefixes) && is_called && !is_declared_in_shader; i += 1) {
                                    String prefix = c_function_prefixes[i];
                                    if (string_starts_with(token, prefix)) text = string_range(token, prefix.count, token.count);
                                }

                                switch (symbol.kind) {
                                    case cparse_Symbol_ENUM_CONSTANT: {
                                        text = string_print(scratch.arena, symbol.data.enum_value < 0 ? "(%d)" : "%d", symbol.data.enum_value);
                                        if (!symbol.enum_value_is_known) error = "the metaprogram doesn't know the value of this enum constant";
                                    } break;
                                    case cparse_Symbol_FUNCTION: break;
                                    case cparse_Symbol_VARIABLE: {
                                        bool is_shader_input = symbols.types.types[symbol.data.type_index].type_index_without_typedefs == shader_input_type_index;
                                        if (is_shader_input && is_whole) error = "only the fields of `GPU_Shader_Input` can be used, like `gpu.uv`";
                                        if (!is_declared_in_shader && !is_called) error = "this is a C variable, which shader code can't read: pass it in the arguments struct";
                                    } break;
                                    default: if (!is_called) error = "unknown name"; break;
                                }
                            } break;
                            case cparse_Node_POSTFIX: text = string_print(scratch.arena, "(%S%S)", child_texts[0], token); break;
                            case cparse_Node_PREFIX: {
                                bool is_sizeof = token_kind == cparse_Token_SIZEOF;
                                bool is_supported = token_kind == '+' || token_kind == '-' || token_kind == '!' || token_kind == '~' || token_kind == cparse_Token_PLUS_PLUS || token_kind == cparse_Token_MINUS_MINUS;
                                if (is_sizeof) {
                                    cparse_Constant size = cparse_constant_value(&parser, node_index);
                                    text = string_print(scratch.arena, "%lluu", size.bits);
                                    if (!size.is_known) error = "the metaprogram doesn't know this size";
                                } else if (is_supported) text = string_print(scratch.arena, "(%S%S)", token, child_texts[0]);
                                else {
                                    bool is_pointer_operator = token_kind == '&' || token_kind == '*';
                                    error = is_pointer_operator ? "shader code can't have pointers" : "this can't be used in shader code";
                                }
                            } break;
                            case cparse_Node_TERNARY: {
                                enum { CONDITION = 0, LEFT = 2, RIGHT = 4, TERNARY_CHILD_COUNT = 5 };
                                if (child_count == TERNARY_CHILD_COUNT) text = string_print(scratch.arena, "(%S ? %S : %S)", child_texts[CONDITION], child_texts[LEFT], child_texts[RIGHT]);
                                else error = "shader code has no `a ?: b`. Write `a ? a : b`";
                            } break;

                            case cparse_Node_DECLARATION: case cparse_Node_FUNCTION_DEFINITION: {
                                bool is_top_level = shader_scope_depth == 0;
                                bool is_typedef = false;
                                bool is_const = false;
                                String type = {0};
                                String_Builder builder = {0};
                                u32 declarator_count = 0;
                                u32 declarator_index = 0;
                                cparse_Symbol declared = {0};
                                String suffix = {0};

                                for (u32 i = 0; i < child_count; i += 1) {
                                    cparse_Node child = nodes[children[i]];
                                    cparse_Node_Kind child_kind = cparse_node_kind(child);
                                    switch (child_kind) {
                                        case cparse_Node_CONST: is_const = is_const || declarator_count == 0; break;
                                        case cparse_Node_DECLARATOR: {
                                            declarator_index = children[i];
                                            declared = symbols.symbols[symbols.symbol_or_type_index_from_node_index[declarator_index]];
                                            String name_text = string_print(scratch.arena, "c_%S", base_string_from_cparse_string(cparse_token_string_at(&parser, cparse_node_token_index(child))));
                                            suffix = string_range(child_texts[i], name_text.count, child_texts[i].count);
                                            if (declarator_count == 0) {
                                                const char *const_text = is_hlsl ? "static const " : "const ";
                                                string_builder_print(scratch.arena, &builder, "%s%S ", is_const && is_top_level ? const_text : "", type);
                                            }
                                            string_builder_print(scratch.arena, &builder, "%s%S", declarator_count > 0 ? ", " : "", child_texts[i]);
                                            declarator_count += 1;
                                        } break;
                                        case cparse_Node_INITIALIZER: {
                                            bool is_list = cparse_node_kind(nodes[children[i] - 1]) == cparse_Node_INITIALIZER_LIST;
                                            bool is_array = suffix.count > 0;
                                            String value = child_texts[i];
                                            if (is_list && !is_array) value = build_shader_construct_text(scratch.arena, shader_language, type, value);
                                            if (is_list && is_array && is_hlsl) value = string_print(scratch.arena, "{ %S }", value);
                                            if (is_list && is_array && !is_hlsl) value = string_print(scratch.arena, "%S%S(%S)", type, suffix, value);
                                            string_builder_print(scratch.arena, &builder, " = %S", value);
                                        } break;
                                        case cparse_Node_SPECIFIER: is_typedef = is_typedef || cparse_token_kind(tokens[cparse_node_token_index(child)]) == cparse_Token_TYPEDEF; break;
                                        default: if (declarator_count == 0) type = child_texts[i]; break;
                                    }
                                }
                                string_builder_print(scratch.arena, &builder, ";");

                                bool is_function = declared.kind == cparse_Symbol_FUNCTION;
                                bool has_struct_body = type.count > 0 && type.data[0] == '{';
                                if (declarator_count == 0 || is_function) {
                                } else if (!is_typedef) text = string_builder_string(builder);
                                else if (has_struct_body) text = string_print(scratch.arena, "struct %S %S;", child_texts[child_count - 1], type);

                                if (is_top_level && declarator_count > 1) error = "shader code can only declare one name at a time here";
                                bool is_mutable = is_top_level && declared.kind == cparse_Symbol_VARIABLE && !is_const;
                                if (is_mutable) error = "shader code can't have a global variable: make it `static const`, or pass it as a parameter";
                                if (has_struct_body && !is_typedef) error = "in shader code, name a struct with `typedef`";

                                for (Build_Shader_Texture i = 0; i < Build_Shader_Texture_COUNT; i += 1) {
                                    bool is_texture = string_equals(type, string_from_cstring(build_shader_texture_names[shader_language][i]));
                                    if (is_texture) error = "a texture can only be a field of the arguments struct or a parameter";
                                }

                                bool is_shader_struct = is_typedef && has_struct_body;
                                Build_Shader_Definition definition = { .head = text, .token_index = token_index };
                                if (is_shader_struct) {
                                    definition.head = string_print(scratch.arena, "struct %S", child_texts[child_count - 1]);
                                    definition.body = type;
                                    definition.type_index = symbols.types.types[declared.data.type_index].type_index_without_typedefs;
                                }
                                if (is_function) {
                                    definition = shader_function;
                                    definition.head = string_print(scratch.arena, "%S %S", type, shader_text_from_node_index[declarator_index]);
                                    definition.parameters = shader_text_from_node_index[declarator_index - 1];
                                    definition.return_type_name = type;
                                    definition.function_type_index = symbols.types.types[declared.data.type_index].type_index_without_typedefs;
                                    definition.return_type_index = symbols.types.types[cparse_type_inner_type_index(symbols.types.types[declared.data.type_index])].type_index_without_typedefs;
                                    bool has_body = kind == cparse_Node_FUNCTION_DEFINITION;
                                    if (has_body) definition.body = child_texts[child_count - 1];
                                    if (has_body && !is_top_level) error = "shader code can't have a function inside another function";
                                }

                                bool is_definition = is_top_level && definition.head.count > 0;
                                if (is_definition) {
                                    definition.first_use_index = (u32)shader_first_use_index;
                                    definition.use_count = (u32)(shader_use_count - shader_first_use_index);
                                    shader_first_use_index = shader_use_count;

                                    u32 *definition_index = &shader_definition_index_from_identifier_index[declared.identifier_index];
                                    if (*definition_index == 0) {
                                        *definition_index = (u32)shader_definition_count;
                                        shader_definitions = arena_array_reserve(scratch.arena, shader_definitions, shader_definition_count, &shader_definition_capacity, shader_definition_count + 1);
                                        shader_definitions[shader_definition_count] = definition;
                                        shader_definition_count += 1;
                                    } else {
                                        Build_Shader_Definition *existing = &shader_definitions[*definition_index];
                                        bool both_are_functions = is_function && existing->is_function;
                                        bool one_has_no_body = existing->body.count == 0 || definition.body.count == 0;
                                        bool is_same_function = both_are_functions && one_has_no_body;
                                        if (!is_same_function) error = "shader code already uses this name for something else";
                                        if (existing->body.count == 0) *existing = definition;
                                    }
                                }
                            } break;
                            case cparse_Node_DECLARATOR: {
                                text = string_print(scratch.arena, "c_%S", token);
                                if (string_has(text, S("__")).ok) error = "a name in shader code can't start with `_` or have `__`";
                                for (u32 i = 0; i < child_count; i += 1) {
                                    bool is_array = cparse_node_kind(nodes[children[i]]) == cparse_Node_ARRAY;
                                    if (is_array) text = string_print(scratch.arena, "%S%S", text, child_texts[i]);
                                }
                                cparse_Symbol symbol = symbols.symbols[symbol_or_type_index];
                                bool is_shader_function = symbol.kind == cparse_Symbol_FUNCTION && shader_scope_depth == 0;
                                if (is_shader_function) {
                                    u32 *definition_index = &shader_definition_index_from_identifier_index[symbol.identifier_index];
                                    if (*definition_index == 0) {
                                        *definition_index = (u32)shader_definition_count;
                                        shader_definitions = arena_array_reserve(scratch.arena, shader_definitions, shader_definition_count, &shader_definition_capacity, shader_definition_count + 1);
                                        shader_definitions[shader_definition_count] = (Build_Shader_Definition){ .is_function = true, .token_index = token_index };
                                        shader_definition_count += 1;
                                    }
                                }

                                bool is_local = !symbol.is_at_file_scope;
                                if (is_local) shader_first_local_symbol_index = MAX(shader_first_local_symbol_index, symbol_or_type_index);
                            } break;
                            case cparse_Node_ENUM: shader_scope_depth -= child_count > 0; break;
                            case cparse_Node_FUNCTION: {
                                shader_function = (Build_Shader_Definition){ .is_function = true, .token_index = token_index };
                                shader_function.use_count_of_parameters = (u32)(shader_use_count - shader_first_use_index);
                                String_Builder builder = {0};
                                String_Builder main_parameters = {0};
                                String_Builder main_values = {0};
                                u32 parameter_count = 0;
                                for (u32 i = 0; i < child_count; i += 1) {
                                    bool has_parameter = child_texts[i].count > 0 && !string_equals(child_texts[i], S("void"));
                                    if (has_parameter) {
                                        string_builder_print(scratch.arena, &builder, "%s%S", parameter_count > 0 ? ", " : "", child_texts[i]);
                                        parameter_count += 1;

                                        u32 name_index = children[i] - 1;
                                        bool has_name = cparse_node_kind(nodes[name_index]) == cparse_Node_DECLARATOR;
                                        String name_text = has_name ? shader_text_from_node_index[name_index] : S("");
                                        cparse_Symbol parameter = symbols.symbols[has_name ? symbols.symbol_or_type_index_from_node_index[name_index] : 0];
                                        u32 type_index = symbols.types.types[parameter.data.type_index].type_index_without_typedefs;

                                        u32 name_token_index = cparse_node_token_index(nodes[name_index]);
                                        String name = has_name ? base_string_from_cparse_string(cparse_token_string_at(&parser, name_token_index)) : S("");
                                        bool is_shader_input = string_equals(name, S("gpu")) && type_index == shader_input_type_index;
                                        bool is_known = is_shader_input;
                                        bool is_struct = cparse_type_kind(symbols.types.types[type_index]) == cparse_Node_STRUCT;
                                        for (Build_Shader_Parameter parameter_kind = 0; parameter_kind < Build_Shader_Parameter_COUNT && is_struct && !is_known; parameter_kind += 1) {
                                            is_known = string_equals(name, string_from_cstring(shader_parameter_names[parameter_kind]));
                                            if (is_known) {
                                                shader_function.parameter_type_indices[parameter_kind] = type_index;
                                                shader_function.parameter_type_names[parameter_kind] = string_range(child_texts[i], 0, child_texts[i].count - name_text.count - 1);
                                            }
                                            if (is_known && parameter_kind != Build_Shader_Parameter_ARGUMENTS) {
                                                const char *separator = string_builder_string(main_values).count > 0 ? ", " : "";
                                                string_builder_print(scratch.arena, &main_parameters, "%s%S", separator, child_texts[i]);
                                                string_builder_print(scratch.arena, &main_values, "%s%S", separator, name_text);
                                            }
                                        }
                                        if (!is_known) shader_function.parameter_unknown_token_index = name_token_index;
                                    }
                                }
                                text = string_print(scratch.arena, "(%S)", string_builder_string(builder));
                                shader_function.main_parameters = string_builder_string(main_parameters);
                                shader_function.main_values = string_builder_string(main_values);
                            } break;
                            case cparse_Node_PARAMETER: case cparse_Node_TYPE: {
                                for (u32 i = 0; i < child_count; i += 1) {
                                    bool is_const = cparse_node_kind(nodes[children[i]]) == cparse_Node_CONST;
                                    if (!is_const) text = string_print(scratch.arena, "%S%s%S", text, text.count > 0 ? " " : "", child_texts[i]);
                                }
                            } break;
                            case cparse_Node_SPECIFIER: {
                                bool is_static_at_top_level = token_kind == cparse_Token_STATIC && shader_scope_depth == 0;
                                bool is_supported = is_static_at_top_level || token_kind == cparse_Token_INLINE || token_kind == cparse_Token_TYPEDEF;
                                if (!is_supported) error = "this can't be used in shader code";
                            } break;
                            case cparse_Node_STRUCT: {
                                shader_scope_depth -= child_count > 0;
                                String_Builder builder = {0};
                                string_builder_print(scratch.arena, &builder, "{\n");
                                for (u32 i = 0; i < child_count; i += 1) string_builder_print(scratch.arena, &builder, "%S%s", child_texts[i], child_texts[i].count > 0 ? "\n" : "");
                                string_builder_print(scratch.arena, &builder, "}");
                                text = string_builder_string(builder);
                                if (child_count == 0) error = "in shader code, name a struct with `typedef`";
                            } break;

                            case cparse_Node_BLOCK: {
                                shader_scope_depth -= 1;
                                String_Builder builder = {0};
                                string_builder_print(scratch.arena, &builder, "{\n");
                                for (u32 i = 0; i < child_count; i += 1) {
                                    bool writes_locations = is_hlsl || build_mode == Build_Mode_DEBUG;
                                    if (child_texts[i].count > 0 && writes_locations) {
                                        cparse_Location location = cparse_token_location(&parser, cparse_node_token_index(nodes[children[i]]));
                                        bool is_near = shader_line > 0 && location.buffer_index == shader_line_location.buffer_index;
                                        if (is_near) {
                                            const char *buffer = lexer.buffers[location.buffer_index];
                                            for (u32 at = shader_line_location.byte_index; at < location.byte_index; at += 1) shader_line += buffer[at] == '\n';
                                            for (u32 at = location.byte_index; at < shader_line_location.byte_index; at += 1) shader_line -= buffer[at] == '\n';
                                        } else {
                                            int column = 0;
                                            shader_line = cparse_location_line(&lexer, location, &column);
                                        }
                                        shader_line_location = location;
                                        string_builder_print(scratch.arena, &builder, "#line %d", shader_line);
                                        if (is_hlsl) {
                                            String path = string_print(scratch.arena, "%S", base_string_from_cparse_string(lexer.paths[location.buffer_index]));
                                            char *path_data = (char *)path.data;
                                            for (u64 path_index = 0; path_index < path.count; path_index += 1) {
                                                if (path_data[path_index] == '\\') path_data[path_index] = '/';
                                            }
                                            string_builder_print(scratch.arena, &builder, " \"%S\"", path);
                                        }
                                        string_builder_print(scratch.arena, &builder, "\n");
                                    }
                                    if (child_texts[i].count > 0) string_builder_print(scratch.arena, &builder, "%S\n", child_texts[i]);
                                }
                                string_builder_print(scratch.arena, &builder, "}");
                                text = string_builder_string(builder);
                            } break;
                            case cparse_Node_BREAK: text = S("break;"); break;
                            case cparse_Node_CASE: {
                                text = string_print(scratch.arena, "case %S:", child_texts[0]);
                                if (child_count > 1) error = "shader code has no `case` ranges. Write a `case` for each value";
                            } break;
                            case cparse_Node_CONTINUE: text = S("continue;"); break;
                            case cparse_Node_DEFAULT: text = S("default:"); break;
                            case cparse_Node_DO: {
                                enum { BODY = 1, CONDITION = 3 };
                                text = string_print(scratch.arena, "do\n%S\nwhile (%S);", child_texts[BODY], child_texts[CONDITION]);
                            } break;
                            case cparse_Node_EMPTY: text = S(";"); break;
                            case cparse_Node_FOR: {
                                enum { START = 1, CONDITION = 3, STEP = 5, BODY = 7 };
                                shader_scope_depth -= 1;
                                bool start_has_semicolon = cparse_node_kind(nodes[children[START]]) == cparse_Node_DECLARATION || cparse_node_kind(nodes[children[START]]) == cparse_Node_EMPTY;
                                String condition = cparse_node_kind(nodes[children[CONDITION]]) == cparse_Node_EMPTY ? S("") : child_texts[CONDITION];
                                String step = cparse_node_kind(nodes[children[STEP]]) == cparse_Node_EMPTY ? S("") : child_texts[STEP];
                                text = string_print(scratch.arena, "for (%S%s %S; %S)\n%S", child_texts[START], start_has_semicolon ? "" : ";", condition, step, child_texts[BODY]);
                            } break;
                            case cparse_Node_IF: {
                                enum { CONDITION = 0, THEN = 2, ELSE = 4 };
                                bool is_in_loop = false;
                                for (u32 i = node_index + 1; is_hlsl && !is_in_loop && i < parser.node_count; i += 1) {
                                    bool is_parent = i + 1 - nodes[i].subtree_size <= node_index;
                                    cparse_Node_Kind parent_kind = is_parent ? cparse_node_kind(nodes[i]) : cparse_Node_ERROR;
                                    is_in_loop = parent_kind == cparse_Node_DO || parent_kind == cparse_Node_FOR || parent_kind == cparse_Node_WHILE;
                                }

                                text = string_print(scratch.arena, "%sif (%S)\n%S", is_in_loop ? "[branch] " : "", child_texts[CONDITION], child_texts[THEN]);
                                if (child_count > ELSE) text = string_print(scratch.arena, "%S\nelse\n%S", text, child_texts[ELSE]);
                            } break;
                            case cparse_Node_RETURN: text = child_count > 0 ? string_print(scratch.arena, "return %S;", child_texts[0]) : S("return;"); break;
                            case cparse_Node_STATEMENT: text = string_print(scratch.arena, "%S;", child_texts[0]); break;
                            case cparse_Node_SWITCH: {
                                enum { VALUE = 0, BODY = 2 };
                                text = string_print(scratch.arena, "switch (%S)\n%S", child_texts[VALUE], child_texts[BODY]);
                            } break;
                            case cparse_Node_WHILE: {
                                enum { CONDITION = 1, BODY = 3 };
                                text = string_print(scratch.arena, "while (%S)\n%S", child_texts[CONDITION], child_texts[BODY]);
                            } break;

                            case cparse_Node_POINTER: error = "shader code can't have pointers"; break;
                            default: error = "this can't be used in shader code"; break;
                        }

                        shader_is_matrix_from_node_index[node_index] = is_matrix;
                        shader_text_from_node_index[node_index] = text;
                        bool is_first_error = error != 0 && shader_error == 0;
                        if (is_first_error) {
                            shader_error = error;
                            shader_error_token_index = error_token_index;
                        }
                    }

                    if (rules_apply_to_declaration) {
                        cparse_Token_Kind token_kind = cparse_token_kind(tokens[token_index]);
                        u32 last_index = node_index - 1;
                        u32 number_type_index = BUILD_NUMBER_TYPE_NONE;
                        u32 index_types_index = INDEX_TYPES_NONE;
                        u32 index_types_expected_index = INDEX_TYPES_NONE;
                        u32 index_types_given_index = INDEX_TYPES_NONE;
                        u32 maths_number_type_index = 0;
                        u32 mixed_number_type_index = 0;
                        u32 number_always_smaller_type_index = 0;
                        u64 conversion_count = 0;
                        u64 list_count = 0;

                        switch (kind) {
                            case cparse_Node_NAME: {
                                cparse_Symbol symbol = symbols.symbols[symbol_or_type_index];
                                u32 from_symbol = number_type_or_index_types_index_from_symbol_index[symbol_or_type_index];
                                if (symbol.kind == cparse_Symbol_ENUM_CONSTANT) number_type_index = from_symbol != 0 ? from_symbol : BUILD_NUMBER_TYPE_CONSTANT;
                                if (symbol.kind == cparse_Symbol_FUNCTION || symbol.kind == cparse_Symbol_VARIABLE) {
                                    number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, symbol.data.type_index);
                                    index_types_index = from_symbol == INDEX_TYPES_CALLED_BEFORE_KNOWN ? INDEX_TYPES_NONE : from_symbol;
                                }
                                if (symbol.kind == cparse_Symbol_FUNCTION) {
                                    function_names = arena_array_reserve(scratch.arena, function_names, function_name_count, &function_name_capacity, function_name_count + 1);
                                    function_names[function_name_count] = (Build_Function_Name){ .identifier_index = symbol.identifier_index, .token_index = token_index };
                                    function_name_count += 1;
                                }
                            } break;
                            case cparse_Node_LITERAL: {
                                bool is_string = cparse_Token_STRING <= token_kind && token_kind <= cparse_Token__STRING_LAST;
                                if (!is_string) number_type_index = BUILD_NUMBER_TYPE_CONSTANT;
                            } break;
                            case cparse_Node_CAST: case cparse_Node_GENERIC: case cparse_Node_STATEMENT_EXPRESSION: {
                                number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, symbol_or_type_index);
                                if (kind == cparse_Node_CAST) {
                                    conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                    conversions[conversion_count] = (Build_Conversion){ .node_index = last_index, .number_type_index = BUILD_NUMBER_TYPE_NONE, .type_index = symbol_or_type_index };
                                    conversion_count += 1;
                                }
                            } break;
                            case cparse_Node_COMPOUND_LITERAL: {
                                number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, symbol_or_type_index);
                                lists = arena_array_reserve(scratch.arena, lists, list_count, &list_capacity, list_count + 1);
                                lists[list_count] = (Build_List){ .node_index = last_index, .type_index = symbol_or_type_index };
                                list_count += 1;
                            } break;
                            case cparse_Node_MEMBER: {
                                number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, symbol_or_type_index);
                                index_types_index = index_types_index_from_field_index[symbols.fields[cparse_member_field_index(&parser, node_index)].declared_field_index];
                            } break;
                            case cparse_Node_INDEX: {
                                number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, symbol_or_type_index);
                                u32 array_index = last_index - nodes[last_index].subtree_size;
                                u32 array_index_types_index = number_from_node_index[array_index].index_types_index;
                                Build_Index_Types array_index_types = index_types[array_index_types_index];
                                index_types_index = array_index_types.inner_index_types_index;

                                conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                u32 expected = array_index_types.number_type_index != 0 ? array_index_types.number_type_index : (u32)BUILD_NUMBER_TYPE_PLAIN;
                                conversions[conversion_count] = (Build_Conversion){ .node_index = last_index, .number_type_index = expected };
                                conversion_count += 1;
                            } break;
                            case cparse_Node_CALL: {
                                number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, symbol_or_type_index);
                                u32 called_index = cparse_called_node_index(nodes, node_index);
                                index_types_index = number_from_node_index[called_index].index_types_index;
                                u32 called_symbol_index = cparse_node_kind(nodes[called_index]) == cparse_Node_NAME ? symbols.symbol_or_type_index_from_node_index[called_index] : 0;
                                bool calls_function = symbols.symbols[called_symbol_index].kind == cparse_Symbol_FUNCTION;
                                bool is_named = !calls_function;
                                for (u64 i = function_name_count; !is_named && i > 0; i -= 1) {
                                    Build_Function_Name *name = &function_names[i - 1];
                                    is_named = name->token_index == cparse_node_token_index(nodes[called_index]);
                                    if (is_named) name->is_allowed = true;
                                }
                                bool calls_os_pointer = build_type_is_called_by_os(&symbols.types, is_called_by_os_from_identifier_index, cparse_node_type_index(&parser, build_node_dereferenced(&parser, called_index)));
                                bool rules_apply_to_call = calls_os_pointer && rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index];
                                if (rules_apply_to_call) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, token_index);
                                    build_report(&reports[0], &lexer, report_location, "only the OS may call this pointer. Call the function by its name\n");
                                }
                                if (calls_function && index_types_index == 0) number_type_or_index_types_index_from_symbol_index[called_symbol_index] = INDEX_TYPES_CALLED_BEFORE_KNOWN;

                                cparse_Type function = cparse_called_function_type(&parser, node_index);
                                u32 last_parameter_type_index = cparse_type_kind(function) == cparse_Node_FUNCTION ? function.detail : 0;
                                if (cparse_type_kind(symbols.types.types[last_parameter_type_index]) == cparse_Node_ELLIPSIS) last_parameter_type_index = symbols.types.types[last_parameter_type_index].detail;
                                u32 parameter_count = 0;
                                for (u32 i = last_parameter_type_index; i != 0 && parameter_count < symbols.types.type_count; i = symbols.types.types[i].detail) parameter_count += 1;
                                assert(parameter_count < symbols.types.type_count);

                                u32 arguments_left = cparse_node_child_count(nodes, node_index) - 1;
                                u32 parameter_type_index = last_parameter_type_index;
                                for (u32 argument_index = node_index; arguments_left > 0 && cparse_node_child_previous(nodes, node_index, &argument_index); arguments_left -= 1) if (arguments_left <= parameter_count) {
                                    cparse_Type parameter = symbols.types.types[parameter_type_index];
                                    conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                    conversions[conversion_count] = (Build_Conversion){
                                        .node_index = argument_index,
                                        .number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, cparse_type_inner_type_index(parameter)),
                                        .type_index = cparse_type_inner_type_index(parameter),
                                    };
                                    conversion_count += 1;
                                    parameter_type_index = parameter.detail;

                                    for (u64 i = 0; calls_function && i < parameter_index_types_count; i += 1) {
                                        u32 given = number_from_node_index[argument_index].index_types_index;
                                        Build_Parameter_Index_Types expected = parameter_index_types[i];
                                        bool is_this = expected.function_symbol_index == called_symbol_index && expected.parameter_index == arguments_left - 1;
                                        if (is_this && given != expected.index_types_index) {
                                            index_types_expected_index = expected.index_types_index;
                                            index_types_given_index = given;
                                        }
                                    }
                                }
                            } break;
                            case cparse_Node_PREFIX: case cparse_Node_POSTFIX: {
                                Build_Node_Number operand = number_from_node_index[last_index];
                                number_type_index = operand.number_type_index;
                                Build_Number_Type operand_type = number_types[operand.number_type_index];
                                bool is_maths = operand_type.is_enum;
                                if (kind == cparse_Node_PREFIX) switch (token_kind) {
                                    case '!': number_type_index = BUILD_NUMBER_TYPE_PLAIN; is_maths = false; break;
                                    case '&': number_type_index = BUILD_NUMBER_TYPE_NONE; is_maths = false; break;
                                    case '*': {
                                        number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, symbol_or_type_index);
                                        index_types_index = index_types[operand.index_types_index].inner_index_types_index;
                                        is_maths = false;
                                    } break;
                                    case '~': is_maths = is_maths && !operand_type.is_bit_set; break;
                                    case cparse_Token_ALIGNOF: case cparse_Token_SIZEOF: number_type_index = BUILD_NUMBER_TYPE_CONSTANT; is_maths = false; break;
                                    case cparse_Token_EXTENSION: index_types_index = operand.index_types_index; is_maths = false; break;
                                    default: break;
                                }
                                if (is_maths) maths_number_type_index = operand.number_type_index;
                            } break;
                            case cparse_Node_INFIX: case cparse_Node_TERNARY: {
                                bool is_ternary = kind == cparse_Node_TERNARY;
                                bool token_is_logic = token_kind == cparse_Token_AND || token_kind == cparse_Token_OR;
                                bool is_logic = !is_ternary && token_is_logic;
                                u32 right_index = last_index;
                                u32 left_index = right_index - nodes[right_index].subtree_size - (is_ternary || is_logic);
                                if (cparse_node_kind(nodes[left_index]) == cparse_Node_TERNARY_CONDITION) left_index -= 1;

                                bool is_assignment = false;
                                bool is_bit_maths = false;
                                bool is_comparison = false;
                                bool is_equality = false;
                                bool is_shift = false;
                                bool sets_left = false;
                                if (!is_ternary) switch (token_kind) {
                                    case '=': is_assignment = true; break;
                                    case '<': case '>': case cparse_Token_GREATER_THAN_OR_EQUAL: case cparse_Token_LESS_THAN_OR_EQUAL: is_comparison = true; break;
                                    case cparse_Token_EQUALITY_CHECK: case cparse_Token_NOT_EQUALS: is_comparison = true; is_equality = true; break;
                                    case '&': case '|': case '^': is_bit_maths = true; break;
                                    case cparse_Token_BIT_AND_ASSIGN: case cparse_Token_BIT_OR_ASSIGN: case cparse_Token_XOR_ASSIGN: is_bit_maths = true; sets_left = true; break;
                                    case cparse_Token_LEFT_SHIFT: case cparse_Token_RIGHT_SHIFT: is_shift = true; break;
                                    case cparse_Token_LEFT_SHIFT_ASSIGN: case cparse_Token_RIGHT_SHIFT_ASSIGN: is_shift = true; sets_left = true; break;
                                    case cparse_Token_DIVIDE_ASSIGN: case cparse_Token_MINUS_ASSIGN: case cparse_Token_MODULO_ASSIGN:
                                    case cparse_Token_MULTIPLY_ASSIGN: case cparse_Token_PLUS_ASSIGN: sets_left = true; break;
                                    default: break;
                                }

                                Build_Node_Number left = number_from_node_index[left_index];
                                Build_Node_Number right = number_from_node_index[right_index];
                                bool left_wins = sets_left || is_assignment || is_shift || right.number_type_index < left.number_type_index;

                                u32 winner = left_wins ? left.number_type_index : right.number_type_index;
                                number_type_index = winner;
                                bool one_is_constant = left.number_type_index == BUILD_NUMBER_TYPE_CONSTANT || right.number_type_index == BUILD_NUMBER_TYPE_CONSTANT;
                                bool one_is_plain = left.number_type_index == BUILD_NUMBER_TYPE_PLAIN || right.number_type_index == BUILD_NUMBER_TYPE_PLAIN;
                                if (one_is_constant && one_is_plain) number_type_index = BUILD_NUMBER_TYPE_PLAIN;
                                bool one_is_not_number = left.number_type_index == BUILD_NUMBER_TYPE_NONE || right.number_type_index == BUILD_NUMBER_TYPE_NONE;
                                if (one_is_not_number) number_type_index = BUILD_NUMBER_TYPE_NONE;
                                if (is_logic || is_comparison) number_type_index = BUILD_NUMBER_TYPE_PLAIN;
                                bool is_comma = !is_ternary && token_kind == ',';
                                if (is_comma) number_type_index = right.number_type_index;

                                Build_Number_Type left_type = number_types[left.number_type_index];
                                bool is_loop_step = token_kind == cparse_Token_PLUS_ASSIGN && !left_type.is_bit_set && right.number_type_index == BUILD_NUMBER_TYPE_CONSTANT;
                                is_loop_step = is_loop_step && cparse_node_kind(nodes[node_index + 1]) == cparse_Node_LOOP_STEP && cparse_constant_value(&parser, right_index).bits == 1;
                                bool is_maths = !is_ternary && !is_logic && !is_comma && !is_assignment && !is_comparison;
                                bool left_is_counted_enum = left_type.is_enum && !left_type.is_bit_set;
                                Build_Number_Type right_type = number_types[right.number_type_index];
                                bool right_is_counted_enum = right_type.is_enum && !right_type.is_bit_set;
                                bool one_is_counted_enum = left_is_counted_enum || right_is_counted_enum;
                                bool is_bit_set_maths = is_bit_maths && !one_is_counted_enum;
                                if (is_maths && !is_bit_set_maths && !is_loop_step) maths_number_type_index = left_type.is_enum ? left.number_type_index : right_type.is_enum ? right.number_type_index : 0;
                                bool one_is_bit_set = left_type.is_bit_set || right_type.is_bit_set;
                                bool orders_bit_set = is_comparison && !is_equality && one_is_bit_set;
                                if (orders_bit_set) maths_number_type_index = left_type.is_bit_set ? left.number_type_index : right.number_type_index;

                                bool needs_same_type = !is_logic && !is_comma && !is_shift && !is_loop_step && maths_number_type_index == 0;
                                if (needs_same_type) {
                                    conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                    u32 loser_index = left_wins ? right_index : left_index;
                                    bool is_pointer_maths = is_maths && one_is_not_number;
                                    conversions[conversion_count] = (Build_Conversion){
                                        .node_index = is_pointer_maths ? (left.number_type_index == BUILD_NUMBER_TYPE_NONE ? right_index : left_index) : loser_index,
                                        .number_type_index = is_pointer_maths ? (u32)BUILD_NUMBER_TYPE_PLAIN : winner,
                                        .type_index = is_assignment ? cparse_node_type_index(&parser, left_index) : 0,
                                    };
                                    conversion_count += 1;
                                }

                                for (u32 side = 0; is_comparison && left.number_type_index == right.number_type_index && side < 2; side += 1) {
                                    u32 side_index = side == 0 ? left_index : right_index;
                                    cparse_Symbol symbol = symbols.symbols[cparse_node_kind(nodes[side_index]) == cparse_Node_NAME ? symbols.symbol_or_type_index_from_node_index[side_index] : 0];
                                    bool is_too_big = left_type.value_max != 0 && symbol.kind == cparse_Symbol_ENUM_CONSTANT && symbol.data.enum_value > 0 && (u32)symbol.data.enum_value > left_type.value_max;
                                    if (is_too_big) number_always_smaller_type_index = left.number_type_index;
                                }

                                if (is_ternary) {
                                    index_types_index = left.index_types_index != 0 ? left.index_types_index : right.index_types_index;
                                    if (left.index_types_index != 0 && right.index_types_index != 0) {
                                        index_types_expected_index = left.index_types_index;
                                        index_types_given_index = right.index_types_index;
                                    }
                                }
                                if (is_assignment) {
                                    index_types_index = left.index_types_index;
                                    bool left_is_name = cparse_node_kind(nodes[left_index]) == cparse_Node_NAME;
                                    u32 left_symbol_index = left_is_name ? symbols.symbol_or_type_index_from_node_index[left_index] : 0;
                                    bool left_is_local = left_symbol_index != 0 && !symbols.symbols[left_symbol_index].is_at_file_scope;
                                    if (left_is_local && left.index_types_index == 0) number_type_or_index_types_index_from_symbol_index[left_symbol_index] = right.index_types_index;
                                    else if (right.number_type_index != BUILD_NUMBER_TYPE_CONSTANT) {
                                        index_types_expected_index = left.index_types_index;
                                        index_types_given_index = right.index_types_index;
                                    }
                                }
                            } break;
                            case cparse_Node_INITIALIZER: {
                                u32 symbol_index = symbols.symbol_or_type_index_from_node_index[node_index - node.subtree_size];
                                u32 type_index = symbols.symbols[symbol_index].data.type_index;
                                u32 symbol_index_types_index = number_type_or_index_types_index_from_symbol_index[symbol_index];
                                bool is_list = cparse_node_kind(nodes[last_index]) == cparse_Node_INITIALIZER_LIST;
                                if (is_list) {
                                    lists = arena_array_reserve(scratch.arena, lists, list_count, &list_capacity, list_count + 1);
                                    lists[list_count] = (Build_List){ .node_index = last_index, .type_index = type_index, .index_types_index = symbol_index_types_index, .variable_identifier_index = symbols.symbols[symbol_index].identifier_index };
                                    list_count += 1;
                                } else {
                                    conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                    conversions[conversion_count] = (Build_Conversion){
                                        .node_index = last_index,
                                        .number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, type_index),
                                        .type_index = type_index,
                                    };
                                    conversion_count += 1;
                                    if (symbol_index_types_index == 0) number_type_or_index_types_index_from_symbol_index[symbol_index] = number_from_node_index[last_index].index_types_index;
                                }
                            } break;
                            case cparse_Node_DECLARATOR: {
                                enum { DIMENSION_COUNT_MAX = 8 };
                                u16 dimensions[DIMENSION_COUNT_MAX] = {0};
                                u32 dimension_count = 0;
                                u32 child_count_max = nodes[node_index].subtree_size - 1;
                                for (u32 i = 0, child_index = node_index; i < child_count_max && cparse_node_child_previous(nodes, node_index, &child_index) && cparse_node_kind(nodes[child_index]) == cparse_Node_ARRAY; i += 1) {
                                    enum { SUBTREE_SIZE_WITH_ONE_NAME = 2 };
                                    ensure(dimension_count < DIMENSION_COUNT_MAX);
                                    bool is_one_name = nodes[child_index].subtree_size == SUBTREE_SIZE_WITH_ONE_NAME && cparse_node_kind(nodes[child_index - 1]) == cparse_Node_NAME;
                                    u16 size_type_index = is_one_name ? number_from_node_index[child_index - 1].number_type_index : 0;
                                    dimensions[dimension_count] = number_types[size_type_index].is_enum ? size_type_index : 0;
                                    dimension_count += 1;
                                }

                                cparse_Symbol symbol = symbols.symbols[symbol_or_type_index];
                                while (dimension_count > 0) {
                                    dimension_count -= 1;
                                    Build_Index_Types wanted = { .number_type_index = dimensions[dimension_count], .inner_index_types_index = (u16)index_types_index };
                                    bool is_needed = wanted.number_type_index != 0 || wanted.inner_index_types_index != 0;
                                    u32 found_index = 0;
                                    for (u32 i = INDEX_TYPES_FIRST; is_needed && found_index == 0 && i < index_types_count; i += 1) {
                                        bool is_same = index_types[i].number_type_index == wanted.number_type_index && index_types[i].inner_index_types_index == wanted.inner_index_types_index;
                                        if (is_same) found_index = i;
                                    }
                                    if (is_needed && found_index == 0) {
                                        index_types = arena_array_reserve(scratch.arena, index_types, index_types_count, &index_types_capacity, index_types_count + 1);
                                        index_types[index_types_count] = wanted;
                                        found_index = index_types_count;
                                        index_types_count += 1;
                                        ensure(index_types_count <= 0xffff);
                                    }
                                    index_types_index = found_index;
                                }

                                bool is_function = symbol.kind == cparse_Symbol_FUNCTION;
                                bool is_first_declaration = is_function && symbol.declaration_token_index == cparse_node_token_index(nodes[node_index]);
                                if (is_first_declaration) {
                                    number_type_or_index_types_index_from_symbol_index[symbol_or_type_index] = INDEX_TYPES_NONE;
                                    for (u64 i = 0; !symbol.is_at_file_scope && i < parameter_index_types_count; i += 1) if (parameter_index_types[i].function_symbol_index == symbol_or_type_index) parameter_index_types[i].function_symbol_index = 0;
                                }
                                for (u32 child_number = 0, child_index = node_index; child_number < child_count_max && is_function && cparse_node_child_previous(nodes, node_index, &child_index); child_number += 1) if (cparse_node_kind(nodes[child_index]) == cparse_Node_FUNCTION) {
                                    u32 parameters_left = 0;
                                    u32 parameter_count_max = nodes[child_index].subtree_size - 1;
                                    for (u32 parameter_number = 0, i = child_index; parameter_number < parameter_count_max && cparse_node_child_previous(nodes, child_index, &i); parameter_number += 1) parameters_left += cparse_node_kind(nodes[i]) == cparse_Node_PARAMETER;
                                    for (u32 parameter_number = 0, i = child_index; parameter_number < parameter_count_max && cparse_node_child_previous(nodes, child_index, &i); parameter_number += 1) if (cparse_node_kind(nodes[i]) == cparse_Node_PARAMETER) {
                                        parameters_left -= 1;
                                        u32 parameter_index_types_index = cparse_node_kind(nodes[i - 1]) == cparse_Node_DECLARATOR ? number_from_node_index[i - 1].index_types_index : 0;
                                        if (parameter_index_types_index != 0) {
                                            parameter_index_types = arena_array_reserve(scratch.arena, parameter_index_types, parameter_index_types_count, &parameter_index_types_capacity, parameter_index_types_count + 1);
                                            parameter_index_types[parameter_index_types_count] = (Build_Parameter_Index_Types){
                                                .function_symbol_index = symbol_or_type_index,
                                                .parameter_index = parameters_left,
                                                .index_types_index = parameter_index_types_index,
                                            };
                                            parameter_index_types_count += 1;
                                        }
                                    }
                                }
                                bool is_definition = is_function && node_index + 1 < parser.node_count && cparse_node_kind(nodes[node_index + 1]) == cparse_Node_BLOCK_OPEN;
                                if (is_definition) current_function_symbol_index = symbol_or_type_index;
                                if (symbol_or_type_index != 0 && !is_function) number_type_or_index_types_index_from_symbol_index[symbol_or_type_index] = (u16)index_types_index;
                            } break;
                            case cparse_Node_ENUMERATOR: number_type_or_index_types_index_from_symbol_index[symbol_or_type_index] = 0; break;
                            case cparse_Node_STRUCT: case cparse_Node_UNION: if (node.subtree_size > 1) {
                                u32 struct_index = symbols.types.types[symbol_or_type_index].detail;
                                u32 declaration_count_max = nodes[node_index].subtree_size - 1;
                                for (u32 declaration_number = 0, declaration_index = node_index; declaration_number < declaration_count_max && cparse_node_child_previous(nodes, node_index, &declaration_index); declaration_number += 1) {
                                    u32 part_count_max = nodes[declaration_index].subtree_size - 1;
                                    for (u32 part_number = 0, part_index = declaration_index; part_number < part_count_max && cparse_node_child_previous(nodes, declaration_index, &part_index); part_number += 1) {
                                        bool is_field = cparse_node_kind(nodes[part_index]) == cparse_Node_DECLARATOR;
                                        u32 identifier_index = is_field ? cparse_token_identifier_index(&parser, cparse_node_token_index(nodes[part_index])) : 0;
                                        u32 field_index = cparse_field_index(&symbols, struct_index, identifier_index);
                                        if (field_index != 0) index_types_index_from_field_index[field_index] = number_from_node_index[part_index].index_types_index;
                                    }
                                }
                            } break;
                            case cparse_Node_DECLARATION: {
                                u32 enum_index = 0;
                                u32 typedef_symbol_index = 0;
                                u32 child_count_max = nodes[node_index].subtree_size - 1;
                                for (u32 i = 0, child_index = node_index; i < child_count_max && cparse_node_child_previous(nodes, node_index, &child_index); i += 1) {
                                    u32 child_symbol_index = symbols.symbol_or_type_index_from_node_index[child_index];
                                    bool is_declarator = cparse_node_kind(nodes[child_index]) == cparse_Node_DECLARATOR;
                                    if (is_declarator && symbols.symbols[child_symbol_index].kind == cparse_Symbol_TYPEDEF) typedef_symbol_index = child_symbol_index;
                                    if (cparse_node_kind(nodes[child_index]) == cparse_Node_ENUM) enum_index = child_index;
                                }

                                cparse_Symbol declared = symbols.symbols[typedef_symbol_index];
                                bool names_number = typedef_symbol_index != 0 && build_number_type_index(&symbols.types, number_type_index_from_identifier_index, declared.data.type_index) != BUILD_NUMBER_TYPE_NONE;
                                bool is_indistinct = false;
                                for (u64 i = 0; names_number && i < mark_count; i += 1) if (marks[i].meta == Build_Meta_INDISTINCT && marks[i].applies_to_identifier_index == declared.identifier_index) {
                                    marks[i].is_used = true;
                                    is_indistinct = true;
                                }

                                bool is_distinct = names_number && !is_indistinct && rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index];
                                u32 number_type_index_of_declaration = 0;
                                if (is_distinct) {
                                    u64 size = cparse_type_layout(&symbols, declared.data.type_index).size;
                                    number_types = arena_array_reserve(scratch.arena, number_types, number_type_count, &number_type_capacity, number_type_count + 1);
                                    number_types[number_type_count] = (Build_Number_Type){ .identifier_index = declared.identifier_index, .value_max = size < sizeof(u32) ? (1u << (8 * size)) - 1 : 0 };
                                    number_type_index_of_declaration = number_type_count;
                                    number_type_count += 1;
                                    ensure(number_type_count <= 0xffff);
                                }
                                if (typedef_symbol_index != 0) number_type_index_from_identifier_index[declared.identifier_index] = (u16)number_type_index_of_declaration;

                                bool enum_is_nameless = enum_index != 0 && cparse_node_token_kind(&parser, enum_index) != cparse_Token_IDENTIFIER;
                                bool belongs_to_previous = enum_is_nameless && enum_index == last_index;
                                u32 enum_number_type_index = belongs_to_previous ? number_type_index_of_previous_declaration : number_type_index_of_declaration;
                                if (enum_index != 0 && enum_number_type_index != 0) {
                                    Build_Number_Type *enum_type = &number_types[enum_number_type_index];
                                    enum_type->is_enum = true;
                                    bool has_bits = false;
                                    bool has_plain = false;
                                    u32 enumerator_count_max = nodes[enum_index].subtree_size - 1;
                                    for (u32 i = 0, child_index = enum_index; i < enumerator_count_max && cparse_node_child_previous(nodes, enum_index, &child_index); i += 1) if (cparse_node_kind(nodes[child_index]) == cparse_Node_ENUMERATOR) {
                                        u32 enumerator_symbol_index = symbols.symbol_or_type_index_from_node_index[child_index];
                                        int value = symbols.symbols[enumerator_symbol_index].data.enum_value;
                                        number_type_or_index_types_index_from_symbol_index[enumerator_symbol_index] = (u16)enum_number_type_index;
                                        bool is_character = 0 < value && value < 128;
                                        if (is_character) enum_type->characters[value / 64] |= (u64)1 << (value % 64);

                                        bool has_value = nodes[child_index].subtree_size > 1;
                                        cparse_Token_Kind value_token_kind = has_value ? cparse_node_token_kind(&parser, child_index - 1) : 0;
                                        cparse_Node_Kind value_kind = has_value ? cparse_node_kind(nodes[child_index - 1]) : 0;
                                        bool is_bits = value_kind == cparse_Node_INFIX && value_token_kind == cparse_Token_LEFT_SHIFT;
                                        has_bits = has_bits || is_bits;
                                        bool combines_bits = value_token_kind == '|' || value_token_kind == '&' || value_token_kind == '^';
                                        bool combines_two = value_kind == cparse_Node_INFIX && combines_bits;
                                        bool inverts_one = value_kind == cparse_Node_PREFIX && value_token_kind == '~';
                                        bool is_combination = combines_two || inverts_one;
                                        bool is_plain = !is_bits && !is_combination && value != 0 && value_kind != cparse_Node_NAME;
                                        has_plain = has_plain || is_plain;
                                    }
                                    enum_type->is_bit_set = has_bits && !has_plain;
                                    if (has_bits && has_plain) mixed_number_type_index = enum_number_type_index;
                                }
                                number_type_index_of_previous_declaration = enum_index == 0 ? number_type_index_of_declaration : 0;
                            } break;
                            case cparse_Node_RETURN: if (node.subtree_size > 1) {
                                cparse_Symbol function = symbols.symbols[current_function_symbol_index];
                                u32 return_type_index = cparse_type_inner_type_index(symbols.types.types[cparse_type_skip(&symbols.types, function.data.type_index, CPARSE_TYPE_TYPEDEF)]);
                                conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                conversions[conversion_count] = (Build_Conversion){
                                    .node_index = last_index,
                                    .number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, return_type_index),
                                    .type_index = return_type_index,
                                };
                                conversion_count += 1;

                                index_types_given_index = number_from_node_index[last_index].index_types_index;
                                u16 *function_index_types_index = &number_type_or_index_types_index_from_symbol_index[current_function_symbol_index];
                                if (index_types_given_index != 0 && *function_index_types_index == 0) *function_index_types_index = (u16)index_types_given_index;
                                bool returns_zero = number_from_node_index[last_index].number_type_index == BUILD_NUMBER_TYPE_CONSTANT;
                                bool is_known = *function_index_types_index != 0 && *function_index_types_index != INDEX_TYPES_CALLED_BEFORE_KNOWN;
                                bool is_known_and_not_zero = is_known && !returns_zero;
                                if (index_types_given_index != 0 || is_known_and_not_zero) index_types_expected_index = *function_index_types_index;
                            } break;
                            case cparse_Node_SWITCH_OPEN: {
                                u16 switched = number_from_node_index[last_index].number_type_index;
                                if (number_types[switched].is_bit_set) maths_number_type_index = switched;
                                ensure(switch_depth < CPARSE_PARSER_DEPTH_MAX);
                                number_type_index_from_switch_depth[switch_depth] = switched;
                                switch_depth += 1;
                            } break;
                            case cparse_Node_SWITCH: switch_depth -= 1; break;
                            case cparse_Node_CASE: {
                                u32 value_count_max = nodes[node_index].subtree_size - 1;
                                for (u32 i = 0, value_index = node_index; i < value_count_max && cparse_node_child_previous(nodes, node_index, &value_index); i += 1) {
                                    conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                    conversions[conversion_count] = (Build_Conversion){ .node_index = value_index, .number_type_index = number_type_index_from_switch_depth[switch_depth - 1] };
                                    conversion_count += 1;
                                }
                            } break;
                            default: break;
                        }

                        for (u32 list_number = 0; list_number < parsed_node_count && list_count > 0; list_number += 1) {
                            list_count -= 1;
                            Build_List list = lists[list_count];
                            u32 child_count = cparse_node_child_count(nodes, list.node_index);
                            list_values = arena_array_reserve(scratch.arena, list_values, 0, &list_value_capacity, child_count + 1);
                            u32 value_count = cparse_initializer_list_values(&parser, list.node_index, list.type_index, list_values);

                            u32 table_enum_type_index = index_types[list.index_types_index].number_type_index;
                            cparse_Type table_type = cparse_type_plain(&symbols.types, list.type_index);
                            bool must_be_complete = number_types[table_enum_type_index].is_enum && cparse_type_kind(table_type) == cparse_Node_ARRAY && value_count > 0;
                            bool may_be_all_zero = value_count == 1 && list_values[0].designator_node_index == 0;
                            if (must_be_complete && may_be_all_zero) {
                                cparse_Constant only_value = cparse_constant_value(&parser, list_values[0].value_node_index);
                                must_be_complete = !only_value.is_known || only_value.bits != 0;
                            }
                            if (must_be_complete) {
                                u32 element_type_index = symbols.types.types[cparse_type_inner_type_index(table_type)].type_index_without_typedefs;
                                cparse_Node_Kind element_kind = cparse_type_kind(symbols.types.types[cparse_type_skip(&symbols.types, element_type_index, CPARSE_TYPE_QUALIFIERS)]);
                                must_be_complete = element_kind != cparse_Node_BOOL;
                            }
                            if (must_be_complete) {
                                Build_Value_Range *entries = arena_make(scratch.arena, value_count, Build_Value_Range);
                                u32 entry_count = 0;
                                for (u32 i = 0; i < value_count; i += 1) if (list_values[i].error_kind == 0) {
                                    u32 repeat_count = list_values[i].sets_whole_position ? list_values[i].repeat_count : 1;
                                    entries[entry_count] = (Build_Value_Range){ .first = list_values[i].position, .last = list_values[i].position + repeat_count - 1 };
                                    entry_count += 1;
                                }
                                String absent = build_enum_values_absent(scratch.arena, &parser, number_type_or_index_types_index_from_symbol_index, table_enum_type_index, entries, entry_count, table_type.detail - 1);

                                u32 list_token_index = cparse_node_token_index(nodes[list.node_index]);
                                bool is_partial = false;
                                for (u64 i = 0; absent.count > 0 && i < mark_count; i += 1) if (marks[i].meta == Build_Meta_PARTIAL) {
                                    bool is_right_before = marks[i].applies_to_identifier_index == 0 && marks[i].token_index == list_token_index;
                                    bool is_named = list.variable_identifier_index != 0 && marks[i].applies_to_identifier_index == list.variable_identifier_index;
                                    if (is_right_before || is_named) {
                                        marks[i].is_used = true;
                                        is_partial = true;
                                    }
                                }

                                if (absent.count > 0 && !is_partial) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, list_token_index);
                                    build_report(&reports[0], &lexer, report_location, "this table has no entry for %S. Either add it, or use `META(partial)` before the `{` if 0 is fine\n", absent);
                                }
                            }

                            for (u32 value_index = 0; value_index < value_count; value_index += 1) if (list_values[value_index].error_kind == 0) {
                                enum { DESIGNATOR_COUNT_MAX = 16 };
                                u32 designator_indices[DESIGNATOR_COUNT_MAX] = {0};
                                u32 designator_count = 0;
                                cparse_Initializer_Value value = list_values[value_index];
                                bool reads_designators = value.designator_node_index != 0;
                                for (u32 i = 0, sibling_index = value.value_node_index; i < child_count && reads_designators && cparse_node_child_previous(nodes, list.node_index, &sibling_index); i += 1) {
                                    cparse_Node_Kind sibling_kind = cparse_node_kind(nodes[sibling_index]);
                                    reads_designators = sibling_kind == cparse_Node_DESIGNATOR_INDEX || sibling_kind == cparse_Node_DESIGNATOR_MEMBER;
                                    if (reads_designators) {
                                        ensure(designator_count < DESIGNATOR_COUNT_MAX);
                                        designator_indices[designator_count] = sibling_index;
                                        designator_count += 1;
                                    }
                                }

                                cparse_Type part_type = cparse_type_plain(&symbols.types, list.type_index);
                                u32 part_index_types_index = list.index_types_index;
                                if (designator_count == 0) {
                                    bool is_array = cparse_type_kind(part_type) == cparse_Node_ARRAY;
                                    if (is_array) part_index_types_index = index_types[part_index_types_index].inner_index_types_index;
                                    bool is_struct = cparse_type_kind(part_type) == cparse_Node_STRUCT || cparse_type_kind(part_type) == cparse_Node_UNION;
                                    if (is_struct) part_index_types_index = index_types_index_from_field_index[symbols.structs[part_type.detail].first_field_index + value.position];
                                    if (!value.sets_whole_position) part_index_types_index = 0;
                                }
                                while (designator_count > 0) {
                                    designator_count -= 1;
                                    u32 inner_type_index = 0;
                                    u32 designator_index = designator_indices[designator_count];
                                    bool is_member = cparse_node_kind(nodes[designator_index]) == cparse_Node_DESIGNATOR_MEMBER;
                                    if (is_member) {
                                        u32 identifier_index = cparse_token_identifier_index(&parser, cparse_node_token_index(nodes[designator_index]));
                                        cparse_Field field = symbols.fields[cparse_field_index(&symbols, part_type.detail, identifier_index)];
                                        inner_type_index = field.type_index;
                                        part_index_types_index = index_types_index_from_field_index[field.declared_field_index];
                                    } else {
                                        u32 expected = index_types[part_index_types_index].number_type_index;
                                        if (expected == 0) expected = BUILD_NUMBER_TYPE_PLAIN;
                                        u32 index_count_max = nodes[designator_index].subtree_size - 1;
                                        for (u32 i = 0, index_index = designator_index; i < index_count_max && cparse_node_child_previous(nodes, designator_index, &index_index); i += 1) {
                                            conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                            conversions[conversion_count] = (Build_Conversion){ .node_index = index_index, .number_type_index = expected };
                                            conversion_count += 1;
                                        }
                                        inner_type_index = cparse_type_inner_type_index(part_type);
                                        part_index_types_index = index_types[part_index_types_index].inner_index_types_index;
                                    }
                                    part_type = cparse_type_plain(&symbols.types, inner_type_index);
                                }

                                bool is_inner_list = cparse_node_kind(nodes[value.value_node_index]) == cparse_Node_INITIALIZER_LIST;
                                if (is_inner_list) {
                                    lists = arena_array_reserve(scratch.arena, lists, list_count, &list_capacity, list_count + 1);
                                    lists[list_count] = (Build_List){ .node_index = value.value_node_index, .type_index = value.type_index, .index_types_index = part_index_types_index };
                                    list_count += 1;
                                } else {
                                    conversions = arena_array_reserve(scratch.arena, conversions, conversion_count, &conversion_capacity, conversion_count + 1);
                                    conversions[conversion_count] = (Build_Conversion){
                                        .node_index = value.value_node_index,
                                        .number_type_index = build_number_type_index(&symbols.types, number_type_index_from_identifier_index, value.type_index),
                                        .type_index = value.type_index,
                                    };
                                    conversion_count += 1;
                                }
                            }
                        }

                        for (u64 i = 0; i < conversion_count; i += 1) {
                            Build_Conversion conversion = conversions[i];
                            u32 given_token_index = cparse_node_token_index(nodes[conversion.node_index]);
                            if (conversion.type_index != 0) {
                                bool goes_to_os = build_type_is_called_by_os(&symbols.types, is_called_by_os_from_identifier_index, conversion.type_index);
                                u32 name_index = goes_to_os && cparse_node_is(&parser, conversion.node_index, cparse_Node_PREFIX, '&') ? conversion.node_index - 1 : conversion.node_index;
                                bool is_name = cparse_node_kind(nodes[name_index]) == cparse_Node_NAME;
                                bool given_must_be_checked = goes_to_os && rules_apply_from_buffer_index[cparse_token_location(&parser, given_token_index).buffer_index];
                                for (u64 name_number = function_name_count; given_must_be_checked && is_name && name_number > 0; name_number -= 1) {
                                    Build_Function_Name *name = &function_names[name_number - 1];
                                    is_name = name->token_index > cparse_node_token_index(nodes[name_index]);
                                    if (name->token_index == cparse_node_token_index(nodes[name_index])) name->is_allowed = true;
                                }

                                bool is_dropped = cparse_type_kind(cparse_type_plain(&symbols.types, conversion.type_index)) == cparse_Node_VOID;
                                bool may_lose_mark = !goes_to_os && !is_dropped;
                                bool loses_mark = may_lose_mark && build_type_is_called_by_os(&symbols.types, is_called_by_os_from_identifier_index, cparse_node_type_index(&parser, build_node_dereferenced(&parser, conversion.node_index)));
                                bool loses_checked_mark = loses_mark && rules_apply_from_buffer_index[cparse_token_location(&parser, given_token_index).buffer_index];
                                if (loses_checked_mark) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, given_token_index);
                                    build_report(&reports[0], &lexer, report_location, "this cast loses `META(called_by_os)`. Use a type that has it\n");
                                }
                            }

                            u32 expected = conversion.number_type_index;
                            Build_Number_Type expected_type = number_types[expected];
                            u32 given = number_from_node_index[conversion.node_index].number_type_index;
                            bool both_are_numbers = expected != BUILD_NUMBER_TYPE_NONE && given != BUILD_NUMBER_TYPE_NONE;
                            bool one_is_distinct = expected >= BUILD_NUMBER_TYPE_FIRST_DISTINCT || given >= BUILD_NUMBER_TYPE_FIRST_DISTINCT;
                            bool is_wrong = both_are_numbers && one_is_distinct && expected != given;

                            bool given_is_constant = given == BUILD_NUMBER_TYPE_CONSTANT;
                            if (is_wrong && given_is_constant) {
                                cparse_Constant value = cparse_constant_value(&parser, conversion.node_index);
                                bool is_character = cparse_node_kind(nodes[conversion.node_index]) == cparse_Node_LITERAL && cparse_token_kind(tokens[given_token_index]) == cparse_Token_CHARACTER;
                                bool names_value = is_character && value.is_known && value.bits < 128 && !!(expected_type.characters[value.bits / 64] >> (value.bits % 64) & 1);
                                bool is_zero = value.is_known && value.bits == 0;
                                is_wrong = expected_type.is_enum && !is_zero && !names_value;
                            }

                            if (is_wrong) {
                                cparse_Location given_location = cparse_token_location(&parser, given_token_index);
                                bool rules_apply_to_given = rules_apply_from_buffer_index[given_location.buffer_index];
                                if (rules_apply_to_given) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, given_token_index);
                                    String expected_name = base_string_from_cparse_string(cparse_identifier_string(&lexer, expected_type.identifier_index));
                                    String given_name = base_string_from_cparse_string(cparse_identifier_string(&lexer, number_types[given].identifier_index));
                                    if (given_is_constant) build_report(&reports[0], &lexer, report_location, "expected `%S`, got a number. Either use a name from `%S`, or cast if no name fits\n", expected_name, expected_name);
                                    else if (given == BUILD_NUMBER_TYPE_PLAIN) build_report(&reports[0], &lexer, report_location, "expected `%S`, got a plain number. Either fix its type, or cast if you mean to convert it\n", expected_name);
                                    else if (expected < BUILD_NUMBER_TYPE_FIRST_DISTINCT) build_report(&reports[0], &lexer, report_location, "expected a plain number, got `%S`. Cast if you mean to convert it\n", given_name);
                                    else build_report(&reports[0], &lexer, report_location, "expected `%S`, got `%S`. Is this the right variable? Cast if you mean to convert it\n", expected_name, given_name);
                                }
                            }
                        }

                        bool pointer_changes_index = index_types_expected_index != 0 && index_types_expected_index != index_types_given_index;
                        String problem = {0};
                        if (pointer_changes_index) {
                            problem = S("this pointer is already used for an array with another index type. Use a new pointer");
                            if (kind == cparse_Node_CALL) problem = S("this function expects an array with another index type");
                            if (kind == cparse_Node_RETURN) problem = S("this function already returns an array with another index type");
                            if (index_types_expected_index == INDEX_TYPES_CALLED_BEFORE_KNOWN) problem = S("this function returns an array with an index type. Define it above its first call");
                        }

                        bool is_in_enumerator = false;
                        for (u32 i = node_index + 1; maths_number_type_index != 0 && !is_in_enumerator && i < parser.node_count; i += 1) {
                            is_in_enumerator = cparse_node_kind(nodes[i]) == cparse_Node_ENUMERATOR && i - nodes[i].subtree_size < node_index;
                        }
                        if (maths_number_type_index != 0 && !is_in_enumerator) {
                            number_type_index = BUILD_NUMBER_TYPE_NONE;
                            Build_Number_Type type = number_types[maths_number_type_index];
                            const char *allowed = type.is_bit_set ? "`|`, `&`, `^`, `~`, `==` and `!=`" : "comparing";
                            problem = string_print(scratch.arena, "`%S` only allows %s. Cast it if you need its number", base_string_from_cparse_string(cparse_identifier_string(&lexer, type.identifier_index)), allowed);
                        }
                        if (mixed_number_type_index != 0) {
                            String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, number_types[mixed_number_type_index].identifier_index));
                            problem = string_print(scratch.arena, "`%S` mixes flags and counted values. Split it into two types", name);
                        }
                        if (number_always_smaller_type_index != 0) {
                            String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, number_types[number_always_smaller_type_index].identifier_index));
                            problem = string_print(scratch.arena, "`%S` can't hold this value, so the result is always the same. Use a larger type", name);
                        }
                        bool rules_apply = problem.count > 0 && rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index];
                        if (rules_apply) {
                            cparse_Location report_location = cparse_token_use_location(&parser, token_index);
                            build_report(&reports[0], &lexer, report_location, "%S\n", problem);
                        }

                        number_from_node_index[node_index] = (Build_Node_Number){ .number_type_index = (u16)number_type_index, .index_types_index = (u16)index_types_index };
                    }

                    bool may_set = kind == cparse_Node_INFIX || kind == cparse_Node_PREFIX || kind == cparse_Node_POSTFIX;
                    bool runs_code = kind == cparse_Node_CALL;
                    if (may_set) runs_code = build_effect(&parser, node_index) == Build_Effect_SETS;
                    if (runs_code) {
                        while (macro_use_index + 1 < parser.macro_use_count && macro_uses[macro_use_index + 1].first_token_index <= token_index) macro_use_index += 1;
                        while (macro_use_index > 0 && macro_uses[macro_use_index].first_token_index > token_index) macro_use_index -= 1;
                        runs_code = parser.macro_use_count > 0 && macro_uses[macro_use_index].end_byte_index != 0 && rules_apply_from_buffer_index[macro_uses[macro_use_index].location.buffer_index];
                    }
                    for (u32 i = node_index + 1; runs_code && i < parser.node_count && cparse_node_kind(nodes[i]) != cparse_Node_STATEMENT; i += 1) if (i - nodes[i].subtree_size < node_index) {
                        cparse_Token_Kind outer_token_kind = cparse_node_token_kind(&parser, i);
                        bool asks_layout = outer_token_kind == cparse_Token_SIZEOF || outer_token_kind == cparse_Token_ALIGNOF;
                        bool is_size = cparse_node_kind(nodes[i]) == cparse_Node_PREFIX && asks_layout;
                        runs_code = !is_size && cparse_node_kind(nodes[i]) != cparse_Node_TYPEOF;
                    }
                    if (runs_code) {
                        u64 same_index = effect_in_macro_count;
                        for (u64 i = effect_in_macro_count; i > 0 && same_index == effect_in_macro_count; i -= 1) {
                            Build_Effect_In_Macro other = effects_in_macros[i - 1];
                            bool is_same = other.macro_use_index == macro_use_index && nodes[other.node_index].subtree_size == node.subtree_size;
                            for (u32 part = 0; is_same && part < node.subtree_size; part += 1) {
                                cparse_Node a = nodes[node_index - part];
                                cparse_Location location_a = cparse_token_location(&parser, cparse_node_token_index(a));
                                cparse_Node b = nodes[other.node_index - part];
                                cparse_Location location_b = cparse_token_location(&parser, cparse_node_token_index(b));
                                is_same = cparse_node_kind(a) == cparse_node_kind(b) && location_a.buffer_index == location_b.buffer_index && location_a.byte_index == location_b.byte_index;
                            }
                            if (is_same) same_index = i - 1;
                        }

                        bool is_new = same_index == effect_in_macro_count;
                        if (is_new) {
                            effects_in_macros = arena_array_reserve(scratch.arena, effects_in_macros, effect_in_macro_count, &effect_in_macro_capacity, effect_in_macro_count + 1);
                            effects_in_macros[effect_in_macro_count] = (Build_Effect_In_Macro){ .node_index = node_index, .macro_use_index = macro_use_index };
                            effect_in_macro_count += 1;
                        } else if (!effects_in_macros[same_index].is_reported) {
                            effects_in_macros[same_index].is_reported = true;
                            cparse_Location report_location = cparse_token_use_location(&parser, token_index);
                            String name = base_string_from_cparse_string(cparse_token_string_at(&parser, token_index - (kind == cparse_Node_CALL)));
                            build_report(&reports[0], &lexer, report_location, "this macro runs `%S` more than once. Pass a variable instead\n", name);
                        }
                    }

                    bool is_needed_by_rules = kind == cparse_Node_DECLARATOR || kind == cparse_Node_FUNCTION_DEFINITION || kind == cparse_Node_NAME || kind == cparse_Node_SPECIFIER;
                    if (rules_apply_to_declaration || is_needed_by_rules) switch (kind) {
                        case cparse_Node_DECLARATION: {
                            u32 uninitialised_token_index = 0;
                            u32 uninitialised_symbol_index = 0;
                            u32 uninitialised_variable_count = 0;
                            bool uninitialised_is_array = false;
                            bool has_initialiser = false;
                            bool may_be_uninitialised = false;
                            u32 child_count_max = nodes[node_index].subtree_size - 1;
                            for (u32 i = 0, child_index = node_index; i < child_count_max && cparse_node_child_previous(nodes, node_index, &child_index); i += 1) {
                                u32 child_token_index = cparse_node_token_index(nodes[child_index]);
                                switch (cparse_node_kind(nodes[child_index])) {
                                    case cparse_Node_INITIALIZER: has_initialiser = true; break;
                                    case cparse_Node_DECLARATOR: {
                                        u32 symbol_index = symbols.symbol_or_type_index_from_node_index[child_index];
                                        cparse_Symbol declared = symbols.symbols[symbol_index];
                                        bool is_local = declared.kind == cparse_Symbol_VARIABLE && !declared.is_at_file_scope && !declared.is_global;
                                        if (is_local && !has_initialiser) {
                                            u32 plain_type_index = cparse_type_skip(&symbols.types, declared.data.type_index, CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                            uninitialised_is_array = cparse_type_kind(symbols.types.types[plain_type_index]) == cparse_Node_ARRAY;
                                            uninitialised_token_index = child_token_index;
                                            uninitialised_symbol_index = symbol_index;
                                            uninitialised_variable_count += 1;
                                        }
                                        has_initialiser = false;
                                    } break;
                                    case cparse_Node_SPECIFIER: may_be_uninitialised = may_be_uninitialised || cparse_token_kind(tokens[child_token_index]) == cparse_Token_STATIC; break;
                                    case cparse_Node_NAMED_TYPE: may_be_uninitialised = may_be_uninitialised || string_equals(base_string_from_cparse_string(cparse_token_string_at(&parser, child_token_index)), S("va_list")); break;
                                    default: break;
                                }
                            }

                            u32 first_declarator_index = 0;
                            for (u32 i = 0, child_index = node_index; i < child_count_max && cparse_node_child_previous(nodes, node_index, &child_index); i += 1) if (cparse_node_kind(nodes[child_index]) == cparse_Node_DECLARATOR) first_declarator_index = child_index;
                            u32 declared_identifier_index = 0;
                            if (first_declarator_index != 0) declared_identifier_index = symbols.symbols[symbols.symbol_or_type_index_from_node_index[first_declarator_index]].identifier_index;

                            Build_Mark *compact = 0;
                            for (u64 i = 0; i < compact_mark_count; i += 1) {
                                Build_Mark *mark = &marks[compact_mark_indices[i]];
                                bool has_same_name = declared_identifier_index != 0 && mark->applies_to_identifier_index == declared_identifier_index;
                                if (has_same_name || mark->token_index == token_index) compact = mark;
                            }
                            for (u32 child_number = 0, child_index = node_index; child_number < child_count_max && compact != 0 && cparse_node_child_previous(nodes, node_index, &child_index); child_number += 1) if (cparse_node_kind(nodes[child_index]) == cparse_Node_STRUCT) {
                                cparse_Struct found = symbols.structs[symbols.types.types[symbols.symbol_or_type_index_from_node_index[child_index]].detail];
                                compact->is_used = true;

                                u64 smallest_size = 0;
                                u32 placed_count = 0;
                                String_Builder order = {0};
                                for (u32 alignment = found.alignment; alignment > 0; alignment /= 2) {
                                    for (u32 i = 0; i < found.field_count; i += 1) {
                                        cparse_Field field = symbols.fields[found.first_field_index + i];
                                        String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, field.identifier_index));
                                        cparse_Layout layout = cparse_type_layout(&symbols, field.type_index);
                                        bool is_placed_now = layout.alignment == alignment && !string_starts_with(name, S("padding"));
                                        if (is_placed_now) {
                                            smallest_size += layout.size;
                                            string_builder_print(scratch.arena, &order, "%s`%S`", placed_count == 0 ? "" : ", ", name.count > 0 ? name : S("struct or union without a name"));
                                            placed_count += 1;
                                        }
                                    }
                                }
                                if (found.alignment > 0) smallest_size = (smallest_size + found.alignment - 1) / found.alignment * found.alignment;

                                if (found.size == 0) {
                                    cparse_Location report_location = compact->location;
                                    build_report(&reports[0], &lexer, report_location, "can't check `META(compact)`, because the layout of this struct is unknown\n");
                                }
                                if (smallest_size < found.size) {
                                    cparse_Location report_location = compact->location;
                                    build_report(&reports[0], &lexer, report_location, "this struct has %u bytes, but only needs %llu. Order its fields like this: %S\n", found.size, smallest_size, string_builder_string(order));
                                }
                            }

                            u32 next_call_node_index = 0;
                            u32 next_first_node_index = node_index + 1;
                            bool may_be_filled_by_memcpy = uninitialised_variable_count == 1 && !may_be_uninitialised;
                            for (u32 i = next_first_node_index; may_be_filled_by_memcpy && i + 1 < parser.node_count; i += 1) {
                                bool starts_next_statement = i + 1 - nodes[i].subtree_size == next_first_node_index;
                                bool is_whole_statement = cparse_node_kind(nodes[i + 1]) == cparse_Node_STATEMENT;
                                if (starts_next_statement && is_whole_statement && cparse_node_kind(nodes[i]) == cparse_Node_CALL) next_call_node_index = i;
                                may_be_filled_by_memcpy = cparse_node_kind(nodes[i]) != cparse_Node_STATEMENT;
                            }

                            enum { MEMCPY_NAME = 0, MEMCPY_DESTINATION, MEMCPY_SOURCE, MEMCPY_SIZE, MEMCPY_PART_COUNT };
                            bool is_filled_by_memcpy = false;
                            if (next_call_node_index != 0 && cparse_node_child_count(nodes, next_call_node_index) == MEMCPY_PART_COUNT) {
                                u32 parts[MEMCPY_PART_COUNT] = {0};
                                u32 part = MEMCPY_PART_COUNT;
                                u32 call_part_count_max = nodes[next_call_node_index].subtree_size - 1;
                                for (u32 i = 0, child_index = next_call_node_index; i < call_part_count_max && cparse_node_child_previous(nodes, next_call_node_index, &child_index); i += 1) {
                                    part -= 1;
                                    u32 part_index = child_index;
                                    while (part_index > 0 && cparse_node_kind(nodes[part_index]) == cparse_Node_CAST) part_index -= 1;
                                    parts[part] = part_index;
                                }

                                String function_name = build_node_text(&parser, parts[MEMCPY_NAME]);
                                String memcpy_name = S("memcpy");
                                bool is_memcpy = function_name.count >= memcpy_name.count;
                                is_memcpy = is_memcpy && string_equals(string_range(function_name, function_name.count - memcpy_name.count, function_name.count), memcpy_name);

                                u32 destination = parts[MEMCPY_DESTINATION];
                                bool takes_address = cparse_node_is(&parser, destination, cparse_Node_PREFIX, '&');
                                destination -= takes_address;
                                bool destination_ok = takes_address || uninitialised_is_array;
                                destination_ok = destination_ok && cparse_node_kind(nodes[destination]) == cparse_Node_NAME;
                                destination_ok = destination_ok && symbols.symbol_or_type_index_from_node_index[destination] == uninitialised_symbol_index;

                                u32 size = parts[MEMCPY_SIZE];
                                bool size_ok = cparse_node_is(&parser, size, cparse_Node_PREFIX, cparse_Token_SIZEOF);
                                size_ok = size_ok && cparse_node_kind(nodes[size - 1]) == cparse_Node_NAME;
                                size_ok = size_ok && symbols.symbol_or_type_index_from_node_index[size - 1] == uninitialised_symbol_index;

                                is_filled_by_memcpy = is_memcpy && destination_ok && size_ok;
                            }

                            if (uninitialised_token_index != 0 && !may_be_uninitialised && !is_filled_by_memcpy) {
                                bool rules_apply = rules_apply_from_buffer_index[cparse_token_location(&parser, uninitialised_token_index).buffer_index];

                                bool is_marked = false;
                                for (u64 i = 0; i < mark_count; i += 1) if (marks[i].meta == Build_Meta_UNINITIALISED && marks[i].token_index == token_index) {
                                    is_marked = true;
                                    marks[i].is_used = true;
                                }

                                if (rules_apply && !is_marked) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, uninitialised_token_index);
                                    String name = base_string_from_cparse_string(cparse_token_string_at(&parser, uninitialised_token_index));
                                    build_report(&reports[0], &lexer, report_location, "initialise `%S`, or use `META(uninitialised)` if needed for performance\n", name);
                                }
                            }

                            for (u32 i = 0, child_index = node_index; i < child_count_max && cparse_node_child_previous(nodes, node_index, &child_index); i += 1) {
                                cparse_Node declarator = nodes[child_index];
                                bool is_declarator = cparse_node_kind(declarator) == cparse_Node_DECLARATOR;
                                cparse_Symbol declared = symbols.symbols[is_declarator ? symbols.symbol_or_type_index_from_node_index[child_index] : 0];
                                u32 name_token_index = cparse_node_token_index(declarator);

                                bool is_shader = is_declarator && shader_index < shader_count && shaders[shader_index].token_index < name_token_index;
                                if (is_shader) {
                                    bool is_directly_after = cparse_token_kind(tokens[shaders[shader_index].token_index]) == cparse_Token_EXTERN;
                                    u32 type_identifier_index = lexed.known_name_identifier_indices[Build_Known_Name_SHADER];
                                    u32 shader_type_index = symbols.symbols[cparse_symbol_index(&symbols, type_identifier_index, false)].data.type_index;
                                    u32 declared_type_index = declared.kind == cparse_Symbol_VARIABLE ? cparse_type_skip(&symbols.types, declared.data.type_index, CPARSE_TYPE_QUALIFIERS) : 0;
                                    bool is_shader_type = declared_type_index != 0 && symbols.types.types[declared_type_index].type_index_without_typedefs == symbols.types.types[shader_type_index].type_index_without_typedefs;
                                    if (is_directly_after && is_shader_type) shaders[shader_index].name = base_string_from_cparse_string(cparse_token_string_at(&parser, name_token_index));
                                    shader_index += 1;
                                }

                                bool is_function = declared.kind == cparse_Symbol_FUNCTION;
                                u64 link_end = is_function ? link_count : 0;
                                while (link_end > 0 && links[link_end - 1].token_index > name_token_index) link_end -= 1;

                                if (link_end > 0) {
                                    Build_Link *link = &links[link_end - 1];
                                    bool has_ended = link->token_index < first_token_index_after_ended_links || cparse_token_kind(tokens[link->token_index]) == '}';
                                    bool is_in_same_file = link->end_location.buffer_index == cparse_token_source_buffer_index(token_sources[name_token_index]);
                                    bool is_linked = !has_ended && is_in_same_file;

                                    if (is_linked) {
                                        if (link->function_count == 0) link->first_function_index = (u32)linked_function_count;
                                        link->function_count += 1;

                                        linked_functions = arena_array_reserve(scratch.arena, linked_functions, linked_function_count, &linked_function_capacity, linked_function_count + 1);
                                        linked_functions[linked_function_count] = declared.identifier_index;
                                        linked_function_count += 1;
                                    }
                                }
                            }
                        } break;
                        case cparse_Node_BREAK: case cparse_Node_CONTINUE: case cparse_Node_GOTO: case cparse_Node_RETURN: {
                            bool is_in_loop = false;
                            bool is_in_switch = false;
                            bool is_in_if = false;
                            bool has_statement_after = false;
                            bool parent_has_statement_after = false;
                            u32 function_index = 0;
                            u32 body_index = 0;
                            u32 body_statement_index = 0;
                            u32 child_index = node_index;
                            bool rules_apply = rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index];
                            bool is_break = kind == cparse_Node_BREAK;
                            bool is_return = kind == cparse_Node_RETURN;
                            bool leaves_code = is_break || is_return;
                            bool is_searching = rules_apply && leaves_code;
                            for (u32 i = node_index + 1; is_searching && i < parser.node_count; i += 1) {
                                bool is_parent = i + 1 - nodes[i].subtree_size <= node_index;
                                cparse_Node_Kind parent_kind = is_parent ? cparse_node_kind(nodes[i]) : cparse_Node_ERROR;
                                switch (parent_kind) {
                                    case cparse_Node_DO: case cparse_Node_FOR: case cparse_Node_WHILE: is_in_loop = true; break;
                                    case cparse_Node_IF: is_in_if = true; break;
                                    case cparse_Node_SWITCH: is_in_switch = true; break;
                                    case cparse_Node_FUNCTION_DEFINITION: function_index = i; break;
                                    default: break;
                                }

                                if (is_parent) {
                                    bool parent_continues = parent_has_statement_after && parent_kind != cparse_Node_SWITCH;
                                    has_statement_after = has_statement_after || parent_continues;
                                    parent_has_statement_after = parent_kind == cparse_Node_BLOCK && child_index + 1 != i;
                                    if (parent_kind == cparse_Node_BLOCK) {
                                        body_index = i;
                                        body_statement_index = child_index;
                                    }
                                    child_index = i;
                                }

                                bool has_break_target = is_in_loop || is_in_switch;
                                bool break_target_is_found = is_break && has_break_target;
                                is_searching = function_index == 0 && !break_target_is_found;
                            }

                            bool is_in_early_check = false;
                            if (is_return && has_statement_after && !is_in_loop) {
                                is_in_early_check = cparse_node_kind(nodes[body_statement_index]) == cparse_Node_IF;
                                u32 end_index = body_statement_index + 1;
                                u32 first_index = body_index + 1 - nodes[body_index].subtree_size;
                                u32 body_token_index = cparse_node_token_index(nodes[body_index]);
                                for (u32 statement_number = 0; statement_number < parsed_node_count && is_in_early_check && end_index > first_index; statement_number += 1) {
                                    u32 statement_index = end_index - 1;
                                    end_index -= nodes[statement_index].subtree_size;

                                    switch (cparse_node_kind(nodes[statement_index])) {
                                        case cparse_Node_BLOCK_OPEN: case cparse_Node_DECLARATION: case cparse_Node_EMPTY: case cparse_Node_FUNCTION_DEFINITION: case cparse_Node_STATIC_ASSERT: break;
                                        default: {
                                            bool is_check = cparse_node_kind(nodes[statement_index]) == cparse_Node_IF;
                                            u32 part_count_max = nodes[statement_index].subtree_size - 1;
                                            for (u32 i = 0, part_index = statement_index; i < part_count_max && cparse_node_child_previous(nodes, statement_index, &part_index); i += 1) {
                                                is_check = is_check && cparse_node_kind(nodes[part_index]) != cparse_Node_ELSE;
                                            }
                                            enum { BLOCK_CHILD_COUNT_WITH_ONE_STATEMENT = 2 };
                                            u32 check_body_index = statement_index - 1;
                                            bool is_block = cparse_node_kind(nodes[check_body_index]) == cparse_Node_BLOCK;
                                            if (is_block) {
                                                is_check = is_check && cparse_node_child_count(nodes, check_body_index) == BLOCK_CHILD_COUNT_WITH_ONE_STATEMENT;
                                                check_body_index -= 1;
                                            }
                                            is_check = is_check && cparse_node_kind(nodes[check_body_index]) == cparse_Node_RETURN;

                                            u32 statement_token_index = cparse_node_token_index(nodes[statement_index]);
                                            bool is_same_file = cparse_token_source_buffer_index(token_sources[statement_token_index]) == cparse_token_source_buffer_index(token_sources[body_token_index]);
                                            bool is_macro = !is_same_file || cparse_token_byte_index(tokens[statement_token_index]) < cparse_token_byte_index(tokens[body_token_index]);
                                            is_in_early_check = is_check || is_macro;
                                        } break;
                                    }
                                }
                            }

                            const char *violation = 0;
                            if (kind == cparse_Node_CONTINUE) violation = "don't use `continue`. Put the rest of the loop in an `if`";
                            else if (kind == cparse_Node_GOTO) violation = "don't use `goto`. Use an `if` or a loop";
                            else if (is_break && is_in_loop) violation = is_shader_code ? 0 : "don't `break` out of a loop. Use the loop condition";
                            else if (is_break && is_in_if) violation = "don't `break` in the middle of a `case`. Put the rest in an `if`";
                            else if (is_return && is_in_loop) violation = "don't `return` from a loop. Use the loop condition, and return at the end of the function";
                            else if (is_return && has_statement_after && !is_in_early_check) violation = "don't `return` in the middle of a function. Either return at the end, or check at the very top";

                            if (rules_apply && violation != 0) {
                                cparse_Location report_location = cparse_token_use_location(&parser, token_index);
                                build_report(&reports[0], &lexer, report_location, "%s\n", violation);
                            }
                        } break;
                        case cparse_Node_STRUCT: {
                            u32 struct_index = symbols.types.types[symbol_or_type_index].detail;
                            for (u64 i = 0; i < shader_flat_count; i += 1) {
                                u32 fields_after = 0;
                                Build_Shader_Flat *flat = &shader_flats[i];
                                bool is_inside = flat->struct_index == 0 && token_index < flat->token_index && flat->token_index <= last_token_index;
                                u32 child_count_max = nodes[node_index].subtree_size - 1;
                                for (u32 child_number = 0, child_index = node_index; child_number < child_count_max && is_inside && cparse_node_child_previous(nodes, node_index, &child_index); child_number += 1) {
                                    u32 part_count_max = nodes[child_index].subtree_size - 1;
                                    for (u32 part_number = 0, part_index = child_index; part_number < part_count_max && cparse_node_child_previous(nodes, child_index, &part_index); part_number += 1) {
                                        cparse_Node part = nodes[part_index];
                                        fields_after += cparse_node_kind(part) == cparse_Node_DECLARATOR && cparse_node_token_index(part) > flat->token_index;
                                    }
                                }
                                if (fields_after > 0) {
                                    cparse_Struct flat_struct = symbols.structs[struct_index];
                                    flat->struct_index = struct_index;
                                    flat->first_field_index = flat_struct.first_field_index + flat_struct.field_count - fields_after;
                                }
                            }
                        } break;
                        case cparse_Node_SWITCH: {
                            u32 enum_type_index = number_type_index_from_switch_depth[switch_depth];
                            bool rules_apply = rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index];
                            if (rules_apply && number_types[enum_type_index].is_enum) {
                                Build_Value_Range *cases = arena_make(scratch.arena, node.subtree_size, Build_Value_Range);
                                u32 case_count = 0;
                                u32 default_token_index = 0;
                                u32 part_index = node_index - 1;
                                for (u32 part_number = 0; part_number < parsed_node_count && part_index > node_index - node.subtree_size; part_number += 1) {
                                    cparse_Node_Kind part_kind = cparse_node_kind(nodes[part_index]);
                                    if (part_kind == cparse_Node_DEFAULT) default_token_index = cparse_node_token_index(nodes[part_index]);
                                    if (part_kind == cparse_Node_CASE) {
                                        u32 first_index = part_index - 1;
                                        u32 value_count_max = nodes[part_index].subtree_size - 1;
                                        for (u32 value_number = 0, value_index = part_index; value_number < value_count_max && cparse_node_child_previous(nodes, part_index, &value_index); value_number += 1) first_index = value_index;
                                        cases[case_count] = (Build_Value_Range){
                                            .first = cparse_constant_value(&parser, first_index).bits,
                                            .last = cparse_constant_value(&parser, part_index - 1).bits,
                                        };
                                        case_count += 1;
                                    }
                                    part_index -= part_kind == cparse_Node_SWITCH ? nodes[part_index].subtree_size : 1;
                                }

                                bool default_is_unreachable = false;
                                if (default_token_index != 0) {
                                    cparse_Location location = cparse_token_use_location(&parser, default_token_index + 2);
                                    const char *text = &lexer.buffers[location.buffer_index][location.byte_index];
                                    u64 statement_length = 0;
                                    while (statement_length < CPARSE_TOKEN_BYTE_INDEX_MAX && text[statement_length] != 0 && text[statement_length] != ';') statement_length += 1;
                                    default_is_unreachable = string_has((String){ .data = text, .count = statement_length }, S("unreachable")).ok;
                                }

                                String absent = build_enum_values_absent(scratch.arena, &parser, number_type_or_index_types_index_from_symbol_index, enum_type_index, cases, case_count, (u64)-1);
                                bool hides_forgotten = absent.count == 0 && !default_is_unreachable;
                                bool is_missing = absent.count > 0 && default_is_unreachable;
                                if (hides_forgotten || is_missing) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, token_index);
                                    if (is_missing) build_report(&reports[0], &lexer, report_location, "this `switch` has no `case` for %S\n", absent);
                                    else build_report(&reports[0], &lexer, report_location, "this `switch` handles every value. Use `default: unreachable;` to keep it that way\n");
                                }
                            }
                        } break;
                        case cparse_Node_INFIX: {
                            u32 whole_index = node_index;
                            cparse_Token_Kind join_kind = cparse_token_kind(tokens[token_index]);
                            bool is_join = join_kind == cparse_Token_AND || join_kind == cparse_Token_OR;
                            bool must_check = is_join && rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index];
                            bool is_in_expression = must_check;
                            for (u32 i = node_index + 1; is_in_expression && i < parser.node_count; i += 1) if (i - nodes[i].subtree_size < node_index) {
                                is_in_expression = cparse_node_kind(nodes[i]) <= cparse_Node_TERNARY_LEFT;
                                if (is_in_expression) whole_index = i;
                            }

                            u32 whole_node_count = nodes[whole_index].subtree_size;
                            u32 inner_first_index = whole_index + 1;
                            u32 join_first_index = whole_index + 1;
                            u32 negated_first_index = whole_index + 1;
                            bool is_mixed = false;
                            bool negates_group = false;
                            for (u32 part_number = 0; must_check && part_number < whole_node_count; part_number += 1) {
                                u32 part_index = whole_index - part_number;
                                cparse_Node part = nodes[part_index];
                                u32 part_first_index = part_index + 1 - part.subtree_size;
                                cparse_Node_Kind part_kind = cparse_node_kind(part);
                                bool is_other_expression = part_kind > cparse_Node_TERNARY_LEFT || part_kind == cparse_Node_STATEMENT_EXPRESSION;
                                if (is_other_expression) inner_first_index = MIN(inner_first_index, part_first_index);

                                bool is_part = part_index < inner_first_index;
                                cparse_Token_Kind part_token_kind = cparse_node_token_kind(&parser, part_index);
                                bool is_negation = is_part && part_kind == cparse_Node_PREFIX && part_token_kind == '!';
                                if (is_negation && part_index >= join_first_index) negated_first_index = MIN(negated_first_index, part_first_index);

                                bool part_is_join = part_token_kind == cparse_Token_AND || part_token_kind == cparse_Token_OR;
                                part_is_join = part_is_join && is_part && part_kind == cparse_Node_INFIX;
                                if (part_is_join) {
                                    bool is_outermost = join_first_index > whole_index;
                                    if (is_outermost) must_check = part_index == node_index;
                                    is_mixed = is_mixed || part_token_kind != join_kind;
                                    negates_group = negates_group || part_index >= negated_first_index;
                                    join_first_index = MIN(join_first_index, part_first_index);
                                }
                            }

                            bool is_hard_to_read = is_mixed || negates_group;
                            if (must_check && is_hard_to_read) {
                                cparse_Location report_location = cparse_token_use_location(&parser, token_index);
                                if (is_mixed) build_report(&reports[0], &lexer, report_location, "don't mix `&&` and `||`. Put the inner group in a named `bool`\n");
                                else build_report(&reports[0], &lexer, report_location, "don't use `!` on a group. Put the group in a named `bool`\n");
                            }
                        } break;
                        case cparse_Node_CAST: {
                            const cparse_Types *types = &symbols.types;
                            u32 cast_type_index = cparse_type_skip(types, types->types[cparse_node_type_index(&parser, node_index)].type_index_without_typedefs, CPARSE_TYPE_QUALIFIERS);
                            u32 value_index = node_index - 1;
                            u32 value_type_index = cparse_type_skip(types, types->types[cparse_node_type_index(&parser, value_index)].type_index_without_typedefs, CPARSE_TYPE_QUALIFIERS);
                            bool is_needless = cast_type_index != 0 && cast_type_index == value_type_index;

                            cparse_Location written = cparse_token_location(&parser, token_index);
                            cparse_Location used = cparse_token_use_location(&parser, token_index);
                            bool is_from_macro = written.buffer_index != used.buffer_index || written.byte_index < used.byte_index;
                            bool drops_index_type = number_from_node_index[value_index].index_types_index != number_from_node_index[node_index].index_types_index;
                            is_needless = is_needless && !drops_index_type && !is_from_macro && rules_apply_from_buffer_index[written.buffer_index];

                            u32 inner_type_indices[] = { cparse_node_type_index(&parser, node_index), cparse_node_type_index(&parser, value_index) };
                            u32 inner_number_type_indices[COUNT_OF(inner_type_indices)] = {0};
                            for (u32 i = 0; is_needless && i < COUNT_OF(inner_type_indices); i += 1) {
                                u32 inner_type_index = cparse_type_skip(types, inner_type_indices[i], CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                bool is_pointer = cparse_type_kind(types->types[inner_type_index]) == cparse_Node_POINTER;
                                u32 pointer_number = 0;
                                while (cparse_type_kind(types->types[inner_type_index]) == cparse_Node_POINTER && pointer_number < types->type_count) {
                                    pointer_number += 1;
                                    inner_type_indices[i] = cparse_type_inner_type_index(types->types[inner_type_index]);
                                    inner_type_index = cparse_type_skip(types, inner_type_indices[i], CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                }
                                assert(pointer_number < types->type_count);
                                inner_number_type_indices[i] = is_pointer ? build_number_type_index(types, number_type_index_from_identifier_index, inner_type_indices[i]) : number_from_node_index[i == 0 ? node_index : value_index].number_type_index;
                                if (inner_number_type_indices[i] == BUILD_NUMBER_TYPE_CONSTANT) inner_number_type_indices[i] = BUILD_NUMBER_TYPE_PLAIN;
                            }
                            is_needless = is_needless && inner_number_type_indices[0] == inner_number_type_indices[1];

                            for (u32 i = node_index + 1 - node.subtree_size; is_needless && i < node_index; i += 1) {
                                cparse_Token_Kind part_token_kind = cparse_node_token_kind(&parser, i);
                                bool token_asks_layout = part_token_kind == cparse_Token_SIZEOF || part_token_kind == cparse_Token_ALIGNOF;
                                bool asks_layout = cparse_node_kind(nodes[i]) == cparse_Node_PREFIX && token_asks_layout;
                                bool size_depends_on_target = asks_layout;

                                bool has_type = cparse_node_kind(nodes[i]) != cparse_Node_LITERAL;
                                u32 part_type_index = has_type ? cparse_node_type_index(&parser, i) : 0;
                                u32 plain_type_index = cparse_type_skip(types, part_type_index, CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                u32 type_number_max = types->type_count;
                                for (u32 type_number = 0; type_number < type_number_max && part_type_index != plain_type_index; type_number += 1) {
                                    cparse_Type part_type = types->types[part_type_index];
                                    String name = {0};
                                    if (cparse_type_kind(part_type) == cparse_Node_NAMED_TYPE) name = base_string_from_cparse_string(cparse_identifier_string(&lexer, part_type.detail));
                                    static const char *names[] = { "intptr_t", "ptrdiff_t", "size_t", "uintptr_t" };
                                    for (u32 name_index = 0; name_index < COUNT_OF(names); name_index += 1) size_depends_on_target = size_depends_on_target || string_equals(name, string_from_cstring(names[name_index]));
                                    part_type_index = cparse_type_inner_type_index(part_type);
                                }
                                if (size_depends_on_target) is_needless = false;
                            }

                            if (is_needless) {
                                cparse_Location report_location = used;
                                build_report(&reports[0], &lexer, report_location, "this cast does nothing. Delete it\n");
                            }
                        } break;
                        case cparse_Node_CALL: {
                            u32 callee_name_identifier_index = cparse_token_identifier_index(&parser, token_index - 1);
                            u32 result_type_index = cparse_type_skip(&symbols.types, cparse_node_type_index(&parser, node_index), CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                            cparse_Node_Kind result_kind = cparse_type_kind(symbols.types.types[result_type_index]);
                            bool has_result = result_kind != cparse_Node_ERROR && result_kind != cparse_Node_VOID;
                            if (callee_name_identifier_index != 0 && allows_ignored_result_from_identifier_index[callee_name_identifier_index]) has_result = false;
                            u32 function_node_index = node_index + 1 - node.subtree_size;
                            u32 order = cparse_node_token_index(nodes[function_node_index]);
                            bool starts_with_name = cparse_node_kind(nodes[function_node_index]) == cparse_Node_NAME;
                            cparse_Symbol called = symbols.symbols[starts_with_name ? symbols.symbol_or_type_index_from_node_index[function_node_index] : 0];
                            if (called.kind == cparse_Symbol_FUNCTION) {
                                calls = arena_array_reserve(scratch.arena, calls, call_count, &call_capacity, call_count + 1);
                                calls[call_count] = (Build_Call){ .from_identifier_index = current_global_identifier_index, .to_identifier_index = called.identifier_index, .token_index = order };
                                call_count += 1;
                            }

                            bool rules_apply_to_call = rules_apply_from_buffer_index[cparse_token_location(&parser, order).buffer_index];
                            bool result_goes_up = has_result && rules_apply_to_call;
                            bool result_is_ignored = false;
                            for (u32 up_number = 0, value_index = node_index; result_goes_up && up_number < parsed_node_count; up_number += 1) {
                                cparse_Node_Kind next_kind = cparse_node_kind(nodes[value_index + 1]);
                                bool ends_statement = next_kind == cparse_Node_STATEMENT || next_kind == cparse_Node_LOOP_OPEN || next_kind == cparse_Node_LOOP_STEP;

                                u32 parent_index = value_index + 1;
                                while (!ends_statement && parent_index < parser.node_count && parent_index + 1 - nodes[parent_index].subtree_size > value_index) parent_index += 1;
                                assert(parent_index < parser.node_count);
                                cparse_Node parent = nodes[parent_index];
                                bool is_last = parent_index == value_index + 1;

                                bool is_statement_expression_value = false;
                                if (next_kind == cparse_Node_STATEMENT && cparse_node_kind(nodes[value_index + 2]) == cparse_Node_BLOCK && cparse_node_kind(nodes[value_index + 3]) == cparse_Node_STATEMENT_EXPRESSION) {
                                    is_statement_expression_value = true;
                                    parent_index = value_index + 3;
                                }

                                bool goes_through = is_statement_expression_value;
                                bool is_left_of_comma = false;
                                if (!ends_statement) switch (cparse_node_kind(parent)) {
                                    case cparse_Node_CAST: {
                                        u32 cast_type_index = cparse_type_skip(&symbols.types, cparse_node_type_index(&parser, parent_index), CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS);
                                        goes_through = cparse_type_kind(symbols.types.types[cast_type_index]) != cparse_Node_VOID;
                                    } break;
                                    case cparse_Node_INFIX: {
                                        u32 parent_token_index = cparse_node_token_index(parent);
                                        cparse_Token_Kind operator_kind = cparse_token_kind(tokens[parent_token_index]);
                                        is_left_of_comma = operator_kind == ',' && !is_last;
                                        bool gives_last = operator_kind == ',' || operator_kind == cparse_Token_AND || operator_kind == cparse_Token_OR;
                                        goes_through = is_last && gives_last;
                                    } break;
                                    case cparse_Node_TERNARY: goes_through = next_kind != cparse_Node_TERNARY_CONDITION; break;
                                    default: break;
                                }

                                bool is_dropped_by_statement = ends_statement && !is_statement_expression_value;
                                result_is_ignored = is_left_of_comma || is_dropped_by_statement;
                                result_goes_up = goes_through && !result_is_ignored;
                                value_index = parent_index;
                            }
                            if (result_is_ignored) {
                                cparse_Location report_location = cparse_token_use_location(&parser, order);
                                String callee_name = callee_name_identifier_index != 0 ? base_string_from_cparse_string(cparse_token_string_at(&parser, token_index - 1)) : S("this call");
                                build_report(&reports[0], &lexer, report_location, "the result of `%S` is ignored. Either handle it, or discard with `(void)` if it doesn't matter here\n", callee_name);
                            }


                            cparse_Node callee = nodes[node_index + 1 - node.subtree_size];
                            u32 callee_identifier_index = 0;
                            if (cparse_node_kind(callee) == cparse_Node_NAME) callee_identifier_index = symbols.symbols[symbols.symbol_or_type_index_from_node_index[node_index + 1 - node.subtree_size]].identifier_index;
                            bool pair_ok = true;
                            String function = base_string_from_cparse_string(cparse_token_string_at(&parser, order));
                            bool is_in_pair = callee_identifier_index != 0 && is_closed_by_name_from_identifier_index[callee_identifier_index];
                            for (u64 pair_index = 0; pair_ok && is_in_pair && pair_index < mark_count; pair_index += 1) if (marks[pair_index].meta == Build_Meta_CLOSED_BY) {
                                Build_Mark pair = marks[pair_index];
                                bool opens = callee_identifier_index == pair.applies_to_identifier_index;
                                bool closes = callee_identifier_index == pair.value_identifier_index;
                                bool opens_or_closes = opens || closes;
                                bool must_check = opens_or_closes && rules_apply_from_buffer_index[cparse_token_location(&parser, order).buffer_index];

                                u32 statement_index = 0;
                                u32 block_index = 0;
                                bool is_direct = true;
                                for (u32 i = node_index + 1; must_check && block_index == 0 && i < parser.node_count; i += 1) if (i + 1 - nodes[i].subtree_size <= node_index) {
                                    cparse_Node_Kind parent_kind = cparse_node_kind(nodes[i]);
                                    bool parent_is_statement = parent_kind == cparse_Node_STATEMENT || parent_kind == cparse_Node_DECLARATION;
                                    cparse_Token_Kind parent_token_kind = cparse_node_token_kind(&parser, i);
                                    bool parent_is_logic = parent_token_kind == cparse_Token_AND || parent_token_kind == cparse_Token_OR;
                                    bool is_logic_part = parent_kind == cparse_Node_INFIX && parent_is_logic;
                                    bool is_condition = parent_kind == cparse_Node_TERNARY || is_logic_part;
                                    if (parent_kind == cparse_Node_BLOCK) block_index = i;
                                    else if (parent_is_statement && statement_index == 0) statement_index = i;
                                    else if (is_condition || statement_index != 0) is_direct = false;
                                }
                                is_direct = is_direct && statement_index != 0;

                                u32 child_count = must_check && is_direct ? cparse_node_child_count(nodes, block_index) : 0;
                                u32 *children = arena_make(scratch.arena, child_count, u32);
                                (void)cparse_node_children(nodes, block_index, children, child_count);

                                u32 open_count = 0;
                                u32 open_count_of_opener = 0;
                                bool has_other_end = false;
                                for (u32 i = 0; i < child_count; i += 1) {
                                    cparse_Node child = nodes[children[i]];
                                    cparse_Node_Kind child_kind = cparse_node_kind(child);
                                    bool child_is_statement = child_kind == cparse_Node_STATEMENT || child_kind == cparse_Node_DECLARATION;
                                    for (u32 part_index = children[i] + 1 - child.subtree_size; child_is_statement && part_index < children[i]; part_index += 1) if (cparse_node_kind(nodes[part_index]) == cparse_Node_CALL) {
                                        u32 part_callee_index = part_index + 1 - nodes[part_index].subtree_size;
                                        bool is_named = cparse_node_kind(nodes[part_callee_index]) == cparse_Node_NAME;
                                        u32 identifier_index = is_named ? symbols.symbols[symbols.symbol_or_type_index_from_node_index[part_callee_index]].identifier_index : 0;

                                        bool part_opens = false;
                                        for (u64 other_index = 0; identifier_index != 0 && is_closed_by_name_from_identifier_index[identifier_index] && other_index < mark_count; other_index += 1) if (marks[other_index].meta == Build_Meta_CLOSED_BY) {
                                            bool has_same_end = marks[other_index].value_identifier_index == pair.value_identifier_index;
                                            bool is_same_pair = has_same_end && marks[other_index].applies_to_identifier_index == identifier_index;
                                            part_opens = part_opens || is_same_pair;
                                        }
                                        bool part_closes = identifier_index == pair.value_identifier_index;

                                        if (part_closes && part_index == node_index) has_other_end = open_count > 0;
                                        if (part_closes && opens && open_count_of_opener > 0 && open_count == open_count_of_opener) has_other_end = true;
                                        if (part_opens) open_count += 1;
                                        if (part_opens && part_index == node_index) open_count_of_opener = open_count;
                                        if (part_closes && open_count > 0) open_count -= 1;
                                    }
                                }

                                pair_ok = !must_check || has_other_end;
                                if (!pair_ok) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, order);
                                    String opened_by = base_string_from_cparse_string(cparse_identifier_string(&lexer, pair.applies_to_identifier_index));
                                    String closed_by = base_string_from_cparse_string(cparse_identifier_string(&lexer, pair.value_identifier_index));
                                    if (!is_direct) build_report(&reports[0], &lexer, report_location, "`%S` must always run. Put it in its own statement, directly in the `{ }`\n", function);
                                    else if (opens) build_report(&reports[0], &lexer, report_location, "this `%S` is never closed. Call `%S` in the same `{ }`\n", opened_by, closed_by);
                                    else build_report(&reports[0], &lexer, report_location, "this `%S` closes nothing. Call `%S` first in the same `{ }`\n", closed_by, opened_by);
                                }
                            }

                            String raw_byte_function_prefixes[] = { S("ds_hash_"), S("memcmp") };
                            bool reads_raw_bytes = false;
                            for (u32 i = 0; i < COUNT_OF(raw_byte_function_prefixes); i += 1) reads_raw_bytes = reads_raw_bytes || string_starts_with(function, raw_byte_function_prefixes[i]);

                            String problem = {0};
                            u32 argument_count_max = nodes[node_index].subtree_size - 1;
                            for (u32 argument_number = 0, argument_index = node_index; argument_number < argument_count_max && reads_raw_bytes && problem.count == 0 && cparse_node_child_previous(nodes, node_index, &argument_index); argument_number += 1) {
                                u32 value_index = argument_index;
                                while (value_index > 0 && cparse_node_kind(nodes[value_index]) == cparse_Node_CAST) value_index -= 1;

                                cparse_Type pointer_type = build_node_type(&parser, value_index);
                                cparse_Location location = cparse_token_location(&parser, cparse_node_token_index(nodes[value_index]));

                                u32 *type_indices = arena_make(scratch.arena, 1, u32);
                                type_indices[0] = cparse_type_inner_type_index(pointer_type);
                                enum { INNER_FIELD_COUNT_MAX = 1 << 20 };
                                bool is_pointer = cparse_type_kind(pointer_type) == cparse_Node_POINTER || cparse_type_kind(pointer_type) == cparse_Node_ARRAY;
                                bool must_check = is_pointer && rules_apply_from_buffer_index[location.buffer_index];
                                u64 type_count = must_check;
                                u64 type_capacity = 1;
                                for (u64 i = 0; i < INNER_FIELD_COUNT_MAX && i < type_count && problem.count == 0; i += 1) {
                                    u32 type_index = type_indices[i];
                                    cparse_Type plain_type = cparse_type_plain(&symbols.types, type_index);
                                    u32 array_number = 0;
                                    while (cparse_type_kind(plain_type) == cparse_Node_ARRAY && array_number < symbols.types.type_count) {
                                        array_number += 1;
                                        type_index = cparse_type_inner_type_index(plain_type);
                                        plain_type = cparse_type_plain(&symbols.types, type_index);
                                    }
                                    assert(array_number < symbols.types.type_count);

                                    bool is_struct = cparse_type_kind(plain_type) == cparse_Node_STRUCT;
                                    bool is_union = cparse_type_kind(plain_type) == cparse_Node_UNION;
                                    cparse_Struct found = symbols.structs[is_struct || is_union ? plain_type.detail : 0];

                                    cparse_Type named_type = symbols.types.types[cparse_type_skip(&symbols.types, type_index, CPARSE_TYPE_QUALIFIERS)];
                                    bool has_typedef = cparse_type_kind(named_type) == cparse_Node_NAMED_TYPE;
                                    u32 name_identifier_index = has_typedef ? named_type.detail : found.identifier_index;
                                    String name = {0};
                                    if (name_identifier_index != 0) name = string_print(scratch.arena, "%S.", base_string_from_cparse_string(cparse_identifier_string(&lexer, name_identifier_index)));

                                    bool layout_is_known = found.size > 0 || found.field_count == 0;
                                    if (!layout_is_known) problem = string_print(scratch.arena, "this struct is compared or hashed, but its layout is unknown, so it may have padding. Use its fields instead");

                                    u32 filled_size = 0;
                                    String field_name = {0};
                                    for (u32 field_index = 0; field_index < found.field_count && problem.count == 0; field_index += 1) {
                                        cparse_Field field = symbols.fields[found.first_field_index + field_index];
                                        u32 field_size = (u32)cparse_type_layout(&symbols, field.type_index).size;
                                        u32 hidden_size = is_union ? found.size - field_size : field.offset - filled_size;
                                        if (is_struct && hidden_size > 0) problem = string_print(scratch.arena, "%u padding bytes after `%S%S` are compared or hashed, and may be garbage. Either reorder the fields, or add a `padding` field", hidden_size, name, field_name);
                                        if (field.identifier_index != 0) field_name = base_string_from_cparse_string(cparse_identifier_string(&lexer, field.identifier_index));
                                        if (is_union && hidden_size > 0) problem = string_print(scratch.arena, "%u bytes not covered by `%S%S` are compared or hashed, and may be garbage. Make all fields of the union the same size", hidden_size, name, field_name);

                                        filled_size = field.offset + field_size;
                                        type_indices = arena_array_reserve(scratch.arena, type_indices, type_count, &type_capacity, type_count + 1);
                                        type_indices[type_count] = field.type_index;
                                        type_count += 1;
                                    }

                                    bool has_hidden_end = is_struct && problem.count == 0 && found.size > filled_size;
                                    if (has_hidden_end) problem = string_print(scratch.arena, "%u padding bytes after `%S%S` are compared or hashed, and may be garbage. Either reorder the fields, or add a `padding` field", found.size - filled_size, name, field_name);
                                }

                                ensure(type_count <= INNER_FIELD_COUNT_MAX);

                                if (problem.count > 0) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, cparse_node_token_index(nodes[value_index]));
                                    build_report(&reports[0], &lexer, report_location, "%S\n", problem);
                                }
                            }

                            enum { WRAPPERS = CPARSE_TYPE_TYPEDEF | CPARSE_TYPE_QUALIFIERS | cparse_type_flag(cparse_Node_ATOMIC) };
                            cparse_Type called_type = cparse_called_function_type(&parser, node_index);
                            u32 last_parameter_type_index = cparse_type_kind(called_type) == cparse_Node_FUNCTION ? called_type.detail : 0;
                            bool is_variadic = cparse_type_kind(symbols.types.types[last_parameter_type_index]) == cparse_Node_ELLIPSIS;
                            if (is_variadic) last_parameter_type_index = symbols.types.types[last_parameter_type_index].detail;

                            cparse_Type format_type = symbols.types.types[cparse_type_skip(&symbols.types, cparse_type_inner_type_index(symbols.types.types[last_parameter_type_index]), WRAPPERS)];
                            bool format_is_pointer = last_parameter_type_index != 0 && cparse_type_kind(format_type) == cparse_Node_POINTER;
                            cparse_Type format_character_type = symbols.types.types[cparse_type_skip(&symbols.types, cparse_type_inner_type_index(format_type), WRAPPERS)];
                            bool takes_format = is_variadic && format_is_pointer && cparse_type_kind(format_character_type) == cparse_Node_CHAR;

                            u32 format_position = 0;
                            for (u32 i = takes_format ? last_parameter_type_index : 0; i != 0 && format_position < symbols.types.type_count; i = symbols.types.types[i].detail) format_position += 1;
                            assert(format_position < symbols.types.type_count);

                            u32 child_count = cparse_node_child_count(nodes, node_index);
                            bool has_format = takes_format && format_position < child_count;
                            u32 *children = 0;
                            u32 *format_node_indices = 0;
                            if (has_format) {
                                children = arena_make(scratch.arena, child_count, u32);
                                (void)cparse_node_children(nodes, node_index, children, child_count);
                                format_node_indices = arena_make(scratch.arena, node.subtree_size, u32);
                                format_node_indices[0] = children[format_position];
                            }

                            u32 format_count = has_format;
                            for (u32 format_index = 0; format_index < parsed_node_count && format_index < format_count; format_index += 1) {
                                u32 format_node_index = format_node_indices[format_index];
                                u32 format_token_index = cparse_node_token_index(nodes[format_node_index]);
                                cparse_Token_Kind format_token_kind = cparse_token_kind(tokens[format_token_index]);
                                bool is_literal = cparse_node_kind(nodes[format_node_index]) == cparse_Node_LITERAL;
                                bool is_null = is_literal && format_token_kind >= cparse_Token_INTEGER && cparse_constant_value(&parser, format_node_index).bits == 0;

                                bool is_choice = false;
                                if (cparse_node_kind(nodes[format_node_index]) == cparse_Node_TERNARY) {
                                    u32 right_index = format_node_index - 1;
                                    u32 left_end_index = right_index - nodes[right_index].subtree_size;
                                    is_choice = cparse_node_kind(nodes[left_end_index]) == cparse_Node_TERNARY_LEFT;
                                    if (is_choice) {
                                        format_node_indices[format_count] = left_end_index - 1;
                                        format_node_indices[format_count + 1] = right_index;
                                        format_count += 2;
                                    }
                                }

                                bool is_utf8 = format_token_kind == cparse_Token_STRING || (u32)format_token_kind == ((u32)cparse_Token_STRING | (u32)cparse_Token_Flag_PREFIX_UTF8);
                                bool is_string = is_literal && is_utf8;
                                if (!is_string && !is_null && !is_choice) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, format_token_index);
                                    build_report(&reports[0], &lexer, report_location, "the format must be a string literal. Use `\"%%s\"` to print other text\n");
                                }

                                u32 text_count = 0;
                                u32 string_end_token_index = format_token_index;
                                for (; string_end_token_index < lexed.token_count && is_string && cparse_Token_STRING <= cparse_token_kind(tokens[string_end_token_index]) && cparse_token_kind(tokens[string_end_token_index]) <= cparse_Token__STRING_LAST; string_end_token_index += 1) {
                                    text_count += (u32)base_string_from_cparse_string(cparse_token_string_at(&parser, string_end_token_index)).count;
                                }
                                enum { TEXT_END_COUNT = 4 };
                                char *text = arena_make(scratch.arena, text_count + TEXT_END_COUNT, char);
                                u32 *token_index_from_text_index = arena_make(scratch.arena, text_count + 1, u32);
                                text_count = 0;
                                for (u32 i = format_token_index; i < string_end_token_index; i += 1) {
                                    String string = base_string_from_cparse_string(cparse_token_string_at(&parser, i));
                                    for (u64 byte_index = 0; byte_index < string.count; byte_index += 1) {
                                        text[text_count] = string.data[byte_index];
                                        token_index_from_text_index[text_count] = i;
                                        text_count += 1;
                                    }
                                }

                                u32 value_position = format_position + 1;
                                for (u32 text_index = 0; text_index < text_count;) {
                                    bool is_specifier = text[text_index] == '%';
                                    u32 specifier_start = text_index;
                                    bool is_escape = text[text_index] == '\\';
                                    text_index += 1;
                                    if (is_escape) text_index += 1;

                                    u32 star_count = 0;
                                    String length = {0};
                                    char conversion = 0;
                                    if (is_specifier) {
                                        static const bool is_flag[256] = { ['-'] = true, ['+'] = true, [' '] = true, ['#'] = true, ['0'] = true };
                                        while (text_index < text_count && is_flag[(u8)text[text_index]]) text_index += 1;
                                        for (u32 field = 0; field < 2; field += 1) {
                                            bool field_is_given = field == 0 || text[text_index] == '.';
                                            if (field == 1 && field_is_given) text_index += 1;
                                            bool is_star = field_is_given && text[text_index] == '*';
                                            star_count += is_star;
                                            if (is_star) text_index += 1;
                                            while (text_index < text_count && field_is_given && !is_star && '0' <= text[text_index] && text[text_index] <= '9') text_index += 1;
                                        }

                                        u32 length_start = text_index;
                                        switch (text[text_index]) {
                                            case 'D': case 'h': case 'l': {
                                                bool is_doubled = text[text_index + 1] == text[text_index];
                                                text_index += 1;
                                                if (is_doubled) text_index += 1;
                                            } break;
                                            case 'H': case 'L': case 'j': case 't': case 'z': text_index += 1; break;
                                            case 'w': {
                                                text_index += 1;
                                                while (text_index < text_count && '0' <= text[text_index] && text[text_index] <= '9') text_index += 1;
                                            } break;
                                            default: break;
                                        }
                                        length = (String){ .data = &text[length_start], .count = text_index - length_start };
                                        conversion = text[text_index];
                                        if (conversion != 0) text_index += 1;
                                    }

                                    bool is_exact_width = length.count > 0 && length.data[0] == 'w';
                                    u32 width_bit_count = 0;
                                    for (u64 i = 1; is_exact_width && i < length.count; i += 1) width_bit_count = MIN(width_bit_count * 10 + (u32)(length.data[i] - '0'), 1000);

                                    bool is_long = string_equals(length, S("l"));

                                    bool is_integer = false;
                                    bool is_signed = false;
                                    bool is_float = false;
                                    bool length_ok = false;
                                    bool conversion_ok = true;
                                    String specifier = { .data = &text[specifier_start], .count = text_index - specifier_start };
                                    switch (conversion) {
                                        case 'd': case 'i': case 'n': is_integer = true; is_signed = true; break;
                                        case 'B': case 'X': case 'b': case 'o': case 'u': case 'x': is_integer = true; break;
                                        case 'A': case 'E': case 'F': case 'G': case 'a': case 'e': case 'f': case 'g': is_float = true; break;
                                        case 'c': case 's': length_ok = length.count == 0 || is_long; break;
                                        case 'p': length_ok = length.count == 0; break;
                                        case '%': case 'S': length_ok = specifier.count == 2; break;
                                        default: conversion_ok = false; break;
                                    }
                                    bool is_decimal_float = string_equals(length, S("H")) || string_equals(length, S("D")) || string_equals(length, S("DD"));
                                    bool is_long_double = string_equals(length, S("L"));
                                    if (is_integer) {
                                        bool width_ok = width_bit_count == 8 || width_bit_count == 16 || width_bit_count == 32 || width_bit_count == 64;
                                        bool exact_width_ok = !is_exact_width || width_ok;
                                        length_ok = !is_decimal_float && !is_long_double && exact_width_ok;
                                    }
                                    if (is_float) length_ok = length.count == 0 || is_long || is_long_double || is_decimal_float;

                                    u32 integer_size = 4;
                                    if (string_equals(length, S("hh"))) integer_size = 1;
                                    if (string_equals(length, S("h"))) integer_size = 2;
                                    if (is_long) integer_size = target.long_size;
                                    if (string_equals(length, S("ll")) || string_equals(length, S("j"))) integer_size = 8;
                                    if (string_equals(length, S("t")) || string_equals(length, S("z"))) integer_size = target.pointer_size;
                                    if (is_exact_width) integer_size = width_bit_count / 8;

                                    u32 string_type_index = 0;
                                    if (conversion == 'S') {
                                        u32 identifier_index = lexed.known_name_identifier_indices[Build_Known_Name_STRING];
                                        cparse_Symbol symbol = symbols.symbols[cparse_symbol_index(&symbols, identifier_index, false)];
                                        if (symbol.kind == cparse_Symbol_TYPEDEF) string_type_index = cparse_type_skip(&symbols.types, symbol.data.type_index, WRAPPERS);
                                    }

                                    u32 specifier_token_index = token_index_from_text_index[specifier_start];
                                    bool specifier_ok = is_specifier && conversion_ok && length_ok;
                                    if (is_specifier && !specifier_ok) {
                                        cparse_Location report_location = cparse_token_use_location(&parser, specifier_token_index);
                                        if (!conversion_ok) build_report(&reports[0], &lexer, report_location, "`%S` is not a format specifier\n", specifier);
                                        else if (conversion == '%' || conversion == 'S') build_report(&reports[0], &lexer, report_location, "`%S` must be written `%%%c`; nothing can stand between the two characters\n", specifier, conversion);
                                        else build_report(&reports[0], &lexer, report_location, "`%S` is not a format specifier; `%S` can't be used with `%c`\n", specifier, length, conversion);
                                    }

                                    u32 value_count = specifier_ok ? star_count + (conversion != '%') : 0;
                                    for (u32 i = 0; i < value_count; i += 1) {
                                        bool has_value = value_position < child_count;
                                        u32 value_node_index = has_value ? children[value_position] : 0;
                                        u32 value_type_index = has_value ? cparse_node_type_index(&parser, value_node_index) : 0;
                                        u32 plain_type_index = cparse_type_skip(&symbols.types, value_type_index, WRAPPERS);
                                        cparse_Type plain_type = symbols.types.types[plain_type_index];
                                        cparse_Node_Kind value_kind = cparse_type_kind(plain_type);

                                        bool is_array = value_kind == cparse_Node_ARRAY;
                                        bool is_pointer = is_array || value_kind == cparse_Node_POINTER;
                                        u32 pointed_type_index = is_pointer ? cparse_type_inner_type_index(plain_type) : 0;
                                        bool points_to_const = cparse_type_kind(symbols.types.types[cparse_type_skip(&symbols.types, pointed_type_index, CPARSE_TYPE_TYPEDEF)]) == cparse_Node_CONST;

                                        bool is_star = i < star_count;
                                        bool reads_through_pointer = !is_star && conversion == 'n';
                                        u32 number_size = (u32)cparse_type_layout(&symbols, reads_through_pointer ? pointed_type_index : value_type_index).size;
                                        cparse_Node_Kind pointed_kind = cparse_type_kind(symbols.types.types[cparse_type_skip(&symbols.types, pointed_type_index, WRAPPERS)]);
                                        cparse_Node_Kind number_kind = reads_through_pointer ? pointed_kind : value_kind;
                                        bool kind_is_unsigned = cparse_Node_CHAR_UNSIGNED <= number_kind && number_kind <= cparse_Node_INT128_UNSIGNED;
                                        bool number_is_unsigned = kind_is_unsigned || number_kind == cparse_Node_BOOL;
                                        bool kind_is_signed = cparse_Node_CHAR_SIGNED <= number_kind && number_kind <= cparse_Node_INT128;
                                        bool number_is_signed = kind_is_signed || number_kind == cparse_Node_CHAR;
                                        bool is_number = number_is_unsigned || number_is_signed;

                                        bool value_ok = false;
                                        const char *needed = 0;
                                        if (is_star || is_integer) {
                                            bool needs_signed = is_star || is_signed;
                                            u32 needed_size = is_star ? 4 : integer_size;
                                            bool is_widened_to_int = !reads_through_pointer && needed_size == 4 && number_size < 4;
                                            bool widening_makes_signed = needs_signed && is_widened_to_int;
                                            bool sign_ok = number_is_signed == needs_signed || widening_makes_signed;
                                            if (is_number && !sign_ok && !reads_through_pointer) {
                                                cparse_Constant constant = cparse_constant_value(&parser, value_node_index);
                                                sign_ok = constant.is_known && constant.bits >> (needed_size * 8 - 1) == 0;
                                            }
                                            bool size_ok = number_size == needed_size || is_widened_to_int;
                                            bool drops_const = reads_through_pointer && points_to_const;
                                            value_ok = is_number && sign_ok && size_ok && !drops_const;
                                            needed = cstring_print(scratch.arena, "%s%s %u-bit %s number", reads_through_pointer ? "a pointer to " : "", needed_size == 1 ? "an" : "a", needed_size * 8, needs_signed ? "signed" : "unsigned");
                                        } else if (is_float) {
                                            bool is_float_or_double = value_kind == cparse_Node_FLOAT || value_kind == cparse_Node_DOUBLE;
                                            bool double_ok = !is_long_double && !is_decimal_float && is_float_or_double;
                                            bool long_double_ok = is_long_double && value_kind == cparse_Node_LONG_DOUBLE;
                                            value_ok = double_ok || long_double_ok;
                                            needed = is_long_double ? "a `long double`" : "a `float` or `double`";
                                            if (is_decimal_float) needed = length.data[0] == 'H' ? "a `_Decimal32`" : length.count == 1 ? "a `_Decimal64`" : "a `_Decimal128`";
                                        } else switch (conversion) {
                                            case 'S': {
                                                value_ok = string_type_index != 0 && plain_type_index == string_type_index;
                                                needed = "a `String`";
                                            } break;
                                            case 'c': {
                                                value_ok = is_number && number_size <= 4;
                                                needed = is_long ? "a `wint_t`" : "a character";
                                            } break;
                                            case 'p': {
                                                value_ok = is_pointer || value_kind == cparse_Node_FUNCTION;
                                                needed = "a pointer";
                                            } break;
                                            case 's': {
                                                bool is_text = pointed_kind == cparse_Node_CHAR || pointed_kind == cparse_Node_CHAR_SIGNED || pointed_kind == cparse_Node_CHAR_UNSIGNED;
                                                value_ok = is_long ? pointed_kind == target.wide_character_type : is_text;
                                                needed = is_long ? "a pointer to `wchar_t`" : "a pointer to `char`";
                                            } break;
                                            default: break;
                                        }

                                        if (!has_value) {
                                            cparse_Location report_location = cparse_token_use_location(&parser, specifier_token_index);
                                            build_report(&reports[0], &lexer, report_location, "%s`%S` has no argument; it needs %s\n", is_star ? "`*` in " : "", specifier, needed);
                                        } else if (!value_ok) {
                                            cparse_Type named_type = symbols.types.types[cparse_type_skip(&symbols.types, value_type_index, CPARSE_TYPE_QUALIFIERS)];
                                            const char *given = "a value of another type";
                                            if (value_type_index == 0) given = "a value whose type is not known";
                                            else if (cparse_type_kind(named_type) == cparse_Node_NAMED_TYPE) given = cstring_print(scratch.arena, "`%S`", base_string_from_cparse_string(cparse_identifier_string(&lexer, named_type.detail)));
                                            else if (is_pointer) given = points_to_const ? "a pointer to `const` data of another type" : "a pointer to another type";
                                            else if (is_number) given = cstring_print(scratch.arena, "%s %u-bit %s number", number_size == 1 ? "an" : "a", number_size * 8, number_is_unsigned ? "unsigned" : "signed");
                                            else if (value_kind == cparse_Node_FLOAT || value_kind == cparse_Node_DOUBLE) given = "a `float` or `double`";
                                            else if (value_kind == cparse_Node_LONG_DOUBLE) given = "a `long double`";
                                            cparse_Location report_location = cparse_token_use_location(&parser, cparse_node_token_index(nodes[value_node_index]));
                                            build_report(&reports[0], &lexer, report_location, "%s`%S` needs %s, got %s%s\n", is_star ? "`*` in " : "", specifier, needed, given, value_kind == cparse_Node_ENUM ? ", an enum; cast it" : "");
                                        }
                                        value_position += 1;
                                    }
                                    if (is_specifier && !specifier_ok) value_position += star_count + 1;
                                }

                                bool value_is_not_shown = is_string || is_null;
                                bool has_unused_value = value_is_not_shown && value_position < child_count;
                                if (has_unused_value) {
                                    cparse_Location report_location = cparse_token_use_location(&parser, cparse_node_token_index(nodes[children[value_position]]));
                                    build_report(&reports[0], &lexer, report_location, "the format doesn't use this argument\n");
                                }
                            }
                        } break;
                        case cparse_Node_DECLARATOR: {
                            cparse_Symbol symbol = symbols.symbols[symbol_or_type_index];
                            if (symbol.is_at_file_scope && symbol.is_global) current_global_identifier_index = symbol.identifier_index;

                            bool is_function = symbol.kind == cparse_Symbol_FUNCTION;
                            bool is_variable = symbol.kind == cparse_Symbol_VARIABLE && symbol.is_at_file_scope && !is_extern && !is_shader_code;
                            if (is_function || is_variable) {
                                // TODO(felix): Try disallowing mutable globals in libraries. The caller should own the state.
                                u32 *global_index = &global_index_from_identifier_index[symbol.identifier_index];
                                if (*global_index == 0) {
                                    *global_index = global_count;
                                    globals = arena_array_reserve(scratch.arena, globals, global_count, &global_capacity, global_count + 1);
                                    globals[global_count] = (Build_Global){ .identifier_index = symbol.identifier_index, .is_variable = is_variable };
                                    global_count += 1;
                                }
                                if (symbol.is_at_file_scope) globals[*global_index].symbol_index = symbol_or_type_index;
                            }
                        } break;
                        case cparse_Node_NAME: {
                            cparse_Symbol symbol = symbols.symbols[symbol_or_type_index];
                            if (symbol.is_global) {
                                mentions = arena_array_reserve(scratch.arena, mentions, mention_count, &mention_capacity, mention_count + 1);
                                mentions[mention_count] = (Build_Mention){ .from_identifier_index = current_global_identifier_index, .to_identifier_index = symbol.identifier_index };
                                mention_count += 1;
                            }

                            u32 global_index = symbol.is_global ? global_index_from_identifier_index[symbol.identifier_index] : 0;
                            bool is_use_by_itself = symbol.identifier_index == current_global_identifier_index;
                            if (is_use_by_itself) globals[global_index].calls_itself = true;
                            if (global_index != 0 && !is_use_by_itself) {
                                Build_Global user = globals[global_index_from_identifier_index[current_global_identifier_index]];
                                u32 user_token_index = user.is_variable ? 0 : symbols.symbols[user.symbol_index].definition_token_index;
                                bool user_is_checked = user_token_index != 0 && rules_apply_from_buffer_index[cparse_token_location(&parser, user_token_index).buffer_index];
                                Build_Global *global = &globals[global_index];
                                bool has_other_user = global->use_count > 0 && global->user_identifier_index != current_global_identifier_index;
                                bool is_call = cparse_token_kind(tokens[token_index + 1]) == '(';
                                bool is_used_as_value = !global->is_variable && !is_call;
                                global->must_stay = global->must_stay || !user_is_checked || has_other_user || is_used_as_value;
                                global->user_identifier_index = current_global_identifier_index;
                                global->use_count += 1;
                            }
                        } break;
                        case cparse_Node_FUNCTION_DEFINITION: {
                            u32 first_node_index = node_index + 1 - node.subtree_size;
                            u64 first_step_index = step_count;
                            bool is_in_body = false;
                            bool is_static_declaration = false;
                            for (u32 i = first_node_index; i < node_index; i += 1) {
                                Build_Step step = { .token_index = cparse_node_token_index(nodes[i]) };
                                bool is_step = false;
                                cparse_Node_Kind step_node_kind = cparse_node_kind(nodes[i]);
                                switch (step_node_kind) {
                                    case cparse_Node_BLOCK_OPEN: {
                                        if (!is_in_body) {
                                            is_static_declaration = false;
                                            for (u32 body_node_index = i; body_node_index < node_index; body_node_index += 1) {
                                                cparse_Node_Kind body_node_kind = cparse_node_kind(nodes[body_node_index]);
                                                bool may_write = body_node_kind == cparse_Node_INFIX || body_node_kind == cparse_Node_PREFIX || body_node_kind == cparse_Node_POSTFIX;
                                                bool is_set = false;
                                                if (may_write) is_set = build_effect(&parser, body_node_index) == Build_Effect_SETS;
                                                bool takes_address = false;
                                                if (body_node_kind == cparse_Node_PREFIX) takes_address = cparse_node_is(&parser, body_node_index, cparse_Node_PREFIX, '&');
                                                if (is_set || takes_address) {
                                                    bool has_value_after = is_set && cparse_node_kind(nodes[body_node_index]) == cparse_Node_INFIX;
                                                    u32 place_index = has_value_after ? body_node_index - 1 - nodes[body_node_index - 1].subtree_size : body_node_index - 1;
                                                    bool goes_through_pointer = build_pointer_base(&parser, place_index) != 0;
                                                    while (place_index > 0 && cparse_node_kind(nodes[place_index]) == cparse_Node_MEMBER) place_index -= 1;
                                                    bool is_variable_itself = !goes_through_pointer && cparse_node_kind(nodes[place_index]) == cparse_Node_NAME;
                                                    if (is_variable_itself) reach_from_symbol_index[symbols.symbol_or_type_index_from_node_index[place_index]] = Build_Reach_LOCAL;
                                                }
                                            }
                                        }
                                        is_in_body = true;
                                    } break;
                                    case cparse_Node_SPECIFIER: is_static_declaration = is_static_declaration || cparse_token_kind(tokens[step.token_index]) == cparse_Token_STATIC; break;
                                    case cparse_Node_DECLARATION: is_static_declaration = false; break;
                                    case cparse_Node_DECLARATOR: {
                                        Build_Reach reach = is_in_body ? Build_Reach_LOCAL : Build_Reach_ARGUMENTS;
                                        if (is_in_body && is_static_declaration) reach = Build_Reach_ANYWHERE;
                                        reach_from_symbol_index[symbols.symbol_or_type_index_from_node_index[i]] = reach;
                                    } break;
                                    case cparse_Node_IF_CONDITION: case cparse_Node_SWITCH_OPEN: is_step = true; step.kind = Build_Step_BRANCH_START; break;
                                    case cparse_Node_ELSE: is_step = true; step.kind = Build_Step_BRANCH_OTHER; break;
                                    case cparse_Node_IF: case cparse_Node_SWITCH: is_step = true; step.kind = Build_Step_BRANCH_END; break;
                                    case cparse_Node_CASE: case cparse_Node_DEFAULT: is_step = true; step.kind = Build_Step_CASE; break;
                                    case cparse_Node_BREAK: is_step = true; step.kind = Build_Step_CASE_END; break;
                                    case cparse_Node_LOOP_OPEN: is_step = true; step.kind = Build_Step_LOOP_START; break;
                                    case cparse_Node_DO: case cparse_Node_FOR: case cparse_Node_WHILE: is_step = true; step.kind = Build_Step_LOOP_END; step.loop_body_always_runs = step_node_kind == cparse_Node_DO; break;
                                    case cparse_Node_INFIX: case cparse_Node_POSTFIX: case cparse_Node_PREFIX: if (build_effect(&parser, i) == Build_Effect_SETS) {
                                        step.kind = Build_Step_CHANGE;
                                        u32 place_index = step_node_kind == cparse_Node_INFIX ? i - 1 - nodes[i - 1].subtree_size : i - 1;
                                        step.reach = build_place_reach(&parser, reach_from_symbol_index, place_index);
                                        is_step = step.reach != Build_Reach_LOCAL;
                                    } break;
                                    case cparse_Node_CALL: {
                                        is_step = true;
                                        step.kind = Build_Step_CALL;
                                        const cparse_Types *types = &symbols.types;
                                        u32 parameter_count = 0;
                                        cparse_Type function = cparse_called_function_type(&parser, i);
                                        u32 last_parameter_index = cparse_type_kind(function) == cparse_Node_FUNCTION ? function.detail : 0;
                                        for (u32 parameter_index = last_parameter_index; parameter_index != 0 && parameter_count < types->type_count; parameter_index = types->types[parameter_index].detail) parameter_count += 1;
                                        u32 parameter_index = last_parameter_index;
                                        u32 passed_count = cparse_node_child_count(nodes, i) - 1;
                                        u32 child_index = i;
                                        for (u32 argument_position = passed_count; argument_position > 0 && cparse_node_child_previous(nodes, i, &child_index); argument_position -= 1) {
                                            bool is_named = argument_position <= parameter_count;
                                            for (; is_named && parameter_count > argument_position; parameter_count -= 1) parameter_index = types->types[parameter_index].detail;
                                            u32 passed_index = child_index;
                                            while (passed_index > 0 && cparse_node_kind(nodes[passed_index]) == cparse_Node_CAST) passed_index -= 1;
                                            bool is_address = cparse_node_is(&parser, passed_index, cparse_Node_PREFIX, '&');
                                            if (is_address) passed_index -= 1;
                                            Build_Reach reach = Build_Reach_LOCAL;
                                            bool is_changeable = is_named && build_parameter_can_change(types, parameter_index);
                                            u32 passed_type_index = cparse_node_type_index(&parser, passed_index);
                                            cparse_Node_Kind passed_kind = cparse_type_kind(cparse_type_plain(types, passed_type_index));
                                            bool is_struct_with_pointer = is_named && !is_changeable && (passed_kind == cparse_Node_STRUCT ? cparse_type_has_pointer(&symbols, passed_type_index) : false);
                                            bool may_reach = is_changeable || is_struct_with_pointer;
                                            if (may_reach && passed_type_index != 0 && passed_kind != cparse_Node_INT) {
                                                bool passes_address = is_address || passed_kind == cparse_Node_ARRAY;
                                                bool is_argument = !passes_address && cparse_node_kind(nodes[passed_index]) == cparse_Node_NAME && reach_from_symbol_index[symbols.symbol_or_type_index_from_node_index[passed_index]] == Build_Reach_ARGUMENTS;
                                                bool is_place = passes_address && build_node_is_place(&parser, passed_index);
                                                reach = is_argument ? Build_Reach_ARGUMENTS : is_place ? build_place_reach(&parser, reach_from_symbol_index, passed_index) : Build_Reach_ANYWHERE;
                                            }
                                            step.reach = MAX(step.reach, reach);
                                            if (is_changeable) {
                                                bool holds_pointer = reach == Build_Reach_LOCAL && cparse_type_has_pointer(&symbols, passed_type_index);
                                                step.reach_without_body = MAX(step.reach_without_body, holds_pointer ? Build_Reach_ANYWHERE : reach);
                                            }
                                        }
                                        if (build_effect(&parser, i) == Build_Effect_UNKNOWN) step.reach_without_body = Build_Reach_ANYWHERE;

                                        u32 called_index = i + 1 - nodes[i].subtree_size;
                                        bool starts_with_name = cparse_node_kind(nodes[called_index]) == cparse_Node_NAME;
                                        cparse_Symbol called = symbols.symbols[starts_with_name ? symbols.symbol_or_type_index_from_node_index[called_index] : 0];
                                        bool is_builtin = starts_with_name && called.kind == 0;
                                        if (is_builtin) {
                                            step.called_identifier_index = cparse_token_identifier_index(&parser, cparse_node_token_index(nodes[called_index]));
                                            is_builtin_from_identifier_index[step.called_identifier_index] = true;
                                        }
                                        if (called.kind == cparse_Symbol_FUNCTION) {
                                            step.called_identifier_index = called.identifier_index;
                                            step.token_index = cparse_node_token_index(nodes[called_index]);
                                        }
                                    } break;
                                    default: break;
                                }
                                if (is_in_body && is_step) {
                                    steps = arena_array_reserve(scratch.arena, steps, step_count, &step_capacity, step_count + 1);
                                    steps[step_count] = step;
                                    step_count += 1;
                                }
                            }
                            function_steps = arena_array_reserve(scratch.arena, function_steps, function_steps_count, &function_steps_capacity, function_steps_count + 1);
                            function_steps[function_steps_count] = (Build_Function_Steps){ .identifier_index = current_global_identifier_index, .token_index = token_index, .first_step_index = first_step_index, .step_count = step_count - first_step_index };
                            function_steps_count += 1;

                            if (rules_apply_from_buffer_index[cparse_token_location(&parser, token_index).buffer_index]) {
                                function_texts = arena_array_reserve(scratch.arena, function_texts, function_text_count, &function_text_capacity, function_text_count + 1);
                                function_texts[function_text_count] = (Build_Function_Text){
                                    .start = cparse_token_use_location(&parser, first_token_index_of_declaration),
                                    .end = cparse_token_use_location(&parser, parser.token_index - 1),
                                };
                                function_text_count += 1;
                            }
                        } break;
                        case cparse_Node_SPECIFIER: is_extern = is_extern || cparse_token_kind(tokens[token_index]) == cparse_Token_EXTERN; break;
                        default: break;
                    }
                }

                first_token_index_of_declaration = parser.token_index;
                effect_in_macro_count = 0;
            }

            for (u32 lane_index = 0; lane_index < LANE_COUNT; lane_index += 1) {
                Build_Function_Rules_Lane *lane = &function_rules_lanes[lane_index];
                if (lane->is_on_thread) thread_join(&lane->thread);
                u64 lane_mark_count = MIN(mark_count, lane->mark_count);
                for (u64 i = 0; i < lane_mark_count; i += 1) marks[i].is_used = marks[i].is_used || lane->marks[i].is_used;
            }
            if (parsing_is_on_thread) thread_join(&parsing_thread);
            if (lexing_is_on_thread) thread_join(&lexing_thread);
            if (source_scan_is_on_thread) thread_join(&source_scan_thread);
            lexer = lexing->lexer;
            symbols = declaration_parsing.symbols;
            parse_ok = lexing->parse_ok;

            if (parse_ok) {
                u32 rule_violation_count = build_reports_print(reports, REPORTS_COUNT);

                String error = {0};
                cparse_Location error_location = parser.error.location;
                if (parser.error.kind != 0) {
                    String text = build_cparse_error_text(scratch.arena, parser.error);
                    String got = base_string_from_cparse_string(cparse_token_string_at(&parser, parser.error.token_index));
                    error = string_print(scratch.arena, "%S; got '%S'", text, got);
                } else if (shader_error != 0) {
                    String at = base_string_from_cparse_string(cparse_token_string_at(&parser, shader_error_token_index));
                    error = string_print(scratch.arena, "%s; at '%S'", shader_error, at);
                    error_location = cparse_token_use_location(&parser, shader_error_token_index);
                }

                for (u64 i = 0; i < link_count && error.count == 0; i += 1) {
                    Build_Link link = links[i];
                    if (link.function_count == 0) {
                        error = string_print(scratch.arena, "`META(link = \"%s\")` has no function declaration after it", link.library);
                        error_location = link.end_location;
                    }
                }

                for (u64 i = 0; i < shader_flat_count && error.count == 0; i += 1) {
                    if (shader_flats[i].struct_index == 0) {
                        error = S("`META(flat)` must be inside a struct, before a field");
                        error_location = shader_flats[i].location;
                    }
                }

                bool is_hlsl = shader_language == Build_Shader_Language_HLSL;
                u32 *shader_reached = arena_make(scratch.arena, size_t_from_u64(shader_definition_count), u32);
                for (u64 i = 0; i < shader_count && error.count == 0; i += 1) {
                    enum { NOT_REACHED = 0, REACHED, CALLS_ARE_CHECKED };

                    Build_Shader *shader = &shaders[i];
                    if (shader->name.count == 0) error = S("`META(fragment_shader = ...)` must be directly before `extern const GPU_Shader name;`");

                    u32 declared_indices[BUILD_SHADER_FUNCTION_CHOICE_COUNT_MAX] = {0};
                    Build_Shader_Definition declared_definitions[BUILD_SHADER_FUNCTION_CHOICE_COUNT_MAX] = {0};
                    u32 error_token_index = 0;
                    u32 function_choice_count = shader->function_choice_count;
                    for (u32 choice_index = 0; choice_index < function_choice_count; choice_index += 1) {
                        Build_Shader_Function_Choice choice = shader->function_choices[choice_index];
                        u32 declared_index = shader_definition_index_from_identifier_index[cparse_identifier_index(&lexer, cparse_string_from_base_string(choice.declared_name))];
                        declared_indices[choice_index] = declared_index;
                        Build_Shader_Definition declared = shader_definitions[declared_index];
                        declared_definitions[choice_index] = declared;

                        u32 chosen_index = shader_definition_index_from_identifier_index[cparse_identifier_index(&lexer, cparse_string_from_base_string(choice.chosen_name))];
                        Build_Shader_Definition chosen = shader_definitions[chosen_index];
                        if (error.count == 0) {
                            if (!declared.is_function || declared.body.count > 0) error = string_print(scratch.arena, "shader code has no function `%S` that is declared without a body", choice.declared_name);
                            else if (!chosen.is_function || chosen.body.count == 0) error = string_print(scratch.arena, "shader code has no function `%S`", choice.chosen_name);
                            else if (chosen.function_type_index != declared.function_type_index) {
                                error = string_print(scratch.arena, "`%S` must have the same type as `%S`", choice.chosen_name, choice.declared_name);
                                error_token_index = chosen.token_index;
                            }
                        }
                        if (error.count == 0) {
                            chosen.head = declared.head;
                            shader_definitions[declared_index] = chosen;
                        }
                    }

                    Build_Shader_Definition mains[Build_Shader_Stage_COUNT] = {0};
                    u32 main_indices[Build_Shader_Stage_COUNT] = {0};
                    u8 *definition_states[Build_Shader_Stage_COUNT] = {0};
                    for (Build_Shader_Stage stage = 0; stage < Build_Shader_Stage_COUNT && error.count == 0; stage += 1) {
                        String function_name = shader->function_names[stage];

                        bool has_function = function_name.count > 0;
                        if (has_function) main_indices[stage] = shader_definition_index_from_identifier_index[cparse_identifier_index(&lexer, cparse_string_from_base_string(function_name))];
                        u32 main_index = main_indices[stage];
                        Build_Shader_Definition main = shader_definitions[main_index];
                        mains[stage] = main;

                        u32 other_stage_type_index = main.parameter_type_indices[Build_Shader_Parameter_VERTEX] | main.parameter_type_indices[Build_Shader_Parameter_INSTANCE];
                        bool is_vertex = stage == Build_Shader_Stage_VERTEX;
                        if (is_vertex) other_stage_type_index = main.parameter_type_indices[Build_Shader_Parameter_VARYINGS];

                        bool main_has_no_body = !main.is_function || main.body.count == 0;
                        if (has_function && main_has_no_body) error = string_print(scratch.arena, "shader code has no function `%S`", function_name);
                        else if (!is_vertex && main.return_type_index != shader_vector_type_indices[Build_Shader_Vector_V4]) {
                            error = S("a fragment function must return `V4`");
                            error_token_index = main.token_index;
                        } else if (main.parameter_unknown_token_index != 0 || other_stage_type_index != 0) {
                            if (is_vertex) error = S("a vertex function can only take `GPU_Shader_Input gpu` and structs named `vertex`, `instance` and `arguments`");
                            else error = S("a fragment function can only take `GPU_Shader_Input gpu` and structs named `varyings` and `arguments`");
                            error_token_index = main.parameter_unknown_token_index != 0 ? main.parameter_unknown_token_index : main.token_index;
                        } else if (main.arguments_whole_token_index != 0) {
                            error = string_print(scratch.arena, "a %s function can only use the fields of `arguments`, not the whole struct", is_vertex ? "vertex" : "fragment");
                            error_token_index = main.arguments_whole_token_index;
                        }

                        u8 *definition_state = arena_make(scratch.arena, size_t_from_u64(shader_definition_count), u8);
                        definition_states[stage] = definition_state;
                        u32 reached_count = 0;
                        if (error.count == 0 && has_function) {
                            definition_state[main_index] = REACHED;
                            shader_reached[0] = main_index;
                            reached_count = 1;
                        }

                        u32 arguments_type_index = main.parameter_type_indices[Build_Shader_Parameter_ARGUMENTS];
                        for (u32 reached_index = 0; reached_index < shader_definition_count && reached_index < reached_count && error.count == 0; reached_index += 1) {
                            u32 definition_index = shader_reached[reached_index];
                            Build_Shader_Definition definition = shader_definitions[definition_index];
                            for (u32 use = 0; use < definition.use_count; use += 1) {
                                bool is_main_parameter = definition_index == main_index && use < definition.use_count_of_parameters;
                                u32 used_index = shader_uses[definition.first_use_index + use];
                                u32 used_type_index = shader_definitions[used_index].type_index;
                                bool is_input_type = used_type_index == arguments_type_index || used_type_index == shader_input_type_index;
                                bool is_global = is_main_parameter && used_type_index != 0 && is_input_type;
                                if (definition_state[used_index] == NOT_REACHED && !is_global) {
                                    definition_state[used_index] = REACHED;
                                    shader_reached[reached_count] = used_index;
                                    reached_count += 1;
                                }
                            }
                            if (definition.has_texture) {
                                error = S("shader code can only use a struct with a texture as `arguments`: pass the texture itself to the function");
                                error_token_index = definition.token_index;
                            }
                            if (definition.is_function && definition.body.count == 0) {
                                error = S("this shader function has no body: give it one, or choose one with `declared_function = function_name` in its `META`");
                                error_token_index = definition.token_index;
                            }
                        }

                        u32 checked_count = 0;
                        bool found_more = error.count == 0;
                        for (u32 round = 0; found_more && round <= reached_count; round += 1) {
                            found_more = false;
                            for (u32 reached_index = 0; reached_index < reached_count; reached_index += 1) {
                                u32 definition_index = shader_reached[reached_index];
                                Build_Shader_Definition definition = shader_definitions[definition_index];
                                bool calls_are_checked = definition_state[definition_index] == REACHED;
                                for (u32 use = 0; use < definition.use_count && calls_are_checked; use += 1) {
                                    u32 used_index = shader_uses[definition.first_use_index + use];
                                    calls_are_checked = !shader_definitions[used_index].is_function || definition_state[used_index] == CALLS_ARE_CHECKED;
                                }
                                if (calls_are_checked) {
                                    definition_state[definition_index] = CALLS_ARE_CHECKED;
                                    checked_count += 1;
                                    found_more = true;
                                }
                            }
                        }
                        for (u32 reached_index = 0; reached_index < reached_count && checked_count < reached_count && error.count == 0; reached_index += 1) {
                            u32 definition_index = shader_reached[reached_index];
                            if (definition_state[definition_index] == REACHED) {
                                error = S("a shader function can't call itself, directly or through another function");
                                error_token_index = shader_definitions[definition_index].token_index;
                            }
                        }
                    }

                    Build_Shader_Definition vertex = mains[Build_Shader_Stage_VERTEX];
                    u32 vertex_arguments_type_index = vertex.parameter_type_indices[Build_Shader_Parameter_ARGUMENTS];
                    Build_Shader_Definition fragment = mains[Build_Shader_Stage_FRAGMENT];
                    u32 arguments_type_index = fragment.parameter_type_indices[Build_Shader_Parameter_ARGUMENTS];
                    bool arguments_differ = arguments_type_index != 0 && vertex_arguments_type_index != 0 && arguments_type_index != vertex_arguments_type_index;
                    if (arguments_type_index == 0) arguments_type_index = vertex_arguments_type_index;

                    bool has_vertex_function = main_indices[Build_Shader_Stage_VERTEX] != 0;
                    if (error.count == 0) {
                        bool has_mesh = vertex.parameter_type_indices[Build_Shader_Parameter_VERTEX] != 0;
                        u32 varyings_type_index = fragment.parameter_type_indices[Build_Shader_Parameter_VARYINGS];
                        bool reads_uv = vertex.uv_token_index != 0 || fragment.uv_token_index != 0;
                        if (varyings_type_index != 0 && !has_vertex_function) error = S("this shader has no vertex function, so the fragment function can't have `varyings`");
                        else if (varyings_type_index != 0 && varyings_type_index != vertex.return_type_index) error = S("`varyings` must have the type that the vertex function returns");
                        else if (arguments_differ) error = S("the vertex function and the fragment function must have the same type of `arguments`");
                        else if (has_mesh && reads_uv) error = S("`gpu.uv` is only known without `vertex`: put it in the vertices and in the varyings");
                        if (error.count > 0) {
                            bool is_about_uv = !arguments_differ && has_mesh && fragment.uv_token_index != 0;
                            error_token_index = is_about_uv ? fragment.uv_token_index : fragment.token_index;
                        }
                    }

                    enum { VECTOR_SIZE = 16 };
                    enum { SLOT_COMPONENT_COUNT = 4, COMPONENT_SIZE = 4, VARYING_VECTORS_GUARANTEED = 15, VARYING_VECTORS_FOR_UV = 1 };
                    typedef struct {
                        u16 offset;
                        u8 component_count;
                        bool is_integer;
                        bool is_flat;
                    } Shader_Slot;

                    String_Builder attribute_declarations = {0};
                    String_Builder declarations[Build_Shader_Stage_COUNT] = {0};
                    String_Builder parameter_values[Build_Shader_Parameter_COUNT] = {0};
                    String_Builder texture_declarations = {0};
                    String_Builder varying_copies = {0};
                    bool varyings_have_position = false;
                    bool arguments_have_values = false;
                    u32 parameter_type_indices[Build_Shader_Parameter_COUNT] = {
                        [Build_Shader_Parameter_ARGUMENTS] = arguments_type_index,
                        [Build_Shader_Parameter_INSTANCE] = vertex.parameter_type_indices[Build_Shader_Parameter_INSTANCE],
                        [Build_Shader_Parameter_VARYINGS] = has_vertex_function ? vertex.return_type_index : 0,
                        [Build_Shader_Parameter_VERTEX] = vertex.parameter_type_indices[Build_Shader_Parameter_VERTEX],
                    };
                    for (Build_Shader_Parameter parameter_kind = 0; parameter_kind < Build_Shader_Parameter_COUNT; parameter_kind += 1) {
                        bool is_arguments = parameter_kind == Build_Shader_Parameter_ARGUMENTS;
                        bool is_varyings = parameter_kind == Build_Shader_Parameter_VARYINGS;

                        cparse_Type struct_type = symbols.types.types[parameter_type_indices[parameter_kind]];
                        bool is_struct = cparse_type_kind(struct_type) == cparse_Node_STRUCT;
                        cparse_Struct parameter_struct = symbols.structs[is_struct ? struct_type.detail : 0];
                        u32 offset = 0;
                        Shader_Slot slots[VARYING_VECTORS_GUARANTEED] = {0};
                        u32 slot_count = 0;
                        static const u32 attribute_starts[Build_Shader_Parameter_COUNT] = META(partial) {
                            [Build_Shader_Parameter_INSTANCE] = GPU_MAX_VERTEX_ATTRIBUTES,
                        };
                        const char *parameter_name = shader_parameter_names[parameter_kind];
                        for (u32 field_index = 0; field_index < parameter_struct.field_count && error.count == 0; field_index += 1) {
                            cparse_Field field = symbols.fields[parameter_struct.first_field_index + field_index];
                            u32 type_index = symbols.types.types[field.type_index].type_index_without_typedefs;
                            cparse_Type type = symbols.types.types[type_index];
                            bool is_array = cparse_type_kind(type) == cparse_Node_ARRAY;
                            if (is_array) type_index = symbols.types.types[cparse_type_inner_type_index(type)].type_index_without_typedefs;

                            bool is_v2_integer = type_index == shader_vector_type_indices[Build_Shader_Vector_V2_I32] || type_index == shader_vector_type_indices[Build_Shader_Vector_V2_U32];
                            bool is_v2 = is_v2_integer || type_index == shader_vector_type_indices[Build_Shader_Vector_V2];
                            bool is_v3 = type_index == shader_vector_type_indices[Build_Shader_Vector_V3];
                            bool is_v4_integer = type_index == shader_vector_type_indices[Build_Shader_Vector_V4_I32] || type_index == shader_vector_type_indices[Build_Shader_Vector_V4_U32];
                            bool is_v4 = is_v4_integer || type_index == shader_vector_type_indices[Build_Shader_Vector_V4];

                            String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, field.identifier_index));
                            cparse_Node_Kind type_kind = cparse_type_kind(symbols.types.types[type_index]);
                            bool is_number_integer = type_kind == cparse_Node_INT || type_kind == cparse_Node_INT_UNSIGNED;
                            bool is_number = type_kind == cparse_Node_FLOAT || is_number_integer;
                            bool is_padding = is_number && string_starts_with(name, S("padding"));

                            if (is_arguments) {
                                u32 alignment = VECTOR_SIZE;
                                if (is_number) alignment = 4;
                                if (is_v2) alignment = 8;
                                offset = (offset + alignment - 1) / alignment * alignment;

                                bool is_m4 = type_index == shader_vector_type_indices[Build_Shader_Vector_M4];
                                bool is_small = is_number || is_v2 || is_v3;
                                bool is_small_value = !is_array && is_small;
                                bool type_ok = is_v4 || is_m4 || is_padding || is_small_value;
                                if (!type_ok) error = string_print(scratch.arena, "`arguments.%S` can't have this type: use f32, i32, u32, V2, V3, V4, M4, an integer vector, or an array of V4 or M4", name);
                                else if (offset != field.offset) error = string_print(scratch.arena, "`arguments.%S` is at byte %u, but the GPU needs a multiple of %u: add a padding field before it", name, field.offset, alignment);
                                offset += (u32)cparse_type_layout(&symbols, field.type_index).size;

                                String texture_name = build_shader_texture_name(shader_language, &symbols.types, shader_texture_identifier_indices, field.type_index);
                                bool is_texture = texture_name.count > 0;
                                bool has_value = !is_texture && !is_padding;
                                arguments_have_values = arguments_have_values || has_value;
                                bool has_free_slot = shader->data.texture_count < GPU_MAX_TEXTURES_PER_DRAW;
                                if (is_texture && !has_free_slot) error = string_print(scratch.arena, "a shader can use at most %u textures", (u32)GPU_MAX_TEXTURES_PER_DRAW);
                                if (is_texture && has_free_slot) {
                                    u32 slot = shader->data.texture_count;
                                    bool is_unsigned = string_equals(texture_name, string_from_cstring(build_shader_texture_names[shader_language][Build_Shader_Texture_UNSIGNED]));
                                    if (is_hlsl) {
                                        string_builder_print(scratch.arena, &texture_declarations, "Texture2D<%s> " GPU_SHADER_TEXTURE_NAME_FORMAT "_image : register(t%u);\n", is_unsigned ? "uint4" : "float4", slot, slot);
                                        string_builder_print(scratch.arena, &texture_declarations, "SamplerState " GPU_SHADER_TEXTURE_NAME_FORMAT "_sampler : register(s%u);\n", slot, slot);
                                        string_builder_print(scratch.arena, &texture_declarations, "static %S " GPU_SHADER_TEXTURE_NAME_FORMAT " = { " GPU_SHADER_TEXTURE_NAME_FORMAT "_image, " GPU_SHADER_TEXTURE_NAME_FORMAT "_sampler };\n", texture_name, slot, slot, slot);
                                    } else string_builder_print(scratch.arena, &texture_declarations, "uniform %S " GPU_SHADER_TEXTURE_NAME_FORMAT ";\n", texture_name, slot);
                                    shader->data.unsigned_integer_texture_slots |= (u8)(is_unsigned << shader->data.texture_count);
                                    shader->data.texture_offsets[shader->data.texture_count] = (u16)field.offset;
                                    shader->data.texture_count += 1;
                                }
                            } else {
                                bool is_small = is_number || is_v2 || is_v3 || is_v4;
                                bool is_small_value = !is_array && is_small;
                                bool type_ok = is_padding || is_small_value;
                                if (!type_ok) error = string_print(scratch.arena, "`%s.%S` can't have this type: use f32, i32, u32, V2, V3, V4 or an integer vector", parameter_name, name);

                                String type_name = build_shader_type_name(shader_language, shader_vector_type_indices, type_index);
                                String_Builder *values = &parameter_values[parameter_kind];
                                const char *separator = field_index > 0 ? ", " : "";
                                bool is_integer = is_number_integer || is_v2_integer || is_v4_integer;
                                bool is_position = is_varyings && is_v4 && !is_integer && string_equals(name, S("position"));

                                if (is_padding) {
                                    u32 padding_count = is_array ? type.detail : 1;
                                    for (u32 padding_index = 0; padding_index < padding_count; padding_index += 1) string_builder_print(scratch.arena, values, "%s%S(0)", padding_index > 0 ? ", " : separator, type_name);
                                } else if (is_position) {
                                    varyings_have_position = true;
                                    const char *position_text = is_hlsl
                                        ? "float4(gpu_varyings.position.xy + gpu_target_origin, gpu_varyings.position.z, 1.0 / gpu_varyings.position.w)"
                                        : "vec4(vec2(gl_FragCoord.x, gpu_target_y_direction < 0.0 ? gpu_target_size.y - gl_FragCoord.y : gl_FragCoord.y) + gpu_target_origin, gl_FragCoord.zw)";
                                    string_builder_print(scratch.arena, values, "%s%s", separator, position_text);
                                } else {
                                    bool is_flat = is_varyings && is_integer;
                                    for (u64 flat_index = 0; flat_index < shader_flat_count && is_varyings; flat_index += 1) {
                                        Build_Shader_Flat flat = shader_flats[flat_index];
                                        bool is_after_flat = flat.struct_index == struct_type.detail && flat.first_field_index <= parameter_struct.first_field_index + field_index;
                                        is_flat = is_flat || is_after_flat;
                                    }

                                    u32 component_count = 1;
                                    if (is_v2) component_count = 2;
                                    if (is_v3) component_count = 3;
                                    if (is_v4) component_count = SLOT_COMPONENT_COUNT;

                                    u32 slot_index = slot_count;
                                    bool fits = false;
                                    for (u32 checked_slot_index = 0; checked_slot_index < slot_count && !fits; checked_slot_index += 1) {
                                        Shader_Slot slot = slots[checked_slot_index];
                                        bool has_room = slot.component_count + component_count <= SLOT_COMPONENT_COUNT;
                                        bool is_next_in_memory = (u32)slot.offset + slot.component_count * COMPONENT_SIZE == field.offset;
                                        bool order_ok = is_varyings || is_next_in_memory;
                                        fits = has_room && slot.is_integer == is_integer && slot.is_flat == is_flat && order_ok;
                                        if (fits) slot_index = checked_slot_index;
                                    }

                                    static const u32 slot_limits[Build_Shader_Parameter_COUNT] = {
                                        [Build_Shader_Parameter_ARGUMENTS] = 0,
                                        [Build_Shader_Parameter_INSTANCE] = GPU_MAX_INSTANCE_ATTRIBUTES,
                                        [Build_Shader_Parameter_VARYINGS] = VARYING_VECTORS_GUARANTEED - VARYING_VECTORS_FOR_UV,
                                        [Build_Shader_Parameter_VERTEX] = GPU_MAX_VERTEX_ATTRIBUTES,
                                    };
                                    if (!fits && slot_count < slot_limits[parameter_kind]) {
                                        slots[slot_count] = (Shader_Slot){ .offset = (u16)field.offset, .is_integer = is_integer, .is_flat = is_flat };
                                        slot_count += 1;
                                        fits = true;
                                    }

                                    if (!fits) error = string_print(scratch.arena, "the fields of `%s` need more than %u groups of 4 numbers, which is the most that every GPU can pass", parameter_name, slot_limits[parameter_kind]);
                                    else {
                                        Shader_Slot *slot = &slots[slot_index];
                                        String components = string_range(S("xyzw"), slot->component_count, slot->component_count + component_count);
                                        slot->component_count = (u8)(slot->component_count + component_count);

                                        const char *slot_kind = is_varyings ? "varying" : "attribute";
                                        u32 location = attribute_starts[parameter_kind] + slot_index;
                                        const char *slot_owner = is_varyings ? "gpu_varyings." : "gpu_attributes.";
                                        String slot_text = string_print(scratch.arena, "%sgpu_%s_%u.%S", is_hlsl ? slot_owner : "", slot_kind, location, components);
                                        string_builder_print(scratch.arena, values, "%s%S", separator, build_shader_cast_text(scratch.arena, shader_language, type_name, slot_text));
                                        if (is_varyings) {
                                            u32 slot_type_index = type_index;
                                            if (is_number_integer) slot_type_index = (u32)cparse_Node_INT_UNSIGNED;
                                            if (is_v2_integer) slot_type_index = shader_vector_type_indices[Build_Shader_Vector_V2_U32];
                                            if (is_v4_integer) slot_type_index = shader_vector_type_indices[Build_Shader_Vector_V4_U32];
                                            String slot_type_name = build_shader_type_name(shader_language, shader_vector_type_indices, slot_type_index);
                                            String value = build_shader_cast_text(scratch.arena, shader_language, slot_type_name, string_print(scratch.arena, "c_varyings.c_%S", name));
                                            string_builder_print(scratch.arena, &varying_copies, "%S = %S;\n", slot_text, value);
                                        }
                                    }
                                }
                            }
                        }

                        for (u32 slot_index = 0; slot_index < slot_count; slot_index += 1) {
                            u32 location = attribute_starts[parameter_kind] + slot_index;
                            Shader_Slot slot = slots[slot_index];
                            Build_Shader_Vector slot_vector = slot.is_integer ? Build_Shader_Vector_V4_U32 : Build_Shader_Vector_V4;
                            String slot_type_name = build_shader_type_name(shader_language, shader_vector_type_indices, shader_vector_type_indices[slot_vector]);
                            if (is_varyings && is_hlsl) {
                                const char *flat_text = slot.is_flat ? "nointerpolation " : "";
                                for (Build_Shader_Stage stage = 0; stage < Build_Shader_Stage_COUNT; stage += 1) {
                                    string_builder_print(scratch.arena, &declarations[stage], "%s%S gpu_varying_%u : VARYING%u;\n", flat_text, slot_type_name, location, location);
                                }
                            } else if (is_varyings) {
                                const char *flat_text = slot.is_flat ? "flat " : "";
                                string_builder_print(scratch.arena, &declarations[Build_Shader_Stage_VERTEX], "%sout %S gpu_varying_%u;\n", flat_text, slot_type_name, location);
                                string_builder_print(scratch.arena, &declarations[Build_Shader_Stage_FRAGMENT], "%sin %S gpu_varying_%u;\n", flat_text, slot_type_name, location);
                            } else {
                                GPU_Vertex_Format first_format = slot.is_integer ? GPU_Vertex_Format_U32X1 : GPU_Vertex_Format_F32X1;
                                shader->data.attributes[location] = (GPU_Shader_Attribute){ .offset = slot.offset, .format = (GPU_Vertex_Format)((u32)first_format + slot.component_count - 1) };
                                if (is_hlsl) string_builder_print(scratch.arena, &attribute_declarations, "%S gpu_attribute_%u : ATTRIBUTE%u;\n", slot_type_name, location, location);
                                else string_builder_print(scratch.arena, &attribute_declarations, "layout(location = %u) in %S gpu_attribute_%u;\n", location, slot_type_name, location);
                            }
                        }

                        enum { STRUCT_SIZE_MAX = 0xffff };
                        if (error.count == 0 && parameter_struct.size > STRUCT_SIZE_MAX) error = string_print(scratch.arena, "the `%s` struct is %u bytes, but can be at most %u", parameter_name, parameter_struct.size, (u32)STRUCT_SIZE_MAX);
                        bool size_ok = !is_arguments || parameter_struct.size % VECTOR_SIZE == 0;
                        if (error.count == 0 && !size_ok) error = string_print(scratch.arena, "the arguments struct is %u bytes, but the GPU needs a multiple of %u: add a padding field at the end", parameter_struct.size, (u32)VECTOR_SIZE);
                        if (is_arguments) shader->data.arguments_size = (u16)parameter_struct.size;
                        bool is_attributes = !is_arguments && !is_varyings;
                        if (is_attributes && parameter_kind == Build_Shader_Parameter_VERTEX) shader->data.vertex_stride = (u16)parameter_struct.size;
                        if (is_attributes && parameter_kind == Build_Shader_Parameter_INSTANCE) shader->data.instance_stride = (u16)parameter_struct.size;
                    }
                    if (error.count == 0 && has_vertex_function && !varyings_have_position) {
                        error = S("a vertex function must return a struct with a field `V4 position`");
                        error_token_index = vertex.token_index;
                    }

                    shader->data.has_arguments_block = arguments_have_values;
                    shader->data.has_vertex_function = has_vertex_function;

                    String_Builder input_fields = {0};
                    cparse_Struct input_struct = symbols.structs[symbols.types.types[shader_input_type_index].detail];
                    for (u32 field_index = 0; field_index < input_struct.field_count && error.count == 0; field_index += 1) {
                        cparse_Field field = symbols.fields[input_struct.first_field_index + field_index];
                        String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, field.identifier_index));
                        u32 field_size = (u32)cparse_type_layout(&symbols, field.type_index).size;
                        u32 alignment = MIN(field_size, VECTOR_SIZE);
                        bool is_in_block = field.offset < GPU_SHADER_INPUT_BLOCK_SIZE;
                        if (is_in_block && field.offset % alignment != 0) error = string_print(scratch.arena, "`GPU_Shader_Input.%S` is at byte %u, but the GPU needs a multiple of %u: add a padding field before it", name, field.offset, alignment);
                        if (is_in_block) {
                            String type_name = build_shader_type_name(shader_language, shader_vector_type_indices, symbols.types.types[field.type_index].type_index_without_typedefs);
                            string_builder_print(scratch.arena, &input_fields, "%S gpu_%S;\n", type_name, name);
                        }
                    }

                    for (Build_Shader_Stage stage = 0; stage < Build_Shader_Stage_COUNT && error.count == 0; stage += 1) {
                        String_Builder builder = {0};

                        String stage_declarations = string_builder_string(declarations[stage]);
                        bool is_vertex = stage == Build_Shader_Stage_VERTEX;
                        String attributes = is_vertex ? string_builder_string(attribute_declarations) : S("");
                        if (is_hlsl) {
                            static const char *start =
                                "#pragma pack_matrix(row_major)\n"
                                "struct gpu_Texture { Texture2D<float4> image; SamplerState image_sampler; };\n"
                                "struct gpu_Texture_Unsigned { Texture2D<uint4> image; SamplerState image_sampler; };\n"
                                "int2 gpu_texture_size(gpu_Texture source, int level) { uint3 size; source.image.GetDimensions(level, size.x, size.y, size.z); return int2(size.xy); }\n"
                                "int2 gpu_texture_size(gpu_Texture_Unsigned source, int level) { uint3 size; source.image.GetDimensions(level, size.x, size.y, size.z); return int2(size.xy); }\n"
                                "static float2 gpu_uv;\n";
                            string_builder_print(scratch.arena, &builder, "%s", start);
                            string_builder_print(scratch.arena, &builder, "cbuffer " GPU_SHADER_BLOCK_NAME_INPUT " : register(b0) {\n%S};\n", string_builder_string(input_fields));
                            if (is_vertex) string_builder_print(scratch.arena, &builder, "struct gpu_Attributes {\n%Suint vertex_index : SV_VertexID;\n};\n", attributes);
                            string_builder_print(scratch.arena, &builder, "struct gpu_Varyings {\nfloat2 uv : UV;\n%Sfloat4 position : SV_Position;\n};\n", stage_declarations);
                        } else {
                            string_builder_print(scratch.arena, &builder, "#version 300 es\nprecision highp float;\nprecision highp int;\n");
                            string_builder_print(scratch.arena, &builder, "layout(std140) uniform " GPU_SHADER_BLOCK_NAME_INPUT " {\n%S};\n", string_builder_string(input_fields));
                            string_builder_print(scratch.arena, &builder, "%s vec2 gpu_uv;\n%S%S", is_vertex ? "out" : "in", attributes, stage_declarations);
                            if (!is_vertex) string_builder_print(scratch.arena, &builder, "out vec4 gpu_color_out;\n");
                        }

                        Build_Shader_Definition main = mains[stage];
                        u32 stage_arguments_type_index = main.parameter_type_indices[Build_Shader_Parameter_ARGUMENTS];
                        if (stage_arguments_type_index != 0) string_builder_print(scratch.arena, &builder, "%S", string_builder_string(texture_declarations));
                        for (u64 definition_index = 1; definition_index < shader_definition_count && stage_arguments_type_index != 0 && arguments_have_values; definition_index += 1) {
                            Build_Shader_Definition definition = shader_definitions[definition_index];
                            if (definition.type_index == stage_arguments_type_index) {
                                if (is_hlsl) string_builder_print(scratch.arena, &builder, "struct gpu_Arguments %S;\ncbuffer " GPU_SHADER_BLOCK_NAME_ARGUMENTS " : register(b1) {\ngpu_Arguments c_arguments;\n};\n", definition.body);
                                else string_builder_print(scratch.arena, &builder, "layout(std140) uniform " GPU_SHADER_BLOCK_NAME_ARGUMENTS " %S c_arguments;\n", definition.body);
                                stage_arguments_type_index = 0;
                            }
                        }

                        u32 main_index = main_indices[stage];
                        const u8 *definition_state = definition_states[stage];
                        for (u64 definition_index = 1; definition_index < shader_definition_count; definition_index += 1) {
                            bool is_reached = definition_state[definition_index] != NOT_REACHED;
                            Build_Shader_Definition definition = shader_definitions[definition_index];
                            bool is_struct = definition.type_index != 0;
                            if (is_reached && definition.is_function && definition_index != main_index) string_builder_print(scratch.arena, &builder, "%S%S;\n", definition.head, definition.parameters);
                            else if (is_reached && is_struct) string_builder_print(scratch.arena, &builder, "%S %S;\n", definition.head, definition.body);
                            else if (is_reached && !definition.is_function) string_builder_print(scratch.arena, &builder, "%S\n", definition.head);

                            if (is_reached && is_struct && is_hlsl) {
                                String struct_name = string_range(definition.head, S("struct ").count, definition.head.count);
                                String_Builder make_parameters = {0};
                                String_Builder make_copies = {0};
                                cparse_Struct made_struct = symbols.structs[symbols.types.types[definition.type_index].detail];
                                for (u32 field_index = 0; field_index < made_struct.field_count; field_index += 1) {
                                    cparse_Field field = symbols.fields[made_struct.first_field_index + field_index];
                                    u32 field_type_index = symbols.types.types[field.type_index].type_index_without_typedefs;
                                    cparse_Type field_type = symbols.types.types[field_type_index];
                                    bool is_array = cparse_type_kind(field_type) == cparse_Node_ARRAY;
                                    if (is_array) field_type_index = symbols.types.types[cparse_type_inner_type_index(field_type)].type_index_without_typedefs;

                                    String type_name = build_shader_type_name(shader_language, shader_vector_type_indices, field_type_index);
                                    for (u64 inner_index = 1; inner_index < shader_definition_count && type_name.count == 0; inner_index += 1) {
                                        Build_Shader_Definition inner = shader_definitions[inner_index];
                                        if (inner.type_index == field_type_index) type_name = string_range(inner.head, S("struct ").count, inner.head.count);
                                    }

                                    String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, field.identifier_index));
                                    bool is_padding_array = is_array && string_starts_with(name, S("padding"));
                                    u32 part_count = is_padding_array ? field_type.detail : 1;
                                    for (u32 part_index = 0; part_index < part_count; part_index += 1) {
                                        String part_name = string_print(scratch.arena, "c_%S", name);
                                        if (is_padding_array) part_name = string_print(scratch.arena, "c_%S_%u", name, part_index);
                                        bool is_first = field_index == 0 && part_index == 0;
                                        string_builder_print(scratch.arena, &make_parameters, "%s%S %S", is_first ? "" : ", ", type_name, part_name);
                                        if (is_array && !is_padding_array) string_builder_print(scratch.arena, &make_parameters, "[%u]", field_type.detail);
                                        string_builder_print(scratch.arena, &make_copies, "made.%S = %S;\n", part_name, part_name);
                                    }
                                }
                                string_builder_print(scratch.arena, &builder, "%S make_%S(%S)\n{\n%S made;\n%Sreturn made;\n}\n", struct_name, struct_name, string_builder_string(make_parameters), struct_name, string_builder_string(make_copies));
                            }
                        }
                        for (u64 definition_index = 1; definition_index < shader_definition_count; definition_index += 1) {
                            Build_Shader_Definition definition = shader_definitions[definition_index];
                            bool is_reached_function = definition.is_function && definition_state[definition_index] != NOT_REACHED;
                            String parameters = definition.parameters;
                            if (definition_index == main_index) parameters = string_print(scratch.arena, "(%S)", definition.main_parameters);
                            if (is_reached_function) string_builder_print(scratch.arena, &builder, "%S%S\n%S\n", definition.head, parameters, definition.body);
                        }

                        const char *main_start = "void main() {\n";
                        if (is_vertex) main_start = "void main() {\ngpu_uv = vec2(gl_VertexID & 1, gl_VertexID >> 1);\n";
                        if (is_hlsl && is_vertex) main_start = "gpu_Varyings main(gpu_Attributes gpu_attributes) {\ngpu_uv = float2(gpu_attributes.vertex_index & 1, gpu_attributes.vertex_index >> 1);\ngpu_Varyings gpu_varyings = (gpu_Varyings)0;\ngpu_varyings.uv = gpu_uv;\n";
                        if (is_hlsl && !is_vertex) main_start = "float4 main(gpu_Varyings gpu_varyings) : SV_Target {\ngpu_uv = gpu_varyings.uv;\n";
                        string_builder_print(scratch.arena, &builder, "%s", main_start);
                        for (Build_Shader_Parameter parameter_kind = 0; parameter_kind < Build_Shader_Parameter_COUNT; parameter_kind += 1) {
                            bool has_value = parameter_kind != Build_Shader_Parameter_ARGUMENTS && main.parameter_type_indices[parameter_kind] != 0;
                            if (has_value) {
                                String type_name = main.parameter_type_names[parameter_kind];
                                String values = string_builder_string(parameter_values[parameter_kind]);
                                string_builder_print(scratch.arena, &builder, "%S c_%s = %S;\n", type_name, shader_parameter_names[parameter_kind], build_shader_construct_text(scratch.arena, shader_language, type_name, values));
                            }
                        }
                        const char *position_name = is_hlsl ? "gpu_varyings.position" : "gl_Position";
                        if (is_vertex && !has_vertex_function) {
                            const char *corner = is_hlsl
                                ? "mul(float4(lerp(gpu_rectangle.xy, gpu_rectangle.zw, gpu_uv), 0.0, 1.0), gpu_transform)"
                                : "gpu_transform * vec4(mix(gpu_rectangle.xy, gpu_rectangle.zw, gpu_uv), 0.0, 1.0)";
                            string_builder_print(scratch.arena, &builder, "%s = %s;\n", position_name, corner);
                        } else if (is_vertex) {
                            string_builder_print(scratch.arena, &builder, "%S c_varyings = c_%S(%S);\n", main.return_type_name, shader->function_names[stage], main.main_values);
                            string_builder_print(scratch.arena, &builder, "%s = c_varyings.c_position;\n%S", position_name, string_builder_string(varying_copies));
                        } else string_builder_print(scratch.arena, &builder, "%s c_%S(%S);\n", is_hlsl ? "return" : "gpu_color_out =", shader->function_names[stage], main.main_values);
                        if (is_vertex && is_hlsl) string_builder_print(scratch.arena, &builder, "gpu_varyings.position.z = (gpu_varyings.position.z + gpu_varyings.position.w) * 0.5;\nreturn gpu_varyings;\n");
                        string_builder_print(scratch.arena, &builder, "}\n");

                        shader->texts[stage] = string_builder_string(builder);
                    }

                    for (u32 choice_index = 0; choice_index < function_choice_count; choice_index += 1) {
                        shader_definitions[declared_indices[choice_index]] = declared_definitions[choice_index];
                    }

                    error_location = error_token_index != 0 ? cparse_token_use_location(&parser, error_token_index) : shader->location;
                }

                if (error.count > 0) {
                    build_log_error_start(&lexer, error_location);
                    print("%S\n", error);
                }

                for (u64 i = 0; i < mark_count && error.count == 0; i += 1) if (!marks[i].is_used) {
                    Build_Mark mark = marks[i];
                    bool is_of_function = mark.meta == Build_Meta_ALLOCATES || mark.meta == Build_Meta_ALLOW_FLOAT_EQUALITY || mark.meta == Build_Meta_ALLOW_IGNORED_RESULT || mark.meta == Build_Meta_CLOSED_BY || mark.meta == Build_Meta_INVALIDATES || mark.meta == Build_Meta_NEVER_RETURNS;
                    u32 function_identifier_indices[] = { mark.applies_to_identifier_index, mark.meta == Build_Meta_CLOSED_BY ? mark.value_identifier_index : 0 };
                    u32 missing_identifier_index = 0;
                    for (u32 name_index = 0; is_of_function && name_index < COUNT_OF(function_identifier_indices); name_index += 1) {
                        u32 identifier_index = function_identifier_indices[name_index];
                        bool is_found = identifier_index == 0 || symbols.symbols[cparse_symbol_index(&symbols, identifier_index, false)].kind == cparse_Symbol_FUNCTION;
                        for (u32 field_index = 0; !is_found && field_index < symbols.field_count; field_index += 1) is_found = symbols.fields[field_index].identifier_index == identifier_index;
                        for (u64 step_index = 0; !is_found && step_index < step_count; step_index += 1) is_found = steps[step_index].called_identifier_index == identifier_index;
                        if (!is_found) missing_identifier_index = identifier_index;
                    }

                    bool has_no_place = mark.applies_to_identifier_index == 0 || !is_of_function;
                    bool has_no_parameter = mark.meta == Build_Meta_INVALIDATES;
                    if (has_no_place || has_no_parameter || missing_identifier_index != 0) {
                        build_log_error_start(&lexer, mark.location);
                        const char *place = build_metas[mark.meta].place_if_apart;
                        if (mark.meta == Build_Meta_MAY_NEVER_END) print("this `META(may_never_end)` does nothing. Either delete it, or put it right before the loop, or use `META(applies_to = function_name: may_never_end)`\n");
                        else if (mark.meta == Build_Meta_PARTIAL) print("this `META(partial)` does nothing. Either delete it, or put it right before the `{` of the table, or use `META(applies_to = table_name: partial)`\n");
                        else if (place == 0) print("this `%s` does nothing. Either delete it, or put it right before an uninitialised local\n", build_metas[mark.meta].format);
                        else if (has_no_parameter && mark.value_identifier_index == 0) print("what does this `META(invalidates)` apply to? Either put it right before a parameter, or use `META(invalidates = parameter_name)`\n");
                        else if (has_no_place) print("`%s` must apply to %s. Either put it right before the declaration, or use `META(applies_to = name: ...)`\n", build_metas[mark.meta].format, place);
                        else if (missing_identifier_index != 0) print("there is no function `%S`\n", base_string_from_cparse_string(cparse_identifier_string(&lexer, missing_identifier_index)));
                        else {
                            String applies_to = base_string_from_cparse_string(cparse_identifier_string(&lexer, mark.applies_to_identifier_index));
                            print("`%S` has no parameter `%S`\n", applies_to, base_string_from_cparse_string(cparse_identifier_string(&lexer, mark.value_identifier_index)));
                        }
                        rule_violation_count += 1;
                    }
                }

                for (u64 i = 0; i < function_name_count && error.count == 0; i += 1) if (!function_names[i].is_allowed) {
                    Build_Function_Name name = function_names[i];
                    bool has_body = symbols.symbols[globals[global_index_from_identifier_index[name.identifier_index]].symbol_index].definition_token_index != 0;
                    bool rules_apply = rules_apply_from_buffer_index[cparse_token_location(&parser, name.token_index).buffer_index];
                    if (has_body && rules_apply) {
                        build_log_error_start(&lexer, cparse_token_use_location(&parser, name.token_index));
                        print("don't use `%S` as a function pointer. Either call it by its name, or use `META(called_by_os)` before the `typedef` of the pointer if the OS calls it\n", base_string_from_cparse_string(cparse_identifier_string(&lexer, name.identifier_index)));
                        rule_violation_count += 1;
                    }
                }

                u32 *remaining_call_counts = arena_make(scratch.arena, lexer.identifier_capacity, u32);
                for (u64 i = 0; i < call_count; i += 1) remaining_call_counts[calls[i].from_identifier_index] += 1;
                bool searching = error.count == 0;
                for (u64 cycle_number = 0; searching && cycle_number <= call_count; cycle_number += 1) {
                    bool found_more = true;
                    for (u64 round = 0; found_more && round <= call_count; round += 1) {
                        found_more = false;
                        for (u64 i = 0; i < call_count; i += 1) {
                            bool ends_here = !calls[i].is_removed && remaining_call_counts[calls[i].to_identifier_index] == 0;
                            if (ends_here) {
                                calls[i].is_removed = true;
                                remaining_call_counts[calls[i].from_identifier_index] -= 1;
                                found_more = true;
                            }
                        }
                    }

                    u64 first_call_index = 0;
                    while (first_call_index < call_count && calls[first_call_index].is_removed) first_call_index += 1;
                    searching = first_call_index < call_count;
                    if (searching) {
                        u32 *path_position_from_identifier_index = arena_make(scratch.arena, lexer.identifier_capacity, u32);
                        u64 *path = arena_make(scratch.arena, (size_t)call_count + 1, u64);
                        u32 path_count = 0;
                        u32 identifier_index = calls[first_call_index].from_identifier_index;
                        while (path_count < call_count && path_position_from_identifier_index[identifier_index] == 0) {
                            u64 call_index = call_count;
                            for (u64 i = 0; i < call_count && call_index == call_count; i += 1) {
                                bool is_from_here = !calls[i].is_removed && calls[i].from_identifier_index == identifier_index;
                                if (is_from_here) call_index = i;
                            }
                            path_count += 1;
                            path[path_count] = call_index;
                            path_position_from_identifier_index[identifier_index] = path_count;
                            identifier_index = calls[call_index].to_identifier_index;
                        }

                        u32 cycle_start = path_position_from_identifier_index[identifier_index];
                        u32 cycle_count = path_count + 1 - cycle_start;
                        u32 reported_position = 0;
                        bool rules_apply = false;
                        for (u32 i = 0; i < cycle_count && !rules_apply; i += 1) {
                            reported_position = i;
                            rules_apply = rules_apply_from_buffer_index[cparse_token_location(&parser, calls[path[cycle_start + i]].token_index).buffer_index];
                        }

                        Build_Call reported = calls[path[cycle_start + reported_position]];
                        if (rules_apply) {
                            build_log_error_start(&lexer, cparse_token_use_location(&parser, reported.token_index));
                            String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, reported.from_identifier_index));
                            print("`%S` calls itself: `%S`", name, name);
                            for (u32 i = 0; i < cycle_count; i += 1) {
                                Build_Call call = calls[path[cycle_start + (reported_position + i) % cycle_count]];
                                print(" -> `%S`", base_string_from_cparse_string(cparse_identifier_string(&lexer, call.to_identifier_index)));
                            }
                            print(". Use a loop\n");
                            rule_violation_count += 1;
                        }
                        for (u64 i = 0; i < call_count; i += 1) {
                            bool is_same_call = calls[i].from_identifier_index == reported.from_identifier_index && calls[i].to_identifier_index == reported.to_identifier_index;
                            if (is_same_call && !calls[i].is_removed) {
                                calls[i].is_removed = true;
                                remaining_call_counts[calls[i].from_identifier_index] -= 1;
                            }
                        }
                    }
                }

                // TODO(felix): Try disallowing public functions in standalone libraries from using types of other libraries, allocating, opening files or printing.
                typedef struct {
                    u32 allocating_call_identifier_index;
                    Build_Reach reach;
                    bool allocates;
                    bool has_body;
                    bool never_returns;
                } Function_Effect;

                Function_Effect *function_effects = arena_make(scratch.arena, lexer.identifier_capacity, Function_Effect);
                for (u64 i = 0; i < mark_count; i += 1) {
                    Function_Effect *effect = &function_effects[marks[i].applies_to_identifier_index];
                    effect->allocates = effect->allocates || marks[i].meta == Build_Meta_ALLOCATES;
                    effect->never_returns = effect->never_returns || marks[i].meta == Build_Meta_NEVER_RETURNS;
                }
                for (u64 i = 0; i < function_steps_count; i += 1) function_effects[function_steps[i].identifier_index].has_body = true;

                enum { STEP_DEPTH_MAX = 256 };
                for (u64 function_index = 0; function_index < function_steps_count && error.count == 0; function_index += 1) {
                    Build_Function_Steps function = function_steps[function_index];
                    bool may_leave_early = !rules_apply_from_buffer_index[cparse_token_location(&parser, function.token_index).buffer_index];
                    bool process_ends[STEP_DEPTH_MAX] = {0};
                    bool loop_body_always_runs[STEP_DEPTH_MAX] = {0};
                    u32 depth = 0;
                    for (u64 steps_left = function.step_count; steps_left > 0; steps_left -= 1) {
                        Build_Step *step = &steps[function.first_step_index + steps_left - 1];
                        switch (step->kind) {
                            case Build_Step_BRANCH_END: {
                                depth += 1;
                                ensure(depth < STEP_DEPTH_MAX);
                                process_ends[depth] = process_ends[depth - 1];
                            } break;
                            case Build_Step_BRANCH_OTHER: case Build_Step_CASE_END: process_ends[depth] = process_ends[depth - 1]; break;
                            case Build_Step_BRANCH_START: depth -= 1; break;
                            case Build_Step_CALL: process_ends[depth] = process_ends[depth] || function_effects[step->called_identifier_index].never_returns; break;
                            case Build_Step_CASE: case Build_Step_CHANGE: break;
                            case Build_Step_LOOP_END: {
                                depth += 1;
                                ensure(depth < STEP_DEPTH_MAX);
                                process_ends[depth] = false;
                                loop_body_always_runs[depth] = step->loop_body_always_runs;
                            } break;
                            case Build_Step_LOOP_START: {
                                depth -= 1;
                                bool process_ends_in_loop = loop_body_always_runs[depth + 1] && process_ends[depth + 1];
                                process_ends[depth] = process_ends[depth] || process_ends_in_loop;
                            } break;
                            default: unreachable;
                        }
                        step->process_ends_after = process_ends[depth] && !may_leave_early;
                    }
                }

                bool effects_grow = error.count == 0;
                for (u64 round = 0; effects_grow && round <= 4 * function_steps_count; round += 1) {
                    effects_grow = false;
                    for (u64 function_index = 0; function_index < function_steps_count; function_index += 1) {
                        Build_Function_Steps function = function_steps[function_index];
                        Function_Effect effect = function_effects[function.identifier_index];
                        for (u64 i = 0; i < function.step_count; i += 1) {
                            Build_Step step = steps[function.first_step_index + i];
                            Build_Reach reach = step.reach;
                            if (step.kind == Build_Step_CALL) {
                                Function_Effect called = function_effects[step.called_identifier_index];
                                if (!called.has_body) reach = step.reach_without_body;
                                else if (called.reach != Build_Reach_ARGUMENTS) reach = called.reach;
                                bool starts_to_allocate = called.allocates && !effect.allocates;
                                if (starts_to_allocate) {
                                    effect.allocates = true;
                                    effect.allocating_call_identifier_index = step.called_identifier_index;
                                    effects_grow = true;
                                }
                            }
                            if (reach > effect.reach && !step.process_ends_after) {
                                effect.reach = reach;
                                effects_grow = true;
                            }
                        }
                        function_effects[function.identifier_index] = effect;
                    }
                }
                assert(!effects_grow);

                // TODO(felix): Disallow zeroing memory that gets fully overwritten anyway.
                for (u64 function_index = 0; function_index < function_steps_count && error.count == 0; function_index += 1) {
                    Build_Function_Steps function = function_steps[function_index];
                    bool rules_apply = rules_apply_from_buffer_index[cparse_token_location(&parser, function.token_index).buffer_index];
                    bool is_checked = rules_apply && function_effects[function.identifier_index].allocates;
                    u32 changed_token_index = 0;
                    u32 depth = 0;
                    struct {
                        u32 token_index_at_start;
                        u32 token_index_at_end;
                        bool has_every_branch;
                        bool case_has_ended;
                    } levels[STEP_DEPTH_MAX] = {0};
                    for (u64 i = 0; is_checked && i < function.step_count; i += 1) {
                        u64 step_index = function.first_step_index + i;
                        Build_Step step = steps[step_index];
                        switch (step.kind) {
                            case Build_Step_BRANCH_START: {
                                depth += 1;
                                ensure(depth < STEP_DEPTH_MAX);
                                levels[depth].token_index_at_start = changed_token_index;
                                levels[depth].token_index_at_end = 0;
                                levels[depth].has_every_branch = false;
                                levels[depth].case_has_ended = false;
                            } break;
                            case Build_Step_BRANCH_OTHER: {
                                levels[depth].token_index_at_end = MAX(levels[depth].token_index_at_end, changed_token_index);
                                levels[depth].has_every_branch = true;
                                changed_token_index = levels[depth].token_index_at_start;
                            } break;
                            case Build_Step_BRANCH_END: {
                                changed_token_index = MAX(levels[depth].token_index_at_end, changed_token_index);
                                if (!levels[depth].has_every_branch) changed_token_index = MAX(levels[depth].token_index_at_start, changed_token_index);
                                depth -= 1;
                            } break;
                            case Build_Step_CASE: {
                                if (levels[depth].case_has_ended) changed_token_index = levels[depth].token_index_at_start;
                                levels[depth].case_has_ended = false;
                            } break;
                            case Build_Step_CASE_END: {
                                levels[depth].token_index_at_end = MAX(levels[depth].token_index_at_end, changed_token_index);
                                levels[depth].case_has_ended = true;
                            } break;
                            case Build_Step_LOOP_END: {
                                if (!step.loop_body_always_runs) changed_token_index = MAX(levels[depth].token_index_at_start, changed_token_index);
                                depth -= 1;
                            } break;
                            case Build_Step_LOOP_START: case Build_Step_CHANGE: case Build_Step_CALL: {
                                Function_Effect called = function_effects[step.called_identifier_index];
                                bool is_too_late = step.kind == Build_Step_CALL && called.allocates && changed_token_index != 0;
                                if (is_too_late) {
                                    int column = 0;
                                    int line = cparse_location_line(&lexer, cparse_token_use_location(&parser, changed_token_index), &column);
                                    build_log_error_start(&lexer, cparse_token_use_location(&parser, step.token_index));
                                    print("`%S` may ask the system for memory", base_string_from_cparse_string(cparse_identifier_string(&lexer, step.called_identifier_index)));
                                    u32 path_identifier_index = called.allocating_call_identifier_index;
                                    for (u64 path_number = 0; path_identifier_index != 0 && path_number < function_steps_count; path_number += 1) {
                                        print(" -> `%S`", base_string_from_cparse_string(cparse_identifier_string(&lexer, path_identifier_index)));
                                        path_identifier_index = function_effects[path_identifier_index].allocating_call_identifier_index;
                                    }
                                    print(", but line %d already changed something outside this function. Get all memory first\n", line);
                                    rule_violation_count += 1;
                                }

                                u64 last_step_index = step_index;
                                if (step.kind == Build_Step_LOOP_START) {
                                    depth += 1;
                                    ensure(depth < STEP_DEPTH_MAX);
                                    levels[depth].token_index_at_start = changed_token_index;
                                    u32 loop_depth = 1;
                                    for (; loop_depth > 0 && last_step_index + 1 < function.first_step_index + function.step_count;) {
                                        last_step_index += 1;
                                        if (steps[last_step_index].kind == Build_Step_LOOP_START) loop_depth += 1;
                                        if (steps[last_step_index].kind == Build_Step_LOOP_END) loop_depth -= 1;
                                    }
                                }
                                for (u64 change_index = step_index; changed_token_index == 0 && change_index <= last_step_index; change_index += 1) {
                                    Build_Step change = steps[change_index];
                                    Function_Effect effect = function_effects[change.called_identifier_index];
                                    Build_Reach reach = change.reach;
                                    if (change.kind == Build_Step_CALL && !effect.has_body) reach = change.reach_without_body;
                                    else if (change.kind == Build_Step_CALL && effect.reach != Build_Reach_ARGUMENTS) reach = effect.reach;
                                    bool is_before_next_step = change_index == step_index || !change.process_ends_after;
                                    if (reach != Build_Reach_LOCAL && is_before_next_step) changed_token_index = change.token_index;
                                }
                                if (called.never_returns) changed_token_index = 0;
                            } break;
                            default: unreachable;
                        }
                    }
                }

                bool *is_reached = arena_make(scratch.arena, lexer.identifier_capacity, bool);
                is_reached[0] = true;
                static const char *entry_names[] = { "entrypoint", "main" };
                for (u64 i = 0; i < COUNT_OF(entry_names); i += 1) {
                    const char *name = entry_names[i];
                    is_reached[cparse_identifier_index(&lexer, (cparse_String){ .start = name, .end = name + cstring_length(name) })] = true;
                }
                u64 linker_extra_flag_count = lexing->linker_extra_flags.count;
                for (u64 i = 0; i < linker_extra_flag_count; i += 1) {
                    static const char *export_flags[] = { "-Wl,--export=", "-Wl,--export-if-defined=" };
                    String flag = string_from_cstring(lexing->linker_extra_flags.items[i]);
                    for (u64 export_index = 0; export_index < COUNT_OF(export_flags); export_index += 1) {
                        String export_flag = string_from_cstring(export_flags[export_index]);
                        bool is_export = string_starts_with(flag, export_flag);
                        if (is_export) is_reached[cparse_identifier_index(&lexer, cparse_string_from_base_string(string_range(flag, export_flag.count, flag.count)))] = true;
                    }
                }

                for (u64 i = 0; i < shader_count; i += 1) {
                    Build_Shader shader = shaders[i];
                    for (Build_Shader_Stage stage = 0; stage < Build_Shader_Stage_COUNT; stage += 1) is_reached[cparse_identifier_index(&lexer, cparse_string_from_base_string(shader.function_names[stage]))] = true;
                    for (u32 choice = 0; choice < shader.function_choice_count; choice += 1) is_reached[cparse_identifier_index(&lexer, cparse_string_from_base_string(shader.function_choices[choice].chosen_name))] = true;
                }

                bool some_global_may_move = false;
                for (u32 global_index = 1; global_index < global_count && error.count == 0; global_index += 1) {
                    Build_Global *global = &globals[global_index];
                    Build_Global user = globals[global_index_from_identifier_index[global->user_identifier_index]];
                    cparse_Symbol symbol = symbols.symbols[global->symbol_index];
                    bool is_unused = global->use_count == 0;
                    bool belongs_in_user = global->is_variable && !is_unused;
                    u32 body_token_index = belongs_in_user ? symbols.symbols[user.symbol_index].definition_token_index : symbol.definition_token_index;
                    bool may_move = body_token_index != 0 && !global->must_stay;
                    bool has_one_user = global->use_count == 1 && !global->calls_itself;
                    bool may_be_local = global->is_variable || is_unused || has_one_user;
                    may_move = may_move && may_be_local;

                    bool may_be_used_from_outside = false;
                    cparse_Location body = cparse_token_location(&parser, body_token_index);
                    if (may_move && is_unused) {
                        String path = base_string_from_cparse_string(lexer.paths[body.buffer_index]);
                        bool is_public_data = global->is_variable && !string_equals(string_cut_last(path, '.').tail, S("c"));
                        String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, global->identifier_index));
                        bool is_reserved_name = string_starts_with(name, S("_"));
                        may_be_used_from_outside = is_public_data || is_reserved_name;
                    }
                    may_move = may_move && !may_be_used_from_outside;
                    bool is_entry_or_export = is_reached[global->identifier_index];
                    may_move = may_move && !is_entry_or_export;
                    may_move = may_move && rules_apply_from_buffer_index[body.buffer_index];

                    u32 declaration_token_index = global->is_variable ? symbol.definition_token_index : symbol.declaration_token_index;
                    bool has_declaration = may_move && declaration_token_index != body_token_index;
                    if (has_declaration) {
                        cparse_Location declaration = cparse_token_location(&parser, declaration_token_index);
                        may_move = declaration.buffer_index == body.buffer_index;

                        bool declaration_is_first = may_move && declaration.byte_index < body.byte_index;
                        if (declaration_is_first) {
                            u32 edge_index = source_scan.first_edge_index_from_buffer_index[body.buffer_index];
                            u32 edge_end = source_scan.first_edge_index_from_buffer_index[body.buffer_index + 1];
                            u32 search_count = edge_end - edge_index;
                            for (u32 search_number = 0; search_number < 32 && search_count > 0; search_number += 1) {
                                u32 half = search_count / 2;
                                bool is_before = source_scan.edges[edge_index + half].byte_index < declaration.byte_index;
                                if (is_before) edge_index += half + 1;
                                search_count = is_before ? search_count - half - 1 : half;
                            }
                            int if_depth = 0;
                            int if_depth_lowest = 0;
                            for (; edge_index < edge_end && source_scan.edges[edge_index].byte_index < body.byte_index; edge_index += 1) {
                                if_depth += source_scan.edges[edge_index].depth_change;
                                if_depth_lowest = MIN(if_depth_lowest, if_depth);
                            }
                            bool has_no_body = if_depth_lowest < 0 || !global->is_variable;
                            bool declaration_is_seen_without_body = if_depth > if_depth_lowest && has_no_body;
                            may_move = !declaration_is_seen_without_body;
                        }
                    }

                    global->may_move = may_move;
                    some_global_may_move = some_global_may_move || may_move;
                }

                u32 *text_use_count_from_global_index = arena_make(scratch.arena, global_count, u32);
                if (error.count == 0) {
                    for (u32 i = 0; i < LANE_COUNT; i += 1) ensure(text_rules_lanes[i].depth_ok);
                    u32 path_count = text_rules.path_count;
                    for (u32 path_index = 0; path_index < path_count; path_index += 1) {
                        const u32 *events = text_rules.events_from_path_index[path_index];
                        u32 event_count = text_rules.event_count_from_path_index[path_index];
                        u32 user_identifier_index = 0;
                        for (u32 event_index = 0; event_index < event_count; event_index += 1) {
                            u32 identifier_index = events[event_index] & ((1u << BUILD_TEXT_EVENT_KIND_SHIFT) - 1);
                            u32 global_index = global_index_from_identifier_index[identifier_index];
                            const Build_Global *global = &globals[global_index];
                            bool is_function = global->identifier_index != 0 && !global->is_variable;
                            switch ((Build_Text_Event)(events[event_index] >> BUILD_TEXT_EVENT_KIND_SHIFT)) {
                                case Build_Text_Event_NAME_OUTSIDE_BRACES: if (is_function) user_identifier_index = identifier_index; break;
                                case Build_Text_Event_UNPARSED_USE: {
                                    bool is_new_use = is_function || global->use_count == 0 || user_identifier_index != global->user_identifier_index;
                                    text_use_count_from_global_index[global_index] += is_new_use;
                                } break;
                                case Build_Text_Event_MACRO_USE: text_use_count_from_global_index[global_index] += 1; break;
                                case Build_Text_Event_USER_END: user_identifier_index = 0; break;
                                default: unreachable;
                            }
                        }
                    }
                    rule_violation_count += build_reports_print(text_reports, LANE_COUNT);
                }

                // TODO(felix): Disallow fields that are never read or never change, and parameters that are the same in every call.
                // TODO(felix): Try disallowing public functions from changing the caller's data through private functions. The caller should be able to replace a big call with smaller ones.
                for (u32 global_index = 1; global_index < global_count && some_global_may_move; global_index += 1) {
                    Build_Global global = globals[global_index];
                    bool must_move = global.may_move && text_use_count_from_global_index[global_index] == 0;
                    if (must_move) {
                        String user = {0};
                        if (global.use_count > 0) user = base_string_from_cparse_string(cparse_identifier_string(&lexer, global.user_identifier_index));
                        build_log_error_start(&lexer, cparse_token_use_location(&parser, symbols.symbols[global.symbol_index].definition_token_index));
                        String name = base_string_from_cparse_string(cparse_identifier_string(&lexer, global.identifier_index));
                        if (global.use_count == 0) print("`%S` is never used. Delete it\n", name);
                        else if (global.is_variable) print("`%S` is only used by `%S`. Make it a `static` in there\n", name, user);
                        else print("`%S` is only called once, by `%S`. Inline it\n", name, user);
                        rule_violation_count += 1;
                    }
                }

                typedef struct {
                    u32 function_index;
                    u32 branch_index;
                    u32 end_byte_index;
                    u32 text_first_byte_index;
                    u32 text_end_byte_index;
                    u32 first_token_index;
                    u32 end_token_index;
                    bool needs_preprocessor;
                } Build_Plain_If;

                const u32 *definition_count_from_identifier_index = source_scan.definition_count_from_identifier_index;
                Build_Preprocessor_Branch *branches = source_scan.branches;
                u32 branch_count = source_scan.branch_count;
                for (u32 branch_index = 1; branch_index < branch_count; branch_index += 1) {
                    Build_Preprocessor_Branch *branch = &branches[branch_index];
                    String condition = branch->is_else ? (String){0} : branch->condition;
                    bool all_are_tested = branch->tests_definition;
                    bool follows_defined = false;
                    u64 name_start = 0;
                    for (u64 i = 0; i <= condition.count; i += 1) {
                        bool is_in_name = i < condition.count && build_character_is_in_name(condition.data[i]);
                        if (!is_in_name) {
                            String name = { .data = condition.data + name_start, .count = i - name_start };
                            bool is_name = name.count > 0 && name.data[0] > '9';
                            bool is_defined_operator = is_name && string_equals(name, S("defined"));
                            if (is_name && !is_defined_operator) {
                                bool is_tested = all_are_tested || follows_defined;
                                branch->tests_value = branch->tests_value || !is_tested;
                                u32 identifier_index = cparse_identifier_index(&lexer, cparse_string_from_base_string(name));
                                u32 name_definition_count = definition_count_from_identifier_index[identifier_index];
                                branch->differs_between_builds = branch->differs_between_builds || !is_tested || name_definition_count == 0;

                                bool is_switch = name_definition_count > 0 && source_scan.switch_definition_count_from_identifier_index[identifier_index] == name_definition_count;
                                bool is_checked = rules_apply_from_buffer_index[branch->buffer_index] && !source_scan.is_read_again_from_buffer_index[branch->buffer_index];
                                if (is_tested && is_switch && is_checked) {
                                    bool gives_default = false;
                                    for (u64 definition_index = 0; definition_index < source_scan.definition_count; definition_index += 1) {
                                        Build_Macro_Definition definition = source_scan.definitions[definition_index];
                                        if (definition.identifier_index == identifier_index) {
                                            bool is_in_branch = definition.location.buffer_index == branch->buffer_index && branch->first_byte_index <= definition.location.byte_index && definition.location.byte_index < branch->end_byte_index;
                                            gives_default = gives_default || is_in_branch;
                                        }
                                    }
                                    if (!gives_default) {
                                        build_log_error_start(&lexer, (cparse_Location){ .buffer_index = branch->buffer_index, .byte_index = branch->directive_byte_index });
                                        print("`%S` is always defined, as 0 or 1. Test its value\n", name);
                                        rule_violation_count += 1;
                                    }
                                }
                            }
                            branch->tests_definition = branch->tests_definition || is_defined_operator;
                            if (is_name) follows_defined = is_defined_operator;
                            name_start = i + 1;
                        }
                    }

                    bool earlier_differs = false;
                    for (u32 earlier_index = branch->group_index; earlier_index < branch_index; earlier_index += 1) if (branches[earlier_index].group_index == branch->group_index) earlier_differs = earlier_differs || branches[earlier_index].differs_between_builds;
                    branch->differs_between_builds = branch->differs_between_builds || earlier_differs;
                }

                u32 source_buffer_count = lexer.buffer_count;
                const u32 *first_branch_index_from_buffer_index = source_scan.first_branch_index_from_buffer_index;
                Build_Plain_If *plain_ifs = 0;
                u64 plain_if_count = 0;
                u64 plain_if_capacity = 0;
                for (u64 function_index = 0; function_index < function_text_count && error.count == 0; function_index += 1) {
                    Build_Function_Text function = function_texts[function_index];
                    u32 group_end = first_branch_index_from_buffer_index[function.start.buffer_index + 1];
                    u32 first_group_index = first_branch_index_from_buffer_index[function.start.buffer_index];
                    u32 search_count = group_end - first_group_index;
                    for (u32 search_number = 0; search_number < 32 && search_count > 0; search_number += 1) {
                        u32 half = search_count / 2;
                        bool is_before = branches[first_group_index + half].directive_byte_index < function.start.byte_index;
                        if (is_before) first_group_index += half + 1;
                        search_count = is_before ? search_count - half - 1 : half;
                    }
                    bool ends_in_same_buffer = function.start.buffer_index == function.end.buffer_index;
                    if (!ends_in_same_buffer) group_end = first_group_index;
                    for (u32 group_index = first_group_index; group_index < group_end && branches[group_index].directive_byte_index < function.end.byte_index; group_index += 1) {
                        Build_Preprocessor_Branch group = branches[group_index];
                        if (group.tests_definition) {
                            build_log_error_start(&lexer, (cparse_Location){ .buffer_index = group.buffer_index, .byte_index = group.directive_byte_index });
                            print("don't test if a macro is defined inside a function. Always define it, as 0 or 1, and test its value\n");
                            rule_violation_count += 1;
                        }

                        bool is_group = group.group_index == group_index;
                        if (is_group) {
                            plain_ifs = arena_array_reserve(scratch.arena, plain_ifs, plain_if_count, &plain_if_capacity, plain_if_count + 1);
                            Build_Plain_If *plain_if = &plain_ifs[plain_if_count];
                            *plain_if = (Build_Plain_If){ .function_index = (u32)function_index, .branch_index = group_index };
                            plain_if_count += 1;

                            for (u32 branch_index = group_index; branch_index < group_end; branch_index += 1) {
                                Build_Preprocessor_Branch branch = branches[branch_index];
                                if (branch.group_index == group_index) {
                                    plain_if->needs_preprocessor = plain_if->needs_preprocessor || branch.tests_definition;
                                    plain_if->end_byte_index = branch.end_byte_index;
                                }
                            }
                        }
                    }
                }

                u64 plain_if_left_count = 0;
                for (u64 plain_if_index = 0; plain_if_index < plain_if_count; plain_if_index += 1) {
                    Build_Plain_If plain_if = plain_ifs[plain_if_index];
                    Build_Preprocessor_Branch group = branches[plain_if.branch_index];
                    cparse_Location group_location = { .buffer_index = group.buffer_index, .byte_index = group.directive_byte_index };
                    const char *text = lexer.buffers[group.buffer_index];
                    u32 branch_end = first_branch_index_from_buffer_index[group.buffer_index + 1];
                    u32 name_start = group.directive_byte_index;
                    for (u32 i = group.directive_byte_index; i < plain_if.end_byte_index && !plain_if.needs_preprocessor; i += 1) {
                        if (!build_character_is_in_name(text[i])) {
                            u32 identifier_index = 0;
                            char before = name_start > 0 ? text[name_start - 1] : 0;
                            bool is_member = before == '.' || before == '>';
                            if (i > name_start && !is_member) identifier_index = cparse_identifier_index(&lexer, (cparse_String){ .start = text + name_start, .end = text + i });

                            for (u32 branch_index = plain_if.branch_index + 1; branch_index < branch_end && identifier_index != 0; branch_index += 1) {
                                Build_Preprocessor_Branch nested = branches[branch_index];
                                bool is_nested = nested.group_index != plain_if.branch_index && nested.directive_byte_index <= name_start && name_start < nested.end_byte_index;
                                if (is_nested) identifier_index = 0;
                            }

                            cparse_Symbol symbol = symbols.symbols[cparse_symbol_index(&symbols, identifier_index, false)];
                            cparse_Identifier identifier = lexer.identifiers[identifier_index];
                            bool is_macro = !!(identifier.buffer_index_and_flags & cparse_Identifier_Flag_DEFINED);
                            u32 declaration_token_index = is_macro ? 0 : symbol.declaration_token_index;
                            bool is_defined_once = is_macro && definition_count_from_identifier_index[identifier_index] == 1;
                            if (is_defined_once || declaration_token_index != 0) {
                                cparse_Location location = { .buffer_index = identifier.buffer_index_and_flags >> CPARSE_IDENTIFIER_BUFFER_INDEX_SHIFT, .byte_index = cparse_token_byte_index(identifier.name) };
                                if (!is_macro) location = cparse_token_use_location(&parser, declaration_token_index);
                                plain_if.needs_preprocessor = build_declaration_may_be_absent(branches, first_branch_index_from_buffer_index, lexing->include_location_from_buffer_index, source_buffer_count, group_location, location);
                            }
                            name_start = i + 1;
                        }
                    }
                    if (!plain_if.needs_preprocessor) {
                        plain_ifs[plain_if_left_count] = plain_if;
                        plain_if_left_count += 1;
                    }
                }
                plain_if_count = plain_if_left_count;

                if (plain_if_count > 0) {
                    String_Builder plain_if_text = {0};
                    for (u64 i = 0; i < plain_if_count; i += 1) {
                        Build_Plain_If *plain_if = &plain_ifs[i];
                        Build_Function_Text function = function_texts[plain_if->function_index];
                        Build_Preprocessor_Branch group = branches[plain_if->branch_index];
                        const char *text = lexer.buffers[group.buffer_index];
                        string_builder_print(scratch.arena, &plain_if_text, "%S", (String){ .data = text + function.start.byte_index, .count = group.directive_byte_index - function.start.byte_index });
                        plain_if->text_first_byte_index = (u32)plain_if_text.count;
                        for (u32 branch_index = plain_if->branch_index; branch_index < branch_count; branch_index += 1) {
                            Build_Preprocessor_Branch branch = branches[branch_index];
                            if (branch.group_index == plain_if->branch_index) {
                                if (branch.number_in_group > 0) string_builder_print(scratch.arena, &plain_if_text, "else ");
                                if (!branch.is_else) string_builder_print(scratch.arena, &plain_if_text, "if (%S\n)", branch.condition);
                                string_builder_print(scratch.arena, &plain_if_text, "%S", (String){ .data = text + branch.first_byte_index, .count = branch.end_byte_index - branch.first_byte_index });
                            }
                        }
                        plain_if->text_end_byte_index = (u32)plain_if_text.count;
                        u32 rest_byte_index = plain_if->end_byte_index;
                        while (rest_byte_index < function.end.byte_index && text[rest_byte_index] != '\n') rest_byte_index += 1;
                        string_builder_print(scratch.arena, &plain_if_text, "%S\n", (String){ .data = text + rest_byte_index, .count = function.end.byte_index + 1 - rest_byte_index });
                    }
                    string_builder_null_terminate(scratch.arena, &plain_if_text);
                    u32 plain_if_buffer_index = lexer.buffer_count;
                    bool text_ok = cparse_push_file(&lexer, cparse_string_from_base_string(S("<plain if>")), cparse_string_from_base_string((String){ .data = plain_if_text.data, .count = plain_if_text.count }));
                    ensure(text_ok);

                    cparse_Token *plain_if_tokens = 0;
                    cparse_Token_Source *plain_if_token_sources = 0;
                    u32 *order_from_plain_if = arena_make(scratch.arena, (size_t)plain_if_count + 1, u32);
                    u32 plain_if_token_count = 0;
                    u64 plain_if_token_capacity = 0;
                    u64 plain_if_token_source_capacity = 0;
                    u64 plain_if_index = 0;
                    u32 meta_parenthesis_depth = 0;
                    bool is_in_meta = false;
                    u32 brace_depth = 0;
                    int file_depth = lexer.depth;
                    bool reading = true;
                    for (u64 token_number = 0; token_number <= plain_if_text.count && reading; token_number += 1) {
                        reading = cparse_lex(&lexer);
                        u32 text_byte_index = reading ? (u32)(lexer.stack[file_depth].c - lexer.stack[file_depth].start) : (u32)plain_if_text.count;
                        Build_Plain_If *plain_if = &plain_ifs[MIN(plain_if_index, plain_if_count - 1)];
                        bool is_inside = plain_if->text_first_byte_index < text_byte_index && text_byte_index <= plain_if->text_end_byte_index;

                        cparse_Token_Kind kind = cparse_token_kind(lexer.token);
                        bool is_directive = reading && kind <= cparse_Token__DIRECTIVE_LAST;
                        if (is_directive && is_inside && kind != cparse_Token_PRAGMA) plain_if->needs_preprocessor = true;

                        bool starts_meta = kind == cparse_Token_IDENTIFIER && string_equals(base_string_from_cparse_token(&lexer), S("META"));
                        is_in_meta = is_in_meta || starts_meta;
                        if (!is_directive && !is_in_meta) {
                            plain_if_tokens = arena_array_reserve(scratch.arena, plain_if_tokens, plain_if_token_count, &plain_if_token_capacity, (u64)plain_if_token_count + 1);
                            plain_if_token_sources = arena_array_reserve(scratch.arena, plain_if_token_sources, plain_if_token_count, &plain_if_token_source_capacity, (u64)plain_if_token_count + 1);
                            plain_if_tokens[plain_if_token_count] = lexer.token;
                            plain_if_token_sources[plain_if_token_count] = cparse_token_source_current(&lexer);
                            if (is_inside && plain_if->first_token_index == 0) plain_if->first_token_index = plain_if_token_count;
                            plain_if_token_count += 1;
                            if (is_inside) plain_if->end_token_index = plain_if_token_count;

                            brace_depth += kind == '{';
                            bool ends_function = kind == '}' && brace_depth == 1;
                            brace_depth -= kind == '}' && brace_depth > 0;
                            if (ends_function) {
                                plain_if_index += 1;
                                order_from_plain_if[MIN(plain_if_index, plain_if_count)] = plain_if_token_count;
                            }
                        }
                        if (is_in_meta) {
                            meta_parenthesis_depth += kind == '(';
                            meta_parenthesis_depth -= kind == ')';
                            is_in_meta = kind != ')' || meta_parenthesis_depth > 0;
                        }
                    }
                    ensure(!reading && lexer.error.kind == 0 && plain_if_index == plain_if_count);

                    cparse_Parser plain_if_parser = {
                        .lexer = &lexer,
                        .tokens = plain_if_tokens,
                        .token_sources = plain_if_token_sources,
                        .token_count = plain_if_token_count,
                        .nodes = declaration_parsing.parser.nodes,
                        .node_capacity = NODE_CAPACITY,
                        .symbols = &symbols,
                    };
                    u32 app_field_count = symbols.field_count;
                    for (plain_if_index = 0; plain_if_index < plain_if_count; plain_if_index += 1) {
                        Build_Plain_If plain_if = plain_ifs[plain_if_index];
                        bool can_be_plain = plain_if.first_token_index != 0 && !plain_if.needs_preprocessor;
                        if (can_be_plain) {
                            plain_if_parser.error = (cparse_Error){0};
                            plain_if_parser.node_count = 0;
                            plain_if_parser.token_index = order_from_plain_if[plain_if_index];
                            bool parsed = cparse_parse(&plain_if_parser);
                            cparse_Error_Kind error_kind = plain_if_parser.error.kind;
                            ensure(error_kind != cparse_Error_NODES_FULL && error_kind != cparse_Error_SYMBOLS_FULL && error_kind != cparse_Error_TOKENS_FULL && error_kind != cparse_Error_TYPES_FULL);
                            can_be_plain = parsed && error_kind == 0;
                        }

                        const cparse_Node *nodes = plain_if_parser.nodes;
                        u32 node_count = can_be_plain ? plain_if_parser.node_count : 0;
                        for (u32 node_index = 0; node_index < node_count; node_index += 1) {
                            u32 token_index = cparse_node_token_index(nodes[node_index]);
                            bool is_inside = plain_if.first_token_index <= token_index && token_index < plain_if.end_token_index;
                            cparse_Node_Kind node_kind = cparse_node_kind(nodes[node_index]);
                            bool is_member = is_inside && node_kind == cparse_Node_MEMBER;
                            if (is_member) {
                                cparse_Field field = symbols.fields[cparse_member_field_index(&plain_if_parser, node_index)];
                                bool is_declared_in_app = field.token_index != 0 && field.declared_field_index < app_field_count;
                                if (is_declared_in_app) {
                                    cparse_Location declaration = cparse_token_use_location(&parser, field.token_index);
                                    Build_Preprocessor_Branch group = branches[plain_if.branch_index];
                                    cparse_Location group_location = { .buffer_index = group.buffer_index, .byte_index = group.directive_byte_index };
                                    can_be_plain = can_be_plain && !build_declaration_may_be_absent(branches, first_branch_index_from_buffer_index, lexing->include_location_from_buffer_index, source_buffer_count, group_location, declaration);
                                }
                            }
                            if (is_inside) switch (node_kind) {
                                case cparse_Node_NAME: {
                                    bool is_unknown = symbols.symbol_or_type_index_from_node_index[node_index] == 0;
                                    if (is_unknown) {
                                        bool is_written_here = cparse_token_source_buffer_index(plain_if_token_sources[token_index]) == plain_if_buffer_index;
                                        bool is_known_builtin = is_builtin_from_identifier_index[cparse_token_identifier_index(&plain_if_parser, token_index)];
                                        can_be_plain = can_be_plain && !is_written_here && is_known_builtin;
                                    }
                                } break;
                                case cparse_Node_CALL: {
                                    u32 called_index = node_index + 1 - nodes[node_index].subtree_size;
                                    bool calls_builtin = cparse_node_kind(nodes[called_index]) == cparse_Node_NAME && symbols.symbol_or_type_index_from_node_index[called_index] == 0;
                                    bool type_is_known = calls_builtin || cparse_node_type_index(&plain_if_parser, node_index) != 0;
                                    can_be_plain = can_be_plain && type_is_known;
                                } break;
                                case cparse_Node_CAST: {
                                    cparse_Node_Kind type_kind = cparse_type_kind(cparse_type_plain(&symbols.types, cparse_node_type_index(&plain_if_parser, node_index)));
                                    can_be_plain = can_be_plain && type_kind != 0 && type_kind != cparse_Node_STRUCT && type_kind != cparse_Node_UNION;
                                } break;
                                case cparse_Node_CASE: case cparse_Node_DEFAULT: can_be_plain = false; break;
                                case cparse_Node_DECLARATOR: {
                                    bool declares_function = symbols.symbols[symbols.symbol_or_type_index_from_node_index[node_index]].kind == cparse_Symbol_FUNCTION;
                                    can_be_plain = can_be_plain && !declares_function;
                                } break;
                                case cparse_Node_INFIX: {
                                    cparse_Token_Kind infix_kind = cparse_token_kind(plain_if_tokens[token_index]);
                                    bool sets_place = build_effect(&plain_if_parser, node_index) == Build_Effect_SETS;
                                    cparse_Node_Kind place_kind = cparse_type_kind(symbols.types.types[symbols.types.types[cparse_node_type_index(&plain_if_parser, node_index)].type_index_without_typedefs]);
                                    bool place_has_fields = place_kind == cparse_Node_STRUCT || place_kind == cparse_Node_UNION;
                                    bool calculates_with_fields = sets_place && infix_kind != '=' && place_has_fields;
                                    can_be_plain = can_be_plain && !calculates_with_fields && place_kind != 0;
                                } break;
                                case cparse_Node_COMPOUND_LITERAL: case cparse_Node_INDEX: case cparse_Node_MEMBER:
                                case cparse_Node_POSTFIX: case cparse_Node_PREFIX: case cparse_Node_TERNARY: {
                                    can_be_plain = can_be_plain && cparse_node_type_index(&plain_if_parser, node_index) != 0;
                                } break;
                                default: break;
                            }
                        }
                        plain_ifs[plain_if_index].needs_preprocessor = !can_be_plain;
                    }

                    for (plain_if_index = 0; plain_if_index < plain_if_count; plain_if_index += 1) if (!plain_ifs[plain_if_index].needs_preprocessor) {
                        Build_Preprocessor_Branch group = branches[plain_ifs[plain_if_index].branch_index];
                        build_log_error_start(&lexer, (cparse_Location){ .buffer_index = group.buffer_index, .byte_index = group.directive_byte_index });
                        print("every branch of this `#if` compiles in every build. Use a plain `if`\n");
                        rule_violation_count += 1;
                    }
                }

                parse_ok = error.count == 0 && rule_violation_count == 0;

                bool found_more = true;
                for (u64 round = 0; found_more && round <= mention_count; round += 1) {
                    found_more = false;
                    for (u64 i = mention_count; i > 0; i -= 1) {
                        Build_Mention mention = mentions[i - 1];
                        bool is_newly_reached = is_reached[mention.from_identifier_index] && !is_reached[mention.to_identifier_index];
                        if (is_newly_reached) {
                            is_reached[mention.to_identifier_index] = true;
                            found_more = true;
                        }
                    }
                }

                for (u64 link_index = 0; link_index < link_count; link_index += 1) {
                    Build_Link link = links[link_index];
                    bool must_link = false;
                    for (u32 i = 0; i < link.function_count && !must_link; i += 1) {
                        must_link = is_reached[linked_functions[link.first_function_index + i]];
                    }
                    for (u64 i = 0; i < link_libraries.count && must_link; i += 1) {
                        must_link = !cstring_equals_case_insensitive(link_libraries.items[i], link.library);
                    }
                    if (must_link) build_push_argument(&link_libraries, link.library);
                }

                shader_reached_count = 0;
                for (u64 i = 0; i < shader_count && parse_ok; i += 1) {
                    Build_Shader shader = shaders[i];
                    bool shader_is_reached = is_reached[cparse_identifier_index(&lexer, cparse_string_from_base_string(shader.name))];
                    if (shader_is_reached) {
                        shaders[i] = shaders[shader_reached_count];
                        shaders[shader_reached_count] = shader;
                        shader_reached_count += 1;
                    }
                }
            }
        }

        parsing = parse_ok && reads_only_settings;
        link_crt = lexing->link_crt_from_meta;
        subsystem_is_windows = lexing->subsystem_is_windows_from_meta;
    }

    if (parse_ok) {
        f64 parse_seconds = time_seconds_between_relative_timestamps(time_at_parse_start, time_relative_timestamp());

        u64 line_count = 0;
        for (u64 i = 0; i < lexing->source_file_count; i += 1) {
            String contents = lexing->source_files[i];
            const char *at = contents.data;
            const char *end = contents.data + contents.count;

            for (; at < end && (u64)at % sizeof(u64) != 0; at += 1) line_count += *at == '\n';
            for (; end - at >= (i64)sizeof(u64); at += sizeof(u64)) {
                static const u64 ones = 0x0101010101010101;
                static const u64 newlines = 0x0a0a0a0a0a0a0a0a;
                u64 difference = *(const u64 *)at ^ newlines;
                static const u64 low_bits = 0x7f7f7f7f7f7f7f7f;
                u64 high_bit_where_newline = ~(((difference & low_bits) + low_bits) | difference | low_bits);
                line_count += ((high_bit_where_newline >> 7) * ones) >> 56;
            }
            for (; at < end; at += 1) line_count += *at == '\n';

            bool last_line_has_no_newline = contents.count > 0 && contents.data[contents.count - 1] != '\n';
            line_count += last_line_has_no_newline;
        }

        print(
            "Parsing took %.2lf seconds over %llu file%s containing %llu line%s.\n",
            parse_seconds, lexing->source_file_count, lexing->source_file_count == 1 ? "" : "s", line_count, line_count == 1 ? "" : "s"
        );
    }

    bool has_hlsl = parse_ok && shader_language == Build_Shader_Language_HLSL && shader_reached_count > 0;
    Build_HLSL hlsl = {0};
    if (has_hlsl) {
        #if BASE_OS == BASE_OS_WINDOWS
        {
            // TODO(felix): Custom compiler. Don't depend on d3dcompiler
            void *d3dcompiler = LoadLibraryA("d3dcompiler_47.dll");
            if (d3dcompiler != 0) {
                *(PROC *)&hlsl.D3DCompile = GetProcAddress(d3dcompiler, "D3DCompile");
                *(PROC *)&hlsl.D3DStripShader = GetProcAddress(d3dcompiler, "D3DStripShader");
            }
        }
        #else
        {
            panic("TODO(felix): Custom compiler. Don't depend on d3dcompiler");
        }
        #endif

        parse_ok = hlsl.D3DCompile != 0 && hlsl.D3DStripShader != 0;
        if (!parse_ok) log_error("can't load d3dcompiler_47.dll");
    }
    Thread *hlsl_threads = 0;
    u32 hlsl_thread_count = 0;
    if (has_hlsl && parse_ok) {
        hlsl.stage_count = (u32)shader_reached_count * (u32)Build_Shader_Stage_COUNT;
        hlsl.stages = arena_make(scratch.arena, hlsl.stage_count, Build_HLSL_Stage);
        for (u32 i = 0; i < hlsl.stage_count; i += 1) {
            const Build_Shader *shader = &shaders[i / (u32)Build_Shader_Stage_COUNT];
            Build_Shader_Stage stage = (Build_Shader_Stage)(i % (u32)Build_Shader_Stage_COUNT);
            hlsl.stages[i] = (Build_HLSL_Stage){
                .name = cstring_from_string(scratch.arena, shader->name),
                .target = stage == Build_Shader_Stage_VERTEX ? "vs_5_0" : "ps_5_0",
                .text = shader->texts[stage],
            };
        }

        // TODO(felix): Won't be necessary to multithread this with a custom compiler.
        enum { HLSL_THREAD_COUNT_MAX = 4 };
        u32 thread_count = MIN((u32)HLSL_THREAD_COUNT_MAX, hlsl.stage_count);
        hlsl_threads = arena_make(scratch.arena, thread_count, Thread);
        bool started = true;
        for (u32 i = 0; started && i < thread_count; i += 1) {
            started = thread_start(&hlsl_threads[hlsl_thread_count], build_hlsl_compile, &hlsl);
            hlsl_thread_count += started;
        }
        if (hlsl_thread_count == 0) (void)build_hlsl_compile(&(Thread){ .data = &hlsl });
    }

    bool has_generated_object = lexing->files_to_embed_count > 0 || shader_count > 0;
    const char *generated_object_name = cstring_print(scratch.arena, "meta.generated.%s", object_extension);
    Build_Arguments objects = {0};
    if (has_generated_object) build_push_argument(&objects, generated_object_name);
    build_push_argument(&objects, main_object_path);

    bool use_asan = link_crt && build_mode == Build_Mode_DEBUG;

    // NOTE(felix): MSVC and LLVM ship incompatible clang_rt.asan_dynamic-x86_64.dll, so the executable must find the one from its own compiler before any on PATH.
    if (use_asan && target_os == BASE_OS_WINDOWS) {
        String runtime_folder = {0};
        u32 query_exit_code = 1;
        switch (compiler) {
            case Build_Compiler_CLANG: {
                const char *query[] = { "clang", "-print-resource-dir", 0 };
                OS_Process_Result result = os_process_run(scratch.arena, query, 0, OS_Process_Flag_CAPTURE_OUTPUT);
                query_exit_code = result.exit_code;
                String resource_folder = result.output;
                bool ends_with_whitespace = true;
                u64 output_size = result.output.count;
                for (u64 i = 0; ends_with_whitespace && i <= output_size; i += 1) {
                    char last = resource_folder.count > 0 ? resource_folder.data[resource_folder.count - 1] : 0;
                    ends_with_whitespace = last == ' ' || last == '\n' || last == '\r' || last == '\t';
                    if (ends_with_whitespace) resource_folder.count -= 1;
                }
                runtime_folder = string_print(scratch.arena, "%S\\lib\\windows", resource_folder);
            } break;
            case Build_Compiler_MSVC: {
                const char *query[] = { "where", "cl", 0 };
                OS_Process_Result result = os_process_run(scratch.arena, query, 0, OS_Process_Flag_CAPTURE_OUTPUT);
                query_exit_code = result.exit_code;
                String compiler_paths = result.output;
                u64 first_path_length = 0;
                while (first_path_length < compiler_paths.count && compiler_paths.data[first_path_length] != '\r' && compiler_paths.data[first_path_length] != '\n') first_path_length += 1;
                String first_compiler_path = string_range(compiler_paths, 0, first_path_length);
                runtime_folder = string_cut_last(first_compiler_path, '\\').head;
            } break;
            case Build_Compiler_GCC: case Build_Compiler_TCC: case Build_Compiler_COUNT: default: unreachable;
        }

        const char *runtime_name = "clang_rt.asan_dynamic-x86_64.dll";
        const char *runtime_source = cstring_print(scratch.arena, "%S\\%s", runtime_folder, runtime_name);
        const char *runtime_destination = cstring_print(scratch.arena, "%s\\%s", build_folder, runtime_name);

        bool read_ok = false;
        String runtime = query_exit_code == 0 ? os_read_entire_file(scratch.arena, runtime_source, &read_ok) : (String){0};
        bool copy_ok = read_ok && os_write_entire_file(runtime_destination, runtime.data, runtime.count);
        if (!copy_ok) log_error("can't copy the address sanitiser runtime from '%s' to '%s'", runtime_source, runtime_destination);
    }

    bool compile_ok = parse_ok;
    u32 exit_code = 1;
    if (compile_process.is_started) {
        f64 time_at_wait_start = time_relative_timestamp();
        OS_Process_Result compile_result = os_process_finish(scratch.arena, &compile_process, !parse_ok);
        if (parse_ok) {
            print("Waited %.2lf seconds for the compiler.\n", time_seconds_between_relative_timestamps(time_at_wait_start, time_relative_timestamp()));
            os_write_console(compile_result.output.data, compile_result.output.count);
            exit_code = compile_result.exit_code;
        }
        compile_ok = parse_ok && exit_code == 0;
    } else compile_ok = false;

    if (hlsl.stage_count > 0) {
        f64 time_at_wait_start = time_relative_timestamp();
        for (u32 i = 0; i < hlsl_thread_count; i += 1) thread_join(&hlsl_threads[i]);
        print("Waited %.2lf seconds for shaders.\n", time_seconds_between_relative_timestamps(time_at_wait_start, time_relative_timestamp()));

        String error = {0};
        for (u32 i = 0; i < hlsl.stage_count; i += 1) {
            Build_HLSL_Stage stage = hlsl.stages[i];
            shaders[i / (u32)Build_Shader_Stage_COUNT].texts[(Build_Shader_Stage)(i % (u32)Build_Shader_Stage_COUNT)] = stage.bytecode;
            if (error.count == 0) error = stage.error;
        }
        if (error.count > 0) {
            os_write_console(error.data, error.count);
            compile_ok = false;
            exit_code = 1;
        }
    }

    if (compile_ok && has_generated_object) {
        object_Format object_format = 0;
        switch (target_os) {
            case BASE_OS_WINDOWS: object_format = object_Format_COFF; break;
            // TODO(felix): Handle iOS separately from iOS-simulator.
            case BASE_OS_IOS_DEVICE: object_format = object_Format_MACHO_IOS; break;
            case BASE_OS_IOS_SIMULATOR: object_format = object_Format_MACHO_IOS_SIMULATOR; break;
            case BASE_OS_MACOS: object_format = object_Format_MACHO_MACOS; break;
            case BASE_OS_LINUX: object_format = object_Format_ELF_X86_64; break;
            case BASE_OS_WASM: object_format = object_Format_WASM; break;
            default: {
                log_error("`META(embed)` and `META(fragment_shader)` are not supported for this target");
                compile_ok = false;
            } break;
        }

        u64 entries_offset = sizeof(u64);
        u64 names_offset = entries_offset + lexing->files_to_embed_count * sizeof(Embedded_File_Entry);
        u64 table_size = names_offset;
        u64 terminator_size = 1;
        for (u64 i = 0; i < lexing->files_to_embed_count; i += 1) table_size += lexing->files_to_embed[i].name.count + terminator_size + lexing->files_to_embed[i].contents.count + terminator_size;

        u64 shader_count_offset = (table_size + sizeof(u32) - 1) / sizeof(u32) * sizeof(u32);
        u64 shaders_offset = shader_count_offset + sizeof(u32);
        u64 shader_texts_offset = shaders_offset + shader_count * sizeof(GPU_Shader);
        u64 data_size = shader_texts_offset;
        for (u64 i = 0; i < shader_reached_count; i += 1) data_size += shaders[i].texts[Build_Shader_Stage_VERTEX].count + shaders[i].texts[Build_Shader_Stage_FRAGMENT].count;
        if (data_size > UINT32_MAX) {
            log_error("embedded files and shaders total %llu bytes, but object files support at most %u", data_size, UINT32_MAX);
            compile_ok = false;
        }

        if (compile_ok) {
            // TODO(felix): Might make more sense to continue using a single exposed variable from the object bundle and generate its type.
            object_Symbol fixed_symbols[] = {
                { .name = "embedded_files", .name_length = sizeof "embedded_files" - 1, .size = (u32)table_size },
                { .name = "gpu_shader_count", .name_length = sizeof "gpu_shader_count" - 1, .offset = (u32)shader_count_offset, .size = sizeof(u32) },
                { .name = "gpu_shaders", .name_length = sizeof "gpu_shaders" - 1, .offset = (u32)shaders_offset, .size = (u32)(shader_count * sizeof(GPU_Shader)) },
            };
            object_Symbol *symbols = arena_make(scratch.arena, size_t_from_u64(COUNT_OF(fixed_symbols) + shader_count), object_Symbol);
            memcpy(symbols, fixed_symbols, sizeof fixed_symbols);
            for (u64 i = 0; i < shader_count; i += 1) {
                symbols[COUNT_OF(fixed_symbols) + i] = (object_Symbol){
                    .name = shaders[i].name.data,
                    .name_length = (u32)shaders[i].name.count,
                    .offset = (u32)(shaders_offset + i * sizeof(GPU_Shader)),
                    .size = sizeof(GPU_Shader),
                };
            }

            object_File object = {
                .symbols = symbols,
                .symbol_count = (u32)(COUNT_OF(fixed_symbols) + shader_count),
                .data_size = (u32)data_size,
                .format = object_format,
            };
            object_Layout layout = object_file_write(&object, 0, 0);
            u8 *bytes = arena_make(scratch.arena, size_t_from_u64(layout.size), u8);
            (void)object_file_write(&object, bytes, layout.size);

            u8 *table = bytes + layout.data_offset;
            memcpy(table, &lexing->files_to_embed_count, sizeof lexing->files_to_embed_count);

            u64 cursor = names_offset;
            u64 files_to_embed_count = lexing->files_to_embed_count;
            for (u64 i = 0; i < files_to_embed_count; i += 1) {
                Build_Embedded_File *file = &lexing->files_to_embed[i];
                memcpy(table + cursor, file->name.data, file->name.count);
                Embedded_File_Entry entry = { .name_offset = cursor };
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

            u32 shader_reached_count_u32 = (u32)shader_reached_count;
            memcpy(table + shader_count_offset, &shader_reached_count_u32, sizeof shader_reached_count_u32);
            cursor = shader_texts_offset;
            for (u64 i = 0; i < shader_reached_count; i += 1) {
                u64 shader_offset = shaders_offset + i * sizeof(GPU_Shader);
                GPU_Shader shader = shaders[i].data;

                shader.vertex_offset = (u32)(cursor - shader_offset);
                String vertex_text = shaders[i].texts[Build_Shader_Stage_VERTEX];
                shader.vertex_size = (u32)vertex_text.count;
                memcpy(table + cursor, vertex_text.data, vertex_text.count);
                cursor += vertex_text.count;

                shader.fragment_offset = (u32)(cursor - shader_offset);
                String fragment_text = shaders[i].texts[Build_Shader_Stage_FRAGMENT];
                shader.fragment_size = (u32)fragment_text.count;
                memcpy(table + cursor, fragment_text.data, fragment_text.count);
                cursor += fragment_text.count;

                memcpy(table + shader_offset, &shader, sizeof shader);
            }
            assert(cursor == data_size);

            const char *output_in_build_folder = cstring_print(scratch.arena, "%s/%s", build_folder, generated_object_name);
            compile_ok = os_write_entire_file(output_in_build_folder, bytes, layout.size);
            if (!compile_ok) log_error("can't write the object file for embedded files to '%s'", output_in_build_folder);
        }
        if (!compile_ok) exit_code = 1;
    }

    const char *icon_object_name = cstring_print(scratch.arena, "icon.generated.%s", object_extension);
    const char *icon_object_path = cstring_print(scratch.arena, "%s%c%s", build_folder, path_separator, icon_object_name);
    bool windows_icon_ok = false;
    if (compile_ok && target_os == BASE_OS_WINDOWS) {
        fs_File_Info icon_info = {0};
        bool times_known = fs_file_info(icon_path, &icon_info);
        char build_executable_path[4096] = {0};
        times_known = times_known && fs_executable_path(build_executable_path, sizeof build_executable_path);
        fs_File_Info build_executable_info = {0};
        times_known = times_known && fs_file_info(build_executable_path, &build_executable_info);
        fs_File_Info icon_object_info = {0};
        times_known = times_known && fs_file_info(icon_object_path, &icon_object_info);
        u64 newest_input_time = MAX(icon_info.modification_time, build_executable_info.modification_time);

        windows_icon_ok = times_known && icon_object_info.modification_time > newest_input_time;
        if (windows_icon_ok) print("Reused '%s'.\n", icon_object_path);

        build_push_argument(&objects, icon_object_name);
    }

    bool windows_icon_is_out_of_date = compile_ok && target_os == BASE_OS_WINDOWS && !windows_icon_ok;
    if (windows_icon_is_out_of_date) {
        f64 time_at_icon_start = time_relative_timestamp();

        enum { ICON_PARSE_MEMORY_SIZE = 1 << 19 };
        void *icon_memory = arena_make_(scratch.arena, ICON_PARSE_MEMORY_SIZE, 1, false);
        svg_Image icon = svg_parse(icon_svg.data, icon_svg.count, icon_memory, ICON_PARSE_MEMORY_SIZE);

        static const u32 icon_sizes[] = { 16, 20, 24, 30, 32, 36, 40, 48, 64, 256 };
        enum { ICON_SIZE_COUNT = COUNT_OF(icon_sizes) };

        object_COFF_Icon_Group group = { .type = object_COFF_Icon_Group_Type_ICON, .number_of_entries = ICON_SIZE_COUNT };
        u8 group_bytes[sizeof group + ICON_SIZE_COUNT * OBJECT_COFF_ICON_GROUP_ENTRY_SIZE] = {0};
        memcpy(group_bytes, &group, sizeof group);

        enum { RESOURCE_GROUP = ICON_SIZE_COUNT, RESOURCE_COUNT };
        object_COFF_Resource resources[RESOURCE_COUNT] = {
            [RESOURCE_GROUP] = { .type = object_COFF_Resource_Type_GROUP_ICON, .id = BUILD_WINDOWS_ICON_ID, .data = group_bytes, .data_size = sizeof group_bytes },
        };

        bool icon_drawn = icon.error == svg_Error_OK;
        for (u64 i = 0; icon_drawn && i < ICON_SIZE_COUNT; i += 1) {
            enum { COLOR_BLACK = 0x000000ff };
            object_COFF_Resource *resource = &resources[i];
            resource->type = object_COFF_Resource_Type_ICON;
            resource->id = (u32)i + 1;

            u32 size = icon_sizes[i];
            u32 *pixels = arena_make(scratch.arena, size * size, u32);
            icon_drawn = svg_draw(icon, COLOR_BLACK, pixels, (int)size, (int)size) == svg_Error_OK;

            void *png_memory = arena_make_(scratch.arena, (size_t)png_encode_memory_size((int)size, (int)size), 1, false);
            png_File png = png_encode(pixels, (int)size, (int)size, png_memory);
            resource->data = png.bytes;
            resource->data_size = png.count;

            object_COFF_Icon_Group_Entry group_entry = {
                .width = (u8)size,
                .height = (u8)size,
                .planes = 1,
                .bits_per_pixel = 32,
                .image_size = resource->data_size,
                .image_id = (u16)resource->id,
            };
            memcpy(&group_bytes[sizeof group + i * OBJECT_COFF_ICON_GROUP_ENTRY_SIZE], &group_entry, OBJECT_COFF_ICON_GROUP_ENTRY_SIZE);
        }

        if (icon_drawn) {
            u64 object_size = object_coff_resources_write(resources, RESOURCE_COUNT, object_COFF_Machine_AMD64, 0, 0);
            u8 *object = arena_make(scratch.arena, size_t_from_u64(object_size), u8);
            (void)object_coff_resources_write(resources, RESOURCE_COUNT, object_COFF_Machine_AMD64, object, object_size);

            windows_icon_ok = os_write_entire_file(icon_object_path, object, object_size);
            if (!windows_icon_ok) {
                log_error("can't write '%s'", icon_object_path);
                (void)fs_remove_file(icon_object_path);
            }
        } else log_error("can't draw icon '%s'", icon_path);

        if (windows_icon_ok) print("Icon handling took %.2lf seconds.\n", time_seconds_between_relative_timestamps(time_at_icon_start, time_relative_timestamp()));
        else exit_code = 1;
    }

    bool target_icon_ok = target_os != BASE_OS_WINDOWS || windows_icon_ok;
    bool link_inputs_ok = compile_ok && target_icon_ok;
    bool link_attempted = false;
    if (link_inputs_ok) {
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
            [Build_Linker_CLANG][BASE_OS_LINUX] = {
                "clang",
                0,
            },
            [Build_Linker_GCC][BASE_OS_LINUX] = {
                "gcc",
                "-Wl,--gc-sections",
                0,
            },
            [Build_Linker_TCC][BASE_OS_LINUX] = {
                "tcc",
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
                "-Wl,--import-memory",
                "-Wl,--initial-memory=67108864", // NOTE(felix): Must match WASM_MEMORY_INITIAL_PAGES in base_platform_wasm.js.
                "-Wl,--max-memory=4294967296",
                "-Wl,--export=__stack_pointer",
                0,
            },
        };

        static const Build_Linker build_linker_of_compiler[Build_Compiler_COUNT] = {
            [Build_Compiler_MSVC] = Build_Linker_MSVC,
            [Build_Compiler_CLANG] = Build_Linker_CLANG,
            [Build_Compiler_GCC] = Build_Linker_GCC,
            [Build_Compiler_TCC] = Build_Linker_TCC,
        };
        Build_Linker linker = build_linker_of_compiler[compiler];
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

        if (linker != Build_Linker_MSVC && use_asan) build_push_argument(&link, "-fsanitize=address");
        if (target_os == BASE_OS_WASM && build_mode == Build_Mode_RELEASE) build_push_argument(&link, "-Wl,--strip-all");
        if (target_os == BASE_OS_WASM && !is_single_threaded) build_push_argument(&link, "-Wl,--shared-memory");

        u64 linked_object_count = objects.count;
        for (u64 i = 0; i < linked_object_count; i += 1) build_push_argument(&link, objects.items[i]);

        const char *link_prefix = "";
        const char *link_suffix = "";
        switch (linker) {
            case Build_Linker_MSVC: link_suffix = ".lib"; break;
            case Build_Linker_CLANG: case Build_Linker_GCC: case Build_Linker_TCC: link_prefix = "-l"; break;
            case Build_Linker_COUNT: default: unreachable;
        }
        for (u64 i = 0; i < link_libraries.count; i += 1) {
            const char *library = link_libraries.items[i];
            const char *to_push = cstring_print(scratch.arena, "%s%s%s", link_prefix, library, link_suffix);
            build_push_argument(&link, to_push);
        }

        build_push_arguments(&link, lexing->linker_extra_flags.items);

        const char *syntax = target_os == BASE_OS_WINDOWS && (linker == Build_Linker_MSVC) ? "-out:" : "-o";

        const char *output = 0;
        bool app_folder_ok = true;
        if (target_os & BASE_OS_ANY_APPLE) {
            const char *app_folder = cstring_print(scratch.arena, "%s%c%s.app", build_folder, path_separator, program_name);
            if (!fs_exists(app_folder)) {
                app_folder_ok = fs_make_folder(app_folder);
                if (!app_folder_ok) log_error("can't create folder '%s'", app_folder);
            }
            output = cstring_print(scratch.arena, "%s%s.app%c%s", syntax, program_name, path_separator, program_name);
        }
        else {
            static const char *build_binary_extension[BASE_OS_COUNT] = {
                [BASE_OS_WINDOWS]       = "exe",
                [BASE_OS_MACOS]         = "bin",
                [BASE_OS_IOS_DEVICE]    = "bin",
                [BASE_OS_IOS_SIMULATOR] = "bin",
                [BASE_OS_LINUX]         = "bin",
                [BASE_OS_WASM]          = "wasm",
            };

            const char *extension = build_binary_extension[target_os];
            output = cstring_print(scratch.arena, "%s%s.%s", syntax, program_name, extension);
        }
        build_push_argument(&link, output);

        if (app_folder_ok) {
            exit_code = os_process_run(scratch.arena, link.items, build_folder, process_flags).exit_code;
            link_attempted = true;
        } else exit_code = 1;

        if (target_os == BASE_OS_WASM && exit_code == 0) {
            const char *glue_path = cstring_print(scratch.arena, "%sbase%cbase_platform_wasm.js", &source_folder[3], path_separator);
            bool glue_ok = false;
            String glue = os_read_entire_file(scratch.arena, glue_path, &glue_ok);
            if (!glue_ok) log_error("can't read '%s'", glue_path);

            bool glue_written = false;
            const char *glue_output_path = cstring_print(scratch.arena, "%s%c%s.js", build_folder, path_separator, program_name);
            if (glue_ok) {
                (void)fs_remove_file(glue_output_path);
                glue_written = os_write_entire_file(glue_output_path, glue.data, glue.count);

                if (glue_written) print("wrote '%s'\n", glue_output_path);
                else print("can't write '%s'\n", glue_output_path);
            }

            const char *page_path = cstring_print(scratch.arena, "%sbase%cbase_platform_wasm.html", &source_folder[3], path_separator);
            bool page_ok = false;
            String page = {0};
            if (glue_written) {
                page = os_read_entire_file(scratch.arena, page_path, &page_ok);
                if (!page_ok) log_error("can't read '%s'", page_path);
            }

            String program_name_marker = S("PROGRAM_NAME");
            u64 marker_index = 0;
            while (marker_index < page.count && !string_starts_with(string_range(page, marker_index, page.count), program_name_marker)) marker_index += 1;
            bool marker_is_missing = page_ok && marker_index == page.count;
            if (marker_is_missing) log_error("`%S` is missing from '%s'", program_name_marker, page_path);
            page_ok = page_ok && !marker_is_missing;

            bool icon_written = false;
            const char *icon_output_path = cstring_print(scratch.arena, "%s%c%s.svg", build_folder, path_separator, program_name);
            if (page_ok) {
                page = string_print(scratch.arena, "%S%s%S", string_range(page, 0, marker_index), program_name, string_range(page, marker_index + program_name_marker.count, page.count));
                (void)fs_remove_file(icon_output_path);
                icon_written = os_write_entire_file(icon_output_path, icon_svg.data, icon_svg.count);

                if (icon_written) print("wrote '%s'\n", icon_output_path);
                else print("can't write '%s'\n", icon_output_path);
            }

            bool html_ok = false;
            const char *html_output_path = cstring_print(scratch.arena, "%s%c%s.html", build_folder, path_separator, program_name);
            if (icon_written) {
                (void)fs_remove_file(html_output_path);
                html_ok = os_write_entire_file(html_output_path, page.data, page.count);

                if (html_ok) print("wrote '%s'\n", html_output_path);
                else print("can't write '%s'\n", html_output_path);
            }
            exit_code = !html_ok;
        }
    }

    if (link_attempted && (target_os & BASE_OS_ANY_IOS)) {
        ok = false;
        const char *bundle_identifier = 0;
        if (exit_code == 0) {
            // TODO(felix): Programmatically get user instead of hardcoding to "felix".
            bundle_identifier = cstring_print(scratch.arena, "com.felix.%c%s", program_name[0] | 0x20, &program_name[1]);
            String plist = string_print(scratch.arena, STRINGIFY(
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
            ), program_name, program_name, program_name, bundle_identifier);

            const char *path = cstring_print(scratch.arena, "%s%c%s.app%cInfo.plist", build_folder, path_separator, program_name, path_separator);

            ok = os_write_entire_file(path, plist.data, plist.count);
            if (!ok) {
                log_error("can't write '%s' (%llu bytes)", path, plist.count);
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

    for (u32 i = 0; i < THREAD_ARENA_COUNT; i += 1) arena_free(thread_arena_needs[i].arena);
    scratch_end(scratch);
    return exit_code;
}

static const f32 APP_ZOOM_DOUBLINGS_PER_WHEEL_STEP = 0.25f;

static void app_frame_info_reset_end_of_frame(App_Frame_Info *frame) {
    frame->scroll = 0;
    frame->zoom_doublings = 0;
    memset(frame->mouse_clicked, 0, sizeof frame->mouse_clicked);
    memset(frame->key_pressed, 0, sizeof frame->key_pressed);
    frame->input_event_count = 0;
    frame->input_text_count = 0;
    frame->gpu_was_restored = false;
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

static void base_platform_begin_frame(Platform *platform) {
    App_Frame_Info *frame = &platform->frame;
    f64 now = time_relative_timestamp();
    frame->seconds_since_last_frame = frame->timestamp_at_frame_start != 0.0 ? (f32)time_seconds_between_relative_timestamps(frame->timestamp_at_frame_start, now) : 0;
    frame->timestamp_at_frame_start = now;
    frame->id += 1;
    if (frame->page_zoom <= 0) frame->page_zoom = 1.f;
    platform->frame_requested_timestamp = 0;
    platform->mouse_position_is_read = false;
}

static u64 base_platform_camera_format_score(u32 width, u32 height, u32 frames_per_second) {
    enum { SMOOTH_FRAMES_PER_SECOND = 24, FRAMES_PER_SECOND_MAX = 255, AREA_SHIFT = 8, IS_SMOOTH_SHIFT = 63 };
    u64 is_smooth = frames_per_second >= SMOOTH_FRAMES_PER_SECOND;
    u64 area = (u64)width * height;
    u64 score = (is_smooth << IS_SMOOTH_SHIFT) | (area << AREA_SHIFT) | MIN(frames_per_second, FRAMES_PER_SECOND_MAX);
    return area <= BASE_CAMERA_PIXEL_COUNT_MAX ? score : 0;
}

static u64 base_platform_camera_image_byte_count(Platform *platform, const Base_Camera *camera, Camera_Status camera_thread_status) {
    bool is_running = camera->thread_is_running && camera_thread_status == Camera_Status_RUNNING && base_platform_camera_should_be_on(platform);
    return is_running ? (u64)camera->width * camera->height * 4 : 0;
}

static void base_platform_camera_image_publish(Base_Camera *camera) {
    camera->image_index += 1;
    camera->slot_index[camera->back_slot] = camera->image_index;
    u32 previous_ready_slot = atomic_exchange_u32(&camera->ready_slot, camera->back_slot | BASE_CAMERA_SLOT_IS_NEW);
    camera->back_slot = previous_ready_slot & BASE_CAMERA_SLOT_MASK;
    if (camera->image_index == 1) atomic_store_u32(&camera->status, (u32)Camera_Status_RUNNING);
    base_platform_request_frame(camera->platform);
}

static void base_platform_camera_rgba8_from_yuv_row(u8 *rgba, const u8 *luma, const u8 *chroma, u32 width, bool is_bt601, bool is_full_range) {
    enum {
        YUV_FRACTION_BITS = 7,
        SCALE_FRACTION_BITS = 13,
        MULTIPLY_HIGH_BITS = 16,
        RGB_FRACTION_BITS = YUV_FRACTION_BITS + SCALE_FRACTION_BITS - MULTIPLY_HIGH_BITS,
    };
    assert(width >= BASE_CAMERA_YUV_WIDTH_MIN && width % 2 == 0);
    simd_i16x8 luma_zero = simd_i16x8_splat((i16)((is_full_range ? 0 : 16) << YUV_FRACTION_BITS));
    simd_i16x8 chroma_zero = simd_i16x8_splat(128 << YUV_FRACTION_BITS);
    simd_i16x8 rgb_half = simd_i16x8_splat(1 << (RGB_FRACTION_BITS - 1));
    f32 scale_one = (f32)(1 << SCALE_FRACTION_BITS);
    f32 luma_scale = scale_one * (is_full_range ? 1.f : 255.f / 219.f);
    simd_i16x8 rgb_from_y = simd_i16x8_splat((i16)luma_scale);
    f32 red_weight = is_bt601 ? 0.299f : 0.2126f;
    f32 red_from_v = 2.f * (1.f - red_weight);
    f32 chroma_scale = scale_one * (is_full_range ? 1.f : 255.f / 224.f);
    simd_i16x8 r_from_v = simd_i16x8_splat((i16)(chroma_scale * red_from_v));
    f32 blue_weight = is_bt601 ? 0.114f : 0.0722f;
    f32 green_weight = 1.f - red_weight - blue_weight;
    f32 blue_from_u = 2.f * (1.f - blue_weight);
    simd_i16x8 g_from_u = simd_i16x8_splat((i16)(-chroma_scale * blue_from_u * blue_weight / green_weight));
    simd_i16x8 g_from_v = simd_i16x8_splat((i16)(-chroma_scale * red_from_v * red_weight / green_weight));
    simd_i16x8 b_from_u = simd_i16x8_splat((i16)(chroma_scale * blue_from_u));
    simd_u8x16 alpha = simd_u8x16_splat(255);
    for (u32 x = 0; x < width; x += BASE_CAMERA_YUV_WIDTH_MIN) {
        u32 first = MIN(x, width - BASE_CAMERA_YUV_WIDTH_MIN);

        simd_u16x8 uv_bytes = simd_u16x8_from_u8x16_bits(simd_u8x16_load(chroma + first));
        simd_u16x8 u_bits = simd_u16x8_shift_right(simd_u16x8_shift_left(uv_bytes, 8), 8 - YUV_FRACTION_BITS);
        simd_i16x8 u = simd_i16x8_sub(simd_i16x8_from_u16x8_bits(u_bits), chroma_zero);
        simd_u16x8 v_bits = simd_u16x8_shift_left(simd_u16x8_shift_right(uv_bytes, 8), YUV_FRACTION_BITS);
        simd_i16x8 v = simd_i16x8_sub(simd_i16x8_from_u16x8_bits(v_bits), chroma_zero);
        simd_i16x8 chroma_rgb[3] = {
            simd_i16x8_multiply_high(v, r_from_v),
            simd_i16x8_add(simd_i16x8_multiply_high(u, g_from_u), simd_i16x8_multiply_high(v, g_from_v)),
            simd_i16x8_multiply_high(u, b_from_u),
        };

        simd_u8x16 y_bytes = simd_u8x16_load(luma + first);
        simd_u16x8 y_bits_low = simd_u16x8_shift_left(simd_u16x8_from_u8x16_low(y_bytes), YUV_FRACTION_BITS);
        simd_i16x8 y_low = simd_i16x8_sub(simd_i16x8_from_u16x8_bits(y_bits_low), luma_zero);
        simd_i16x8 luma_low = simd_i16x8_add(simd_i16x8_multiply_high(y_low, rgb_from_y), rgb_half);
        simd_u16x8 y_bits_high = simd_u16x8_shift_left(simd_u16x8_from_u8x16_high(y_bytes), YUV_FRACTION_BITS);
        simd_i16x8 y_high = simd_i16x8_sub(simd_i16x8_from_u16x8_bits(y_bits_high), luma_zero);
        simd_i16x8 luma_high = simd_i16x8_add(simd_i16x8_multiply_high(y_high, rgb_from_y), rgb_half);

        simd_u8x16 rgb[3] = {0};
        for (u32 c = 0; c < 3; c += 1) {
            simd_i16x8 low = simd_i16x8_add(luma_low, simd_i16x8_interleave_low(chroma_rgb[c], chroma_rgb[c]));
            simd_i16x8 high = simd_i16x8_add(luma_high, simd_i16x8_interleave_high(chroma_rgb[c], chroma_rgb[c]));
            rgb[c] = simd_u8x16_from_i16x8_pair_saturating(simd_i16x8_shift_right(low, RGB_FRACTION_BITS), simd_i16x8_shift_right(high, RGB_FRACTION_BITS));
        }

        u8 *pixels = rgba + first * 4;
        simd_u8x16 rb_low = simd_u8x16_interleave_low(rgb[0], rgb[2]);
        simd_u8x16 ga_low = simd_u8x16_interleave_low(rgb[1], alpha);
        simd_u8x16_store(pixels + 0, simd_u8x16_interleave_low(rb_low, ga_low));
        simd_u8x16_store(pixels + 16, simd_u8x16_interleave_high(rb_low, ga_low));
        simd_u8x16 rb_high = simd_u8x16_interleave_high(rgb[0], rgb[2]);
        simd_u8x16 ga_high = simd_u8x16_interleave_high(rgb[1], alpha);
        simd_u8x16_store(pixels + 32, simd_u8x16_interleave_low(rb_high, ga_high));
        simd_u8x16_store(pixels + 48, simd_u8x16_interleave_high(rb_high, ga_high));
    }
}

static bool base_platform_camera_should_be_on(Platform *platform) {
    bool app_allows_camera = !platform->frame.window_is_hidden || platform->camera_stays_on_when_window_hidden;
    return platform->camera_is_wanted && app_allows_camera;
}

static void base_platform_camera_still_copy(Platform *platform, Camera_Image image) {
    Arena *arena = &platform->camera_still_arena;
    arena_clear(arena);
    size_t size = size_t_from_u64((u64)image.stride * image.height);
    bool has_memory = size <= arena_room(arena);
    if (has_memory) {
        u8 *pixels = arena_make_(arena, size, 1, false);
        memcpy(pixels, image.pixels, size);
        u64 index = platform->frame.camera_still.index + 1;
        platform->frame.camera_still = image;
        platform->frame.camera_still.pixels = pixels;
        platform->frame.camera_still.index = index;
    } else platform->frame.camera_still.pixels = 0;
    platform->camera_still_is_requested = false;
}

static void base_platform_camera_update(Platform *platform, Base_Camera *camera, Camera_Status camera_thread_status, Thread_Entry *camera_thread) {
    bool should_be_on = base_platform_camera_should_be_on(platform);
    platform->camera_is_turned_on = should_be_on;
    bool thread_has_ended = camera->thread_is_running && atomic_load_u32(&camera->thread_has_ended);
    bool should_stop = !should_be_on || atomic_load_u32(&camera->should_stop);
    bool joins = thread_has_ended && should_stop;
    if (joins) {
        thread_join(&camera->thread);
        arena_free(&camera->slot_arena);
        memset(camera->slot_pixels, 0, sizeof camera->slot_pixels);
        camera->thread_is_running = false;
    }

    if (!should_be_on && camera->thread_is_running) atomic_store_u32(&camera->should_stop, 1);

    bool starts = should_be_on && !camera->thread_is_running;
    if (starts) {
        camera->thread_has_ended = 0;
        camera->should_stop = 0;
        camera->status = (u32)Camera_Status_STARTING;
        camera_thread_status = Camera_Status_STARTING;
        camera->ready_slot = 2;
        camera->back_slot = 1;
        camera->front_slot = 0;
        camera->image_index = 0;
        memset(camera->slot_index, 0, sizeof camera->slot_index);
        camera->platform = platform;
        camera->thread_is_running = thread_start(&camera->thread, camera_thread, camera);
        if (!camera->thread_is_running) camera_thread_status = Camera_Status_NOT_AVAILABLE;
    }

    bool is_stopping = camera->thread_is_running && atomic_load_u32(&camera->should_stop);
    Camera_Status status = should_be_on ? camera_thread_status : Camera_Status_OFF;
    if (should_be_on && is_stopping) status = Camera_Status_STARTING;
    bool image_is_new = status == Camera_Status_RUNNING && !!(atomic_load_u32(&camera->ready_slot) & BASE_CAMERA_SLOT_IS_NEW);
    if (image_is_new) {
        u32 previous_ready_slot = atomic_exchange_u32(&camera->ready_slot, camera->front_slot);
        camera->front_slot = previous_ready_slot & BASE_CAMERA_SLOT_MASK;
    }

    Camera_Image image = {0};
    bool has_image = status == Camera_Status_RUNNING;
    if (has_image) {
        assert(camera->slot_index[camera->front_slot] != 0);
        image = (Camera_Image){
            .pixels = camera->slot_pixels[camera->front_slot],
            .width = camera->width,
            .height = camera->height,
            .stride = camera->width * 4,
            .index = camera->slot_index[camera->front_slot],
            .is_front_facing = camera->is_front_facing,
        };
    }

    bool takes_still = platform->camera_still_is_requested && image_is_new;
    if (takes_still) base_platform_camera_still_copy(platform, image);

    App_Frame_Info *frame = &platform->frame;
    frame->camera_status = status;
    frame->camera_image_to_show = image;
    frame->camera_image_as_cpu_readable_pixels = image;
    platform->camera_image_as_cpu_readable_pixels_is_requested = false;
}

static bool base_platform_memory_get(Platform *platform, Arena *persistent_arena, Arena *frame_arena, u64 camera_image_byte_count) {
    enum { PERSISTENT_ROOM = BASE_PLATFORM_PERSISTENT_ROOM, FRAME_ROOM = BASE_PLATFORM_FRAME_ROOM };
    arena_Need needs[APP_MEMORY_NEED_COUNT_MAX + 3] = {
        { persistent_arena, PERSISTENT_ROOM },
        { frame_arena, FRAME_ROOM },
        { &platform->camera_still_arena, platform->camera_still_is_requested ? camera_image_byte_count : 0 },
    };
    u32 app_need_count = 0;

    #if !PLATFORM_NONE
    {
        app_need_count = app_memory_needs(platform, camera_image_byte_count, &needs[3]);
    }
    #endif

    assert(app_need_count <= APP_MEMORY_NEED_COUNT_MAX);
    return arenas_grow(needs, 3 + app_need_count);
}

static bool base_platform_mouse_is_resting(Platform *platform) {
    App_Frame_Info *frame = &platform->frame;
    bool a_mouse_button_is_down = false;
    for (App_Mouse_Button button = 0; button < App_Mouse_Button_MAX_VALUE; button += 1) a_mouse_button_is_down = a_mouse_button_is_down || frame->mouse_down[button];
    V2 mouse = frame->mouse_position_read_without_redraw_on_move;
    V4 rest = platform->mouse_rest_rectangle;
    bool mouse_is_resting = !a_mouse_button_is_down && rest.x <= mouse.x && mouse.x < rest.z && rest.y <= mouse.y && mouse.y < rest.w;
    return mouse_is_resting;
}

static V2 base_platform_mouse_position(Platform *platform) {
    platform->mouse_position_is_read = true;
    return platform->frame.mouse_position_read_without_redraw_on_move;
}

static void base_platform_request_frame(Platform *platform) {
    bool frame_was_requested = atomic_exchange_u32(&platform->frame_is_requested, 1) != 0;
    if (!frame_was_requested) base_platform__wake(platform);
}

static void base_platform_request_frame_at(Platform *platform, f64 timestamp) {
    bool is_earlier = platform->frame_requested_timestamp == 0.0 || timestamp < platform->frame_requested_timestamp;
    if (is_earlier) platform->frame_requested_timestamp = timestamp;
}

static void base_platform__update_lanes(Platform *platform) {
    #if PLATFORM_NONE
    {
        (void)platform;
        panic("PLATFORM=NONE");
    }
    #else
    {
        app_update_lanes(platform);
    }
    #endif
}

static void base_platform_start_lanes(Platform *platform) {
    u32 processor_count = 1;
    if (BASE_OS == BASE_OS_WINDOWS || BASE_OS == BASE_OS_LINUX || BASE_OS == BASE_OS_WASM) processor_count = thread_processor_count();

    bool uses_worker_threads = processor_count > 1;
    u32 lane_count = 1;
    if (uses_worker_threads) {
        bool has_many_processors = processor_count > 8;
        lane_count = has_many_processors ? MAX(8, processor_count / 2) : processor_count - 1;
        if (platform->lane_count_at_startup > 0) lane_count = platform->lane_count_at_startup;
    }

    lanes_start(platform, lane_count, uses_worker_threads);
}

static Thread_Result lanes__worker_loop(void *thread) {
    Lanes_Worker *worker = thread_entry_start(thread);
    Lanes *lanes = &worker->platform->lanes;
    (void)thread_lane_set((Thread_Lane){ .group = &lanes->group, .index = worker->index });
    u64 handled_wake_count = 0;
    bool is_running = true;
    META(may_never_end)
    while (is_running) {
        if (thread_lane_index() == 0) {
            thread_address_wait_while_equal(&lanes->wake_count, (u32)handled_wake_count);
            handled_wake_count = atomic_load_u32(&lanes->wake_count);
        }
        thread_lane_broadcast_u64(&handled_wake_count, 0);

        base_platform__update_lanes(worker->platform);
        thread_lane_sync();

        if (thread_lane_index() == 0) {
            atomic_store_u32(&lanes->finished_wake_count, (u32)handled_wake_count);
            thread_address_wake_all(&lanes->finished_wake_count);
        }
    }

    return thread_entry_finish(thread);
}

static void lanes_start(Platform *platform, u32 lane_count, bool uses_worker_threads) {
    assert(lane_count > 0);
    assert(lane_count == 1 || uses_worker_threads);
    Lanes *lanes = &platform->lanes;
    *lanes = (Lanes){0};
    thread_lane_group_init(&lanes->group, lane_count);
    if (uses_worker_threads) {
        lanes->workers = arena_make(platform->persistent_arena, lane_count, Lanes_Worker);
        for (u32 index = 0; index < lane_count; index += 1) {
            Lanes_Worker *worker = &lanes->workers[index];
            *worker = (Lanes_Worker){ .platform = platform, .index = index };
            bool started = thread_start(&worker->thread, lanes__worker_loop, worker);
            assert(started);
        }
    }
}

static void lanes_wait(Lanes *lanes) {
    u32 wanted_wake_count = atomic_load_u32(&lanes->wake_count);
    u32 finished_wake_count = atomic_load_u32(&lanes->finished_wake_count);
    i32 unfinished_wake_count = (i32)(wanted_wake_count - finished_wake_count);
    for (i32 i = 0; i < unfinished_wake_count && (i32)(finished_wake_count - wanted_wake_count) < 0; i += 1) {
        thread_address_wait_while_equal(&lanes->finished_wake_count, finished_wake_count);
        finished_wake_count = atomic_load_u32(&lanes->finished_wake_count);
    }
    assert((i32)(finished_wake_count - wanted_wake_count) >= 0);
}

static void lanes_wake(Platform *platform) {
    Lanes *lanes = &platform->lanes;
    u32 wake_count = atomic_add_u32(&lanes->wake_count, 1) + 1;
    if (lanes->workers != 0) {
        thread_address_wake_all(&lanes->wake_count);
    } else {
        base_platform__update_lanes(platform);
        atomic_store_u32(&lanes->finished_wake_count, wake_count);
    }
}

#define SVG_IMPLEMENTATION
#define SVG_ASSERT assert
#define SVG_SINF sinf
#define SVG_COSF cosf
#define SVG_SQRTF sqrtf
#define SVG_ATAN2F atan2f
#include "base/svg.h"

#if !PLATFORM_NONE
    #define BASE_GPU_IMPLEMENTATION
    #include "base/base_gpu.h"

    #define BASE_UI_IMPLEMENTATION
    #include "base/base_ui.h"
#endif


#endif // defined(BASE_IMPLEMENTATION)
