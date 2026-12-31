// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(THREAD_H)
#define THREAD_H


#if defined(_WIN32)
    #define THREAD_OS_LINUX         0
    #define THREAD_OS_UNIMPLEMENTED 0
    #define THREAD_OS_WASM          0
    #define THREAD_OS_WINDOWS       1
#elif defined(__wasm__) && defined(__wasm_atomics__)
    #define THREAD_OS_LINUX         0
    #define THREAD_OS_UNIMPLEMENTED 0
    #define THREAD_OS_WASM          1
    #define THREAD_OS_WINDOWS       0
#elif defined(__linux__)
    #define THREAD_OS_LINUX         1
    #define THREAD_OS_UNIMPLEMENTED 0
    #define THREAD_OS_WASM          0
    #define THREAD_OS_WINDOWS       0
#else
    #define THREAD_OS_LINUX         0
    #define THREAD_OS_UNIMPLEMENTED 1
    #define THREAD_OS_WASM          0
    #define THREAD_OS_WINDOWS       0
#endif

#if defined(__wasm__) && !defined(__wasm_atomics__)
    #define THREAD_WASM_HAS_ONE_THREAD 1
#else
    #define THREAD_WASM_HAS_ONE_THREAD 0
#endif

#if !defined(THREAD_NO_SYSTEM_INCLUDE)
    #if defined(_MSC_VER)
        #pragma comment(lib, "Kernel32.lib")
        #pragma comment(lib, "Synchronization.lib")
    #endif
#endif

#if !defined(THREAD_FUNCTION)
    #define THREAD_FUNCTION
#endif

#if (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L) && !defined(thread_local)
    #if defined(_MSC_VER) && !defined(__clang__)
        #define thread_local __declspec(thread)
    #elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
        #define thread_local _Thread_local
    #else
        #define thread_local __thread
    #endif
#endif

typedef struct {
    void *data;
    void *handle;
    volatile unsigned is_finished;
} Thread;

#if THREAD_OS_WINDOWS
    typedef unsigned long Thread_Result;
#else
    typedef void *Thread_Result;
#endif

typedef Thread_Result Thread_Entry(void *thread);

typedef struct {
    unsigned thread_count;
    volatile unsigned arrived_thread_count;
    volatile unsigned opened_count;
} Thread_Barrier;

typedef struct {
    Thread_Barrier barrier;
    unsigned long long broadcast_value;
} Thread_Lane_Group;

typedef struct {
    Thread_Lane_Group *group;
    unsigned index;
} Thread_Lane;

typedef struct {
    unsigned long long start;
    unsigned long long end;
} Thread_Lane_Range;

// TODO(felix): Support timeouts.
THREAD_FUNCTION void              thread_address_wait_while_equal(volatile unsigned *address, unsigned value);
THREAD_FUNCTION void              thread_address_wake_all(volatile unsigned *address);
THREAD_FUNCTION void              thread_address_wake_one(volatile unsigned *address);
THREAD_FUNCTION _Bool             thread_barrier_wait(Thread_Barrier *barrier);
THREAD_FUNCTION Thread_Result     thread_entry_finish(void *thread);
THREAD_FUNCTION void             *thread_entry_start(void *thread);
THREAD_FUNCTION void              thread_join(Thread *thread);
THREAD_FUNCTION void              thread_lane_broadcast_u64(unsigned long long *value, unsigned source_lane_index);
THREAD_FUNCTION unsigned          thread_lane_count(void);
THREAD_FUNCTION void              thread_lane_group_init(Thread_Lane_Group *group, unsigned lane_count);
THREAD_FUNCTION unsigned          thread_lane_index(void);
THREAD_FUNCTION Thread_Lane_Range thread_lane_range(unsigned long long count);
THREAD_FUNCTION Thread_Lane       thread_lane_set(Thread_Lane lane);
THREAD_FUNCTION void              thread_lane_sync(void);
THREAD_FUNCTION unsigned          thread_processor_count(void);
THREAD_FUNCTION _Bool             thread_start(Thread *thread, Thread_Entry *entry, void *data);


