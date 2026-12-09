# HiGHS dependency

## vcpkg package and version

The root manifest installs the `highs` port through the repository's configured
`vcpkg-custom-ports` overlay. The overlay fetches the pinned upstream HiGHS
source tag `v1.6.0` and verifies it with a SHA512 checksum. The overlay port
also records its local port revision in `vcpkg-custom-ports/highs/vcpkg.json`.

FMT keeps the existing `builtin-baseline` unchanged. This avoids upgrading
unrelated registry dependencies. vcpkg resolves overlay ports before registry
version resolution, so the HiGHS overlay itself—not a top-level version
override—is the source of the selected HiGHS port.

The upstream HiGHS 1.6.0 `FAST_BUILD=ON` configuration already installs and
exports its library target from `cmake/cpp-highs.cmake` as `highs::highs`.
The overlay does not add a second install/export rule. It patches the generated
package configuration to discover the target's transitive ZLIB and Threads
dependencies, including `Threads::Threads`.

HiGHS is installed as a manifest dependency, but FMT does not link it by default.
The CMake option `FMT_WITH_HIGHS` is opt-in and defaults to `OFF`. Enable it with:

```powershell
cmake ... -DFMT_WITH_HIGHS=ON
```

When enabled, FMT requires the existing COIN-OR Osi/CoinUtils stack to be discovered,
loads the HiGHS CMake package, and links its exported `highs::highs` target to
`FMTlib`.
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
