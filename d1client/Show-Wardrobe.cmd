@echo off
setlocal
pushd "%~dp0bin" || exit /b 1
if not exist "..\build\world-regression\Release\world-test.exe" (
    echo Build world-regression in Release first. See WORLD3D.md.
    popd
    pause
    exit /b 1
)
start "DarkEden Wardrobe" "..\build\world-regression\Release\world-test.exe" --studio
popd
