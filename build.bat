@echo off
rem Build with DreamSDK (MSYS2 + KallistiOS).
rem Usage: build.bat [make target]   e.g. build.bat / build.bat clean / build.bat run
set MSYSTEM=MSYS
set CHERE_INVOKING=1
set "PROJ=%~dp0"
"C:\DreamSDK\usr\bin\bash.exe" -lc "cd \"$(cygpath -u '%PROJ%')\" && source /opt/toolchains/dc/kos/environ.sh && make %*"
