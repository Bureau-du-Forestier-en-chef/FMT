/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifdef FMTWITHOSI
<<<<<<< ours
=======
    #include "CoupledProblem.h"
>>>>>>> theirs
    #include "FMTLagrangianHeuristic.h"
    #include "FMTLpSolver.h"
    #include "FMTsolverinterface.h"
#endif

#include <gtest/gtest.h>

#include <cmath>
<<<<<<< ours
#include <limits>
#include <vector>

// Heuristics::FMTLagrangianHeuristic with the real solver of the build: the dual bound of a Lagrangian relaxation of the big-M rows.
// The problem is built in code. Three sites k = 0, 1, 2 give a profit per unit of flow y_k and cost a fixed price when they are
// opened (z_k = 1); the flow of a site needs the site to be open (big-M row y_k <= 6 z_k), the sites share a capacity of 10
// and the sites 0 and 1 cannot be both opened:
//     maximize 4 y0 + 3 y1 + 5 y2 - 6 z0 - 4 z1 - 7 z2
//     subject to y0 + y1 + y2 <= 10, z0 + z1 <= 1, y_k - 6 z_k <= 0, y >= 0, z binary.
// Opening the sites 0 and 2 is the optimum: y2 = 6 and y0 = 4 give 30 + 16 - 13 = 33. The other choices give at most 31, and the
// linear relaxation gives 35. The columns are y0, y1, y2, z0, z1, z2. The dual bound of the minimization of the opposite
// objective is the opposite of the one above.
// The primal recovery fixes the sites that the integer subproblem opens and solves the flows that remain. With a minimum total flow
// of 1 the first attempts, which open no site, are infeasible.
=======
#include <vector>

// Heuristics::FMTLagrangianHeuristic with the real solver of the build: the dual bound, the primal recovery and the concurrent solve of a
// Lagrangian relaxation of the big-M rows, on the problem of CoupledProblem.h, whose optimum is 33 and whose linear relaxation gives 35.
// The dual bound of the minimization of the opposite objective is the opposite of the one of the maximization.
>>>>>>> theirs

#ifdef FMTWITHOSI
namespace
{
<<<<<<< ours
    const double TOLERANCE = 1e-6;
    const double NO_UPPER_BOUND = (std::numeric_limits<double>::max)();
    const double NO_LOWER_BOUND = -(std::numeric_limits<double>::max)();
    const double OPTIMUM = 33.0;
    const double WEAKEST_USEFUL_BOUND = 38.0;
    const unsigned int ITERATIONS = 60;
    const std::vector<int> INTEGER_COLUMNS({ 3, 4, 5 });

    // MOSEK, then HiGHS, when the build has them: CLP does not branch and bound.
    Models::FMTSolverInterface getSolverInterface()
    {
        #ifdef FMTWITHMOSEK
            return Models::FMTSolverInterface::MOSEK;
        #elif defined(FMTWITHHIGHS)
            return Models::FMTSolverInterface::HIGHS;
        #else
            return Models::FMTSolverInterface::CLP;
        #endif
    }

    Models::FMTLpSolver getEmptySolver()
    {
        return Models::FMTLpSolver(getSolverInterface(), "", "", "");
    }

    // The integer subproblem is solved by branch and bound: tell if the solver of the build does it.
    bool canBranchAndBound()
    {
        static const bool CAN = []()
        {
            try
            {
                Models::FMTLpSolver solver = getEmptySolver();
                solver.addCol(0, nullptr, nullptr, 0.0, 1.0, -1.0);
                solver.setInteger(0);
                solver.branchAndBound();
                return solver.isProvenOptimal();
            }
            catch (...)
            {
                return false;
            }
        }();
        return CAN;
    }

    void addRowWithTwoColumns(Models::FMTLpSolver& p_solver, int p_first, double p_firstElement, int p_second, double p_secondElement, double p_upper)
    {
        const std::vector<int> columns({ p_first, p_second });
        const std::vector<double> elements({ p_firstElement, p_secondElement });
        p_solver.addRow(2, columns.data(), elements.data(), NO_LOWER_BOUND, p_upper);
    }

