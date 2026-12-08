@echo off
setlocal

call "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"

pushd "%~dp0..\.."

set BUILD_DIR=build\clang

if not exist "%BUILD_DIR%\compile_commands.json" (
    echo ERROR: %BUILD_DIR%\compile_commands.json not found.
    pause
    exit /b 1
)

echo.
echo ==========================================
echo Fixing source files
echo ==========================================
echo.

for /R Source %%f in (*.cpp) do (
 echo.
 echo ===== %%f =====
 clang-tidy "%%f" -p "%BUILD_DIR%" --fix  --quiet
 if errorlevel 1 (
  echo.
  echo ERROR while processing %%f
  set FAILED=1
 )
)


for /R Tests\Integration %%f in (*.cpp) do (
 echo.
 echo ===== %%f =====
 clang-tidy "%%f" -p "%BUILD_DIR%" --fix  --quiet
 if errorlevel 1 (
  echo.
  echo ERROR while processing %%f
  set FAILED=1
 )
)

for /R Tests\System\Cpp %%f in (*.cpp) do (
 echo.
 echo ===== %%f =====
 clang-tidy "%%f" -p "%BUILD_DIR%" --fix  --quiet
 if errorlevel 1 (
  echo.
  echo ERROR while processing %%f
  set FAILED=1
 )
)

for /R Tests\Unit %%f in (*.cpp) do (
 echo.
 echo ===== %%f =====
 clang-tidy "%%f" -p "%BUILD_DIR%" --fix  --quiet
 if errorlevel 1 (
  echo.
  echo ERROR while processing %%f
  set FAILED=1
 )
)


echo.

echo ==========================================
echo Rebuilding project
echo ==========================================
echo.


cmake --build "%BUILD_DIR%"



if errorlevel 1 (
    echo.
    echo BUILD FAILED AFTER CLANG-TIDY FIXES
    pause
    exit /b 1
)

echo.
echo ==========================================
echo SUCCESS
echo ==========================================
echo.

popd



