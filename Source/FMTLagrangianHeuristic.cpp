/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifdef FMTWITHOSI

#include "FMTLagrangianHeuristic.h"

#include "FMTExceptionHandler.h"
#include "FMTsolverinterface.h"

#include "CoinPackedMatrix.hpp"

#include <algorithm>
#include <cmath>
#include <future>
#include <limits>
#include <string>
#include <type_traits>

namespace Heuristics
{
	namespace
	{
		static_assert(std::is_same<CoinBigIndex, int>::value, "FMTLagrangianHeuristic reads the matrix of COIN-OR with int indexes");

		const double INFINITE_BOUND = 1e20;
		const double INITIAL_THETA = 2.0;
		const double THETA_REDUCTION = 0.5;
		const unsigned int STALLS_BEFORE_REDUCTION = 7;
		const double GAP_TOLERANCE_PERCENT = 1e-4;
		const double TARGET_MARGIN_RATIO = 0.05;
		const double MINIMUM_TARGET_MARGIN = 1e-3;

		std::vector<double> getValuesOfColumns(const std::vector<double>& p_values, const std::vector<int>& p_columns)
		{
			std::vector<double> values;
			values.reserve(p_columns.size());
			for (const int column : p_columns)
			{
				values.push_back(p_values[static_cast<std::size_t>(column)]);
			}
			return values;
		}
	}

	FMTLagrangianHeuristic::FMTLagrangianHeuristic(Models::FMTLpSolver& p_baseSolver,
		size_t p_seed,
		bool p_copySolver,
		unsigned int p_maxIterations) :
		FMTLpHeuristic(p_baseSolver, p_seed, p_copySolver),
		m_maxIterations(p_maxIterations)
	{
	}

	bool FMTLagrangianHeuristic::computeDualBound()
	{
		try
		{
			_resetBounds();
			_preparePartition();
			Subproblems subproblems = _buildSubproblems();
			_runSubgradient(subproblems);
			_logResult();
		}
		catch (...)
		{
			_exhandler->raiseFromCatch("", "FMTLagrangianHeuristic::computeDualBound", __LINE__, __FILE__);
		}
		return m_hasDualBound;
	}

	bool FMTLagrangianHeuristic::branchNBoundSolve()
	{
		computeDualBound();
		if (hasPrimalSolution())
		{
			setColSolution(m_bestSolution.data());
		}
		return hasPrimalSolution();
	}

	bool FMTLagrangianHeuristic::isThreadSafe(Models::FMTSolverInterface p_solver) noexcept
	{
		#ifdef FMTWITHHIGHS
			if (p_solver == Models::FMTSolverInterface::HIGHS)
			{
				return true;
			}
		#endif
		return p_solver == Models::FMTSolverInterface::CLP || p_solver == Models::FMTSolverInterface::MOSEK;
	}

	bool FMTLagrangianHeuristic::isConcurrent() const
	{
		return m_concurrent && isThreadSafe(solvertype);
	}

	void FMTLagrangianHeuristic::setPrimalObjective(double p_objective) noexcept
	{
		m_givenPrimalObjective = p_objective;
		m_hasGivenPrimalObjective = true;
		m_primalObjective = p_objective;
		m_hasPrimalObjective = true;
	}

	double FMTLagrangianHeuristic::getPrimalObjective() const
	{
		return m_hasPrimalObjective ? m_primalObjective : getObjSense() * std::numeric_limits<double>::infinity();
	}

	double FMTLagrangianHeuristic::getBestDualBound() const
	{
		const double sense = getObjSense();
		const double lowerBound = m_hasDualBound ? m_bestLowerBound : -std::numeric_limits<double>::infinity();
		return sense * lowerBound;
	}

	double FMTLagrangianHeuristic::getRelativeGapPercent() const
	{
		if (!m_hasDualBound || !m_hasPrimalObjective)
		{
			return std::numeric_limits<double>::infinity();
		}
		const double scale = std::max(std::abs(m_primalObjective), 1e-10);
		return 100.0 * std::abs(m_primalObjective - getBestDualBound()) / scale;
	}

	void FMTLagrangianHeuristic::_resetBounds() noexcept
	{
		m_iterations = 0;
		m_recoveryAttempts = 0;
		m_hasDualBound = false;
		m_bestLowerBound = 0.0;
		m_hasPrimalObjective = m_hasGivenPrimalObjective;
		m_primalObjective = m_givenPrimalObjective;
		m_bestSolution.clear();
	}

