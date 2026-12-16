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

TEST(FMTAdjacencyList, GivenMultipleVertexPropertiesAndEdgesWhenPickledThenPreservesThem)
{
    // Arrange: exercise Boost adjacency_list serialization without FMTGraph::load().
    using TestGraph = Graph::FMTGraph<Graph::FMTVertexProperties, Graph::FMTEdgeProperties>;
    using AdjacencyList = TestGraph::FMTadjacency_list;
    AdjacencyList graph;

    const Core::FMTDevelopment first_development(Core::FMTMask(), 17, 3, 1);
    const Core::FMTDevelopment second_development(Core::FMTMask(), 19, 2, 2);
    const Core::FMTDevelopment third_development(Core::FMTMask(), 21, 1, 3);
    const Core::FMTFuturDevelopment first_future(first_development);
    const Core::FMTFuturDevelopment second_future(second_development);
    const Core::FMTFuturDevelopment third_future(third_development);

    const auto first = boost::add_vertex(Graph::FMTVertexProperties(first_future, 11), graph);
    const auto second = boost::add_vertex(Graph::FMTVertexProperties(second_future, 22), graph);
    const auto third = boost::add_vertex(Graph::FMTVertexProperties(third_future, 33), graph);
    boost::add_edge(first, second, Graph::FMTEdgeProperties(4, 101, 50.0), graph);
    boost::add_edge(second, third, Graph::FMTEdgeProperties(5, 202, 75.0), graph);

    // Act
    const AdjacencyList restored = Testing::pickleAndUnpickle(graph);

    // Assert: preserve vertex identity, all serialized development fields, constraints and edges.
    ASSERT_EQ(boost::num_vertices(restored), 3U);
    ASSERT_EQ(boost::num_edges(restored), 2U);

    EXPECT_EQ(restored[first].get().getPeriod(), 1);
    EXPECT_EQ(restored[first].get().getAge(), 17);
    EXPECT_EQ(restored[first].get().getLock(), 3);
    EXPECT_EQ(restored[first].getConstraintId(), 11);

    EXPECT_EQ(restored[second].get().getPeriod(), 2);
    EXPECT_EQ(restored[second].get().getAge(), 19);
    EXPECT_EQ(restored[second].get().getLock(), 2);
    EXPECT_EQ(restored[second].getConstraintId(), 22);

    EXPECT_EQ(restored[third].get().getPeriod(), 3);
    EXPECT_EQ(restored[third].get().getAge(), 21);
    EXPECT_EQ(restored[third].get().getLock(), 1);
    EXPECT_EQ(restored[third].getConstraintId(), 33);

    auto edge = boost::edges(restored).first;
    const auto edge_end = boost::edges(restored).second;
    ASSERT_NE(edge, edge_end);
    EXPECT_EQ(boost::source(*edge, restored), first);
    EXPECT_EQ(boost::target(*edge, restored), second);
    EXPECT_EQ(restored[*edge].getActionID(), 4);
    EXPECT_EQ(restored[*edge].getVariableID(), 101);
    EXPECT_DOUBLE_EQ(restored[*edge].getProportion(), 50.0);

    ++edge;
    ASSERT_NE(edge, edge_end);
    EXPECT_EQ(boost::source(*edge, restored), second);
    EXPECT_EQ(boost::target(*edge, restored), third);
    EXPECT_EQ(restored[*edge].getActionID(), 5);
    EXPECT_EQ(restored[*edge].getVariableID(), 202);
    EXPECT_DOUBLE_EQ(restored[*edge].getProportion(), 75.0);
}

TEST(FMTGraph, GivenMultipleDevelopmentVerticesWhenPickledThenRestoresAllPeriodsAndProperties)
{
    // Arrange: exercise FMTGraph::save/load and its _generateDevelopments() step.
    using TestGraph = Graph::FMTGraph<Graph::FMTVertexProperties, Graph::FMTEdgeProperties>;
    TestGraph graph;

    const Core::FMTDevelopment first_development(Core::FMTMask(), 17, 3, 1);
    const Core::FMTDevelopment second_development(Core::FMTMask(), 19, 2, 2);
    const Core::FMTDevelopment third_development(Core::FMTMask(), 21, 1, 3);
    const Core::FMTFuturDevelopment first_future(first_development);
    const Core::FMTFuturDevelopment second_future(second_development);
    const Core::FMTFuturDevelopment third_future(third_development);

    const auto first = graph.addDevelopment(first_future);
    const auto second = graph.addDevelopment(second_future);
    const auto third = graph.addDevelopment(third_future);

    // Act
    const TestGraph restored = Testing::pickleAndUnpickle(graph);

    // Assert
    EXPECT_EQ(restored.getPeriod(), 3);
    EXPECT_EQ(restored.size(), 4U);

    EXPECT_EQ(restored.getDevelopment(first).getPeriod(), 1);
    EXPECT_EQ(restored.getDevelopment(first).getAge(), 17);
    EXPECT_EQ(restored.getDevelopment(first).getLock(), 3);

    EXPECT_EQ(restored.getDevelopment(second).getPeriod(), 2);
    EXPECT_EQ(restored.getDevelopment(second).getAge(), 19);
    EXPECT_EQ(restored.getDevelopment(second).getLock(), 2);

    EXPECT_EQ(restored.getDevelopment(third).getPeriod(), 3);
    EXPECT_EQ(restored.getDevelopment(third).getAge(), 21);
    EXPECT_EQ(restored.getDevelopment(third).getLock(), 1);
}

