/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTLagrangianMultipliers.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

// Heuristics::FMTLagrangianMultipliers: the sides of the dualized rows, their projected subgradient, their update and the
// Polyak step. The problem is a minimization and the rows are, by index:
//     0: x0 <= 5,   1: x1 >= 2,   2: x2 = 3,   3: 1 <= x3 <= 4,   4: free.
// No solver is involved.

namespace
{
    const double TOLERANCE = 1e-12;
    const double INFINITY_BOUND = 1e20;
    const std::vector<double> ROW_LOWER({ -1e30, 2.0, 3.0, 1.0, -1e30 });
    const std::vector<double> ROW_UPPER({ 5.0, 1e30, 3.0, 4.0, 1e30 });
    const std::vector<int> ALL_ROWS({ 0, 1, 2, 3, 4 });

    Heuristics::FMTLagrangianMultipliers getMultipliers()
    {
        return Heuristics::FMTLagrangianMultipliers(ALL_ROWS, ROW_LOWER.data(), ROW_UPPER.data(), INFINITY_BOUND);
    }
}

TEST(FMTLagrangianMultipliers, GivenInequalityEqualityRangeAndFreeRowsWhenConstructedThenBuildsOneSidePerBound)
{
    // Arrange / Act
    const Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();

    // Assert: one side for rows 0, 1 and 2, two for the range row 3, none for the free row 4.
    ASSERT_EQ(multipliers.size(), 5u);
    EXPECT_EQ(multipliers.getRow(0), 0);
    EXPECT_EQ(multipliers.getRow(1), 1);
    EXPECT_EQ(multipliers.getRow(2), 2);
    EXPECT_EQ(multipliers.getRow(3), 3);
    EXPECT_EQ(multipliers.getRow(4), 3);
}

TEST(FMTLagrangianMultipliers, GivenNewMultipliersWhenGetPriceAndConstantThenAreZero)
{
    // Arrange / Act
    const Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();

    // Assert
    for (std::size_t side = 0; side < multipliers.size(); ++side)
    {
        EXPECT_DOUBLE_EQ(multipliers.getPrice(side), 0.0);
    }
    EXPECT_DOUBLE_EQ(multipliers.getConstant(), 0.0);
}

TEST(FMTLagrangianMultipliers, GivenViolatedAndSatisfiedSidesWhenGetSubgradientThenKeepsOnlyTheViolationsOfNullMultipliers)
{
    // Arrange: sides 0..4 are x0 <= 5, x1 >= 2, x2 = 3, x3 <= 4, x3 >= 1.
    const Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();
    const std::vector<double> activities({ 7.0, 1.0, 5.0, 2.0, 2.0 });

    // Act
    const std::vector<double> subgradient = multipliers.getSubgradient(activities);

    // Assert: x0 exceeds 5 by 2, x1 misses 2 by 1, x2 exceeds 3 by 2; x3 satisfies both of its sides, so its components are
    // negative and, the multipliers being null, projected to zero.
    ASSERT_EQ(subgradient.size(), 5u);
    EXPECT_NEAR(subgradient[0], 2.0, TOLERANCE);
    EXPECT_NEAR(subgradient[1], 1.0, TOLERANCE);
    EXPECT_NEAR(subgradient[2], 2.0, TOLERANCE);
    EXPECT_NEAR(subgradient[3], 0.0, TOLERANCE);
    EXPECT_NEAR(subgradient[4], 0.0, TOLERANCE);
}

TEST(FMTLagrangianMultipliers, GivenAnEqualityBelowItsValueWhenGetSubgradientThenKeepsTheNegativeComponent)
{
    // Arrange
    const Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();
    const std::vector<double> activities({ 0.0, 2.0, 1.0, 2.0, 2.0 });

    // Act
    const std::vector<double> subgradient = multipliers.getSubgradient(activities);

    // Assert: the multiplier of an equality is free, so its negative component is not projected.
    EXPECT_NEAR(subgradient[2], -2.0, TOLERANCE);
}

TEST(FMTLagrangianMultipliers, GivenAPositiveMultiplierWhenGetSubgradientThenKeepsTheNegativeComponent)
{
    // Arrange: raise the multiplier of side 0 (x0 <= 5) to 1.
    Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();
    multipliers.update({ 1.0, 0.0, 0.0, 0.0, 0.0 }, 1.0);

    // Act
    const std::vector<double> subgradient = multipliers.getSubgradient({ 3.0, 2.0, 3.0, 2.0, 2.0 });

    // Assert
    EXPECT_NEAR(subgradient[0], -2.0, TOLERANCE);
}

