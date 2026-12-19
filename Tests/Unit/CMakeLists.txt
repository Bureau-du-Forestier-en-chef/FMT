#[[
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

# Unit tests, labelled unit, on GoogleTest: one folder per component, each building one executable whose
# cases registergoogletests registers (Tests/Support/TestRegistration.cmake). Core/ tests the core classes of
# FMTlib, Graph/ its graphs, Spatial/ its spatial classes and Heuristics/ the solver independent classes of its heuristics.
include("${CMAKE_CURRENT_LIST_DIR}/Core/CMakeLists.txt")
include("${CMAKE_CURRENT_LIST_DIR}/Graph/CMakeLists.txt")
include("${CMAKE_CURRENT_LIST_DIR}/Spatial/CMakeLists.txt")
include("${CMAKE_CURRENT_LIST_DIR}/Heuristics/CMakeLists.txt")
