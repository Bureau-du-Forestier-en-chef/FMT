#[[
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

# These tests are deliberately registered only after CMake has discovered
# both HiGHS and the Osi stack.
if(FMT_WITH_HIGHS AND FMT_WITH_OSI)
  # Coverage collection stalls when CTest launches these separate test processes
  # concurrently, so keep the cases from this executable under one resource lock.
  registergoogletests(IntegrationHiGHS Integration highs
    "${CMAKE_CURRENT_LIST_DIR}/../HiGHS.cpp"
    PROPERTIES RESOURCE_LOCK FMT_HIGHS TIMEOUT 120)
  target_include_directories(IntegrationHiGHS PRIVATE
    ${OSI_INCLUDE_DIRS}
    ${_FMT_HIGHS_INCLUDE_DIRS})
  target_link_libraries(IntegrationHiGHS PRIVATE
    ${OSI_LIBRARIES}
    ${FMT_HIGHS_TARGET})

  # Osi's standalone conformance sources/data are not consistently installed
  # by dependency managers. Build the supplied driver only when its test
  # support is available in the selected Osi source/dependency tree.
  find_path(FMT_OSI_TEST_INCLUDE_DIR OsiUnitTests.hpp
    HINTS "${OSI_DIR}/include" "${OSI_DIR}/include/coin"
          "${OSI_DIR}/src/Osi" "${OSI_DIR}/src/OsiTest")
  find_file(FMT_OSI_TEST_SOURCE OsiUnitTests.cpp
    HINTS "${OSI_DIR}/src/Osi" "${OSI_DIR}/src/OsiTest"
          "${OSI_DIR}/share/coin/Osi")
  find_path(FMT_OSI_TEST_DATA_DIR NAMES afiro.mps
    HINTS "${OSI_DIR}/share/coin/Data/Sample"
          "${OSI_DIR}/share/coin/Osi/Data/Sample"
          "${OSI_DIR}/Data-Sample"
          "${OSI_DIR}/src/OsiTest/Data-Sample")
  if(FMT_OSI_TEST_INCLUDE_DIR AND FMT_OSI_TEST_SOURCE AND FMT_OSI_TEST_DATA_DIR)
    add_executable(HiGHSOsiConformance
      "${CMAKE_CURRENT_LIST_DIR}/unitTestHiGHS.cpp"
      "${FMT_OSI_TEST_SOURCE}")
    target_include_directories(HiGHSOsiConformance PRIVATE
      "${FMT_OSI_TEST_INCLUDE_DIR}" "${FMTINCLUDEDIR}")
    target_link_libraries(HiGHSOsiConformance PRIVATE
      FMTlib "${FMT_HIGHS_TARGET}" ${OSI_LIBRARIES})
    add_test(NAME Integration.HiGHS.OsiConformance
      COMMAND HiGHSOsiConformance
        "-mpsDir=${FMT_OSI_TEST_DATA_DIR}"
        "-netlibDir=${FMT_OSI_TEST_DATA_DIR}")
    set_tests_properties(Integration.HiGHS.OsiConformance
      PROPERTIES LABELS "integration;highs")
  endif()
endif()
