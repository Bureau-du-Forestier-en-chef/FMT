#[[
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

if(NOT VCPKG_TARGET_IS_WINDOWS OR NOT VCPKG_TARGET_ARCHITECTURE STREQUAL "x64")
    message(FATAL_ERROR "The onnxruntime port currently supports Windows x64 only.")
endif()

if(NOT VCPKG_LIBRARY_LINKAGE STREQUAL "dynamic")
    message(FATAL_ERROR "The onnxruntime NuGet package provides a shared runtime and supports dynamic triplets only.")
endif()

set(ONNXRUNTIME_VERSION "1.32.0")
set(ONNXRUNTIME_SHA512 "7e3d8ff6ce68dace4cbf0c1d0e2085e1faf05d425e77580b875c1bd22802527a276ebbdfa07326005b5a8fd6ad8186c17e5710b44dc543acc6bffb3be45404b1")
set(ONNXRUNTIME_URL
    "https://api.nuget.org/v3-flatcontainer/microsoft.ml.onnxruntime/${ONNXRUNTIME_VERSION}/microsoft.ml.onnxruntime.${ONNXRUNTIME_VERSION}.nupkg"
)

vcpkg_download_distfile(ONNXRUNTIME_PACKAGE
    URLS "${ONNXRUNTIME_URL}"
    FILENAME "microsoft.ml.onnxruntime.${ONNXRUNTIME_VERSION}.nupkg"
    SHA512 "${ONNXRUNTIME_SHA512}"
)

set(ONNXRUNTIME_ROOT "${CURRENT_BUILDTREES_DIR}/nuget-${ONNXRUNTIME_VERSION}")
file(REMOVE_RECURSE "${ONNXRUNTIME_ROOT}")
file(MAKE_DIRECTORY "${ONNXRUNTIME_ROOT}")
file(ARCHIVE_EXTRACT
    INPUT "${ONNXRUNTIME_PACKAGE}"
    DESTINATION "${ONNXRUNTIME_ROOT}"
)

set(ONNXRUNTIME_INCLUDE "${ONNXRUNTIME_ROOT}/build/native/include")
set(ONNXRUNTIME_NATIVE "${ONNXRUNTIME_ROOT}/runtimes/win-x64/native")

foreach(required_file IN ITEMS
        "${ONNXRUNTIME_INCLUDE}/onnxruntime_c_api.h"
        "${ONNXRUNTIME_INCLUDE}/onnxruntime_cxx_api.h"
        "${ONNXRUNTIME_NATIVE}/onnxruntime.lib"
        "${ONNXRUNTIME_NATIVE}/onnxruntime.dll"
        "${ONNXRUNTIME_NATIVE}/onnxruntime_providers_shared.dll"
        "${ONNXRUNTIME_ROOT}/LICENSE"
        "${ONNXRUNTIME_ROOT}/ThirdPartyNotices.txt")
    if(NOT EXISTS "${required_file}")
        message(FATAL_ERROR "The Microsoft.ML.OnnxRuntime NuGet package is missing: ${required_file}")
    endif()
endforeach()

file(MAKE_DIRECTORY
    "${CURRENT_PACKAGES_DIR}/include"
    "${CURRENT_PACKAGES_DIR}/lib"
    "${CURRENT_PACKAGES_DIR}/bin"
)

file(COPY "${ONNXRUNTIME_INCLUDE}/" DESTINATION "${CURRENT_PACKAGES_DIR}/include")
file(INSTALL "${ONNXRUNTIME_NATIVE}/onnxruntime.lib" DESTINATION "${CURRENT_PACKAGES_DIR}/lib")
file(INSTALL
    "${ONNXRUNTIME_NATIVE}/onnxruntime.dll"
    "${ONNXRUNTIME_NATIVE}/onnxruntime_providers_shared.dll"
    DESTINATION "${CURRENT_PACKAGES_DIR}/bin"
)

vcpkg_install_copyright(FILE_LIST
    "${ONNXRUNTIME_ROOT}/LICENSE"
    "${ONNXRUNTIME_ROOT}/ThirdPartyNotices.txt"
)