    // The columns of the problem above, the objective being p_objectiveSign times the profit to maximize.
    void addColumns(Models::FMTLpSolver& p_solver, double p_objectiveSign)
    {
        const std::vector<double> profits({ 4.0, 3.0, 5.0 });
        const std::vector<double> fixedCosts({ 6.0, 4.0, 7.0 });
        for (const double profit : profits)
        {
            p_solver.addCol(0, nullptr, nullptr, 0.0, NO_UPPER_BOUND, p_objectiveSign * profit);
        }
        for (const double fixedCost : fixedCosts)
        {
            p_solver.addCol(0, nullptr, nullptr, 0.0, 1.0, -p_objectiveSign * fixedCost);
        }
        p_solver.setInteger(INTEGER_COLUMNS.data(), 3);
    }

    void addCapacityAndAdjacencyRows(Models::FMTLpSolver& p_solver)
    {
        const std::vector<int> flows({ 0, 1, 2 });
        const std::vector<double> ones({ 1.0, 1.0, 1.0 });
        p_solver.addRow(3, flows.data(), ones.data(), NO_LOWER_BOUND, 10.0);
        addRowWithTwoColumns(p_solver, 3, 1.0, 4, 1.0, 1.0);
    }

    void addBigMRows(Models::FMTLpSolver& p_solver)
    {
        for (int site = 0; site < 3; ++site)
        {
            addRowWithTwoColumns(p_solver, site, 1.0, 3 + site, -6.0, 0.0);
        }
    }

    // The total flow must reach 1: a continuous row that no closed site can serve.
    void addMinimumFlowRow(Models::FMTLpSolver& p_solver)
    {
        const std::vector<int> flows({ 0, 1, 2 });
        const std::vector<double> ones({ 1.0, 1.0, 1.0 });
        p_solver.addRow(3, flows.data(), ones.data(), 1.0, NO_UPPER_BOUND);
    }

    // The maximization when p_sense is -1, the minimization of the opposite objective when it is 1.
    Models::FMTLpSolver getCoupledProblem(double p_sense, bool p_withMinimumFlow = false)
    {
        Models::FMTLpSolver solver = getEmptySolver();
        addColumns(solver, p_sense < 0.0 ? 1.0 : -1.0);
        addCapacityAndAdjacencyRows(solver);
        addBigMRows(solver);
        if (p_withMinimumFlow)
        {
            addMinimumFlowRow(solver);
        }
        solver.setObjSense(p_sense);
        return solver;
    }

    // Check the solution against every row of the problem above, by hand.
    bool isFeasible(const std::vector<double>& p_solution)
    {
        if (p_solution.size() != 6)
        {
            return false;
        }
        bool feasible = p_solution[0] + p_solution[1] + p_solution[2] <= 10.0 + TOLERANCE;
        feasible = feasible && p_solution[3] + p_solution[4] <= 1.0 + TOLERANCE;
        for (int site = 0; site < 3; ++site)
        {
            const double opened = p_solution[static_cast<std::size_t>(3 + site)];
            feasible = feasible && p_solution[static_cast<std::size_t>(site)] >= -TOLERANCE;
            feasible = feasible && (std::abs(opened) < TOLERANCE || std::abs(opened - 1.0) < TOLERANCE);
            feasible = feasible && p_solution[static_cast<std::size_t>(site)] <= 6.0 * opened + TOLERANCE;
        }
        return feasible;
    }
=======
    const double TOLERANCE = Testing::COUPLED_TOLERANCE;
    const double OPTIMUM = Testing::COUPLED_OPTIMUM;
    const double WEAKEST_USEFUL_BOUND = 38.0;
    const unsigned int ITERATIONS = 60;

    using Testing::addCapacityAndAdjacencyRows;
    using Testing::addColumns;
    using Testing::addRowWithTwoColumns;
    using Testing::canBranchAndBound;
    using Testing::getCoupledProblem;
    using Testing::getEmptySolver;
    using Testing::isCoupledSolutionFeasible;
>>>>>>> theirs
}

