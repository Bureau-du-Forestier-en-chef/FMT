/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef FMTLAGRANGIANMULTIPLIERS_H_INCLUDED
#define FMTLAGRANGIANMULTIPLIERS_H_INCLUDED

#include "FMTutility.h"

#include <cstddef>
#include <vector>

namespace Heuristics
{
	// DocString: FMTLagrangianMultipliers
	/**
	@brief Multipliers of the rows that a Lagrangian relaxation dualizes, with their subgradient update.
	@details The problem is written as a minimization. A row with a finite upper bound gives a side "a x <= upper" and a row
	with a finite lower bound gives a side "a x >= lower": a range row gives two sides, an equality row one free side and a free
	row none. Each side has a multiplier, non negative except for the side of an equality. The Lagrangian of the sides is
	c x + sum(price * (a x - rightHandSide)), where the price of a side is its multiplier for an upper or an equality side and the
	opposite of its multiplier for a lower side. The class does not depend on any solver.
	*/
	class FMTEXPORT FMTLagrangianMultipliers
	{
	public:
		// DocString: FMTLagrangianMultipliers()
		/**
		@brief Default constructor: no side.
		*/
		FMTLagrangianMultipliers() = default;

		// DocString: FMTLagrangianMultipliers(const std::vector<int>&,const double*,const double*,double)
		/**
		@brief Build the sides of the rows to dualize, all multipliers starting at zero.
		@param[in] p_rows the indexes of the rows to dualize.
		@param[in] p_rowLower the lower bound of every row of the problem, indexed by row.
		@param[in] p_rowUpper the upper bound of every row of the problem, indexed by row.
		@param[in] p_infinity a bound whose absolute value reaches p_infinity is not a bound.
		*/
		FMTLagrangianMultipliers(const std::vector<int>& p_rows,
			const double* p_rowLower,
			const double* p_rowUpper,
			double p_infinity);

		// DocString: FMTLagrangianMultipliers::size
		/**
		@brief Get the number of sides.
		@return the number of sides.
		*/
		std::size_t size() const noexcept { return m_sides.size(); }

		// DocString: FMTLagrangianMultipliers::getRow
		/**
		@brief Get the row of a side.
		@param[in] p_side the side.
		@return the row index in the problem.
		@throw std::out_of_range if the side is unknown.
		*/
		int getRow(std::size_t p_side) const;

		// DocString: FMTLagrangianMultipliers::getPrice
		/**
		@brief Get the price that a side adds to the objective of every column of its row, per unit of coefficient.
		@param[in] p_side the side.
		@return the multiplier of the side, with the sign of its inequality.
		@throw std::out_of_range if the side is unknown.
		*/
		double getPrice(std::size_t p_side) const;

		// DocString: FMTLagrangianMultipliers::getConstant
		/**
		@brief Get the constant of the Lagrangian: minus the sum of the price times the right hand side of every side.
		@return the constant to add to the value of the relaxed problem.
		*/
		double getConstant() const noexcept;

		// DocString: FMTLagrangianMultipliers::getSubgradient
		/**
		@brief Get the projected subgradient of the dual function: how much each side is violated.
		@details A component is positive when its side is violated. A component that is negative while its multiplier is
		already zero is set to zero, since the multiplier cannot decrease.
		@param[in] p_activities the activity of the row of every side, in the order of the sides.
		@return the projected subgradient, in the order of the sides.
		@throw std::invalid_argument if there is not one activity per side.
		*/
		std::vector<double> getSubgradient(const std::vector<double>& p_activities) const;

		// DocString: FMTLagrangianMultipliers::update
		/**
		@brief Move the multipliers along a subgradient, keeping the multipliers of the inequalities non negative.
		@param[in] p_subgradient the subgradient, in the order of the sides.
		@param[in] p_stepSize the length of the step.
		@throw std::invalid_argument if there is not one component per side.
		*/
		void update(const std::vector<double>& p_subgradient, double p_stepSize);

		// DocString: FMTLagrangianMultipliers::getStepSize
		/**
		@brief Get the Polyak step size theta * (target - dualValue) / ||subgradient||^2 of a minimization.
		@param[in] p_theta the step factor, in (0, 2].
		@param[in] p_targetValue the value to reach: the value of a feasible solution, or an estimate of it.
		@param[in] p_dualValue the value of the dual function at the current multipliers.
		@param[in] p_subgradient the projected subgradient.
		@return the step size, zero when the subgradient is zero or when the target does not exceed the dual value.
		*/
		static double getStepSize(double p_theta,
			double p_targetValue,
			double p_dualValue,
			const std::vector<double>& p_subgradient) noexcept;

	private:
		struct Side
		{
			int row;
			double rightHandSide;
			double sign;
			bool equality;
			double multiplier;
		};

		std::vector<Side> m_sides;

		void _addSides(int p_row, double p_lower, double p_upper, double p_infinity);
	};
}
#endif