#endif // THREAD_H


#if defined(THREAD_IMPLEMENTATION)


#if defined(_MSC_VER) && !defined(__clang__)
    #define THREAD_COMPILER_GCC_OR_CLANG 0
    #define THREAD_COMPILER_MSVC         1
#elif defined(__GNUC__) || defined(__clang__)
    #define THREAD_COMPILER_GCC_OR_CLANG 1
    #define THREAD_COMPILER_MSVC         0
#else
    #define THREAD_COMPILER_GCC_OR_CLANG 0
    #define THREAD_COMPILER_MSVC         0
#endif

#if THREAD_COMPILER_MSVC && !defined(_M_X64)
    #error "UNIMPLEMENTED: MSVC atomics outside x64"
#endif

#if !defined(THREAD_NO_SYSTEM_INCLUDE)
    #if THREAD_COMPILER_MSVC
        #include <intrin.h>
    #endif
    #if THREAD_OS_LINUX
        #include <pthread.h>
    #endif
    #if THREAD_OS_WINDOWS
        #include <windows.h>
    #endif
#endif

#if !defined(THREAD_ASSERT)
    #include <assert.h>
    #define THREAD_ASSERT assert
#endif

#if !defined(THREAD_STATIC_ASSERT)
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
        #define THREAD_STATIC_ASSERT(expression, message) _Static_assert(expression, message)
    #else
        #define THREAD__GLUE(a, b) a##b
        #define THREAD__GLUE_GLUE(a, b) THREAD__GLUE(a, b)
        #define THREAD_STATIC_ASSERT(expression, message) typedef char THREAD__GLUE_GLUE(thread__static_assert_line_, __LINE__)[(expression) ? 1 : -1]
    #endif
#endif

#if !THREAD_COMPILER_MSVC
    #if !defined(THREAD_ATOMIC_ADD_U32)
        #if THREAD_COMPILER_GCC_OR_CLANG
            #define THREAD_ATOMIC_ADD_U32(target, value) __atomic_fetch_add((target), (value), __ATOMIC_SEQ_CST)
        #else
            #error "define `unsigned THREAD_ATOMIC_ADD_U32(volatile unsigned *target, unsigned value)` to add atomically and return the previous value"
        #endif
    #endif
    #if !defined(THREAD_ATOMIC_LOAD_U32)
        #if THREAD_COMPILER_GCC_OR_CLANG
            #define THREAD_ATOMIC_LOAD_U32(target) __atomic_load_n((target), __ATOMIC_SEQ_CST)
        #else
            #error "define `unsigned THREAD_ATOMIC_LOAD_U32(volatile unsigned *target)` to load atomically"
        #endif
    #endif
    #if !defined(THREAD_ATOMIC_STORE_U32)
        #if THREAD_COMPILER_GCC_OR_CLANG
            #define THREAD_ATOMIC_STORE_U32(target, value) __atomic_store_n((target), (value), __ATOMIC_SEQ_CST)
        #else
            #error "define `void THREAD_ATOMIC_STORE_U32(volatile unsigned *target, unsigned value)` to store atomically"
        #endif
    #endif
#endif

#if THREAD_OS_LINUX
    long syscall(long number, ...);

    #if defined(__x86_64__)
        enum { THREAD__SYS_futex = 202, THREAD__SYS_sched_getaffinity = 204 };
    #else
        #error "UNIMPLEMENTED: system call numbers on Linux outside x86-64"
    #endif
#endif

