/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/
#ifndef FMT_SOLVER_INTERFACE_H_INCLUDED
#define FMT_SOLVER_INTERFACE_H_INCLUDED

#ifdef FMT_WITH_OSI

namespace Models
{ 
    
    // DocString: FMTSolverInterface
    /**
    @brief Enumerator used to specify the solver to use when solving the FMTLpModel.
    */
	enum class FMTSolverInterface
	{
		CLP = 1,/**< Coin-or linear programming solver : https://github.com/coin-or/Clp */
		MOSEK = 2,/**< MOSEK optimization software : https://www.mosek.com */
		GLPK = 3,
		CPLEX = 4,/**< IBM CPLEX Optimizer : https://www.ibm.com/analytics/cplex-optimizer */
		GUROBI = 5,/**< Gurobi optimizer : https://www.gurobi.com/ */
		// Keep the solver identifiers stable across builds. HIGHS is only
		// available when FMT_WITH_HIGHS is enabled.
		HIGHS = 6,/**< HiGHS linear programming solver : https://highs.dev/ */
		COUNT = 7
	};

}

#endif
#endif 