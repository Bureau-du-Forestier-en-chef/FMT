# HiGHS dependency

## vcpkg package and version

The root manifest installs the `highs` port and pins it to **1.6.0#2**. FMT keeps
the existing `builtin-baseline` unchanged, avoiding upgrades to unrelated
dependencies.

FMT carries a small overlay port in `vcpkg-custom-ports/highs`. The upstream
HiGHS 1.6.0 port builds with `FAST_BUILD=ON`, but that build path installs the
headers and CMake config without installing/exporting the `highs` library target.
The overlay adds the missing target install/export rules and makes the exported
target find its ZLIB and Threads dependencies. The source version and upstream
port patches otherwise follow the vcpkg port at the repository's existing
builtin baseline.

HiGHS is installed as a manifest dependency, but FMT does not link it by default.
The CMake option `FMT_WITH_HIGHS` is opt-in and defaults to `OFF`. Enable it with:

```powershell
cmake ... -DFMT_WITH_HIGHS=ON
```

When enabled, FMT requires the existing COIN-OR Osi/CoinUtils stack to be discovered,
loads the HiGHS CMake package, and links its exported `highs` target to `FMTlib`.
HiGHS 1.6.0's package configuration tests `FAST_BUILD` when selecting its exported
target; FMT sets that variable to `ON` only while loading the package, matching the
vcpkg port's build configuration without changing the rest of FMT's build.

## Index compatibility

The temporary Osi adapter tracked by issue #433 requires both `HighsInt` and
`CoinBigIndex` to be `int`.

- The HiGHS port does not enable `HIGHSINT64`; its default is 32-bit.
- The selected CoinUtils port does not enable `--enable-coinutils-bigindex`;
  its default `CoinBigIndex` is 32-bit.

When `FMT_WITH_HIGHS=ON`, CMake compiles and links a small probe against HiGHS,
OsiClp and CoinUtils. It has compile-time assertions for both index types and
constructs/uses objects from the three libraries. Configuration stops with an
explicit error if either index type changes or the libraries cannot be linked
together. This check protects the future adapter from an incompatible dependency
configuration; it does not implement the adapter itself.

## Build coverage and limitations

The repository's current vcpkg-backed Visual Studio 2022 build and CI use the
`x64-windows` triplet. The MSVC unit-test workflow enables `FMT_WITH_HIGHS` so
the manifest resolution, package discovery, index assertions and combined link
probe are exercised on that triplet.

The RTools/MinGW build uses a separately built COIN-OR stack rather than the vcpkg
manifest. HiGHS is not enabled in that configuration. Other vcpkg triplets should
only be considered supported after running the same configure/build check for
those triplets; this change does not claim that they have been validated.