#if THREAD_OS_WASM
    #if !defined(THREAD_JS_CROSS_ORIGIN_ISOLATED)
        #error "define `_Bool THREAD_JS_CROSS_ORIGIN_ISOLATED(void)` (intended to be used with crossOriginIsolated from JS)"
    #endif
    #if !defined(THREAD_JS_NAVIGATOR_HARDWARE_CONCURRENCY)
        #error "define `unsigned THREAD_JS_NAVIGATOR_HARDWARE_CONCURRENCY(void)` (intended to be used with navigator.hardwareConcurrency from JS)"
    #endif
    #if !defined(THREAD_JS_THREAD_START)
        #error "define `_Bool THREAD_JS_THREAD_START(Thread_Entry *entry, Thread *thread, void *stack_top)` to start a worker that instantiates the same module on the same shared memory, sets its __stack_pointer global to stack_top, then calls entry(thread), where entry is an index into __indirect_function_table, which the linker must export (--export-table). It returns 0 when it cannot start a worker."
    #endif
    #if !defined(THREAD_WASM_ALLOCATE)
        #error "define THREAD_WASM_ALLOCATE(byte_count) to return zeroed memory, aligned to 16 bytes, that lives as long as the thread"
    #endif
    #if !defined(THREAD_WASM_STACK_SIZE)
        #define THREAD_WASM_STACK_SIZE (1024 * 1024)
    #endif
    #if !defined(THREAD_WASM_ATOMIC_NOTIFY)
        #if defined(__clang__)
            #define THREAD_WASM_ATOMIC_NOTIFY(address, count) __builtin_wasm_memory_atomic_notify((int *)(address), (count))
        #else
            #error "define `void THREAD_WASM_ATOMIC_NOTIFY(volatile unsigned *address, unsigned count)` to run the instruction memory.atomic.notify"
        #endif
    #endif
    #if !defined(THREAD_WASM_ATOMIC_WAIT_U32)
        #if defined(__clang__)
            #define THREAD_WASM_ATOMIC_WAIT_U32(address, value) __builtin_wasm_memory_atomic_wait32((int *)(address), (int)(value), -1)
        #else
            #error "define `void THREAD_WASM_ATOMIC_WAIT_U32(volatile unsigned *address, unsigned value)` to run the instruction memory.atomic.wait32 without a timeout"
        #endif
    #endif
    #if !defined(THREAD_WASM_TLS_ALIGNMENT)
        #if defined(__clang__)
            #define THREAD_WASM_TLS_ALIGNMENT() __builtin_wasm_tls_align()
        #else
            #error "define `unsigned THREAD_WASM_TLS_ALIGNMENT(void)` to return the alignment of one thread's thread-local memory"
        #endif
    #endif
    #if !defined(THREAD_WASM_TLS_INIT)
        #if defined(__clang__)
            extern void __wasm_init_tls(void *memory);
            #define THREAD_WASM_TLS_INIT(memory) __wasm_init_tls(memory)
        #else
            #error "define `void THREAD_WASM_TLS_INIT(void *memory)` to make memory the calling thread's thread-local memory and set its initial values"
        #endif
    #endif
    #if !defined(THREAD_WASM_TLS_SIZE)
        #if defined(__clang__)
            #define THREAD_WASM_TLS_SIZE() __builtin_wasm_tls_size()
        #else
            #error "define `unsigned THREAD_WASM_TLS_SIZE(void)` to return the byte count of one thread's thread-local memory"
        #endif
    #endif

    THREAD_STATIC_ASSERT(sizeof(void *) == sizeof(unsigned), "wasm32 pointers are 32 bits");
#endif

#if defined(THREAD_DEFINES_TLS_DIRECTORY)
    #if !THREAD_OS_WINDOWS || !defined(_MSC_VER) || !defined(_M_X64)
        #error "UNIMPLEMENTED: TLS directory outside Windows x64 with MSVC or clang"
    #endif

    #pragma comment(linker, "/include:_tls_used")
    #pragma section(".tls", long, read, write)
    #pragma section(".tls$ZZZ", long, read, write)
    #pragma section(".rdata$T", long, read)

    typedef struct {
        const void *template_start;
        const void *template_end;
        const void *index_address;
        const void *callbacks_address;
        unsigned zero_fill_size;
        unsigned characteristics;
    } Thread__Tls_Directory;

    unsigned long _tls_index = 0;
    __declspec(allocate(".tls")) char _tls_start = 0;
    __declspec(allocate(".tls$ZZZ")) char _tls_end = 0;
    __declspec(allocate(".rdata$T")) const Thread__Tls_Directory _tls_used = {
        .template_start = &_tls_start,
        .template_end = &_tls_end,
        .index_address = &_tls_index,
    };
