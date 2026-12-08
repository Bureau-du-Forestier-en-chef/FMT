#[[
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

registergoogletests(IntegrationONNXRuntime Integration onnxruntime
    "${CMAKE_CURRENT_LIST_DIR}/ONNXRuntime.cpp"
)

target_include_directories(IntegrationONNXRuntime PRIVATE ${onnxruntime_INCLUDE_DIRS})
target_link_libraries(IntegrationONNXRuntime PRIVATE ${onnxruntime_LIBRARIES})
