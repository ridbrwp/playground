$MSVC = "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.41.34120"
$SDK = "C:\Program Files (x86)\Windows Kits\10"
$SDK_VER = "10.0.22621.0"

$env:INCLUDE = "$MSVC\include;$SDK\Include\$SDK_VER\ucrt;$SDK\Include\$SDK_VER\um;$SDK\Include\$SDK_VER\shared"
$env:LIB = "$MSVC\lib\x64;$SDK\Lib\$SDK_VER\ucrt\x64;$SDK\Lib\$SDK_VER\um\x64"

$cl = "$MSVC\bin\Hostx64\x64\cl.exe"

Write-Host "Compiling GlowingHeart..." -ForegroundColor Cyan

& $cl main.c /Fe:heart.exe /std:c17

if ($LASTEXITCODE -eq 0) {
    Write-Host "`nBuild successful! Run heart.exe to see the glowing heart.`n" -ForegroundColor Green
} else {
    Write-Host "Build failed." -ForegroundColor Red
}

pause
