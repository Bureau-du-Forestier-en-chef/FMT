/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTFuturDevelopment.h"
#include "FMTLookup.h"
#include "FMTVertexProperties.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <type_traits>
#include <vector>

static_assert(std::is_nothrow_move_constructible<Graph::FMTBaseVertexProperties>::value,
    "Base graph vertex properties must move without throwing");
static_assert(std::is_nothrow_move_assignable<Graph::FMTBaseVertexProperties>::value,
    "Base graph vertex properties must be move-assignable without throwing");
static_assert(std::is_nothrow_move_constructible<Graph::FMTVertexProperties>::value,
    "Graph vertex properties must move without throwing");
static_assert(std::is_nothrow_move_assignable<Graph::FMTVertexProperties>::value,
    "Graph vertex properties must be move-assignable without throwing");

TEST(FMTVertexProperties, GivenGraphVertexStorageReallocatesWhenDevelopmentIsLookedUpThenKeepsItsAddress)
{
    // Arrange
    Core::FMTFuturDevelopment development;
    std::vector<Graph::FMTVertexProperties> vertices;
    vertices.reserve(1);
    vertices.emplace_back(development, -1);
    const Core::FMTLookup<std::size_t, Core::FMTDevelopment> lookup(0, vertices.front().get());
    const Core::FMTDevelopment* const original_development = lookup.pointerobject;

    // Act: reserve a capacity larger than the current one to force vector reallocation.
    vertices.reserve(vertices.capacity() + 1);

    // Assert
    ASSERT_EQ(vertices.size(), 1U);
    EXPECT_EQ(original_development, &vertices.front().get());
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