	void FMTLagrangianHeuristic::_preparePartition()
	{
		const int numberOfColumns = getNumCols();
		std::vector<bool> integerColumns(static_cast<std::size_t>(numberOfColumns), false);
		for (int column = 0; column < numberOfColumns; ++column)
		{
			integerColumns[static_cast<std::size_t>(column)] = isInteger(column);
		}
		const CoinPackedMatrix* matrix = getMatrixByRow();
		m_partition = FMTLagrangianPartition(integerColumns, getNumRows(),
			matrix->getVectorStarts(), matrix->getVectorLengths(), matrix->getIndices());
		if (!m_partition.isDecomposable())
		{
			_exhandler->raise(Exception::FMTexc::FMTfunctionfailed,
				"A Lagrangian relaxation needs at least one continuous column, one integer column and one linking row",
				"FMTLagrangianHeuristic::_preparePartition", __LINE__, __FILE__);
		}
		m_multipliers = FMTLagrangianMultipliers(m_partition.getLinkingRows(), getRowLower(), getRowUpper(), INFINITE_BOUND);
	}

	FMTLagrangianHeuristic::Subproblems FMTLagrangianHeuristic::_buildSubproblems() const
	{
		const std::vector<double> objective = _getMinimizationObjective();
		// The recovery problem: the continuous columns with their rows and the linking rows, whose integer part is fixed later.
		std::vector<int> recoveryRows = m_partition.getContinuousRows();
		recoveryRows.insert(recoveryRows.end(), m_partition.getLinkingRows().begin(), m_partition.getLinkingRows().end());
		return Subproblems{
			_buildSubproblem(m_partition.getContinuousColumns(), m_partition.getContinuousRows(), objective, false, "LagrangianContinuous"),
			_buildSubproblem(m_partition.getIntegerColumns(), m_partition.getIntegerRows(), objective, true, "LagrangianInteger"),
			_buildSubproblem(m_partition.getContinuousColumns(), recoveryRows, objective, false, "LagrangianRecovery") };
	}

	Models::FMTLpSolver FMTLagrangianHeuristic::_buildSubproblem(const std::vector<int>& p_columns,
		const std::vector<int>& p_rows,
		const std::vector<double>& p_objective,
		bool p_integer,
		const std::string& p_name) const
	{
		Models::FMTLpSolver subproblem(solvertype, std::string(), std::string(), p_name);
		// A clone of the logger for each subproblem: the message handler of a solver is not thread safe, so the
		// subproblems that run at the same time cannot share the handler of the heuristic.
		subproblem.passInLogger(_logger);
		subproblem.setObjSense(1.0);
		const std::vector<double> lower(getValuesOfColumns(std::vector<double>(getColLower(), getColLower() + getNumCols()), p_columns));
		const std::vector<double> upper(getValuesOfColumns(std::vector<double>(getColUpper(), getColUpper() + getNumCols()), p_columns));
		const std::vector<double> columnObjective(getValuesOfColumns(p_objective, p_columns));
		// Columns without any element: the rows come next, once the columns exist. The one element arrays are never read.
		const std::vector<int> columnStarts(p_columns.size() + 1, 0);
		const std::vector<int> noRows(1, 0);
		const std::vector<double> noElements(1, 0.0);
		subproblem.addCols(static_cast<int>(p_columns.size()), columnStarts.data(), noRows.data(), noElements.data(),
			lower.data(), upper.data(), columnObjective.data());
		if (!p_rows.empty())
		{
			const CoinPackedMatrix* matrix = getMatrixByRow();
			std::vector<int> rowStarts(1, 0);
			std::vector<int> rowColumns;
			std::vector<double> rowElements;
			std::vector<double> rowLower;
			std::vector<double> rowUpper;
			for (const int row : p_rows)
			{
				const int first = matrix->getVectorStarts()[row];
				for (int position = first; position < first + matrix->getVectorLengths()[row]; ++position)
				{
					const int column = matrix->getIndices()[position];
					if (m_partition.isIntegerColumn(column) == p_integer)
					{
						rowColumns.push_back(m_partition.getPositionInSubproblem(column));
						rowElements.push_back(matrix->getElements()[position]);
					}
				}
				rowStarts.push_back(static_cast<int>(rowColumns.size()));
				rowLower.push_back(getRowLower()[row]);
				rowUpper.push_back(getRowUpper()[row]);
			}
			subproblem.addRows(static_cast<int>(p_rows.size()), rowStarts.data(), rowColumns.data(), rowElements.data(),
				rowLower.data(), rowUpper.data());
		}
		if (p_integer)
		{
			std::vector<int> integerColumns(p_columns.size());
			for (std::size_t position = 0; position < integerColumns.size(); ++position)
			{
				integerColumns[position] = static_cast<int>(position);
			}
			subproblem.setInteger(integerColumns.data(), static_cast<int>(integerColumns.size()));
		}
		return subproblem;
	}

