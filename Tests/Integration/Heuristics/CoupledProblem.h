/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef COUPLEDPROBLEM_H_INCLUDED
#define COUPLEDPROBLEM_H_INCLUDED

#ifdef FMTWITHOSI

#include "FMTLpSolver.h"
#include "FMTsolverinterface.h"

#include <cmath>
#include <cstddef>
#include <limits>
#include <vector>

// The problem of the tests of the Lagrangian relaxation, with the solver of the build: a MIP whose continuous and integer columns
// are linked by big-M rows. Three sites k = 0, 1, 2 give a profit per unit of flow y_k and cost a fixed price when they are
// opened (z_k = 1); the flow of a site needs the site to be open (big-M row y_k <= 6 z_k), the sites share a capacity of 10
// and the sites 0 and 1 cannot be both opened:
//     maximize 4 y0 + 3 y1 + 5 y2 - 6 z0 - 4 z1 - 7 z2
//     subject to y0 + y1 + y2 <= 10, z0 + z1 <= 1, y_k - 6 z_k <= 0, y >= 0, z binary.
// Opening the sites 0 and 2 is the optimum: y2 = 6 and y0 = 4 give 30 + 16 - 13 = 33. The other choices give at most 31, and the
// linear relaxation gives 35. The columns are y0, y1, y2, z0, z1, z2. The minimization of the opposite objective has the
// opposite optimum.

namespace Testing
{
    const double COUPLED_OPTIMUM = 33.0;
    const double COUPLED_TOLERANCE = 1e-6;
    const double NO_UPPER_BOUND = (std::numeric_limits<double>::max)();
    const double NO_LOWER_BOUND = -(std::numeric_limits<double>::max)();
    const std::vector<int> INTEGER_COLUMNS({ 3, 4, 5 });

    // MOSEK, then HiGHS, when the build has them, else CLP. The tests skip themselves when that solver cannot branch and bound.
    inline Models::FMTSolverInterface getSolverInterface()
    {
        #ifdef FMTWITHMOSEK
            return Models::FMTSolverInterface::MOSEK;
        #elif defined(FMTWITHHIGHS)
            return Models::FMTSolverInterface::HIGHS;
        #else
            return Models::FMTSolverInterface::CLP;
        #endif
    }

    inline Models::FMTLpSolver getEmptySolver()
    {
        return Models::FMTLpSolver(getSolverInterface(), "", "", "");
    }

    // The integer subproblem is solved by branch and bound: tell if the solver of the build does it.
    inline bool canBranchAndBound()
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

    inline void addRowWithTwoColumns(Models::FMTLpSolver& p_solver, int p_first, double p_firstElement, int p_second, double p_secondElement, double p_upper)
    {
        const std::vector<int> columns({ p_first, p_second });
        const std::vector<double> elements({ p_firstElement, p_secondElement });
        p_solver.addRow(2, columns.data(), elements.data(), NO_LOWER_BOUND, p_upper);
    }

    // The columns of the problem above, the objective being p_objectiveSign times the profit to maximize.
    inline void addColumns(Models::FMTLpSolver& p_solver, double p_objectiveSign)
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

    inline void addCapacityAndAdjacencyRows(Models::FMTLpSolver& p_solver)
    {
        const std::vector<int> flows({ 0, 1, 2 });
        const std::vector<double> ones({ 1.0, 1.0, 1.0 });
        p_solver.addRow(3, flows.data(), ones.data(), NO_LOWER_BOUND, 10.0);
        addRowWithTwoColumns(p_solver, 3, 1.0, 4, 1.0, 1.0);
    }

    inline void addBigMRows(Models::FMTLpSolver& p_solver)
    {
        for (int site = 0; site < 3; ++site)
        {
            addRowWithTwoColumns(p_solver, site, 1.0, 3 + site, -6.0, 0.0);
        }
    }

    // The total flow must reach 1: a continuous row that no closed site can serve.
    inline void addMinimumFlowRow(Models::FMTLpSolver& p_solver)
    {
        const std::vector<int> flows({ 0, 1, 2 });
        const std::vector<double> ones({ 1.0, 1.0, 1.0 });
        p_solver.addRow(3, flows.data(), ones.data(), 1.0, NO_UPPER_BOUND);
    }

    // The maximization when p_sense is -1, the minimization of the opposite objective when it is 1.
    inline Models::FMTLpSolver getCoupledProblem(double p_sense, bool p_withMinimumFlow = false)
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
    inline bool isCoupledSolutionFeasible(const std::vector<double>& p_solution)
    {
        if (p_solution.size() != 6)
        {
            return false;
        }
        bool feasible = p_solution[0] + p_solution[1] + p_solution[2] <= 10.0 + COUPLED_TOLERANCE;
        feasible = feasible && p_solution[3] + p_solution[4] <= 1.0 + COUPLED_TOLERANCE;
        for (int site = 0; site < 3; ++site)
        {
            const double opened = p_solution[static_cast<std::size_t>(3 + site)];
            feasible = feasible && p_solution[static_cast<std::size_t>(site)] >= -COUPLED_TOLERANCE;
            feasible = feasible && (std::abs(opened) < COUPLED_TOLERANCE || std::abs(opened - 1.0) < COUPLED_TOLERANCE);
            feasible = feasible && p_solution[static_cast<std::size_t>(site)] <= 6.0 * opened + COUPLED_TOLERANCE;
        }
        return feasible;
    }
}
#endif
#endif
