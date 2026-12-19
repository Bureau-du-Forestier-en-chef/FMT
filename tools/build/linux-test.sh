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
LOG_DIR="${BUILD_DIR}/logs"
BUILD_JOBS="${FMT_BUILD_JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || printf "1")}"

usage() {
    cat <<'USAGE'
Usage: tools/build/linux-test.sh [unit|integration|public] [--gdal|--osi|--gdal-osi]

Configures the selected Linux GCC preset, builds the selected C++ test targets,
and runs the matching CTest preset. The default suite is public.
Use --gdal, --osi, or --gdal-osi to enable the corresponding optional dependencies.

Set FMT_BUILD_JOBS to override the number of parallel build jobs.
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
    -h|--help)
        usage
        exit 0
        ;;
    *)
        usage >&2
        exit 2
        ;;
esac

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

run_logged "${LOG_DIR}/configure.log" cmake --preset "${CONFIGURE_PRESET}"

if [[ "${PROFILE}" == "--gdal" || "${PROFILE}" == "--gdal-osi" ]]; then
    if ! grep -Fq "Found GDAL include here:" "${LOG_DIR}/configure.log"; then
        printf 'GDAL was requested but CMake did not find it.\n' >&2
        exit 1
    fi
    if ! grep -Fq "DFMTWITHGDAL" "${BUILD_DIR}/compile_commands.json"; then
        printf 'GDAL was found but FMTWITHGDAL is absent from the compile commands.\n' >&2
        exit 1
    fi
fi

if [[ "${PROFILE}" == "--osi" || "${PROFILE}" == "--gdal-osi" ]]; then
    if ! grep -Fq "Found OSI include here:" "${LOG_DIR}/configure.log"; then
        printf 'OSI was requested but CMake did not find it.\n' >&2
        exit 1
    fi
    if ! grep -Fq "DFMTWITHOSI" "${BUILD_DIR}/compile_commands.json"; then
        printf 'OSI was found but FMTWITHOSI is absent from the compile commands.\n' >&2
        exit 1
    fi
fi

run_logged "${LOG_DIR}/build-${SUITE}.log" \
    cmake --build --preset "${CONFIGURE_PRESET}" --parallel "${BUILD_JOBS}" --target "${TARGETS[@]}"

# Deploy runtime assets (including Templates/YieldPredModels) before running CTest.
run_logged "${LOG_DIR}/install.log" cmake --install "${BUILD_DIR}"

# PRE_TEST GoogleTest discovery must register every unit-test executable in the selected build.
if [[ "${SUITE}" == "unit" || "${SUITE}" == "public" ]]; then
    run_logged "${LOG_DIR}/ctest-discovery-${SUITE}.log" \
        ctest --test-dir "${BUILD_DIR}" --show-only=json-v1
    for test_suite in FMTLineGraph FMTSpatialGraphs; do
        if ! grep -Fq "\"name\": \"Unit.${test_suite}." "${LOG_DIR}/ctest-discovery-${SUITE}.log"; then
            printf 'CTest did not discover tests for unit suite %s.\n' "${test_suite}" >&2
            exit 1
        fi
    done
fi

run_logged "${LOG_DIR}/ctest-${SUITE}.log" \
    ctest --preset "${TEST_PRESET}" --output-log "${LOG_DIR}/ctest-output-${SUITE}.log"