TEST(FMTLagrangianHeuristic, GivenAMaximizationWhenComputeDualBoundThenTheBoundIsNotBelowTheOptimum)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    const bool computed = heuristic.computeDualBound();

    // Assert: a dual bound of a maximization is valid when it is not below the optimum, and useful when it stays near the
    // linear relaxation, 35.
    ASSERT_TRUE(computed);
    EXPECT_TRUE(heuristic.hasDualBound());
    EXPECT_GE(heuristic.getBestDualBound(), OPTIMUM - TOLERANCE);
    EXPECT_LE(heuristic.getBestDualBound(), WEAKEST_USEFUL_BOUND);
}

TEST(FMTLagrangianHeuristic, GivenAMinimizationWhenComputeDualBoundThenTheBoundIsNotAboveTheOptimum)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    const bool computed = heuristic.computeDualBound();

    // Assert
    ASSERT_TRUE(computed);
    EXPECT_LE(heuristic.getBestDualBound(), -OPTIMUM + TOLERANCE);
    EXPECT_GE(heuristic.getBestDualBound(), -WEAKEST_USEFUL_BOUND);
}

TEST(FMTLagrangianHeuristic, GivenThePrimalObjectiveOfTheOptimumWhenComputeDualBoundThenReportsASmallGap)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);
    heuristic.setPrimalObjective(OPTIMUM);

    // Act
    heuristic.computeDualBound();

    // Assert: the bound is within (38 - 33) / 33 = 15 percent of the optimum.
    EXPECT_GE(heuristic.getRelativeGapPercent(), 0.0);
    EXPECT_LE(heuristic.getRelativeGapPercent(), 15.0);
}

TEST(FMTLagrangianHeuristic, GivenAMaximizationWhenComputeDualBoundThenRecoversTheOptimalFeasibleSolution)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    heuristic.computeDualBound();

    // Assert: the solution opens the sites 0 and 2, and the primal objective never exceeds the dual bound of a maximization.
    ASSERT_TRUE(heuristic.hasPrimalSolution());
<<<<<<< ours
    EXPECT_TRUE(isFeasible(heuristic.getBestSolution()));
=======
    EXPECT_TRUE(isCoupledSolutionFeasible(heuristic.getBestSolution()));
>>>>>>> theirs
    EXPECT_NEAR(heuristic.getPrimalObjective(), OPTIMUM, TOLERANCE);
    EXPECT_LE(heuristic.getPrimalObjective(), heuristic.getBestDualBound() + TOLERANCE);
}

TEST(FMTLagrangianHeuristic, GivenAMinimizationWhenComputeDualBoundThenRecoversTheOppositeOptimum)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    heuristic.computeDualBound();

    // Assert: the primal objective of a minimization never falls below its dual bound.
    ASSERT_TRUE(heuristic.hasPrimalSolution());
<<<<<<< ours
    EXPECT_TRUE(isFeasible(heuristic.getBestSolution()));
=======
    EXPECT_TRUE(isCoupledSolutionFeasible(heuristic.getBestSolution()));
>>>>>>> theirs
    EXPECT_NEAR(heuristic.getPrimalObjective(), -OPTIMUM, TOLERANCE);
    EXPECT_GE(heuristic.getPrimalObjective(), heuristic.getBestDualBound() - TOLERANCE);
}

TEST(FMTLagrangianHeuristic, GivenAnInfeasibleFirstRecoveryWhenComputeDualBoundThenRecoversOnceASiteIsOpened)
{
    // Arrange: with null multipliers no site opens, so the minimum flow cannot be served at the first iteration.
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0, true);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    heuristic.computeDualBound();

    // Assert
    ASSERT_TRUE(heuristic.hasPrimalSolution());
<<<<<<< ours
    EXPECT_TRUE(isFeasible(heuristic.getBestSolution()));
=======
    EXPECT_TRUE(isCoupledSolutionFeasible(heuristic.getBestSolution()));
>>>>>>> theirs
    EXPECT_NEAR(heuristic.getPrimalObjective(), OPTIMUM, TOLERANCE);
}

