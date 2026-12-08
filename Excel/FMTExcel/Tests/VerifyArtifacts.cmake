#[[
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

if(NOT DEFINED FMT_EXCEL_OUTPUT_DIRECTORY OR FMT_EXCEL_OUTPUT_DIRECTORY STREQUAL "")
    message(FATAL_ERROR "FMT_EXCEL_OUTPUT_DIRECTORY was not provided")
endif()

foreach(FMT_EXCEL_ARTIFACT IN ITEMS FMTlib.dll FMTExcelWrapper.dll FMTExcel.dll FMTExcel-AddIn64.xll)
    if(NOT EXISTS "${FMT_EXCEL_OUTPUT_DIRECTORY}/${FMT_EXCEL_ARTIFACT}")
        message(FATAL_ERROR "Expected FMT Excel build artifact is missing: ${FMT_EXCEL_OUTPUT_DIRECTORY}/${FMT_EXCEL_ARTIFACT}")
    endif()
endforeach()

message(STATUS "FMTExcel build artifacts are present in ${FMT_EXCEL_OUTPUT_DIRECTORY}")
