// https://github.com/felix-u 2026-11-27
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(ATOMIC_H)
#define ATOMIC_H


#if !defined(ATOMIC_FUNCTION)
    #define ATOMIC_FUNCTION
#endif

ATOMIC_FUNCTION unsigned           atomic_add_u32(volatile unsigned *target, unsigned value);
ATOMIC_FUNCTION unsigned long long atomic_add_u64(volatile unsigned long long *target, unsigned long long value);
ATOMIC_FUNCTION unsigned           atomic_compare_exchange_u32(volatile unsigned *target, unsigned expected, unsigned desired);
ATOMIC_FUNCTION unsigned long long atomic_compare_exchange_u64(volatile unsigned long long *target, unsigned long long expected, unsigned long long desired);
ATOMIC_FUNCTION unsigned           atomic_exchange_u32(volatile unsigned *target, unsigned value);
ATOMIC_FUNCTION unsigned long long atomic_exchange_u64(volatile unsigned long long *target, unsigned long long value);
ATOMIC_FUNCTION unsigned           atomic_load_u32(volatile unsigned *target);
ATOMIC_FUNCTION unsigned long long atomic_load_u64(volatile unsigned long long *target);
ATOMIC_FUNCTION void               atomic_store_u32(volatile unsigned *target, unsigned value);
ATOMIC_FUNCTION void               atomic_store_u64(volatile unsigned long long *target, unsigned long long value);


#endif // ATOMIC_H


#if defined(ATOMIC_IMPLEMENTATION)


#if defined(_MSC_VER) && !defined(__clang__)
    #define ATOMIC_COMPILER_MSVC
#elif defined(__GNUC__) || defined(__clang__)
    #define ATOMIC_COMPILER_GCC_OR_CLANG
#else
    #error "UNIMPLEMENTED: atomics for this compiler"
#endif

#if defined(ATOMIC_COMPILER_MSVC) && !defined(_M_X64)
    #error "UNIMPLEMENTED: MSVC atomics outside x64"
#endif

#if !defined(ATOMIC_NO_SYSTEM_INCLUDE)
    #if defined(ATOMIC_COMPILER_MSVC)
        #include <intrin.h>
    #endif
#endif

ATOMIC_FUNCTION unsigned atomic_add_u32(volatile unsigned *target, unsigned value) {
    unsigned previous = 0;

    #if defined(ATOMIC_COMPILER_MSVC)
    {
        previous = (unsigned)_InterlockedExchangeAdd((volatile long *)target, (long)value);
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        previous = __atomic_fetch_add(target, value, __ATOMIC_SEQ_CST);
    }
    #endif

    return previous;
}

ATOMIC_FUNCTION unsigned long long atomic_add_u64(volatile unsigned long long *target, unsigned long long value) {
    unsigned long long previous = 0;

    #if defined(ATOMIC_COMPILER_MSVC)
    {
        previous = (unsigned long long)_InterlockedExchangeAdd64((volatile long long *)target, (long long)value);
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        previous = __atomic_fetch_add(target, value, __ATOMIC_SEQ_CST);
    }
    #endif

    return previous;
}

ATOMIC_FUNCTION unsigned atomic_compare_exchange_u32(volatile unsigned *target, unsigned expected, unsigned desired) {
    unsigned previous = 0;

    #if defined(ATOMIC_COMPILER_MSVC)
    {
        previous = (unsigned)_InterlockedCompareExchange((volatile long *)target, (long)desired, (long)expected);
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        previous = expected;
        __atomic_compare_exchange_n(target, &previous, desired, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    }
    #endif

    return previous;
}

ATOMIC_FUNCTION unsigned long long atomic_compare_exchange_u64(volatile unsigned long long *target, unsigned long long expected, unsigned long long desired) {
    unsigned long long previous = 0;

    #if defined(ATOMIC_COMPILER_MSVC)
    {
        previous = (unsigned long long)_InterlockedCompareExchange64((volatile long long *)target, (long long)desired, (long long)expected);
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        previous = expected;
        __atomic_compare_exchange_n(target, &previous, desired, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    }
    #endif

    return previous;
}

ATOMIC_FUNCTION unsigned atomic_exchange_u32(volatile unsigned *target, unsigned value) {
    unsigned previous = 0;

    #if defined(ATOMIC_COMPILER_MSVC)
    {
        previous = (unsigned)_InterlockedExchange((volatile long *)target, (long)value);
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        previous = __atomic_exchange_n(target, value, __ATOMIC_SEQ_CST);
    }
    #endif

    return previous;
}

ATOMIC_FUNCTION unsigned long long atomic_exchange_u64(volatile unsigned long long *target, unsigned long long value) {
    unsigned long long previous = 0;

    #if defined(ATOMIC_COMPILER_MSVC)
    {
        previous = (unsigned long long)_InterlockedExchange64((volatile long long *)target, (long long)value);
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        previous = __atomic_exchange_n(target, value, __ATOMIC_SEQ_CST);
    }
    #endif

    return previous;
}

ATOMIC_FUNCTION unsigned atomic_load_u32(volatile unsigned *target) {
    unsigned value = 0;

    #if defined(ATOMIC_COMPILER_MSVC)
    {
        value = *target;
        _ReadWriteBarrier();
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        value = __atomic_load_n(target, __ATOMIC_SEQ_CST);
    }
    #endif

    return value;
}

ATOMIC_FUNCTION unsigned long long atomic_load_u64(volatile unsigned long long *target) {
    unsigned long long value = 0;

    #if defined(ATOMIC_COMPILER_MSVC)
    {
        value = *target;
        _ReadWriteBarrier();
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        value = __atomic_load_n(target, __ATOMIC_SEQ_CST);
    }
    #endif

    return value;
}

ATOMIC_FUNCTION void atomic_store_u32(volatile unsigned *target, unsigned value) {
    #if defined(ATOMIC_COMPILER_MSVC)
    {
        _InterlockedExchange((volatile long *)target, (long)value);
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        __atomic_store_n(target, value, __ATOMIC_SEQ_CST);
    }
    #endif
}

ATOMIC_FUNCTION void atomic_store_u64(volatile unsigned long long *target, unsigned long long value) {
    #if defined(ATOMIC_COMPILER_MSVC)
    {
        _InterlockedExchange64((volatile long long *)target, (long long)value);
    }
    #elif defined(ATOMIC_COMPILER_GCC_OR_CLANG)
    {
        __atomic_store_n(target, value, __ATOMIC_SEQ_CST);
    }
    #endif
}


#endif // ATOMIC_IMPLEMENTATION
