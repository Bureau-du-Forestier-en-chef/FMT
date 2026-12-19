/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifdef FMTWITHOSI
    #include "FMTLpSolver.h"
    #include "FMTsolverinterface.h"
#endif

#include <gtest/gtest.h>

#include <limits>

// Models::FMTLpSolver::isInteger with the real solver of the build, MOSEK when FMT is built with it, CLP otherwise. The problem
// is built in code: the column 0 is continuous and the column 1 is integer.

#ifdef FMTWITHOSI
namespace
{
    Models::FMTLpSolver getSolverWithOneContinuousAndOneIntegerColumn()
    {
        #ifdef FMTWITHMOSEK
            Models::FMTLpSolver solver(Models::FMTSolverInterface::MOSEK, "", "", "");
        #else
            Models::FMTLpSolver solver(Models::FMTSolverInterface::CLP, "", "", "");
        #endif
        solver.addCol(0, nullptr, nullptr, 0.0, (std::numeric_limits<double>::max)(), 1.0);
        solver.addCol(0, nullptr, nullptr, 0.0, 1.0, 1.0);
        solver.setInteger(1);
        return solver;
    }
}

TEST(FMTLpSolver, GivenAnIntegerColumnWhenIsIntegerThenReturnsTrue)
{
    // Arrange
    const Models::FMTLpSolver solver = getSolverWithOneContinuousAndOneIntegerColumn();

    // Act / Assert
    EXPECT_TRUE(solver.isInteger(1));
}

TEST(FMTLpSolver, GivenAContinuousColumnWhenIsIntegerThenReturnsFalse)
{
    // Arrange
    const Models::FMTLpSolver solver = getSolverWithOneContinuousAndOneIntegerColumn();

    // Act / Assert
    EXPECT_FALSE(solver.isInteger(0));
}
#endif
