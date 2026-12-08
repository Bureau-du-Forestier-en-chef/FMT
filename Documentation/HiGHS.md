# HiGHS dependency

## vcpkg package and version

The root manifest installs the `highs` port and pins it to **1.6.0#1**. The existing
`builtin-baseline` already contains this exact port revision
(`13766fcd1292a973fea53fba731a0fb90c7ee310`), so the baseline does not need to move.
Keeping it unchanged avoids upgrading unrelated dependencies.

HiGHS is installed as a manifest dependency, but FMT does not link it by default.
The CMake option `FMT_WITH_HIGHS` is opt-in and defaults to `OFF`. Enable it with:

```powershell
cmake ... -DFMT_WITH_HIGHS=ON
```

When enabled, FMT requires the existing COIN-OR Osi/CoinUtils stack to be discovered,
loads the HiGHS CMake package, and links its exported library target to `FMTlib`.
HiGHS 1.6.0's package configuration tests `FAST_BUILD` when selecting its exported
target; FMT sets that variable to `ON` only while loading the package, matching the
vcpkg port's build configuration without changing the rest of FMT's build.

## Index compatibility

The temporary Osi adapter tracked by issue #433 requires both `HighsInt` and
`CoinBigIndex` to be `int`.

- The selected HiGHS 1.6.0 port does not enable `HIGHSINT64`; its default is 32-bit.
- The CoinUtils port selected by the existing manifest override does not enable
  `--enable-coinutils-bigindex`; its default `CoinBigIndex` is 32-bit.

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
