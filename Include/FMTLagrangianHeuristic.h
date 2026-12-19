/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef FMTLAGRANGIANHEURISTIC_H_INCLUDED
#define FMTLAGRANGIANHEURISTIC_H_INCLUDED

#ifdef FMTWITHOSI

#include "FMTLagrangianMultipliers.h"
#include "FMTLagrangianPartition.h"
#include "FMTLpHeuristic.h"

<<<<<<< ours
=======
#include <boost/serialization/base_object.hpp>
#include <boost/serialization/export.hpp>
#include <boost/serialization/nvp.hpp>
#include <boost/serialization/serialization.hpp>
#include <boost/serialization/vector.hpp>

>>>>>>> theirs
#include <cstddef>
#include <vector>

namespace Heuristics
{
	// DocString: FMTLagrangianHeuristic
	/**
	@brief Lagrangian relaxation of a MIP whose continuous and integer columns are only linked by a few rows, using any solver supported by FMT.
	@details The linking rows (the rows that hold both continuous and integer columns, such as the big-M rows of a spatial model) are
	dualized. What remains splits in two independent subproblems: a linear program on the continuous columns and a pure integer program
	on the integer columns. Both are built as FMTLpSolver and solved through it, so that the heuristic does not depend on one solver.
	A subgradient loop with a Polyak step moves the multipliers of the linking rows to tighten the dual bound.
	The linear subproblem is kept and warm started from one iteration to the next. The integer subproblem is rebuilt at every
	iteration: a solver may keep state from a previous branch and bound, such as the objective cutoff that CLP and Cbc leave
	behind, and report a later subproblem with a worse optimum as infeasible.
	Every few iterations the integer part of the integer subproblem is fixed and the linear program of the continuous columns is
	solved with the linking rows, which gives a feasible solution when it is feasible: the primal recovery. The best feasible
	solution is the target of the step size and gives the gap.
	The linear and the integer subproblems are independent: setConcurrent solves them at the same time, which gives the same
	result as solving them one after the other. It only runs with a solver whose independent instances are thread safe.
	The objective constant of the base problem is not supported.
	*/
	class FMTEXPORT FMTLagrangianHeuristic : public FMTLpHeuristic
	{
	public:
		// DocString: FMTLagrangianHeuristic(Models::FMTLpSolver&,size_t,bool,unsigned int)
		/**
		@brief Main constructor for FMTLagrangianHeuristic from an assembled FMTLpSolver.
		@param[in,out] p_baseSolver the base solver holding the coupled continuous and integer formulation.
		@param[in] p_seed the seed of the random generator.
		@param[in] p_copySolver if true the heuristic works on its own copy of the solver, else on the solver of the base solver.
		@param[in] p_maxIterations the maximum number of subgradient iterations.
		*/
		FMTLagrangianHeuristic(Models::FMTLpSolver& p_baseSolver,
			size_t p_seed = 0,
			bool p_copySolver = true,
			unsigned int p_maxIterations = 60);

		// DocString: FMTLagrangianHeuristic()
		/**
		@brief Default constructor for FMTLagrangianHeuristic.
		*/
		FMTLagrangianHeuristic() = default;

		// DocString: FMTLagrangianHeuristic::branchNBoundSolve
		/**
		@brief Run the Lagrangian relaxation with its primal recovery and give the best feasible solution found to the solver.
		@details The solution is set as the column solution of the heuristic, whose getObjValue() is not updated: use getPrimalObjective().
		@return true if a feasible solution was found.
		*/
		bool branchNBoundSolve() override;

		// DocString: FMTLagrangianHeuristic::computeDualBound
		/**
		@brief Run the subgradient loop, keep the tightest dual bound found and, unless the recovery period is zero, the best feasible solution.
		@details A new call starts again from null multipliers and from the primal objective given by setPrimalObjective, if any. The loop stops at the maximum number of iterations, when the
		subgradient is null, when the gap to the primal objective is closed, or when a subproblem is not solved to optimality.
		@return true if at least one dual bound was computed.
		@throw FMTexception if the problem has no integer column, no continuous column or no linking row.
		*/
		bool computeDualBound();

		// DocString: FMTLagrangianHeuristic::setPrimalObjective
		/**
		@brief Give the objective value of a known feasible solution, used as the target of the step size and for the gap.
		@param[in] p_objective the objective value, in the objective sense of the problem.
		*/
		void setPrimalObjective(double p_objective) noexcept;

		// DocString: FMTLagrangianHeuristic::isThreadSafe
		/**
		@brief Tell if independent instances of a solver can be used by different threads at the same time.
		@details Only the solvers known to allow it are accepted: CLP, MOSEK and HiGHS. The other solvers, GLPK among them, keep global state.
		@param[in] p_solver the solver.
		@return true if the solver is thread safe.
		*/
		static bool isThreadSafe(Models::FMTSolverInterface p_solver) noexcept;

