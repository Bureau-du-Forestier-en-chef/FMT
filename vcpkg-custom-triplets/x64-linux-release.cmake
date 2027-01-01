# The HiGHS CI job configures FMT in Release mode. Avoid building a separate
# Debug OpenBLAS configuration, which currently fails on the Ubuntu GCC runner
# when vcpkg selects AVX-512 kernel sources for a non-AVX-512 compile.
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CMAKE_SYSTEM_NAME Linux)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_BUILD_TYPE release)