#endif

static thread_local Thread_Lane thread__lane;

#if THREAD_OS_WASM
    static thread_local _Bool thread__can_block;
#endif

static unsigned thread__atomic_add_u32(volatile unsigned *target, unsigned value) {
    unsigned previous = 0;

    #if THREAD_COMPILER_MSVC
    {
        previous = (unsigned)_InterlockedExchangeAdd((volatile long *)target, (long)value);
    }
    #else
    {
        previous = THREAD_ATOMIC_ADD_U32(target, value);
    }
    #endif

    return previous;
}

static unsigned thread__atomic_load_u32(volatile unsigned *target) {
    unsigned value = 0;

    #if THREAD_COMPILER_MSVC
    {
        value = *target;
        _ReadWriteBarrier();
    }
    #else
    {
        value = THREAD_ATOMIC_LOAD_U32(target);
    }
    #endif

    return value;
}

static void thread__atomic_store_u32(volatile unsigned *target, unsigned value) {
    #if THREAD_COMPILER_MSVC
    {
        _InterlockedExchange((volatile long *)target, (long)value);
    }
    #else
    {
        THREAD_ATOMIC_STORE_U32(target, value);
    }
    #endif
}

THREAD_FUNCTION void thread_address_wait_while_equal(volatile unsigned *address, unsigned value) {
    #if THREAD_OS_WINDOWS
    {
        while (thread__atomic_load_u32(address) == value) {
            const unsigned long THREAD__INFINITE = 0xffffffff;
            (void)WaitOnAddress(address, &value, sizeof value, THREAD__INFINITE);
        }
    }
    #elif THREAD_OS_LINUX
    {
        while (thread__atomic_load_u32(address) == value) {
            enum { THREAD__FUTEX_WAIT_PRIVATE = 128 };
            (void)syscall(THREAD__SYS_futex, address, THREAD__FUTEX_WAIT_PRIVATE, value, (void *)0);
        }
    }
    #elif THREAD_OS_WASM
    {
        while (thread__atomic_load_u32(address) == value) {
            if (thread__can_block) THREAD_WASM_ATOMIC_WAIT_U32(address, value);
        }
    }
    #elif THREAD_OS_UNIMPLEMENTED
    {
        (void)address;
        (void)value;
        THREAD_ASSERT(0 && "unimplemented");
    }
    #endif
}

THREAD_FUNCTION void thread_address_wake_all(volatile unsigned *address) {
    #if THREAD_OS_WINDOWS
    {
        WakeByAddressAll((void *)address);
    }
    #elif THREAD_OS_LINUX
    {
        enum { THREAD__FUTEX_WAKE_PRIVATE = 129, THREAD__INT_MAX = 0x7fffffff };
        (void)syscall(THREAD__SYS_futex, address, THREAD__FUTEX_WAKE_PRIVATE, THREAD__INT_MAX);
    }
    #elif THREAD_OS_WASM
    {
        THREAD_WASM_ATOMIC_NOTIFY(address, 0xffffffffu);
    }
    #elif THREAD_OS_UNIMPLEMENTED
    {
        (void)address;
        THREAD_ASSERT(0 && "unimplemented");
    }
    #endif
}

THREAD_FUNCTION void thread_address_wake_one(volatile unsigned *address) {
    #if THREAD_OS_WINDOWS
    {
        WakeByAddressSingle((void *)address);
    }
    #elif THREAD_OS_LINUX
    {
        enum { THREAD__FUTEX_WAKE_PRIVATE = 129 };
        (void)syscall(THREAD__SYS_futex, address, THREAD__FUTEX_WAKE_PRIVATE, 1);
    }
    #elif THREAD_OS_WASM
    {
        THREAD_WASM_ATOMIC_NOTIFY(address, 1);
    }
    #elif THREAD_OS_UNIMPLEMENTED
    {
        (void)address;
        THREAD_ASSERT(0 && "unimplemented");
    }
    #endif
}

