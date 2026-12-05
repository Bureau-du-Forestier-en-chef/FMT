@echo off
setlocal

call "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1

pushd "%~dp0..\.." || exit /b 1

cmake CMakeLists.txt ^
-B build\clang ^
-G Ninja ^
-DCMAKE_BUILD_TYPE=Release ^
-DCMAKE_EXPORT_COMPILE_COMMANDS=ON ^
-DWITHOUT_TESTS=false ^
-DCMAKE_TOOLCHAIN_FILE="C:/Program Files/Microsoft Visual Studio/2022/Professional/VC/vcpkg/scripts/buildsystems/vcpkg.cmake" ^
-DVCPKG_TARGET_TRIPLET=x64-windows ^
-DVCPKG_MANIFEST_MODE=ON ^
-DVCPKG_MANIFEST_FEATURES=onnx

set "CONFIGURE_EXIT_CODE=%ERRORLEVEL%"
popd
exit /b %CONFIGURE_EXIT_CODE%
