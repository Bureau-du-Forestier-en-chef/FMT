#!/usr/bin/env bash
# Copyright (c) 2019 Gouvernement du Québec
#
# SPDX-License-Identifier: LiLiQ-R-1.1
# License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt

set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd -- "${SCRIPT_DIR}/../.." && pwd)"
BUILD_DIR="${REPO_ROOT}/build/linux-gcc"
LOG_DIR="${BUILD_DIR}/logs"
SUITE="${1:-public}"
BUILD_JOBS="${FMT_BUILD_JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || printf "1")}"

usage() {
    cat <<'USAGE'
Usage: tools/build/linux-test.sh [unit|integration|public]

Configures the Linux GCC preset, builds the selected C++ test targets,
and runs the matching CTest preset. The default suite is public.

Set FMT_BUILD_JOBS to override the number of parallel build jobs.
USAGE
}

case "${SUITE}" in
    unit)
        TEST_PRESET="linux-unit"
        TARGETS=(FMTlib UnitCore)
        ;;
    integration)
        TEST_PRESET="linux-integration"
        TARGETS=(FMTlib IntegrationParser IntegrationModels IntegrationSerialization IntegrationParallel)
        ;;
    public)
        TEST_PRESET="linux-public"
        TARGETS=(FMTlib UnitCore IntegrationParser IntegrationModels IntegrationSerialization IntegrationParallel)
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

run_logged "${LOG_DIR}/configure.log" cmake --preset linux-gcc
run_logged "${LOG_DIR}/build-${SUITE}.log" \
    cmake --build --preset linux-gcc --parallel "${BUILD_JOBS}" --target "${TARGETS[@]}"

# Deploy runtime assets (including Templates/YieldPredModels) before running CTest.
run_logged "${LOG_DIR}/install.log" cmake --install "${BUILD_DIR}"
run_logged "${LOG_DIR}/ctest-${SUITE}.log" \
    ctest --preset "${TEST_PRESET}" --output-log "${LOG_DIR}/ctest-output-${SUITE}.log"
