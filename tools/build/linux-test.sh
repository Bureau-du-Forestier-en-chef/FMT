#!/usr/bin/env bash
# Copyright (c) 2019 Gouvernement du Québec
#
# SPDX-License-Identifier: LiLiQ-R-1.1
# License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt

set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd -- "${SCRIPT_DIR}/../.." && pwd)"
SUITE="${1:-public}"
PROFILE="${2:-}"
CONFIGURE_PRESET="linux-gcc"
TEST_PRESET_PREFIX="linux"
BUILD_DIR="${REPO_ROOT}/build/linux-gcc"

case "${PROFILE}" in
    "")
        ;;
    --gdal)
        CONFIGURE_PRESET="linux-gcc-gdal"
        TEST_PRESET_PREFIX="linux-gdal"
        BUILD_DIR="${REPO_ROOT}/build/linux-gcc-gdal"
        ;;
    --osi)
        CONFIGURE_PRESET="linux-gcc-osi"
        TEST_PRESET_PREFIX="linux-osi"
        BUILD_DIR="${REPO_ROOT}/build/linux-gcc-osi"
        ;;
    --gdal-osi)
        CONFIGURE_PRESET="linux-gcc-gdal-osi"
        TEST_PRESET_PREFIX="linux-gdal-osi"
        BUILD_DIR="${REPO_ROOT}/build/linux-gcc-gdal-osi"
        ;;
    *)
        printf 'Unknown profile: %s\n' "${PROFILE}" >&2
        exit 2
        ;;
esac
BUILD_JOBS="${FMT_BUILD_JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || printf "1")}"

usage() {
    cat <<'USAGE'
Usage: tools/build/linux-test.sh [unit|integration|public|full] [--gdal|--osi|--gdal-osi]

Configures the selected Linux GCC preset, builds the selected test targets,
and runs the matching CTest preset. The default suite is public; full runs every public Linux test.
Use --gdal, --osi, or --gdal-osi to enable the corresponding optional dependencies.

Set FMT_BUILD_JOBS to override the number of parallel build jobs.
For full, activate a Python 3 venv first; its interpreter is used to build and test FMT.
USAGE
}

case "${SUITE}" in
    unit)
        TEST_PRESET="${TEST_PRESET_PREFIX}-unit"
        TARGETS=(FMTlib UnitCore UnitGraph UnitSpatial)
        ;;
    integration)
        TEST_PRESET="${TEST_PRESET_PREFIX}-integration"
        TARGETS=(FMTlib IntegrationParser IntegrationModels IntegrationSerialization IntegrationParallel)
        ;;
    public)
        TEST_PRESET="${TEST_PRESET_PREFIX}-public"
        TARGETS=(FMTlib UnitCore UnitGraph UnitSpatial IntegrationParser IntegrationModels IntegrationSerialization)
        ;;
    full)
        if [[ -n "${PROFILE}" ]]; then
            printf 'The full suite uses its own GDAL + OSI profile; do not pass a profile.\n' >&2
            exit 2
        fi
        CONFIGURE_PRESET="linux-gcc-full"
        TEST_PRESET="linux-full-public"
        BUILD_DIR="${REPO_ROOT}/build/linux-gcc-full"
        TARGETS=()
        ;;
    -h|--help)
        usage
        exit 0
        ;;
    *)
        usage >&2
        exit 2
        ;;
esac

LOG_DIR="${BUILD_DIR}/logs"

# Parallel integration tests require both the GDAL CSV driver and an OSI solver.
if [[ "${PROFILE}" == "--gdal-osi" && "${SUITE}" != "unit" ]]; then
    TARGETS+=(IntegrationParallel)
fi

for tool in cmake ctest ninja g++; do
    if ! command -v "${tool}" >/dev/null 2>&1; then
        printf 'Required tool not found in PATH: %s\n' "${tool}" >&2
        exit 127
    fi
done

mkdir -p "${LOG_DIR}"
cd "${REPO_ROOT}"

run_logged() {
    local log_file="$1"
    shift
    printf '\n+'
    printf ' %q' "$@"
    printf '\n'
    "$@" 2>&1 | tee "${log_file}"
}

if [[ "${SUITE}" == "full" ]]; then
    PYTHON_EXECUTABLE="${Python_EXECUTABLE:-$(command -v python3)}"
    if [[ ! -x "${PYTHON_EXECUTABLE}" ]]; then
        printf 'A Python 3 virtual environment is required for the full Linux suite.\n' >&2
        exit 1
    fi
    run_logged "${LOG_DIR}/configure.log" cmake --preset "${CONFIGURE_PRESET}" "-DPython_EXECUTABLE=${PYTHON_EXECUTABLE}"