TEST(FMTLagrangianHeuristic, GivenTheRecoveryTurnedOffWhenComputeDualBoundThenFindsNoSolution)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);
    heuristic.setRecoveryPeriod(0);

    // Act
    const bool solved = heuristic.branchNBoundSolve();

    // Assert
    EXPECT_FALSE(solved);
    EXPECT_FALSE(heuristic.hasPrimalSolution());
    EXPECT_FALSE(heuristic.hasPrimalObjective());
    EXPECT_TRUE(heuristic.hasDualBound());
}

TEST(FMTLagrangianHeuristic, GivenAPrimalObjectiveBetterThanAnyFeasibleSolutionWhenComputeDualBoundThenKeepsIt)
{
    // Arrange: 34 exceeds the optimum, 33, of the maximization: no recovered solution can beat it.
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);
    heuristic.setPrimalObjective(OPTIMUM + 1.0);

    // Act
    heuristic.computeDualBound();

    // Assert
    EXPECT_FALSE(heuristic.hasPrimalSolution());
    EXPECT_DOUBLE_EQ(heuristic.getPrimalObjective(), OPTIMUM + 1.0);
}

TEST(FMTLagrangianHeuristic, GivenARecoveredSolutionWhenBranchNBoundSolveThenReturnsTrueAndSetsTheColumnSolution)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    const bool solved = heuristic.branchNBoundSolve();

    // Assert
    ASSERT_TRUE(solved);
    const std::vector<double>& best = heuristic.getBestSolution();
    ASSERT_EQ(best.size(), 6u);
    for (std::size_t column = 0; column < best.size(); ++column)
    {
        EXPECT_NEAR(heuristic.getColSolution()[column], best[column], TOLERANCE);
    }
}

TEST(FMTLagrangianHeuristic, GivenConcurrentSubproblemsWhenComputeDualBoundThenGivesTheSameResultAsSequentialOnes)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver sequentialSolver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic sequential(sequentialSolver, 0, true, ITERATIONS);
    Models::FMTLpSolver concurrentSolver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic concurrent(concurrentSolver, 0, true, ITERATIONS);
    concurrent.setConcurrent(true);
    ASSERT_TRUE(concurrent.isConcurrent());

    // Act
    sequential.computeDualBound();
    concurrent.computeDualBound();

    // Assert
    EXPECT_DOUBLE_EQ(concurrent.getBestDualBound(), sequential.getBestDualBound());
    EXPECT_DOUBLE_EQ(concurrent.getPrimalObjective(), sequential.getPrimalObjective());
    EXPECT_EQ(concurrent.getIterations(), sequential.getIterations());
    EXPECT_EQ(concurrent.getBestSolution(), sequential.getBestSolution());
}

TEST(FMTLagrangianHeuristic, GivenConcurrentSubproblemsWhenComputeDualBoundRepeatedlyThenAlwaysGivesTheSameBound)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);
    heuristic.setConcurrent(true);
    heuristic.computeDualBound();
    const double firstBound = heuristic.getBestDualBound();

    // Act / Assert
    for (int run = 0; run < 10; ++run)
    {
        heuristic.computeDualBound();
        EXPECT_DOUBLE_EQ(heuristic.getBestDualBound(), firstBound);
    }
}

TEST(FMTLagrangianHeuristic, GivenNoRequestWhenIsConcurrentThenIsFalse)
{
    // Arrange
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    const Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act / Assert
    EXPECT_FALSE(heuristic.isConcurrent());
}

TEST(FMTLagrangianHeuristic, GivenAThreadSafeSolverWhenSetConcurrentThenIsConcurrent)
{
    // Arrange: the solver of the build, MOSEK, HiGHS or CLP, is thread safe.
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    heuristic.setConcurrent(true);

    // Assert
    EXPECT_TRUE(heuristic.isConcurrent());
}

