// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(ARENA_H)
#define ARENA_H


#if !defined(ARENA_NO_SYSTEM_INCLUDE)
    #include <stddef.h> // size_t
#endif

typedef struct {
    unsigned char *memory;
    size_t capacity;
    size_t committed;
    size_t offset;
    size_t last_offset;
} Arena;

typedef struct {
    Arena *arena;
    unsigned long long byte_count;
} arena_Need;

typedef struct {
    Arena *arena;
    size_t offset;
} arena_Scratch;

#if !defined(ARENA_FUNCTION)
    #define ARENA_FUNCTION
#endif

#define arena_make(arena, item_count, T) (T *)arena_make_((arena), (item_count), sizeof(T), 1)

ARENA_FUNCTION void          arena_clear(Arena *arena);
ARENA_FUNCTION void          arena_free(Arena *arena);
ARENA_FUNCTION void         *arena_make_(Arena *arena, size_t item_count, size_t item_size, _Bool should_zero);
ARENA_FUNCTION void         *arena_push(Arena *arena, const void *data, size_t byte_count);
ARENA_FUNCTION size_t        arena_room(const Arena *arena);
ARENA_FUNCTION _Bool         arenas_grow(const arena_Need *needs, unsigned need_count);
ARENA_FUNCTION arena_Scratch scratch_begin(Arena *arena);
ARENA_FUNCTION void          scratch_end(arena_Scratch scratch);


#endif // ARENA_H


#if defined(ARENA_IMPLEMENTATION)


#if defined(_WIN32)
    #define ARENA_OS_LINUX   0
    #define ARENA_OS_WASM    0
    #define ARENA_OS_WINDOWS 1
#elif defined(__wasm__)
    #define ARENA_OS_LINUX   0
    #define ARENA_OS_WASM    1
    #define ARENA_OS_WINDOWS 0
#elif defined(__linux__)
    #define ARENA_OS_LINUX   1
    #define ARENA_OS_WASM    0
    #define ARENA_OS_WINDOWS 0
#else
    #error "UNIMPLEMENTED"
#endif

#if !defined(ARENA_NO_SYSTEM_INCLUDE)
    #if defined(_MSC_VER)
        #pragma comment(lib, "Ntdll.lib")
    #endif
#endif

#if ARENA_OS_WINDOWS
    long NtAllocateVirtualMemory(void *ProcessHandle, unsigned long long *BaseAddress, unsigned long long ZeroBits, unsigned long long *RegionSize, unsigned long AllocationType, unsigned long Protect);
    long NtFreeVirtualMemory(void *ProcessHandle, unsigned long long *BaseAddress, unsigned long long *RegionSize, unsigned long FreeType);
#elif ARENA_OS_LINUX
    int   mprotect(void *address, size_t byte_count, int protection);
    void *mmap(void *address, size_t byte_count, int protection, int flags, int file, long offset);
    int   munmap(void *address, size_t byte_count);
#endif

#if !defined(ARENA_ASSERT)
    #include <assert.h>
    #define ARENA_ASSERT assert
#endif

#if !defined(ARENA_STATIC_ASSERT)
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
        #define ARENA_STATIC_ASSERT(expression, message) _Static_assert(expression, message)
    #else
        #define ARENA__GLUE(a, b) a##b
        #define ARENA__GLUE_GLUE(a, b) ARENA__GLUE(a, b)
        #define ARENA_STATIC_ASSERT(expression, message) typedef char ARENA__GLUE_GLUE(arena__static_assert_line_, __LINE__)[(expression) ? 1 : -1]
    #endif
#endif

#if !defined(ARENA_PANIC)
    #define ARENA_PANIC(message) ARENA_ASSERT(0 && (message))
#endif

#if !defined(ARENA_ASAN_POISON)
    #define ARENA_ASAN_POISON(address, byte_count) ((void)(address), (void)(byte_count))
#endif

