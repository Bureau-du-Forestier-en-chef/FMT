@echo off
setlocal EnableExtensions EnableDelayedExpansion

call "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1

pushd "%~dp0..\.." || exit /b 1

set "BUILD_DIR=build\clang"
set "FAILED=0"

if not exist "%BUILD_DIR%\compile_commands.json" (
    echo ERROR: %BUILD_DIR%\compile_commands.json not found.
    echo Run tools\build\clang-configure.bat first.
    popd
    exit /b 1
)

for %%D in (Source Tests) do (
    if not exist "%%D\." (
        echo ERROR: Directory %%D not found.
        set "FAILED=1"
    ) else (
        echo.
        echo ==========================================
        echo Fixing C++ files in %%D
        echo ==========================================
        echo.

        for /R "%%D" %%f in (*.cpp *.cxx *.cc) do (
            echo.
            echo ===== FIXING %%f =====
            clang-tidy "%%f" -p "%BUILD_DIR%" --fix --quiet
            if errorlevel 1 (
                echo ERROR: clang-tidy failed while processing %%f
                set "FAILED=1"
            )
        )
    )
)

echo.
echo ==========================================
echo Rebuilding project
echo ==========================================
echo.

cmake --build "%BUILD_DIR%"
if errorlevel 1 (
    echo ERROR: Build failed after Clang-Tidy fixes.
    set "FAILED=1"
)

popd

if "!FAILED!"=="1" (
    echo.
    echo ==========================================
    echo CLANG-TIDY FIX OR REBUILD FAILED
    echo ==========================================
    exit /b 1
)

echo.
echo ==========================================
echo SUCCESS
echo ==========================================
exit /b 0