		// DocString: FMTLagrangianHeuristic::setConcurrent
		/**
		@brief Ask to solve the linear and the integer subproblems of an iteration at the same time.
		@details The request is ignored with a solver that is not thread safe, see isConcurrent. It does not change the result.
		@param[in] p_concurrent true to ask for concurrency, false to solve the subproblems one after the other.
		*/
		void setConcurrent(bool p_concurrent) noexcept { m_concurrent = p_concurrent; }

		// DocString: FMTLagrangianHeuristic::isConcurrent
		/**
		@brief Tell if the subproblems are solved at the same time.
		@return true if setConcurrent asked for it and the solver of the heuristic is thread safe.
		*/
		bool isConcurrent() const;

		// DocString: FMTLagrangianHeuristic::setRecoveryPeriod
		/**
		@brief Set how often the primal recovery runs.
		@param[in] p_period the recovery runs at the first iteration, then every p_period iterations. Zero turns the recovery off.
		*/
		void setRecoveryPeriod(unsigned int p_period) noexcept { m_recoveryPeriod = p_period; }

		// DocString: FMTLagrangianHeuristic::hasPrimalObjective
		/**
		@brief Tell if a primal objective is known, given by setPrimalObjective or found by the recovery.
		@return true if a primal objective is available.
		*/
		bool hasPrimalObjective() const noexcept { return m_hasPrimalObjective; }

		// DocString: FMTLagrangianHeuristic::getPrimalObjective
		/**
		@brief Get the best primal objective, in the objective sense of the problem.
		@return the objective of the best feasible solution, or the infinity that is the worst objective when there is none.
		*/
		double getPrimalObjective() const;

		// DocString: FMTLagrangianHeuristic::hasPrimalSolution
		/**
		@brief Tell if the recovery found a feasible solution that is at least as good as the given primal objective.
		@return true if getBestSolution() holds a solution.
		*/
		bool hasPrimalSolution() const noexcept { return !m_bestSolution.empty(); }

		// DocString: FMTLagrangianHeuristic::getBestSolution
		/**
		@brief Get the best feasible solution found by the recovery.
		@return the value of every column of the problem, empty when hasPrimalSolution() is false.
		*/
		const std::vector<double>& getBestSolution() const noexcept { return m_bestSolution; }

		// DocString: FMTLagrangianHeuristic::hasDualBound
		/**
		@brief Tell if computeDualBound computed a dual bound.
		@return true if a dual bound is available.
		*/
		bool hasDualBound() const noexcept { return m_hasDualBound; }

		// DocString: FMTLagrangianHeuristic::getBestDualBound
		/**
		@brief Get the tightest dual bound, in the objective sense of the problem: an upper bound of a maximization, a lower bound of a minimization.
		@return the dual bound, or the infinity that bounds nothing when no dual bound was computed.
		*/
		double getBestDualBound() const;

		// DocString: FMTLagrangianHeuristic::getRelativeGapPercent
		/**
		@brief Get the gap, in percent of the primal objective, between the dual bound and the primal objective.
		@return the gap, or infinity when the dual bound or the primal objective is missing.
		*/
		double getRelativeGapPercent() const;

		// DocString: FMTLagrangianHeuristic::getIterations
		/**
		@brief Get the number of subgradient iterations of the last computeDualBound.
		@return the number of iterations.
		*/
		unsigned int getIterations() const noexcept { return m_iterations; }

	private:
		struct Subproblems
		{
			Models::FMTLpSolver continuous;
			Models::FMTLpSolver integer;
			Models::FMTLpSolver recovery;
		};

		struct Evaluation
		{
			double lowerBound = 0.0;
			std::vector<double> subgradient;
			std::vector<double> solution;
		};

		FMTLagrangianPartition m_partition;
		FMTLagrangianMultipliers m_multipliers;
		unsigned int m_maxIterations = 60;
		unsigned int m_iterations = 0;
		unsigned int m_recoveryPeriod = 1;
		unsigned int m_recoveryAttempts = 0;
		bool m_concurrent = false;
		bool m_hasDualBound = false;
		double m_bestLowerBound = 0.0;
		bool m_hasGivenPrimalObjective = false;
		double m_givenPrimalObjective = 0.0;
		bool m_hasPrimalObjective = false;
		double m_primalObjective = 0.0;
		std::vector<double> m_bestSolution;

