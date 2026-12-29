#define PLATFORM_NONE 1
#define BASE_IMPLEMENTATION
#include "src/base/base.h"

static void program(void) {
    enum { BUILD_ARENA_SIZE_IN_MIB = 512 };
    Arena arena = {0};
    arena_Need need = { &arena, (size_t)BUILD_ARENA_SIZE_IN_MIB * 1024 * 1024 };
    bool memory_ok = arenas_grow(&need, 1);
    ensure(memory_ok);

    u32 exit_code = build_default_everything(&arena, "App", 0);
    os_exit(exit_code);
}