TEST(FMTLagrangianHeuristic, GivenSolversWhenIsThreadSafeThenOnlyTheKnownThreadSafeOnesAre)
{
    // Arrange / Act / Assert
    EXPECT_TRUE(Heuristics::FMTLagrangianHeuristic::isThreadSafe(Models::FMTSolverInterface::CLP));
    EXPECT_TRUE(Heuristics::FMTLagrangianHeuristic::isThreadSafe(Models::FMTSolverInterface::MOSEK));
    EXPECT_FALSE(Heuristics::FMTLagrangianHeuristic::isThreadSafe(Models::FMTSolverInterface::GLPK));
    EXPECT_FALSE(Heuristics::FMTLagrangianHeuristic::isThreadSafe(Models::FMTSolverInterface::CPLEX));
    EXPECT_FALSE(Heuristics::FMTLagrangianHeuristic::isThreadSafe(Models::FMTSolverInterface::GUROBI));
    #ifdef FMTWITHHIGHS
        EXPECT_TRUE(Heuristics::FMTLagrangianHeuristic::isThreadSafe(Models::FMTSolverInterface::HIGHS));
    #endif
}

TEST(FMTLagrangianHeuristic, GivenNoPrimalObjectiveWhenGetRelativeGapPercentThenIsInfinite)
{
    // Arrange
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    const Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act / Assert
    EXPECT_TRUE(std::isinf(heuristic.getRelativeGapPercent()));
}

TEST(FMTLagrangianHeuristic, GivenAnIterationBudgetWhenComputeDualBoundThenStopsWithinTheBudget)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, 3);

    // Act
    heuristic.computeDualBound();

    // Assert
    EXPECT_GE(heuristic.getIterations(), 1u);
    EXPECT_LE(heuristic.getIterations(), 3u);
}

TEST(FMTLagrangianHeuristic, GivenNoIterationAllowedWhenComputeDualBoundThenReturnsFalseAndHasNoDualBound)
{
    // Arrange
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, 0);

    // Act
    const bool computed = heuristic.computeDualBound();

    // Assert: the infinity that bounds nothing, +infinity for a maximization.
    EXPECT_FALSE(computed);
    EXPECT_FALSE(heuristic.hasDualBound());
    EXPECT_TRUE(std::isinf(heuristic.getBestDualBound()));
    EXPECT_GT(heuristic.getBestDualBound(), 0.0);
}

TEST(FMTLagrangianHeuristic, GivenTheSameProblemWhenComputeDualBoundTwiceThenGivesTheSameBound)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);
    heuristic.computeDualBound();
    const double firstBound = heuristic.getBestDualBound();

    // Act
    heuristic.computeDualBound();

    // Assert
    EXPECT_DOUBLE_EQ(heuristic.getBestDualBound(), firstBound);
}

TEST(FMTLagrangianHeuristic, GivenACopiedSolverWhenComputeDualBoundThenLeavesTheBaseSolverUntouched)
{
    // Arrange
    if (!canBranchAndBound()) { GTEST_SKIP() << "The solver of this build cannot branch and bound"; }
    Models::FMTLpSolver solver = getCoupledProblem(-1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act
    heuristic.computeDualBound();

    // Assert
    EXPECT_EQ(solver.getNumCols(), 6);
    EXPECT_EQ(solver.getNumRows(), 5);
    EXPECT_DOUBLE_EQ(solver.getObjSense(), -1.0);
}

TEST(FMTLagrangianHeuristic, GivenNoIntegerColumnWhenComputeDualBoundThenThrows)
{
    // Arrange
    Models::FMTLpSolver solver = getEmptySolver();
    solver.addCol(0, nullptr, nullptr, 0.0, 1.0, 1.0);
    solver.addCol(0, nullptr, nullptr, 0.0, 1.0, 1.0);
    addRowWithTwoColumns(solver, 0, 1.0, 1, 1.0, 1.0);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act / Assert
    EXPECT_ANY_THROW(heuristic.computeDualBound());
}

TEST(FMTLagrangianHeuristic, GivenNoLinkingRowWhenComputeDualBoundThenThrows)
{
    // Arrange: the continuous and the integer columns share no row.
    Models::FMTLpSolver solver = getEmptySolver();
    addColumns(solver, 1.0);
    addCapacityAndAdjacencyRows(solver);
    Heuristics::FMTLagrangianHeuristic heuristic(solver, 0, true, ITERATIONS);

    // Act / Assert
    EXPECT_ANY_THROW(heuristic.computeDualBound());
}
#endif