else
    run_logged "${LOG_DIR}/configure.log" cmake --preset "${CONFIGURE_PRESET}"
fi

if [[ "${PROFILE}" == "--gdal" || "${PROFILE}" == "--gdal-osi" ]]; then
    if ! grep -Fq "Found GDAL include here:" "${LOG_DIR}/configure.log"; then
        printf 'GDAL was requested but CMake did not find it.\n' >&2
        exit 1
    fi
    if ! grep -Fq "DFMT_WITH_GDAL" "${BUILD_DIR}/compile_commands.json"; then
        printf 'GDAL was found but FMT_WITH_GDAL is absent from the compile commands.\n' >&2
        exit 1
    fi
fi

if [[ "${PROFILE}" == "--osi" || "${PROFILE}" == "--gdal-osi" ]]; then
    if ! grep -Fq "Found OSI include here:" "${LOG_DIR}/configure.log"; then
        printf 'OSI was requested but CMake did not find it.\n' >&2
        exit 1
    fi
    if ! grep -Fq "DFMT_WITH_OSI" "${BUILD_DIR}/compile_commands.json"; then
        printf 'OSI was found but FMT_WITH_OSI is absent from the compile commands.\n' >&2
        exit 1
    fi
fi

if [[ "${SUITE}" == "full" ]]; then
    run_logged "${LOG_DIR}/build-${SUITE}.log" \
        cmake --build --preset "${CONFIGURE_PRESET}" --parallel "${BUILD_JOBS}"
else
    run_logged "${LOG_DIR}/build-${SUITE}.log" \
        cmake --build --preset "${CONFIGURE_PRESET}" --parallel "${BUILD_JOBS}" --target "${TARGETS[@]}"
fi

# Deploy runtime assets (including Templates/YieldPredModels) before running CTest.
run_logged "${LOG_DIR}/install.log" cmake --install "${BUILD_DIR}"

# The full suite must expose every public test category before CTest is allowed to run it.
if [[ "${SUITE}" == "full" ]]; then
    run_logged "${LOG_DIR}/ctest-discovery-${SUITE}.log" \
        ctest --test-dir "${BUILD_DIR}" --show-only=json-v1
    python3 - "${LOG_DIR}/ctest-discovery-${SUITE}.log" <<'PYTHON'
import json
import sys

with open(sys.argv[1], encoding="utf-8") as stream:
    inventory = json.load(stream)
tests = inventory.get("tests", [])
labels = {
    label
    for test in tests
    for prop in test.get("properties", [])
    if prop.get("name") == "LABELS"
    for label in prop.get("value", [])
}
required = {"unit", "integration", "parallel", "system", "cpp", "performance", "python"}
missing = sorted(required - labels)
if missing:
    raise SystemExit("CTest inventory is missing required public categories: " + ", ".join(missing))
python_tests = [test.get("name", "") for test in tests if test.get("name", "").startswith("System.Python.")]
if not python_tests:
    raise SystemExit("CTest inventory contains no System.Python.* tests")
print(f"CTest inventory: {len(tests)} tests; required categories present; {len(python_tests)} Python tests.")
PYTHON
    if ! grep -Fq "Found GDAL include here:" "${LOG_DIR}/configure.log" || ! grep -Fq "DFMT_WITH_GDAL" "${BUILD_DIR}/compile_commands.json"; then
        printf 'The full Linux suite requires GDAL, but it was not enabled.\n' >&2
        exit 1
    fi
    if ! grep -Fq "Found OSI include here:" "${LOG_DIR}/configure.log" || ! grep -Fq "DFMT_WITH_OSI" "${BUILD_DIR}/compile_commands.json"; then
        printf 'The full Linux suite requires OSI, but it was not enabled.\n' >&2
        exit 1
    fi
fi

# PRE_TEST GoogleTest discovery must register every unit-test executable in the selected build.
if [[ "${SUITE}" == "unit" || "${SUITE}" == "public" ]]; then
    run_logged "${LOG_DIR}/ctest-discovery-${SUITE}.log" \
        ctest --test-dir "${BUILD_DIR}" --show-only=json-v1
    for test_suite in FMTLineGraph FMTSpatialGraphs; do
        if ! grep -Fq "Unit.${test_suite}." "${LOG_DIR}/ctest-discovery-${SUITE}.log"; then
            printf 'CTest did not discover tests for unit suite %s.\n' "${test_suite}" >&2
            exit 1
        fi
    done
fi

run_logged "${LOG_DIR}/ctest-${SUITE}.log" \
    ctest --preset "${TEST_PRESET}" --output-log "${LOG_DIR}/ctest-output-${SUITE}.log"
