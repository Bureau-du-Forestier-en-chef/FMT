@echo off
setlocal EnableExtensions

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo ERROR: vswhere.exe was not found.
    exit /b 1
)

set "VSINSTALLDIR="
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALLDIR=%%i"

if not defined VSINSTALLDIR (
    echo ERROR: No Visual Studio installation with the MSVC x64 tools was found.
    exit /b 1
)

call "%VSINSTALLDIR%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1

set "VCPKG_TOOLCHAIN=%VSINSTALLDIR%\VC\vcpkg\scripts\buildsystems\vcpkg.cmake"
if not exist "%VCPKG_TOOLCHAIN%" (
    echo ERROR: vcpkg toolchain was not found at "%VCPKG_TOOLCHAIN%".
    exit /b 1
)

pushd "%~dp0..\.." || exit /b 1

cmake CMakeLists.txt ^
-B build\clang ^
-G Ninja ^
-DCMAKE_BUILD_TYPE=Release ^
-DCMAKE_EXPORT_COMPILE_COMMANDS=ON ^
-DWITHOUT_TESTS=false ^
-DCMAKE_TOOLCHAIN_FILE="%VCPKG_TOOLCHAIN%" ^
-DVCPKG_TARGET_TRIPLET=x64-windows ^
-DVCPKG_MANIFEST_MODE=ON ^
-DVCPKG_MANIFEST_FEATURES=onnx

set "CONFIGURE_EXIT_CODE=%ERRORLEVEL%"
popd
exit /b %CONFIGURE_EXIT_CODE%