#if !defined(ARENA_ASAN_UNPOISON)
    #define ARENA_ASAN_UNPOISON(address, byte_count) ((void)(address), (void)(byte_count))
#endif

#if !defined(ARENA_ASAN)
    #define ARENA_ASAN 0
#endif

#if !defined(ARENA_DEFAULT_RESERVE_SIZE)
    #define ARENA_DEFAULT_RESERVE_SIZE ((size_t)1 << (sizeof(size_t) == 4 ? 26 : 32))
#endif

#if !defined(ARENA_COMMIT_SIZE)
    #define ARENA_COMMIT_SIZE ((size_t)256 * 1024)
#endif
ARENA_STATIC_ASSERT((ARENA_COMMIT_SIZE & (ARENA_COMMIT_SIZE - 1)) == 0, "ARENA_COMMIT_SIZE must be a power of 2");
ARENA_STATIC_ASSERT(ARENA_COMMIT_SIZE >= 4096, "ARENA_COMMIT_SIZE must be a multiple of the page size");

#if !defined(ARENA_MEMCPY)
    #define ARENA_MEMCPY arena__memcpy
    static void *arena__memcpy(void *destination, const void *source, size_t byte_count) {
        for (size_t i = 0; i < byte_count; i += 1) ((unsigned char *)destination)[i] = ((const unsigned char *)source)[i];
        return destination;
    }
#endif

#if !defined(ARENA_MEMSET)
    #define ARENA_MEMSET arena__memset
    static void *arena__memset(void *destination, int byte, size_t byte_count) {
        for (size_t i = 0; i < byte_count; i += 1) ((unsigned char *)destination)[i] = (unsigned char)byte;
        return destination;
    }
#endif

enum {
    Arena_NT_Memory_COMMIT  = 0x1000,
    Arena_NT_Memory_RESERVE = 0x2000,
    Arena_NT_Memory_RELEASE = 0x8000,

    Arena_NT_Protection_READ_WRITE = 0x04,
};

#define ARENA__CURRENT_PROCESS ((void *)-1)

#if ARENA_OS_WASM
    #if defined(__clang__)
        #if !defined(ARENA_WASM_HEAP_BASE)
            extern unsigned char __heap_base;
            #define ARENA_WASM_HEAP_BASE (&__heap_base)
        #endif
        #if !defined(ARENA_WASM_MEMORY_PAGE_COUNT)
            #define ARENA_WASM_MEMORY_PAGE_COUNT() __builtin_wasm_memory_size(0)
        #endif
        #if !defined(ARENA_WASM_MEMORY_GROW)
            #define ARENA_WASM_MEMORY_GROW(page_count) __builtin_wasm_memory_grow(0, (page_count))
        #endif
    #endif

    #if !defined(ARENA_WASM_HEAP_BASE) || !defined(ARENA_WASM_MEMORY_PAGE_COUNT) || !defined(ARENA_WASM_MEMORY_GROW)
        #error "define ARENA_WASM_HEAP_BASE, ARENA_WASM_MEMORY_PAGE_COUNT() and ARENA_WASM_MEMORY_GROW(page_count), with the semantics of clang's __heap_base, __builtin_wasm_memory_size and __builtin_wasm_memory_grow"
    #endif

    static unsigned char *arena__wasm_highest_reservation_end;

    enum { ARENA__WASM_FREE_RANGE_CAPACITY = 1024 };
    static struct { unsigned char *memory; size_t capacity; } arena__wasm_free_ranges[ARENA__WASM_FREE_RANGE_CAPACITY];
    static unsigned arena__wasm_free_range_count;

    static __thread unsigned char arena__wasm_thread_marker;
    static unsigned char *arena__wasm_only_thread;

    #define ARENA__WASM_PAGE_SIZE 65536ull
    #define ARENA__WASM_ADDRESS_LIMIT (65536ull * ARENA__WASM_PAGE_SIZE)
#endif

#if defined(ARENA_POISON_BYTE)
    #define ARENA__HAS_POISON_BYTE 1
