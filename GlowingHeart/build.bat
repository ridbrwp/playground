@echo off
chcp 65001 >nul
echo Compiling GlowingHeart...

where gcc >nul 2>&1
if %errorlevel% equ 0 (
    gcc main.c -o heart.exe -lm
    if %errorlevel% equ 0 (
        echo.
echo Build successful! Run heart.exe to see the glowing heart.
        echo.
    ) else (
        echo Build failed.
    )
) else (
    echo GCC not found. Install MinGW-w64 or use another C compiler.
    echo.
    echo Alternative: cl main.c /Fe:heart.exe (MSVC)
)
pause
