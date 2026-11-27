#if BASE_OS == BASE_OS_WINDOWS
    #include "base/base_platform_wingles3.c"
#elif BASE_OS == BASE_OS_WASM
    #include "base/base_platform_wasm.c"
#else
    #error "UNIMPLEMENTED"
#endif