#else
    #define ARENA__HAS_POISON_BYTE 0
    #define ARENA_POISON_BYTE 0
#endif
#define ARENA__FILL_INACCESSIBLE (ARENA__HAS_POISON_BYTE && !ARENA_ASAN)

static void arena__shrink(Arena *arena, size_t offset) {
    if (offset < arena->offset) {
        if (ARENA__FILL_INACCESSIBLE) {
            ARENA_ASAN_UNPOISON(arena->memory + offset, arena->offset - offset);
            ARENA_MEMSET(arena->memory + offset, ARENA_POISON_BYTE, arena->offset - offset);
        }
        ARENA_ASAN_POISON(arena->memory + offset, arena->offset - offset);

        arena->offset = offset;
        if (arena->last_offset > offset) arena->last_offset = offset;
    }
}

ARENA_FUNCTION void arena_clear(Arena *arena) {
    arena__shrink(arena, 0);
}

ARENA_FUNCTION void arena_free(Arena *arena) {
    if (arena->memory != 0) {
        ARENA_ASAN_UNPOISON(arena->memory, arena->committed);

        #if ARENA_OS_WINDOWS
        {
            unsigned long long base_address = (unsigned long long)arena->memory;
            unsigned long long whole_reservation = 0;
            (void)NtFreeVirtualMemory(ARENA__CURRENT_PROCESS, &base_address, &whole_reservation, Arena_NT_Memory_RELEASE);
        }
        #elif ARENA_OS_LINUX
        {
            (void)munmap(arena->memory, arena->capacity);
        }
        #elif ARENA_OS_WASM
        {
            ARENA_ASSERT(arena__wasm_only_thread == &arena__wasm_thread_marker);
            _Bool is_highest_reservation = arena->memory + arena->capacity == arena__wasm_highest_reservation_end;
            if (is_highest_reservation) {
                arena__wasm_highest_reservation_end = arena->memory;
                _Bool merges_below = 1;
                for (int round = 0; merges_below && round < ARENA__WASM_FREE_RANGE_CAPACITY; round += 1) {
                    merges_below = 0;
                    unsigned free_range_count = arena__wasm_free_range_count;
                    for (unsigned i = 0; i < free_range_count && !merges_below; i += 1) {
                        merges_below = arena__wasm_free_ranges[i].memory + arena__wasm_free_ranges[i].capacity == arena__wasm_highest_reservation_end;
                        if (merges_below) {
                            arena__wasm_highest_reservation_end = arena__wasm_free_ranges[i].memory;
                            arena__wasm_free_range_count -= 1;
                            arena__wasm_free_ranges[i] = arena__wasm_free_ranges[arena__wasm_free_range_count];
                        }
                    }
                }
            } else if (arena__wasm_free_range_count < ARENA__WASM_FREE_RANGE_CAPACITY) {
                arena__wasm_free_ranges[arena__wasm_free_range_count].memory = arena->memory;
                arena__wasm_free_ranges[arena__wasm_free_range_count].capacity = arena->capacity;
                arena__wasm_free_range_count += 1;
            }
        }
        #endif
    }
    *arena = (Arena){0};
}

#define ARENA__ALIGNMENT (2 * sizeof(void *))

