/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include <gtest/gtest.h>
#include <onnxruntime_cxx_api.h>

#include <array>
#include <cstdint>
#include <vector>

TEST(ONNXRuntime, GivenAnIdentityModelWhenRunOnCpuThenReturnsTheInputValue)
{
    // Arrange
    constexpr unsigned char IDENTITY_MODEL[] = {
        0x08, 0x09, 0x3a, 0x60, 0x0a, 0x23, 0x0a, 0x05, 0x69, 0x6e, 0x70, 0x75, 0x74,
        0x12, 0x06, 0x6f, 0x75, 0x74, 0x70, 0x75, 0x74, 0x1a, 0x08, 0x69, 0x64, 0x65,
        0x6e, 0x74, 0x69, 0x74, 0x79, 0x22, 0x08, 0x49, 0x64, 0x65, 0x6e, 0x74, 0x69,
        0x74, 0x79, 0x12, 0x0e, 0x69, 0x64, 0x65, 0x6e, 0x74, 0x69, 0x74, 0x79, 0x5f,
        0x67, 0x72, 0x61, 0x70, 0x68, 0x5a, 0x13, 0x0a, 0x05, 0x69, 0x6e, 0x70, 0x75,
        0x74, 0x12, 0x0a, 0x0a, 0x08, 0x08, 0x01, 0x12, 0x04, 0x0a, 0x02, 0x08, 0x01,
        0x62, 0x14, 0x0a, 0x06, 0x6f, 0x75, 0x74, 0x70, 0x75, 0x74, 0x12, 0x0a, 0x0a,
        0x08, 0x08, 0x01, 0x12, 0x04, 0x0a, 0x02, 0x08, 0x01, 0x42, 0x04, 0x0a, 0x00,
        0x10, 0x0d
    };
    Ort::Env environment(ORT_LOGGING_LEVEL_WARNING, "FMT ONNX Runtime integration test");
    Ort::SessionOptions session_options;
    session_options.SetIntraOpNumThreads(1);

    // Act
    Ort::Session session(environment, IDENTITY_MODEL, sizeof(IDENTITY_MODEL), session_options);

    std::array<float, 1> input_values{ 42.5f };
    constexpr std::array<int64_t, 1> input_shape{ 1 };
    Ort::MemoryInfo memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
        memory_info, input_values.data(), input_values.size(), input_shape.data(), input_shape.size());

    const char* input_names[] = { "input" };
    const char* output_names[] = { "output" };
    std::vector<Ort::Value> output_tensors = session.Run(
        Ort::RunOptions{ nullptr }, input_names, &input_tensor, 1, output_names, 1);

    // Assert
    ASSERT_EQ(output_tensors.size(), 1u);
    ASSERT_TRUE(output_tensors.front().IsTensor());
    const float* output_values = output_tensors.front().GetTensorData<float>();
    ASSERT_NE(output_values, nullptr);
    EXPECT_FLOAT_EQ(output_values[0], input_values[0]);
}