	void FMTLagrangianHeuristic::_runSubgradient(Subproblems& p_subproblems)
	{
		double theta = INITIAL_THETA;
		unsigned int stalls = 0;
		while (m_iterations < m_maxIterations)
		{
			Evaluation evaluation;
			if (!_evaluateMultipliers(p_subproblems, m_iterations == 0, evaluation))
			{
				break;
			}
			++m_iterations;
			if (_isRecoveryDue())
			{
				_recoverPrimal(p_subproblems, evaluation.solution);
			}
			stalls = _recordLowerBound(evaluation.lowerBound) ? 0 : stalls + 1;
			if (stalls >= STALLS_BEFORE_REDUCTION)
			{
				theta *= THETA_REDUCTION;
				stalls = 0;
			}
			const double step = FMTLagrangianMultipliers::getStepSize(theta, _getTargetValue(), evaluation.lowerBound, evaluation.subgradient);
			if (step <= 0.0 || _isGapClosed())
			{
				break;
			}
			m_multipliers.update(evaluation.subgradient, step);
		}
	}

	bool FMTLagrangianHeuristic::_evaluateMultipliers(Subproblems& p_subproblems, bool p_firstIteration, Evaluation& p_evaluation)
	{
		_applyMultipliers(p_subproblems);
		if (!_solveSubproblems(p_subproblems, p_firstIteration))
		{
			return false;
		}
		p_evaluation.lowerBound = p_subproblems.continuous.getObjValue() + p_subproblems.integer.getObjValue() + m_multipliers.getConstant();
		p_evaluation.solution = _getFullSolution(p_subproblems);
		p_evaluation.subgradient = m_multipliers.getSubgradient(_getSideActivities(p_evaluation.solution));
		return true;
	}

	void FMTLagrangianHeuristic::_applyMultipliers(Subproblems& p_subproblems)
	{
		std::vector<double> objective = _getMinimizationObjective();
		_addMultiplierPrices(objective);
		p_subproblems.continuous.setObjective(getValuesOfColumns(objective, m_partition.getContinuousColumns()).data());
		p_subproblems.integer = _buildSubproblem(m_partition.getIntegerColumns(), m_partition.getIntegerRows(), objective, true, "LagrangianInteger");
	}

	bool FMTLagrangianHeuristic::_solveSubproblems(Subproblems& p_subproblems, bool p_firstIteration)
	{
		if (isConcurrent())
		{
			return _solveConcurrently(p_subproblems, p_firstIteration);
		}
		const bool continuousSolved = _solveContinuous(p_subproblems, p_firstIteration);
		p_subproblems.integer.branchAndBound();
		return _areOptimal(p_subproblems, continuousSolved);
	}

	bool FMTLagrangianHeuristic::_solveConcurrently(Subproblems& p_subproblems, bool p_firstIteration)
	{
		// The task only touches the integer subproblem and this thread only touches the others. An exception of the task
		// comes out of get().
		Models::FMTLpSolver& integer = p_subproblems.integer;
		std::future<void> integerSolve = std::async(std::launch::async, [&integer]() { integer.branchAndBound(); });
		const bool continuousSolved = _solveContinuous(p_subproblems, p_firstIteration);
		integerSolve.get();
		return _areOptimal(p_subproblems, continuousSolved);
	}

	bool FMTLagrangianHeuristic::_solveContinuous(Subproblems& p_subproblems, bool p_firstIteration)
	{
		return p_firstIteration ? p_subproblems.continuous.initialSolve() : p_subproblems.continuous.resolve();
	}

