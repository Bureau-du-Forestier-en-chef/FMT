@echo off
setlocal EnableExtensions EnableDelayedExpansion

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
        echo Running clang-tidy on C++ files in %%D
        echo ==========================================
        echo.

        for /R "%%D" %%f in (*.cpp *.cxx *.cc) do (
            echo.
            echo ===== %%f =====
            clang-tidy "%%f" -p "%BUILD_DIR%" --quiet

            if errorlevel 1 (
                echo ERROR: clang-tidy failed while processing %%f
                set "FAILED=1"
            )
        )
    )
)

popd

echo.
if "!FAILED!"=="1" (
    echo ==========================================
    echo CLANG-TIDY FAILED
    echo ==========================================
    exit /b 1
)

echo ==========================================
echo CLANG-TIDY PASSED
echo ==========================================
exit /b 0
