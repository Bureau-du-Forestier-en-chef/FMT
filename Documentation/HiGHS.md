# HiGHS dependency

HiGHS is an optional dependency selected by the build environment, not by a
user-facing CMake option.

## vcpkg builds

The root manifest exposes the optional `highs` feature. Select it through
`VCPKG_MANIFEST_FEATURES=highs` (or alongside other features, such as
`onnx;highs`). Without that feature, HiGHS is not installed by the manifest
and FMT configures without the adapter.

The `highs` feature uses the repository's `vcpkg-custom-ports` overlay,
which pins upstream HiGHS 1.6.0 and applies the package-configuration fixes.

## Rtools builds

Rtools uses the existing MinGW static POSIX dependency prefix configured by
`ENV_PREFIX`. CMake searches that prefix for the HiGHS package alongside Osi.
The Rtools CI job exercises the adapter using that already-provisioned package;
it does not use vcpkg.

## CMake detection and ABI

CMake quietly discovers the HiGHS package only after Osi has been found. The
internal `FMT_WITH_HIGHS` result becomes true only when HiGHS and the required
COIN-OR Osi/CoinUtils stack are available and the link/ABI probe succeeds.
CMake then defines `FMTWITHHIGHS` and compiles the adapter. Do not pass
`-DFMT_WITH_HIGHS` or define `FMTWITHHIGHS` manually.

The temporary adapter requires both `HighsInt` and `CoinBigIndex` to be
`int` (32-bit). Configuration fails with a diagnostic if those types or the
combined link check are incompatible.

## Tests

HiGHS-specific test targets and CTest registrations are added only when CMake
successfully detects HiGHS and Osi. When HiGHS is absent, no HiGHS test target
or test registration is created. The integration tests cover solving through
FMT's `FMTLpSolver`, while the separate Osi conformance driver is built when
the Osi test headers and test data are available.
