@echo off

set "CONFIG=Debug"

:beginloop
if "%~1"=="" goto endloop
if /i "%~1"=="--config" set "CONFIG=%~2" & shift & shift & goto beginloop
echo Unknown argument: %~1
exit /b 1

:endloop

if not exist "build\CMakeCache.txt" (
    call cmake -B build
)

call cmake --build build --config %CONFIG% || exit /b