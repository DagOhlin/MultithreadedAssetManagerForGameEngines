@echo off

set "EXE="
set "APPNAME=AssetManager.exe"
set "CONFIG=Debug"

:beginloop
if "%~1"=="" goto endloop
if /i "%~1"=="--config" set "CONFIG=%~2" & shift & shift & goto beginloop
echo Unknown argument: %~1
exit /b 1

:endloop


:: Different path for different compiler
if /i "%CONFIG%"=="Release" (
    if exist "%~dp0build\Release\%APPNAME%" (
        set "EXE=%~dp0build\Release\%APPNAME%"
    )
) else if /i "%CONFIG%"=="Debug" (
    if exist "%~dp0build\Debug\%APPNAME%" (
        set "EXE=%~dp0build\Debug\%APPNAME%"
    )
) else (
    if exist "%~dp0build\%APPNAME%" (
        set "EXE=%~dp0build\%APPNAME%"
    )
)

if not defined EXE (
    echo executable file didn't exist, build first
    exit /b 1
)

call "%EXE%"
