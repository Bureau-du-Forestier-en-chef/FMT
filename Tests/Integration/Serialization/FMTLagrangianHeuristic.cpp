/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifdef FMTWITHOSI
    #include "CoupledProblem.h"
    #include "PickleArchive.h"
    #include "FMTLagrangianHeuristic.h"
    #include "FMTLpSolver.h"
#endif

#include <gtest/gtest.h>

#include <vector>

// Heuristics::FMTLagrangianHeuristic through the archive of the pickle of Python, with the real solver of the build: the
// parameters, the given primal objective and the results of the heuristic, on the problem of
// Tests/Integration/Heuristics/CoupledProblem.h, whose maximization has the optimum 33. The solver of a heuristic does not
// pickle the sense of its objective (defect 31, #414 of Tests/ETAT.md): the heuristic saves it itself.

#ifdef FMTWITHOSI
namespace
{
    const unsigned int ITERATIONS = 60;
}

TEST(FMTLagrangianHeuristic, GivenAComputedMaximizationWhenPickledThenUnpicklesTheBoundsAndTheSolution)
{
    // Arrange
    if (!Testing::canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = Testing::getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);
    heuristic.computeDualBound();

    // Act
    const Heuristics::FMTLagrangianHeuristic unpickled = Testing::pickleAndUnpickle(heuristic);

    // Assert
    ASSERT_TRUE(heuristic.hasPrimalSolution());
    EXPECT_TRUE(unpickled.hasDualBound());
    EXPECT_DOUBLE_EQ(unpickled.getBestDualBound(), heuristic.getBestDualBound());
    EXPECT_TRUE(unpickled.hasPrimalObjective());
    EXPECT_DOUBLE_EQ(unpickled.getPrimalObjective(), heuristic.getPrimalObjective());
    EXPECT_EQ(unpickled.getBestSolution(), heuristic.getBestSolution());
    EXPECT_EQ(unpickled.getIterations(), heuristic.getIterations());
}

TEST(FMTLagrangianHeuristic, GivenAMaximizationWhenPickledThenKeepsTheSenseOfTheObjective)
{
    // Arrange
    Models::FMTLpSolver solver = Testing::getCoupledProblem(-1.0);
    const Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    const Heuristics::FMTLagrangianHeuristic unpickled = Testing::pickleAndUnpickle(heuristic);

    // Assert
    EXPECT_DOUBLE_EQ(unpickled.getObjSense(), -1.0);
}

TEST(FMTLagrangianHeuristic, GivenAnUnpickledHeuristicWhenComputeDualBoundThenGivesTheSameResultAsTheOriginal)
{
    // Arrange: pickled before any computation, as a worker of a pool receives it.
    if (!Testing::canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = Testing::getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);
    Heuristics::FMTLagrangianHeuristic unpickled = Testing::pickleAndUnpickle(heuristic);

    // Act
    heuristic.computeDualBound();
    unpickled.computeDualBound();

    // Assert
    EXPECT_DOUBLE_EQ(unpickled.getBestDualBound(), heuristic.getBestDualBound());
    EXPECT_DOUBLE_EQ(unpickled.getPrimalObjective(), heuristic.getPrimalObjective());
    EXPECT_EQ(unpickled.getBestSolution(), heuristic.getBestSolution());
}

TEST(FMTLagrangianHeuristic, GivenParametersAndAGivenPrimalObjectiveWhenPickledThenUnpicklesThem)
{
    // Arrange: 3 iterations at most, no recovery, concurrency asked, and a primal objective that no solution beats.
    if (!Testing::canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = Testing::getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, 3);
    heuristic.setRecoveryPeriod(0);
    heuristic.setConcurrent(true);
    heuristic.setPrimalObjective(Testing::COUPLED_OPTIMUM + 1.0);

    // Act
    Heuristics::FMTLagrangianHeuristic unpickled = Testing::pickleAndUnpickle(heuristic);
    unpickled.computeDualBound();

    // Assert
    EXPECT_TRUE(unpickled.isConcurrent());
    EXPECT_LE(unpickled.getIterations(), 3u);
    EXPECT_FALSE(unpickled.hasPrimalSolution());
    EXPECT_DOUBLE_EQ(unpickled.getPrimalObjective(), Testing::COUPLED_OPTIMUM + 1.0);
}
#endif
