#[[
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

cmake_minimum_required(VERSION 3.20)

if(NOT MSVC OR NOT TARGET FMTExcelWrapper)
    return()
endif()

if(NOT TARGET FMTlib)
    message(FATAL_ERROR "FMTExcel requires the FMTlib target")
endif()

# Use the MSBuild instance selected by the Visual Studio generator when possible.
if(DEFINED CMAKE_VS_MSBUILD_COMMAND AND EXISTS "${CMAKE_VS_MSBUILD_COMMAND}")
    set(FMTEXCEL_MSBUILD "${CMAKE_VS_MSBUILD_COMMAND}")
elseif(CMAKE_GENERATOR MATCHES "^Visual Studio")
    set(FMTEXCEL_MSBUILD "${CMAKE_MAKE_PROGRAM}")
else()
    find_program(FMTEXCEL_MSBUILD NAMES MSBuild.exe msbuild HINTS "$ENV{VSINSTALLDIR}/MSBuild/Current/Bin")
endif()

if(NOT FMTEXCEL_MSBUILD)
    message(FATAL_ERROR "FMTExcel requires MSBuild (Visual Studio 2019 16.5 or newer)")
endif()

set(FMTEXCEL_PROJECT_DIR "${CMAKE_CURRENT_BINARY_DIR}/project")
set(FMTEXCEL_PACKAGES_DIR "${CMAKE_CURRENT_BINARY_DIR}/packages")
file(MAKE_DIRECTORY "${FMTEXCEL_PROJECT_DIR}/Properties" "${FMTEXCEL_PACKAGES_DIR}")
set(FMTEXCEL_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
configure_file(FMTExcel.csproj.in "${FMTEXCEL_PROJECT_DIR}/FMTExcel.csproj" @ONLY)
configure_file(packages.config "${FMTEXCEL_PROJECT_DIR}/packages.config" COPYONLY)
configure_file(FMTExcel-AddIn.dna "${FMTEXCEL_PROJECT_DIR}/FMTExcel-AddIn.dna" COPYONLY)
configure_file(Properties/ExcelDna.Build.props "${FMTEXCEL_PROJECT_DIR}/Properties/ExcelDna.Build.props" COPYONLY)

# Configure a build-tree NuGet.Config so packages.config restores to a stable sibling folder.
file(WRITE "${FMTEXCEL_PROJECT_DIR}/NuGet.Config"
    "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
    "<configuration><config><add key=\"repositoryPath\" value=\"../packages\" /></config></configuration>\n")

# Excel-DNA and the managed assembly are generated beside the native FMT binaries.
add_custom_target(FMTExcel ALL
    COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:FMTlib>"
    COMMAND "${FMTEXCEL_MSBUILD}" "${FMTEXCEL_PROJECT_DIR}/FMTExcel.csproj"
        -restore /m /verbosity:minimal "/p:RestorePackagesConfig=true"
        "/p:Configuration=$<CONFIG>" "/p:Platform=AnyCPU"
        "/p:OutputPath=$<TARGET_FILE_DIR:FMTlib>/"
        "/p:FMTExcelWrapperPath=$<TARGET_FILE:FMTExcelWrapper>"
    WORKING_DIRECTORY "${FMTEXCEL_PROJECT_DIR}"
    COMMENT "Building the FMT Excel-DNA add-in" VERBATIM)
add_dependencies(FMTExcel FMTExcelWrapper)

# Build an Excel-independent C# test runner with the same restored NuGet assemblies.
if(NOT WITHOUT_TESTS)
    set(FMTEXCEL_TEST_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/test-bin/$<CONFIG>")
    configure_file(Tests/FMTExcel.Tests.csproj.in "${FMTEXCEL_PROJECT_DIR}/FMTExcel.Tests.csproj" @ONLY)
    add_custom_target(FMTExcelTests ALL
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${FMTEXCEL_TEST_OUTPUT_DIR}"
        COMMAND "${FMTEXCEL_MSBUILD}" "${FMTEXCEL_PROJECT_DIR}/FMTExcel.Tests.csproj"
            /m /verbosity:minimal "/p:Configuration=$<CONFIG>"
            "/p:OutputPath=${FMTEXCEL_TEST_OUTPUT_DIR}/"
        WORKING_DIRECTORY "${FMTEXCEL_PROJECT_DIR}"
        COMMENT "Building Excel-independent FMTExcel tests" VERBATIM)
    add_dependencies(FMTExcelTests FMTExcel)
    set(FMTEXCEL_TEST_EXECUTABLE "${FMTEXCEL_TEST_OUTPUT_DIR}/FMTExcel.Tests.exe" PARENT_SCOPE)
    set(FMTEXCEL_OUTPUT_DIRECTORY "$<TARGET_FILE_DIR:FMTlib>" PARENT_SCOPE)
endif()
