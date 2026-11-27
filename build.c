#define PLATFORM_NONE 1
#define BASE_IMPLEMENTATION
#include "src/base/base.h"

static void program(void) {
    Arena arena = {0};
    u32 exit_code = build_default_everything(&arena, "App", 0);
    os_exit(exit_code);
}
