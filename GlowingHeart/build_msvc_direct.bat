@echo off
chcp 65001 >nul

set MSVC=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.41.34120
set SDK=C:\Program Files (x86)\Windows Kits\10
set SDK_VER=10.0.22621.0

set INCLUDE=%MSVC%\include;%SDK%\Include\%SDK_VER%\ucrt;%SDK%\Include\%SDK_VER%\um;%SDK%\Include\%SDK_VER%\shared
set LIB=%MSVC%\lib\x64;%SDK%\Lib\%SDK_VER%\ucrt\x64;%SDK%\Lib\%SDK_VER%\um\x64

"%MSVC%\bin\Hostx64\x64\cl.exe" main.c /Fe:heart.exe /std:c17

if %errorlevel% equ 0 (
    echo.
    echo Build successful! Run heart.exe to see the glowing heart.
) else (
    echo Build failed.
)

pause
