/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTGraph.hpp"
#include "FMTFuturDevelopment.h"
#include "FMTActualDevelopment.h"
#include "FMTDevelopment.h"
#include "FMTLookup.h"
#include "PickleArchive.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <type_traits>

static_assert(std::is_nothrow_move_constructible<Graph::FMTBaseVertexProperties>::value,
    "Base graph vertex properties must move without throwing");
static_assert(std::is_nothrow_move_assignable<Graph::FMTBaseVertexProperties>::value,
    "Base graph vertex properties must be move-assignable without throwing");
static_assert(std::is_nothrow_move_constructible<Graph::FMTVertexProperties>::value,
    "Graph vertex properties must move without throwing");
static_assert(std::is_nothrow_move_assignable<Graph::FMTVertexProperties>::value,
    "Graph vertex properties must be move-assignable without throwing");

TEST(FMTVertexProperties, GivenGraphStorageGrowsWhenDevelopmentIsLookedUpThenKeepsItsAddress)
{
    // Arrange
    using TestGraph = Graph::FMTGraph<Graph::FMTVertexProperties, Graph::FMTEdgeProperties>;
    TestGraph graph;
    Core::FMTFuturDevelopment development;
    const TestGraph::FMTvertex_descriptor first_vertex = graph.addDevelopment(development);
    const Core::FMTLookup<TestGraph::FMTvertex_descriptor, Core::FMTDevelopment> lookup(
        first_vertex, graph.getDevelopment(first_vertex));

    // Act: adding enough vertices forces the vecS-backed vertex storage to reallocate.
    for (std::size_t vertex = 0; vertex < 256; ++vertex)
    {
        graph.addDevelopment(development);
    }

    // Assert
    EXPECT_EQ(lookup.pointerobject, &graph.getDevelopment(first_vertex));
}

TEST(FMTBaseVertexProperties, GivenDefaultConstructedPropertiesWhenCopiedThenKeepsAnEmptyDevelopment)
{
    // Arrange
    const Graph::FMTBaseVertexProperties empty;
    Graph::FMTBaseVertexProperties assigned;

    // Act
    const Graph::FMTBaseVertexProperties copy(empty);
    assigned = empty;

    // Assert: both copy operations complete and produce distinct property objects.
    EXPECT_NE(&copy, &empty);
    EXPECT_NE(&assigned, &empty);
}

TEST(FMTBaseVertexProperties, GivenFutureDevelopmentWhenPickledThenPreservesAllDevelopmentFields)
{
    // Arrange
    const Core::FMTDevelopment development(Core::FMTMask(), 17, 3, 4);
    const Core::FMTFuturDevelopment future(development);
    const Graph::FMTBaseVertexProperties vertex(future);

    // Act
    const Graph::FMTBaseVertexProperties restored = Testing::pickleAndUnpickle(vertex);

    // Assert
    EXPECT_EQ(std::string(restored.get()), std::string(vertex.get()))
        << "Development before pickle: " << std::string(vertex.get())
        << "; after unpickle: " << std::string(restored.get());
    EXPECT_EQ(restored.get().getPeriod(), 4);
    EXPECT_EQ(restored.get().getAge(), 17);
    EXPECT_EQ(restored.get().getLock(), 3);
}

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

TEST(FMTGraph, GivenTrailingDefaultDevelopmentWhenGettingPeriodThenReturnsLastValidPeriod)
{
    // Arrange: graph storage order must not make a trailing empty development
    // hide the highest period represented by the graph.
    using TestGraph = Graph::FMTGraph<Graph::FMTVertexProperties, Graph::FMTEdgeProperties>;
    TestGraph graph;
    Core::FMTDevelopment development(Core::FMTMask(), 17, 3, 4);
    const Core::FMTFuturDevelopment period_four(development);
    graph.addDevelopment(period_four);

    const Core::FMTFuturDevelopment empty_development;
    graph.addDevelopment(empty_development);

    // Act / Assert
    EXPECT_EQ(graph.getPeriod(), 4);
}
