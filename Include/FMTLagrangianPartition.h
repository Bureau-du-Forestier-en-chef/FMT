/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef FMTLAGRANGIANPARTITION_H_INCLUDED
#define FMTLAGRANGIANPARTITION_H_INCLUDED

#include "FMTutility.h"

#include <cstddef>
#include <vector>

namespace Heuristics
{
	// DocString: FMTLagrangianPartition
	/**
	@brief Split of the columns and rows of a MIP into a continuous part, an integer part and the linking rows between both.
	@details A column is either continuous or integer. A row that only holds continuous columns (or no column at all) is a
	continuous row, a row that only holds integer columns is an integer row, and a row that holds both kinds is a linking
	row. The partition only needs the sparsity pattern of the rows: it does not depend on any solver.
	*/
	class FMTEXPORT FMTLagrangianPartition
	{
	public:
		// DocString: FMTLagrangianPartition()
		/**
		@brief Default constructor: an empty partition.
		*/
		FMTLagrangianPartition() = default;

		// DocString: FMTLagrangianPartition(const std::vector<bool>&,int,const int*,const int*,const int*)
		/**
		@brief Build the partition of a problem stored by rows.
		@details The rows follow the layout of a CoinPackedMatrix by row: the row r holds the columns
		p_columnIndices[p_rowStarts[r]] to p_columnIndices[p_rowStarts[r] + p_rowLengths[r] - 1], so the storage of the rows may have gaps.
		@param[in] p_integerColumns one flag per column, true when the column is an integer variable.
		@param[in] p_numberOfRows the number of rows.
		@param[in] p_rowStarts the start of each row in p_columnIndices.
		@param[in] p_rowLengths the number of columns of each row.
		@param[in] p_columnIndices the column indexes of the rows.
		@throw std::out_of_range if a row holds a column that p_integerColumns does not describe.
		*/
		FMTLagrangianPartition(const std::vector<bool>& p_integerColumns,
			int p_numberOfRows,
			const int* p_rowStarts,
			const int* p_rowLengths,
			const int* p_columnIndices);

		// DocString: FMTLagrangianPartition::isDecomposable
		/**
		@brief Tell if dualizing the linking rows splits the problem in two non empty subproblems.
		@return true if there is at least one continuous column, one integer column and one linking row.
		*/
		bool isDecomposable() const noexcept;

		// DocString: FMTLagrangianPartition::getContinuousColumns
		/**
		@brief Get the continuous columns, in increasing order.
		@return the indexes of the continuous columns.
		*/
		const std::vector<int>& getContinuousColumns() const noexcept { return m_continuousColumns; }

		// DocString: FMTLagrangianPartition::getIntegerColumns
		/**
		@brief Get the integer columns, in increasing order.
		@return the indexes of the integer columns.
		*/
		const std::vector<int>& getIntegerColumns() const noexcept { return m_integerColumns; }

		// DocString: FMTLagrangianPartition::getContinuousRows
		/**
		@brief Get the rows that only hold continuous columns, in increasing order.
		@return the indexes of the continuous rows.
		*/
		const std::vector<int>& getContinuousRows() const noexcept { return m_continuousRows; }

		// DocString: FMTLagrangianPartition::getIntegerRows
		/**
		@brief Get the rows that only hold integer columns, in increasing order.
		@return the indexes of the integer rows.
		*/
		const std::vector<int>& getIntegerRows() const noexcept { return m_integerRows; }

		// DocString: FMTLagrangianPartition::getLinkingRows
		/**
		@brief Get the rows that hold both continuous and integer columns, in increasing order.
		@return the indexes of the linking rows.
		*/
		const std::vector<int>& getLinkingRows() const noexcept { return m_linkingRows; }

		// DocString: FMTLagrangianPartition::getPositionInSubproblem
		/**
		@brief Get the position of a column among the columns of its own kind.
		@param[in] p_column the column index.
		@return the position of the column in getContinuousColumns() or in getIntegerColumns().
		@throw std::out_of_range if the column is unknown.
		*/
		int getPositionInSubproblem(int p_column) const;

		// DocString: FMTLagrangianPartition::isIntegerColumn
		/**
		@brief Tell if a column is an integer variable.
		@param[in] p_column the column index.
		@return true if the column is integer.
		@throw std::out_of_range if the column is unknown.
		*/
		bool isIntegerColumn(int p_column) const;

	private:
		std::vector<bool> m_integerFlags;
		std::vector<int> m_continuousColumns;
		std::vector<int> m_integerColumns;
		std::vector<int> m_continuousRows;
		std::vector<int> m_integerRows;
		std::vector<int> m_linkingRows;
		std::vector<int> m_columnPositions;

		void _classifyColumns();
		void _classifyRow(int p_row, const int* p_columns, int p_length);
	};
}
#endif