	bool FMTLagrangianHeuristic::_areOptimal(const Subproblems& p_subproblems, bool p_continuousSolved)
	{
		return p_continuousSolved && p_subproblems.continuous.isProvenOptimal() && p_subproblems.integer.isProvenOptimal();
	}

	std::vector<double> FMTLagrangianHeuristic::_getMinimizationObjective() const
	{
		const double sense = getObjSense();
		const double* objective = getObjCoefficients();
		std::vector<double> minimization(static_cast<std::size_t>(getNumCols()));
		for (std::size_t column = 0; column < minimization.size(); ++column)
		{
			minimization[column] = sense * objective[column];
		}
		return minimization;
	}

	void FMTLagrangianHeuristic::_addMultiplierPrices(std::vector<double>& p_objective) const
	{
		const CoinPackedMatrix* matrix = getMatrixByRow();
		for (std::size_t side = 0; side < m_multipliers.size(); ++side)
		{
			const int row = m_multipliers.getRow(side);
			const double price = m_multipliers.getPrice(side);
			const int first = matrix->getVectorStarts()[row];
			for (int position = first; position < first + matrix->getVectorLengths()[row]; ++position)
			{
				p_objective[static_cast<std::size_t>(matrix->getIndices()[position])] += price * matrix->getElements()[position];
			}
		}
	}

	std::vector<double> FMTLagrangianHeuristic::_getFullSolution(const Subproblems& p_subproblems) const
	{
		std::vector<double> solution(static_cast<std::size_t>(getNumCols()), 0.0);
		const std::vector<int>& continuousColumns = m_partition.getContinuousColumns();
		const double* continuousSolution = p_subproblems.continuous.getColSolution();
		for (std::size_t position = 0; position < continuousColumns.size(); ++position)
		{
			solution[static_cast<std::size_t>(continuousColumns[position])] = continuousSolution[position];
		}
		const std::vector<int>& integerColumns = m_partition.getIntegerColumns();
		const double* integerSolution = p_subproblems.integer.getColSolution();
		for (std::size_t position = 0; position < integerColumns.size(); ++position)
		{
			solution[static_cast<std::size_t>(integerColumns[position])] = integerSolution[position];
		}
		return solution;
	}

	std::vector<double> FMTLagrangianHeuristic::_getSideActivities(const std::vector<double>& p_solution) const
	{
		const CoinPackedMatrix* matrix = getMatrixByRow();
		std::vector<double> activities(m_multipliers.size(), 0.0);
		for (std::size_t side = 0; side < activities.size(); ++side)
		{
			const int row = m_multipliers.getRow(side);
			const int first = matrix->getVectorStarts()[row];
			for (int position = first; position < first + matrix->getVectorLengths()[row]; ++position)
			{
				activities[side] += matrix->getElements()[position] * p_solution[static_cast<std::size_t>(matrix->getIndices()[position])];
			}
		}
		return activities;
	}

	bool FMTLagrangianHeuristic::_recordLowerBound(double p_lowerBound) noexcept
	{
		const bool improved = !m_hasDualBound || p_lowerBound > m_bestLowerBound;
		if (improved)
		{
			m_bestLowerBound = p_lowerBound;
			m_hasDualBound = true;
		}
		return improved;
	}

	bool FMTLagrangianHeuristic::_isRecoveryDue() const noexcept
	{
		return m_recoveryPeriod != 0 && (m_iterations - 1) % m_recoveryPeriod == 0;
	}

	void FMTLagrangianHeuristic::_recoverPrimal(Subproblems& p_subproblems, const std::vector<double>& p_solution)
	{
		std::vector<double> candidate = p_solution;
		for (const int column : m_partition.getIntegerColumns())
		{
			candidate[static_cast<std::size_t>(column)] = std::round(candidate[static_cast<std::size_t>(column)]);
		}
		_fixIntegerPart(p_subproblems.recovery, candidate);
		const bool solved = m_recoveryAttempts == 0 ? p_subproblems.recovery.initialSolve() : p_subproblems.recovery.resolve();
		++m_recoveryAttempts;
		if (!solved || !p_subproblems.recovery.isProvenOptimal())
		{
			return;
		}
		const std::vector<int>& continuousColumns = m_partition.getContinuousColumns();
		const double* continuousSolution = p_subproblems.recovery.getColSolution();
		for (std::size_t position = 0; position < continuousColumns.size(); ++position)
		{
			candidate[static_cast<std::size_t>(continuousColumns[position])] = continuousSolution[position];
		}
		_recordPrimal(p_subproblems.recovery.getObjValue() + _getIntegerObjective(candidate), candidate);
	}

