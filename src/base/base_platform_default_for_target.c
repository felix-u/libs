#if BASE_OS == BASE_OS_WINDOWS
    #include "base/base_platform_wind3d11.c"
#elif BASE_OS == BASE_OS_WASM
    #include "base/base_platform_wasm.c"
#elif BASE_OS == BASE_OS_LINUX
    #include "base/base_platform_linux.c"
#else
    #error "UNIMPLEMENTED"
#endif
