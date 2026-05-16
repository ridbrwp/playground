@echo off
chcp 65001 >nul
echo Compiling GlowingHeart with MSVC...

call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
cl main.c /Fe:heart.exe /std:c17

if %errorlevel% equ 0 (
    echo.
    echo Build successful! Run heart.exe to see the glowing heart.
    echo.
) else (
    echo Build failed.
)

pause