THREAD_FUNCTION _Bool thread_barrier_wait(Thread_Barrier *barrier) {
    unsigned opened_count = thread__atomic_load_u32(&barrier->opened_count);
    unsigned arrived_thread_count = thread__atomic_add_u32(&barrier->arrived_thread_count, 1) + 1;
    _Bool is_last = arrived_thread_count == barrier->thread_count;
    if (is_last) {
        thread__atomic_store_u32(&barrier->arrived_thread_count, 0);
        (void)thread__atomic_add_u32(&barrier->opened_count, 1);
        thread_address_wake_all(&barrier->opened_count);
    } else {
        thread_address_wait_while_equal(&barrier->opened_count, opened_count);
    }
    return is_last;
}

THREAD_FUNCTION Thread_Result thread_entry_finish(void *thread) {
    if (THREAD_OS_WASM) {
        Thread *finished = thread;
        thread__atomic_store_u32(&finished->is_finished, 1);
        thread_address_wake_all(&finished->is_finished);
    }

    return 0;
}

THREAD_FUNCTION void *thread_entry_start(void *thread) {
    Thread *started = thread;

    #if THREAD_OS_WASM
    {
        unsigned tls_alignment = (unsigned)THREAD_WASM_TLS_ALIGNMENT();
        unsigned tls = ((unsigned)started->handle + tls_alignment - 1) & ~(tls_alignment - 1);
        THREAD_WASM_TLS_INIT((void *)tls);
        thread__can_block = 1;
    }
    #endif

    return started->data;
}

THREAD_FUNCTION void thread_join(Thread *thread) {
    #if THREAD_OS_WINDOWS
    {
        const unsigned long THREAD__INFINITE = 0xffffffff;
        (void)WaitForSingleObject(thread->handle, THREAD__INFINITE);
        CloseHandle(thread->handle);
        thread->handle = 0;
    }
    #elif THREAD_OS_LINUX
    {
        int error = pthread_join((pthread_t)thread->handle, 0);
        THREAD_ASSERT(error == 0);
        (void)error;
    }
    #elif THREAD_OS_WASM
    {
        thread_address_wait_while_equal(&thread->is_finished, 0);
    }
    #elif THREAD_OS_UNIMPLEMENTED
    {
        THREAD_ASSERT(0 && "unimplemented");
    }
    #endif

    *thread = (Thread){0};
}

THREAD_FUNCTION void thread_lane_broadcast_u64(unsigned long long *value, unsigned source_lane_index) {
    if (thread_lane_count() > 1) {
        Thread_Lane_Group *group = thread__lane.group;
        _Bool is_source = thread__lane.index == source_lane_index;
        if (is_source) group->broadcast_value = *value;
        thread_barrier_wait(&group->barrier);
        if (!is_source) *value = group->broadcast_value;
        thread_barrier_wait(&group->barrier);
    }
}

THREAD_FUNCTION unsigned thread_lane_count(void) {
    return thread__lane.group != 0 ? thread__lane.group->barrier.thread_count : 1;
}

THREAD_FUNCTION void thread_lane_group_init(Thread_Lane_Group *group, unsigned lane_count) {
    *group = (Thread_Lane_Group){ .barrier = { .thread_count = lane_count } };
}

THREAD_FUNCTION unsigned thread_lane_index(void) {
    return thread__lane.index;
}