		void _resetBounds() noexcept;
		void _preparePartition();
		Subproblems _buildSubproblems() const;
		Models::FMTLpSolver _buildSubproblem(const std::vector<int>& p_columns,
			const std::vector<int>& p_rows,
			const std::vector<double>& p_objective,
			bool p_integer,
			const std::string& p_name) const;
		void _runSubgradient(Subproblems& p_subproblems);
		bool _evaluateMultipliers(Subproblems& p_subproblems, bool p_firstIteration, Evaluation& p_evaluation);
		void _applyMultipliers(Subproblems& p_subproblems);
		bool _solveSubproblems(Subproblems& p_subproblems, bool p_firstIteration);
		bool _solveConcurrently(Subproblems& p_subproblems, bool p_firstIteration);
		bool _solveContinuous(Subproblems& p_subproblems, bool p_firstIteration);
		static bool _areOptimal(const Subproblems& p_subproblems, bool p_continuousSolved);
		std::vector<double> _getMinimizationObjective() const;
		void _addMultiplierPrices(std::vector<double>& p_objective) const;
		std::vector<double> _getFullSolution(const Subproblems& p_subproblems) const;
		std::vector<double> _getSideActivities(const std::vector<double>& p_solution) const;
		bool _recordLowerBound(double p_lowerBound) noexcept;
		bool _isRecoveryDue() const noexcept;
		void _recoverPrimal(Subproblems& p_subproblems, const std::vector<double>& p_solution);
		void _fixIntegerPart(Models::FMTLpSolver& p_recovery, const std::vector<double>& p_candidate) const;
		double _getIntegerObjective(const std::vector<double>& p_candidate) const;
		void _recordPrimal(double p_minimizationObjective, const std::vector<double>& p_solution);
		double _getTargetValue() const;
		bool _isGapClosed() const;
		void _logResult() const;
<<<<<<< ours
	};
}
=======
		std::vector<int> _getIntegerColumns() const;

		// DocString: FMTLagrangianHeuristic::save
		/**
		@brief Save function used for serialization to do multiprocessing across multiple cpus (pickle in Python).
		@details The parameters, the given primal objective and the results are saved. The partition and the multipliers are not:
		every computeDualBound builds them again. The objective sense (defect 31, #414) and the integer columns are saved too, because
		the pickle of FMTLpSolver does not restore them.
		@tparam Archive the archive type.
		@param[in,out] ar the archive to save to.
		@param[in] version the serialization version.
		*/
		friend class boost::serialization::access;
		template<class Archive>
		void save(Archive& ar, const unsigned int /*version*/) const
		{
			ar & boost::serialization::make_nvp("lpheuristic", boost::serialization::base_object<FMTLpHeuristic>(*this));
			const double objectiveSense = getObjSense();
			ar & boost::serialization::make_nvp("objectivesense", objectiveSense);
			const std::vector<int> integerColumns = _getIntegerColumns();
			ar & boost::serialization::make_nvp("integercolumns", integerColumns);
			ar & boost::serialization::make_nvp("maxiterations", m_maxIterations);
			ar & boost::serialization::make_nvp("iterations", m_iterations);
			ar & boost::serialization::make_nvp("recoveryperiod", m_recoveryPeriod);
			ar & boost::serialization::make_nvp("concurrent", m_concurrent);
			ar & boost::serialization::make_nvp("hasdualbound", m_hasDualBound);
			ar & boost::serialization::make_nvp("bestlowerbound", m_bestLowerBound);
			ar & boost::serialization::make_nvp("hasgivenprimalobjective", m_hasGivenPrimalObjective);
			ar & boost::serialization::make_nvp("givenprimalobjective", m_givenPrimalObjective);
			ar & boost::serialization::make_nvp("hasprimalobjective", m_hasPrimalObjective);
			ar & boost::serialization::make_nvp("primalobjective", m_primalObjective);
			ar & boost::serialization::make_nvp("bestsolution", m_bestSolution);
		}

		// DocString: FMTLagrangianHeuristic::load
		/**
		@brief Load function used for serialization to do multiprocessing across multiple cpus (pickle in Python).
		@tparam Archive the archive type.
		@param[in,out] ar the archive to load from.
		@param[in] version the serialization version.
		*/
		template<class Archive>
		void load(Archive& ar, const unsigned int /*version*/)
		{
			ar & boost::serialization::make_nvp("lpheuristic", boost::serialization::base_object<FMTLpHeuristic>(*this));
			double objectiveSense = 1.0;
			ar & boost::serialization::make_nvp("objectivesense", objectiveSense);
			setObjSense(objectiveSense);
			std::vector<int> integerColumns;
			ar & boost::serialization::make_nvp("integercolumns", integerColumns);
			if (!integerColumns.empty())
			{
				setInteger(integerColumns.data(), static_cast<int>(integerColumns.size()));
			}
			ar & boost::serialization::make_nvp("maxiterations", m_maxIterations);
			ar & boost::serialization::make_nvp("iterations", m_iterations);
			ar & boost::serialization::make_nvp("recoveryperiod", m_recoveryPeriod);
			ar & boost::serialization::make_nvp("concurrent", m_concurrent);
			ar & boost::serialization::make_nvp("hasdualbound", m_hasDualBound);
			ar & boost::serialization::make_nvp("bestlowerbound", m_bestLowerBound);
			ar & boost::serialization::make_nvp("hasgivenprimalobjective", m_hasGivenPrimalObjective);
			ar & boost::serialization::make_nvp("givenprimalobjective", m_givenPrimalObjective);
			ar & boost::serialization::make_nvp("hasprimalobjective", m_hasPrimalObjective);
			ar & boost::serialization::make_nvp("primalobjective", m_primalObjective);
			ar & boost::serialization::make_nvp("bestsolution", m_bestSolution);
		}
		BOOST_SERIALIZATION_SPLIT_MEMBER()
	};
}
BOOST_CLASS_EXPORT_KEY(Heuristics::FMTLagrangianHeuristic)
>>>>>>> theirs
#endif
#endif