TEST(FMTLagrangianMultipliers, GivenASubgradientWhenUpdateThenMovesTheMultipliersAlongIt)
{
    // Arrange
    Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();

    // Act
    multipliers.update({ 2.0, 1.0, 2.0, 0.0, 0.0 }, 0.5);

    // Assert: the price of an upper or equality side is its multiplier, the price of a lower side is its opposite.
    EXPECT_NEAR(multipliers.getPrice(0), 1.0, TOLERANCE);
    EXPECT_NEAR(multipliers.getPrice(1), -0.5, TOLERANCE);
    EXPECT_NEAR(multipliers.getPrice(2), 1.0, TOLERANCE);
}

TEST(FMTLagrangianMultipliers, GivenANegativeStepWhenUpdateThenKeepsInequalityMultipliersNonNegativeButNotEqualityOnes)
{
    // Arrange
    Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();

    // Act
    multipliers.update({ -4.0, -4.0, -4.0, 0.0, 0.0 }, 1.0);

    // Assert
    EXPECT_DOUBLE_EQ(multipliers.getPrice(0), 0.0);
    EXPECT_DOUBLE_EQ(multipliers.getPrice(1), 0.0);
    EXPECT_NEAR(multipliers.getPrice(2), -4.0, TOLERANCE);
}

TEST(FMTLagrangianMultipliers, GivenUpdatedMultipliersWhenGetConstantThenIsMinusThePriceTimesTheRightHandSide)
{
    // Arrange: multipliers 1 on x0 <= 5, 2 on x1 >= 2 and 3 on x2 = 3.
    Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();
    multipliers.update({ 1.0, 2.0, 3.0, 0.0, 0.0 }, 1.0);

    // Act
    const double constant = multipliers.getConstant();

    // Assert: -(1 * 5) - (-2 * 2) - (3 * 3) = -10.
    EXPECT_NEAR(constant, -10.0, TOLERANCE);
}

TEST(FMTLagrangianMultipliers, GivenASubgradientWhenGetStepSizeThenIsThePolyakStep)
{
    // Arrange: the squared norm of (3, 4) is 25.
    const std::vector<double> subgradient({ 3.0, 4.0 });

    // Act
    const double step = Heuristics::FMTLagrangianMultipliers::getStepSize(2.0, 10.0, 0.0, subgradient);

    // Assert: 2 * (10 - 0) / 25.
    EXPECT_NEAR(step, 0.8, TOLERANCE);
}

TEST(FMTLagrangianMultipliers, GivenANullSubgradientWhenGetStepSizeThenReturnsZero)
{
    // Arrange / Act
    const double step = Heuristics::FMTLagrangianMultipliers::getStepSize(2.0, 10.0, 0.0, { 0.0, 0.0 });

    // Assert
    EXPECT_DOUBLE_EQ(step, 0.0);
}

TEST(FMTLagrangianMultipliers, GivenATargetNotAboveTheDualValueWhenGetStepSizeThenReturnsZero)
{
    // Arrange / Act
    const double step = Heuristics::FMTLagrangianMultipliers::getStepSize(2.0, 5.0, 5.0, { 1.0 });

    // Assert
    EXPECT_DOUBLE_EQ(step, 0.0);
}

TEST(FMTLagrangianMultipliers, GivenTheWrongNumberOfActivitiesWhenGetSubgradientThenThrowsInvalidArgument)
{
    // Arrange
    const Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();

    // Act / Assert
    EXPECT_THROW(multipliers.getSubgradient({ 1.0 }), std::invalid_argument);
}

TEST(FMTLagrangianMultipliers, GivenTheWrongNumberOfComponentsWhenUpdateThenThrowsInvalidArgument)
{
    // Arrange
    Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();

    // Act / Assert
    EXPECT_THROW(multipliers.update({ 1.0 }, 1.0), std::invalid_argument);
}

TEST(FMTLagrangianMultipliers, GivenAnUnknownSideWhenGetRowThenThrowsOutOfRange)
{
    // Arrange
    const Heuristics::FMTLagrangianMultipliers multipliers = getMultipliers();

    // Act / Assert
    EXPECT_THROW(multipliers.getRow(5), std::out_of_range);
}
