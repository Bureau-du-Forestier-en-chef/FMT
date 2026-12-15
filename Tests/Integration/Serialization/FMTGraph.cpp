TEST(FMTBaseVertexProperties, GivenActualDevelopmentWhenPickledThenPreservesAllDevelopmentFields)
{
    // Arrange
    const Core::FMTDevelopment development(Core::FMTMask(), 17, 3, 4);
    const Core::FMTActualDevelopment actual(development, 12.5);
    const Graph::FMTBaseVertexProperties vertex(actual);

    // Act
    const Graph::FMTBaseVertexProperties restored = Testing::pickleAndUnpickle(vertex);

    // Assert
    EXPECT_EQ(std::string(restored.get()), std::string(vertex.get()))
        << "Development before pickle: " << std::string(vertex.get())
        << "; after unpickle: " << std::string(restored.get());
    EXPECT_EQ(restored.get().getPeriod(), 4);
    EXPECT_EQ(restored.get().getAge(), 17);
    EXPECT_EQ(restored.get().getLock(), 3);
    EXPECT_DOUBLE_EQ(restored.get().getArea(), 12.5);
}

TEST(FMTVertexProperties, GivenFutureDevelopmentWhenPickledThenPreservesDevelopmentAndConstraint)
{
    // Arrange
    const Core::FMTDevelopment development(Core::FMTMask(), 17, 3, 4);
    const Core::FMTFuturDevelopment future(development);
    const Graph::FMTVertexProperties vertex(future, 23);

    // Act
    const Graph::FMTVertexProperties restored = Testing::pickleAndUnpickle(vertex);

    // Assert
    EXPECT_EQ(std::string(restored.get()), std::string(vertex.get()))
        << "Development before pickle: " << std::string(vertex.get())
        << "; after unpickle: " << std::string(restored.get());
    EXPECT_EQ(restored.get().getPeriod(), 4);
    EXPECT_EQ(restored.get().getAge(), 17);
    EXPECT_EQ(restored.get().getLock(), 3);
    EXPECT_NE(nullptr, dynamic_cast<const Core::FMTFuturDevelopment*>(&restored.get()));
    EXPECT_EQ(restored.getConstraintId(), 23);
}

TEST(FMTVertexProperties, GivenActualDevelopmentWhenPickledThenPreservesDevelopmentAreaAndConstraint)
{
    // Arrange
    const Core::FMTDevelopment development(Core::FMTMask(), 17, 3, 4);
    const Core::FMTActualDevelopment actual(development, 12.5);
    const Graph::FMTVertexProperties vertex(actual, 29);

    // Act
    const Graph::FMTVertexProperties restored = Testing::pickleAndUnpickle(vertex);

    // Assert
    EXPECT_EQ(std::string(restored.get()), std::string(vertex.get()))
        << "Development before pickle: " << std::string(vertex.get())
        << "; after unpickle: " << std::string(restored.get());
    EXPECT_EQ(restored.get().getPeriod(), 4);
    EXPECT_EQ(restored.get().getAge(), 17);
    EXPECT_EQ(restored.get().getLock(), 3);
    const auto* restored_actual =
        dynamic_cast<const Core::FMTActualDevelopment*>(&restored.get());
    ASSERT_NE(nullptr, restored_actual);
    EXPECT_DOUBLE_EQ(restored_actual->getArea(), 12.5);
    EXPECT_EQ(restored.getConstraintId(), 29);
}
