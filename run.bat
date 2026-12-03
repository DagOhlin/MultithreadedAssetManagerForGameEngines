@echo off

set "EXE="

:: Different path for different compiler
if exist "%~dp0build\assetManager.exe" (
    set "EXE=%~dp0build\assetManager.exe"
) else if exist "%~dp0build\Debug\AssetManager.exe" (
    set "EXE=%~dp0build\Debug\AssetManager.exe"
)

if not defined EXE (
    echo executable file didn't exist, build first
    exit /b 1
)

call "%EXE%"
