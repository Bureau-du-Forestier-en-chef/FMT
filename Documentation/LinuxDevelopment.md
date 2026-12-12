# Linux development environment

This is the supported, dependency-light Linux path for configuring and testing the portable C++ part of FMT. It is designed for a clean Ubuntu 24.04 clone and uses the repository CMake targets and CTest labels.

The Linux path is additive. It does not replace or alter the Visual Studio/MSVC presets, Windows batch scripts, Excel integration, or the MSYS2/Rtools build.

## 1. Install dependencies

On Ubuntu 24.04:

```bash
sudo apt-get update
sudo apt-get install --no-install-recommends -y \
  build-essential \
  cmake \
  libboost-filesystem-dev \
  libboost-iostreams-dev \
  libboost-regex-dev \
  libboost-serialization-dev \
  libboost-system-dev \
  libboost-thread-dev \
  libbz2-dev \
  libgtest-dev \
  ninja-build \
  zlib1g-dev
```

The profile requires CMake 3.21 or newer, Ninja, GCC, Boost (including serialization), and GoogleTest. It deliberately uses the system packages rather than the full vcpkg manifest: that manifest also contains dependencies for optional integrations which this core Linux profile does not need.

## 2. Configure and build

From the repository root:

```bash
cmake --preset linux-gcc
cmake --build --preset linux-gcc --target FMTlib UnitCore IntegrationParser IntegrationModels IntegrationSerialization IntegrationParallel --parallel 8
```

The preset writes to `build/linux-gcc`. It explicitly disables the Python wrapper and the optional HiGHS integration while keeping C++ tests enabled. It does not set any `GDAL_DIR`, `OSI_DIR`, `R_DIR`, `PYTHON_DIR`, or `ONNXR_DIR` paths, so those optional integrations are not discovered or made mandatory.

## 3. Run tests

Use the script to configure, build and run a test scope in one command:

```bash
./tools/build/linux-test.sh unit
./tools/build/linux-test.sh integration
./tools/build/linux-test.sh public
```

`public` is the default and runs the public C++ unit and integration tests. The integration targets include parser, model, serialization and parallel suites; test cases that require an unavailable optional solver report GoogleTest skips where the test source declares that requirement. Private tests tied to `T:/`, Windows-only Excel tests, Python/R system tests and performance benchmarks are not part of this profile.

The same test scopes are available through CTest presets: `linux-unit`, `linux-integration` and `linux-public`. Test labels are the existing `unit` and `integration` labels; no parallel test-registration system is introduced.

The script returns a non-zero status if configuration, compilation or any selected test fails. Set `FMT_BUILD_JOBS=4` to limit compile parallelism. Logs are written under `build/linux-gcc/logs/`, and CTest also keeps its standard files under `build/linux-gcc/Testing/Temporary/`.

## 4. Dev Container

Open the repository in a Dev Container using `.devcontainer/devcontainer.json`. Its Dockerfile installs the same compiler, CMake, Ninja, Boost, GoogleTest, zlib and bzip2 dependencies as the CI job. Once the container is ready, run:

```bash
./tools/build/linux-test.sh public
```

## 5. Continuous integration

`.github/workflows/ci-linux.yml` runs the same `linux-test.sh public` entry point on pushes and pull requests targeting `dev` and `master`. On failure it uploads the configure/build logs and CTest diagnostics as the `linux-ctest-logs` artifact.

The existing MSVC unit-test, Clang-Tidy and Rtools workflows remain separate and continue to run under their existing Windows runner configurations.
