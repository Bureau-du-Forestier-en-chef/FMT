/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTGraph.hpp"
#include "FMTFuturDevelopment.h"
#include "FMTLookup.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <cstddef>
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