THREAD_FUNCTION Thread_Lane_Range thread_lane_range(unsigned long long count) {
    unsigned long long lane_count = thread_lane_count();
    unsigned long long base_size = count / lane_count;
    unsigned long long remainder = count % lane_count;
    unsigned long long lane_index = thread__lane.index;
    _Bool takes_remainder = lane_index < remainder;
    unsigned long long start = lane_index * base_size + (takes_remainder ? lane_index : remainder);
    Thread_Lane_Range range = { .start = start, .end = start + base_size + (takes_remainder ? 1 : 0) };
    return range;
}

THREAD_FUNCTION Thread_Lane thread_lane_set(Thread_Lane lane) {
    Thread_Lane previous = thread__lane;
    thread__lane = lane;
    return previous;
}

THREAD_FUNCTION void thread_lane_sync(void) {
    if (thread_lane_count() > 1) thread_barrier_wait(&thread__lane.group->barrier);
}

THREAD_FUNCTION unsigned thread_processor_count(void) {
    unsigned count = 0;

    #if THREAD_OS_WINDOWS
    {
        enum { THREAD__ALL_PROCESSOR_GROUPS = 0xffff };
        count = (unsigned)GetActiveProcessorCount(THREAD__ALL_PROCESSOR_GROUPS);
    }
    #elif THREAD_OS_LINUX
    {
        enum { THIS_THREAD = 0 };
        unsigned long long usable_processors[128] = {0};
        (void)syscall(THREAD__SYS_sched_getaffinity, THIS_THREAD, sizeof usable_processors, usable_processors);
        for (unsigned i = 0; i < sizeof usable_processors * 8; i += 1) count += (unsigned)(usable_processors[i / 64] >> (i % 64)) & 1;
    }
    #elif THREAD_OS_WASM
    {
        _Bool memory_can_be_shared = THREAD_JS_CROSS_ORIGIN_ISOLATED();
        if (memory_can_be_shared) count = THREAD_JS_NAVIGATOR_HARDWARE_CONCURRENCY();
    }
    #elif THREAD_WASM_HAS_ONE_THREAD
    {
        count = 1;
    }
    #elif THREAD_OS_UNIMPLEMENTED
    {
        THREAD_ASSERT(0 && "unimplemented");
    }
    #endif

    return count > 0 ? count : 1;
}

THREAD_FUNCTION _Bool thread_start(Thread *thread, Thread_Entry *entry, void *data) {
    *thread = (Thread){ .data = data };

    #if THREAD_OS_WINDOWS
    {
        thread->handle = CreateThread(0, 0, entry, thread, 0, 0);
    }
    #elif THREAD_OS_LINUX
    {
        pthread_t handle = 0;
        _Bool started = pthread_create(&handle, 0, entry, thread) == 0;
        if (started) thread->handle = (void *)handle;
    }
    #elif THREAD_OS_WASM
    {
        enum { STACK_ALIGNMENT = 16 };
        unsigned tls_size = (unsigned)THREAD_WASM_TLS_SIZE();
        unsigned tls_alignment = (unsigned)THREAD_WASM_TLS_ALIGNMENT();
        unsigned byte_count = tls_alignment + tls_size + STACK_ALIGNMENT + THREAD_WASM_STACK_SIZE;
        unsigned char *memory = THREAD_WASM_ALLOCATE(byte_count);
        if (memory != 0) {
            unsigned memory_start = (unsigned)memory;
            unsigned tls = (memory_start + tls_alignment - 1) & ~(tls_alignment - 1);
            unsigned stack_top = (memory_start + byte_count) & ~(unsigned)(STACK_ALIGNMENT - 1);
            THREAD_ASSERT(stack_top - (tls + tls_size) >= THREAD_WASM_STACK_SIZE);
            thread->handle = memory;
            _Bool started = THREAD_JS_THREAD_START(entry, thread, (void *)stack_top);
            if (!started) thread->handle = 0;
        }
    }
    #elif THREAD_OS_UNIMPLEMENTED
    {
        (void)entry;
        THREAD_ASSERT(0 && "unimplemented");
    }
    #endif

    _Bool ok = thread->handle != 0;
    return ok;
}


#endif // THREAD_IMPLEMENTATION
