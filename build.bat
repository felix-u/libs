@echo off
setlocal
pushd "%~dp0"

if not exist build.exe (
    if exist build.pdb del build.pdb
    cl -nologo -FC -diagnostics:column -std:c11 -Oi build.c -Z7 -MTd -DBUILD_DEBUG -DWINDOWS_SUBSYSTEM=WINDOWS_SUBSYSTEM_CONSOLE -Isrc ^
        -link -subsystem:console -incremental:no -entry:entrypoint ^
        Kernel32.lib Ntdll.lib Synchronization.lib -Fe:build.exe
    if errorlevel 9009 echo error: cl.exe is not on PATH.
    if errorlevel 1 (
        popd
        exit /b 1
    )
)

.\build.exe %*
set build_exit_code=%errorlevel%
popd
exit /b %build_exit_code%