ARENA_FUNCTION void *arena_make_(Arena *arena, size_t item_count, size_t item_size, _Bool should_zero) {
    ARENA_ASSERT(arena != 0);
    ARENA_ASSERT(item_size > 0);
    if (item_count == 0) return 0;

    _Bool size_fits = item_count <= (size_t)-1 / item_size;
    if (!size_fits) ARENA_PANIC("arena_make_: size overflow");

    size_t byte_count = item_count * item_size;
    _Bool fits = size_fits && byte_count <= arena_room(arena);
    if (!fits) ARENA_PANIC("arena_make_: the arena has too little memory; ask for more with arenas_grow");

    unsigned char *result = 0;
    if (fits) {
        size_t pad = (ARENA__ALIGNMENT - (arena->offset & (ARENA__ALIGNMENT - 1))) & (ARENA__ALIGNMENT - 1);
        if (ARENA__FILL_INACCESSIBLE) {
            ARENA_ASAN_UNPOISON(arena->memory + arena->offset, pad);
            ARENA_MEMSET(arena->memory + arena->offset, ARENA_POISON_BYTE, pad);
        }

        ARENA_ASAN_POISON(arena->memory + arena->offset, pad);
        arena->offset += pad;

        result = arena->memory + arena->offset;
        arena->last_offset = arena->offset;
        arena->offset += byte_count;

        ARENA_ASAN_UNPOISON(result, byte_count);
        ARENA_ASAN_POISON(arena->memory + arena->offset, arena->committed - arena->offset);

        if (should_zero) ARENA_MEMSET(result, 0, byte_count);
        if (ARENA__HAS_POISON_BYTE && !should_zero) ARENA_MEMSET(result, ARENA_POISON_BYTE, byte_count);
    }

    return result;
}

ARENA_FUNCTION void *arena_push(Arena *arena, const void *data, size_t byte_count) {
    void *result = arena_make_(arena, byte_count, 1, 0);
    if (result != 0) ARENA_MEMCPY(result, data, byte_count);
    return result;
}

ARENA_FUNCTION size_t arena_room(const Arena *arena) {
    size_t alignment_mask = ARENA__ALIGNMENT - 1;
    size_t aligned_offset = (arena->offset + alignment_mask) & ~alignment_mask;
    return aligned_offset <= arena->committed ? arena->committed - aligned_offset : 0;
}

