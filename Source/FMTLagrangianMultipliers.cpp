/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTLagrangianMultipliers.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace Heuristics
{
	namespace
	{
		const double EQUALITY_TOLERANCE = 1e-12;
		const double NULL_SUBGRADIENT_NORM = 1e-18;
	}

	FMTLagrangianMultipliers::FMTLagrangianMultipliers(const std::vector<int>& p_rows,
		const double* p_rowLower,
		const double* p_rowUpper,
		double p_infinity)
	{
		for (const int row : p_rows)
		{
			_addSides(row, p_rowLower[row], p_rowUpper[row], p_infinity);
		}
	}

	int FMTLagrangianMultipliers::getRow(std::size_t p_side) const
	{
		return m_sides.at(p_side).row;
	}

	double FMTLagrangianMultipliers::getPrice(std::size_t p_side) const
	{
		const Side& side = m_sides.at(p_side);
		return side.sign * side.multiplier;
	}

	double FMTLagrangianMultipliers::getConstant() const noexcept
	{
		double constant = 0.0;
		for (const Side& side : m_sides)
		{
			constant -= side.sign * side.multiplier * side.rightHandSide;
		}
		return constant;
	}

	std::vector<double> FMTLagrangianMultipliers::getSubgradient(const std::vector<double>& p_activities) const
	{
		if (p_activities.size() != m_sides.size())
		{
			throw std::invalid_argument("FMTLagrangianMultipliers::getSubgradient needs one activity per side");
		}
		std::vector<double> subgradient(m_sides.size(), 0.0);
		for (std::size_t index = 0; index < m_sides.size(); ++index)
		{
			const Side& side = m_sides[index];
			const double violation = side.sign * (p_activities[index] - side.rightHandSide);
			const bool cannotDecrease = !side.equality && side.multiplier <= 0.0 && violation < 0.0;
			subgradient[index] = cannotDecrease ? 0.0 : violation;
		}
		return subgradient;
	}

	void FMTLagrangianMultipliers::update(const std::vector<double>& p_subgradient, double p_stepSize)
	{
		if (p_subgradient.size() != m_sides.size())
		{
			throw std::invalid_argument("FMTLagrangianMultipliers::update needs one component per side");
		}
		for (std::size_t index = 0; index < m_sides.size(); ++index)
		{
			Side& side = m_sides[index];
			side.multiplier += p_stepSize * p_subgradient[index];
			if (!side.equality)
			{
				side.multiplier = std::max(0.0, side.multiplier);
			}
		}
	}

	double FMTLagrangianMultipliers::getStepSize(double p_theta,
		double p_targetValue,
		double p_dualValue,
		const std::vector<double>& p_subgradient) noexcept
	{
		double squaredNorm = 0.0;
		for (const double component : p_subgradient)
		{
			squaredNorm += component * component;
		}
		if (squaredNorm <= NULL_SUBGRADIENT_NORM || p_targetValue <= p_dualValue)
		{
			return 0.0;
		}
		return p_theta * (p_targetValue - p_dualValue) / squaredNorm;
	}

	void FMTLagrangianMultipliers::_addSides(int p_row, double p_lower, double p_upper, double p_infinity)
	{
		const bool hasLower = std::abs(p_lower) < p_infinity;
		const bool hasUpper = std::abs(p_upper) < p_infinity;
		if (hasLower && hasUpper && p_upper - p_lower <= EQUALITY_TOLERANCE)
		{
			m_sides.push_back({ p_row, p_upper, 1.0, true, 0.0 });
			return;
		}
		if (hasUpper)
		{
			m_sides.push_back({ p_row, p_upper, 1.0, false, 0.0 });
		}
		if (hasLower)
		{
			m_sides.push_back({ p_row, p_lower, -1.0, false, 0.0 });
		}
	}
}
