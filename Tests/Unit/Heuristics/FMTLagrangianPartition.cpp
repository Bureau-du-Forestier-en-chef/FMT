/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTLagrangianPartition.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

// Heuristics::FMTLagrangianPartition: the split of a MIP into its continuous part, its integer part and the rows between
// both. The rows are given as the CSR arrays of a CoinPackedMatrix by row, so that no solver is involved.

namespace
{
    // Columns 0 and 2 are continuous, columns 1 and 3 are integer.
    const std::vector<bool> MIXED_COLUMNS({ false, true, false, true });

    // Row 0 holds {0, 2}, row 1 holds {1, 3}, row 2 holds {0, 1} and row 3 holds {2, 3}.
    const std::vector<int> ROW_STARTS({ 0, 2, 4, 6 });
    const std::vector<int> ROW_LENGTHS({ 2, 2, 2, 2 });
    const std::vector<int> COLUMN_INDICES({ 0, 2, 1, 3, 0, 1, 2, 3 });
}

TEST(FMTLagrangianPartition, GivenMixedColumnsAndRowsWhenConstructedThenSplitsTheColumns)
{
    // Arrange / Act
    const Heuristics::FMTLagrangianPartition partition(MIXED_COLUMNS, 4, ROW_STARTS.data(), ROW_LENGTHS.data(), COLUMN_INDICES.data());

    // Assert
    EXPECT_EQ(partition.getContinuousColumns(), std::vector<int>({ 0, 2 }));
    EXPECT_EQ(partition.getIntegerColumns(), std::vector<int>({ 1, 3 }));
}

TEST(FMTLagrangianPartition, GivenMixedColumnsAndRowsWhenConstructedThenSplitsTheRows)
{
    // Arrange / Act
    const Heuristics::FMTLagrangianPartition partition(MIXED_COLUMNS, 4, ROW_STARTS.data(), ROW_LENGTHS.data(), COLUMN_INDICES.data());

    // Assert
    EXPECT_EQ(partition.getContinuousRows(), std::vector<int>({ 0 }));
    EXPECT_EQ(partition.getIntegerRows(), std::vector<int>({ 1 }));
    EXPECT_EQ(partition.getLinkingRows(), std::vector<int>({ 2, 3 }));
    EXPECT_TRUE(partition.isDecomposable());
}

TEST(FMTLagrangianPartition, GivenMixedColumnsWhenGetPositionInSubproblemThenReturnsThePositionAmongItsKind)
{
    // Arrange
    const Heuristics::FMTLagrangianPartition partition(MIXED_COLUMNS, 4, ROW_STARTS.data(), ROW_LENGTHS.data(), COLUMN_INDICES.data());

    // Act / Assert
    EXPECT_EQ(partition.getPositionInSubproblem(0), 0);
    EXPECT_EQ(partition.getPositionInSubproblem(1), 0);
    EXPECT_EQ(partition.getPositionInSubproblem(2), 1);
    EXPECT_EQ(partition.getPositionInSubproblem(3), 1);
}

TEST(FMTLagrangianPartition, GivenAnEmptyRowWhenConstructedThenTreatsItAsAContinuousRow)
{
    // Arrange
    const std::vector<int> starts({ 0, 0 });
    const std::vector<int> lengths({ 0, 2 });
    const std::vector<int> columns({ 0, 1 });

    // Act
    const Heuristics::FMTLagrangianPartition partition(MIXED_COLUMNS, 2, starts.data(), lengths.data(), columns.data());

    // Assert
    EXPECT_EQ(partition.getContinuousRows(), std::vector<int>({ 0 }));
    EXPECT_EQ(partition.getLinkingRows(), std::vector<int>({ 1 }));
}

TEST(FMTLagrangianPartition, GivenRowsWithGapsInTheirStorageWhenConstructedThenReadsEachRowFromItsOwnStart)
{
    // Arrange: the 7 and 9 are storage left over after the rows, outside their lengths, and must not be read.
    const std::vector<int> starts({ 0, 3 });
    const std::vector<int> lengths({ 2, 1 });
    const std::vector<int> columns({ 1, 3, 7, 0, 9 });
    const std::vector<bool> flags({ false, true, false, true });

    // Act
    const Heuristics::FMTLagrangianPartition partition(flags, 2, starts.data(), lengths.data(), columns.data());

    // Assert
    EXPECT_EQ(partition.getIntegerRows(), std::vector<int>({ 0 }));
    EXPECT_EQ(partition.getContinuousRows(), std::vector<int>({ 1 }));
}

TEST(FMTLagrangianPartition, GivenOnlyContinuousColumnsWhenConstructedThenIsNotDecomposable)
{
    // Arrange
    const std::vector<bool> flags({ false, false });
    const std::vector<int> starts({ 0 });
    const std::vector<int> lengths({ 2 });
    const std::vector<int> columns({ 0, 1 });

    // Act
    const Heuristics::FMTLagrangianPartition partition(flags, 1, starts.data(), lengths.data(), columns.data());

    // Assert
    EXPECT_FALSE(partition.isDecomposable());
    EXPECT_TRUE(partition.getIntegerColumns().empty());
}

TEST(FMTLagrangianPartition, GivenNoLinkingRowWhenConstructedThenIsNotDecomposable)
{
    // Arrange
    const std::vector<int> starts({ 0, 1 });
    const std::vector<int> lengths({ 1, 1 });
    const std::vector<int> columns({ 0, 1 });

    // Act
    const Heuristics::FMTLagrangianPartition partition(MIXED_COLUMNS, 2, starts.data(), lengths.data(), columns.data());

    // Assert
    EXPECT_TRUE(partition.getLinkingRows().empty());
    EXPECT_FALSE(partition.isDecomposable());
}

TEST(FMTLagrangianPartition, GivenAColumnOutsideTheColumnsWhenConstructedThenThrowsOutOfRange)
{
    // Arrange
    const std::vector<int> starts({ 0 });
    const std::vector<int> lengths({ 1 });
    const std::vector<int> columns({ 4 });

    // Act / Assert
    EXPECT_THROW(Heuristics::FMTLagrangianPartition(MIXED_COLUMNS, 1, starts.data(), lengths.data(), columns.data()), std::out_of_range);
}

TEST(FMTLagrangianPartition, GivenAnUnknownColumnWhenGetPositionInSubproblemThenThrowsOutOfRange)
{
    // Arrange
    const Heuristics::FMTLagrangianPartition partition(MIXED_COLUMNS, 4, ROW_STARTS.data(), ROW_LENGTHS.data(), COLUMN_INDICES.data());

    // Act / Assert
    EXPECT_THROW(partition.getPositionInSubproblem(4), std::out_of_range);
    EXPECT_THROW(partition.getPositionInSubproblem(-1), std::out_of_range);
}

TEST(FMTLagrangianPartition, GivenADefaultConstructedPartitionWhenQueriedThenIsEmptyAndNotDecomposable)
{
    // Arrange / Act
    const Heuristics::FMTLagrangianPartition partition;

    // Assert
    EXPECT_TRUE(partition.getContinuousColumns().empty());
    EXPECT_TRUE(partition.getLinkingRows().empty());
    EXPECT_FALSE(partition.isDecomposable());
}