	void FMTLagrangianHeuristic::_fixIntegerPart(Models::FMTLpSolver& p_recovery, const std::vector<double>& p_candidate) const
	{
		// In the recovery problem the linking rows follow the continuous rows and only hold the continuous columns:
		// the rounded integer columns move to their bounds.
		const CoinPackedMatrix* matrix = getMatrixByRow();
		const std::vector<int>& linkingRows = m_partition.getLinkingRows();
		const int firstLinkingRow = static_cast<int>(m_partition.getContinuousRows().size());
		std::vector<int> recoveryRows(linkingRows.size());
		std::vector<double> bounds;
		bounds.reserve(2 * linkingRows.size());
		for (std::size_t position = 0; position < linkingRows.size(); ++position)
		{
			const int row = linkingRows[position];
			recoveryRows[position] = firstLinkingRow + static_cast<int>(position);
			double integerActivity = 0.0;
			const int first = matrix->getVectorStarts()[row];
			for (int element = first; element < first + matrix->getVectorLengths()[row]; ++element)
			{
				const int column = matrix->getIndices()[element];
				if (m_partition.isIntegerColumn(column))
				{
					integerActivity += matrix->getElements()[element] * p_candidate[static_cast<std::size_t>(column)];
				}
			}
			const double lower = getRowLower()[row];
			const double upper = getRowUpper()[row];
			bounds.push_back(std::abs(lower) < INFINITE_BOUND ? lower - integerActivity : lower);
			bounds.push_back(std::abs(upper) < INFINITE_BOUND ? upper - integerActivity : upper);
		}
		p_recovery.setRowSetBounds(recoveryRows.data(), recoveryRows.data() + recoveryRows.size(), bounds.data());
	}

	double FMTLagrangianHeuristic::_getIntegerObjective(const std::vector<double>& p_candidate) const
	{
		const std::vector<double> objective = _getMinimizationObjective();
		double integerObjective = 0.0;
		for (const int column : m_partition.getIntegerColumns())
		{
			integerObjective += objective[static_cast<std::size_t>(column)] * p_candidate[static_cast<std::size_t>(column)];
		}
		return integerObjective;
	}

	void FMTLagrangianHeuristic::_recordPrimal(double p_minimizationObjective, const std::vector<double>& p_solution)
	{
		const double sense = getObjSense();
		if (!m_hasPrimalObjective || p_minimizationObjective < sense * m_primalObjective)
		{
			m_primalObjective = sense * p_minimizationObjective;
			m_hasPrimalObjective = true;
			m_bestSolution = p_solution;
		}
	}

	double FMTLagrangianHeuristic::_getTargetValue() const
	{
		if (m_hasPrimalObjective)
		{
			return getObjSense() * m_primalObjective;
		}
		return m_bestLowerBound + std::max(MINIMUM_TARGET_MARGIN, TARGET_MARGIN_RATIO * std::abs(m_bestLowerBound));
	}

	bool FMTLagrangianHeuristic::_isGapClosed() const
	{
		return m_hasPrimalObjective && getRelativeGapPercent() <= GAP_TOLERANCE_PERCENT;
	}

<<<<<<< ours
=======
	std::vector<int> FMTLagrangianHeuristic::_getIntegerColumns() const
	{
		std::vector<int> integerColumns;
		for (int column = 0; column < getNumCols(); ++column)
		{
			if (isInteger(column))
			{
				integerColumns.push_back(column);
			}
		}
		return integerColumns;
	}

>>>>>>> theirs
	void FMTLagrangianHeuristic::_logResult() const
	{
		(*_logger) << "Lagrangian dual bound: " + std::to_string(getBestDualBound()) +
			" after " + std::to_string(m_iterations) + " iterations." << "\n";
	}
}
<<<<<<< ours
=======
BOOST_CLASS_EXPORT_IMPLEMENT(Heuristics::FMTLagrangianHeuristic)
>>>>>>> theirs
#endif