ARENA_FUNCTION _Bool arenas_grow(const arena_Need *needs, unsigned need_count) {
    enum { NEED_COUNT_MAX = 32 };
    ARENA_ASSERT(need_count <= NEED_COUNT_MAX);

    _Bool ok = need_count <= NEED_COUNT_MAX;
    size_t new_committed_sizes[NEED_COUNT_MAX] = {0};
    for (unsigned need_index = 0; need_index < need_count && need_index < NEED_COUNT_MAX; need_index += 1) {
        unsigned long long byte_count = needs[need_index].byte_count;
        _Bool has_room = byte_count <= arena_room(needs[need_index].arena);
        size_t offset = needs[need_index].arena->offset;
        size_t rounding = ARENA_COMMIT_SIZE + ARENA__ALIGNMENT;
        _Bool size_fits = offset <= (size_t)-1 - rounding && byte_count <= (size_t)-1 - rounding - offset;
        _Bool is_possible = has_room || size_fits;
        ok = ok && is_possible;
        if (!has_room && size_fits) {
            size_t aligned_offset = (offset + ARENA__ALIGNMENT - 1) & ~(size_t)(ARENA__ALIGNMENT - 1);
            new_committed_sizes[need_index] = (aligned_offset + (size_t)byte_count + ARENA_COMMIT_SIZE - 1) & ~(ARENA_COMMIT_SIZE - 1);
        }
    }

    Arena grown_arenas[NEED_COUNT_MAX] = {0};
    #if ARENA_OS_WINDOWS
    {
        for (unsigned need_index = 0; need_index < need_count && need_index < NEED_COUNT_MAX; need_index += 1) {
            size_t new_committed = new_committed_sizes[need_index];
            if (new_committed != 0) {
                Arena arena = *needs[need_index].arena;
                _Bool is_reserved = new_committed <= arena.capacity;
                _Bool moves = !is_reserved && arena.offset == 0;
                if (moves) {
                    unsigned long long memory = 0;
                    unsigned long long capacity = new_committed > ARENA_DEFAULT_RESERVE_SIZE ? new_committed : ARENA_DEFAULT_RESERVE_SIZE;
                    is_reserved = NtAllocateVirtualMemory(ARENA__CURRENT_PROCESS, &memory, 0, &capacity, Arena_NT_Memory_RESERVE, Arena_NT_Protection_READ_WRITE) >= 0;
                    arena = (Arena){ .memory = (unsigned char *)memory, .capacity = (size_t)capacity };
                }

                _Bool is_committed = 0;
                if (is_reserved) {
                    unsigned long long address = (unsigned long long)arena.memory + arena.committed;
                    unsigned long long size = new_committed - arena.committed;
                    is_committed = NtAllocateVirtualMemory(ARENA__CURRENT_PROCESS, &address, 0, &size, Arena_NT_Memory_COMMIT, Arena_NT_Protection_READ_WRITE) >= 0;
                }
                if (is_committed) {
                    arena.committed = new_committed;
                    grown_arenas[need_index] = arena;
                }
                _Bool drops_reservation = moves && is_reserved && !is_committed;
                if (drops_reservation) {
                    unsigned long long memory = (unsigned long long)arena.memory;
                    unsigned long long whole_reservation = 0;
                    (void)NtFreeVirtualMemory(ARENA__CURRENT_PROCESS, &memory, &whole_reservation, Arena_NT_Memory_RELEASE);
                }
            }
        }
    }
    #elif ARENA_OS_LINUX
    {
        for (unsigned need_index = 0; need_index < need_count && need_index < NEED_COUNT_MAX; need_index += 1) {
            size_t new_committed = new_committed_sizes[need_index];
            if (new_committed != 0) {
                Arena arena = *needs[need_index].arena;
                _Bool is_reserved = new_committed <= arena.capacity;
                _Bool moves = !is_reserved && arena.offset == 0;
                if (moves) {
                    enum { ARENA__PROT_NONE = 0, ARENA__MAP_PRIVATE = 0x02, ARENA__MAP_ANONYMOUS = 0x20 };
                    size_t capacity = new_committed > ARENA_DEFAULT_RESERVE_SIZE ? new_committed : ARENA_DEFAULT_RESERVE_SIZE;
                    void *memory = mmap(0, capacity, ARENA__PROT_NONE, ARENA__MAP_PRIVATE | ARENA__MAP_ANONYMOUS, -1, 0);
                    is_reserved = memory != (void *)-1;
                    arena = (Arena){0};
                    if (is_reserved) arena = (Arena){ .memory = memory, .capacity = capacity };
                }

                _Bool is_committed = 0;
                if (is_reserved) {
                    enum { ARENA__PROT_READ = 0x1, ARENA__PROT_WRITE = 0x2 };
                    is_committed = mprotect(arena.memory + arena.committed, new_committed - arena.committed, ARENA__PROT_READ | ARENA__PROT_WRITE) == 0;
                }
                if (is_committed) {
                    arena.committed = new_committed;
                    grown_arenas[need_index] = arena;
                }
                _Bool drops_reservation = moves && is_reserved && !is_committed;
                if (drops_reservation) (void)munmap(arena.memory, arena.capacity);
            }
        }
    }
    #elif ARENA_OS_WASM
    {
        unsigned char *highest_reservation_end = arena__wasm_highest_reservation_end;
        if (highest_reservation_end == 0) highest_reservation_end = ARENA_WASM_HEAP_BASE;
        _Bool range_is_taken[ARENA__WASM_FREE_RANGE_CAPACITY] = {0};
        for (unsigned need_index = 0; need_index < need_count && need_index < NEED_COUNT_MAX; need_index += 1) {
            size_t new_committed = new_committed_sizes[need_index];
            if (new_committed != 0) {
                Arena arena = *needs[need_index].arena;
                _Bool is_highest_reservation = arena.memory != 0 && arena.memory + arena.capacity == highest_reservation_end;
                _Bool is_committed = new_committed <= arena.capacity;
                _Bool moves = !is_committed && !is_highest_reservation && arena.offset == 0;
                if (moves) {
                    unsigned best_fit = ARENA__WASM_FREE_RANGE_CAPACITY;
                    unsigned free_range_count = arena__wasm_free_range_count;
                    for (unsigned i = 0; i < free_range_count; i += 1) {
                        _Bool fits = !range_is_taken[i] && arena__wasm_free_ranges[i].capacity >= new_committed;
                        _Bool is_first = best_fit == ARENA__WASM_FREE_RANGE_CAPACITY;
                        _Bool is_tighter = is_first || arena__wasm_free_ranges[i].capacity < arena__wasm_free_ranges[best_fit].capacity;
                        if (fits && is_tighter) best_fit = i;
                    }
                    if (best_fit < free_range_count) {
                        range_is_taken[best_fit] = 1;
                        arena = (Arena){ .memory = arena__wasm_free_ranges[best_fit].memory, .capacity = arena__wasm_free_ranges[best_fit].capacity };
                        is_committed = 1;
                    } else arena = (Arena){ .memory = highest_reservation_end };
                }

                _Bool ends_at_highest = moves || is_highest_reservation;
                _Bool extends_highest_reservation = !is_committed && ends_at_highest;
                if (extends_highest_reservation) {
                    unsigned long long required_size = (unsigned long long)(size_t)arena.memory + new_committed;
                    unsigned long long current_size = (unsigned long long)ARENA_WASM_MEMORY_PAGE_COUNT() * ARENA__WASM_PAGE_SIZE;
                    is_committed = required_size <= current_size;
                    _Bool grows_memory = !is_committed && required_size <= ARENA__WASM_ADDRESS_LIMIT;
                    if (grows_memory) {
                        unsigned long long page_count = (required_size - current_size + ARENA__WASM_PAGE_SIZE - 1) / ARENA__WASM_PAGE_SIZE;
                        is_committed = ARENA_WASM_MEMORY_GROW((size_t)page_count) != (size_t)-1;
                    }
                    if (is_committed) {
                        arena.capacity = new_committed;
                        highest_reservation_end = arena.memory + new_committed;
                    }
                }
                if (is_committed) {
                    arena.committed = new_committed;
                    grown_arenas[need_index] = arena;
                }
            }
        }

        if (arena__wasm_only_thread == 0) arena__wasm_only_thread = &arena__wasm_thread_marker;
        ARENA_ASSERT(arena__wasm_only_thread == &arena__wasm_thread_marker);
        arena__wasm_highest_reservation_end = highest_reservation_end;
        for (unsigned range_end = arena__wasm_free_range_count; range_end > 0; range_end -= 1) {
            if (range_is_taken[range_end - 1]) {
                arena__wasm_free_range_count -= 1;
                arena__wasm_free_ranges[range_end - 1] = arena__wasm_free_ranges[arena__wasm_free_range_count];
            }
        }
    }
    #endif

    for (unsigned need_index = 0; need_index < need_count && need_index < NEED_COUNT_MAX; need_index += 1) {
        Arena grown = grown_arenas[need_index];
        _Bool has_grown = grown.memory != 0;
        _Bool is_missing = !has_grown && new_committed_sizes[need_index] != 0;
        ok = ok && !is_missing;
        if (has_grown) {
            Arena *arena = needs[need_index].arena;
            if (arena->memory != grown.memory) arena_free(arena);
            ARENA_ASAN_POISON(grown.memory + arena->committed, grown.committed - arena->committed);
            *arena = grown;
        }
    }
    return ok;
}

ARENA_FUNCTION arena_Scratch scratch_begin(Arena *arena) {
    arena_Scratch scratch = { .arena = arena, .offset = arena->offset };
    return scratch;
}

ARENA_FUNCTION void scratch_end(arena_Scratch scratch) {
    _Bool is_reverse_order = scratch.offset <= scratch.arena->offset;
    ARENA_ASSERT(is_reverse_order);
    arena__shrink(scratch.arena, scratch.offset);
}


#endif // ARENA_IMPLEMENTATION
