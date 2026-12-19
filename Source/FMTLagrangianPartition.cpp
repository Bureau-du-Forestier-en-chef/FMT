/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTLagrangianPartition.h"

namespace Heuristics
{
	FMTLagrangianPartition::FMTLagrangianPartition(const std::vector<bool>& p_integerColumns,
		int p_numberOfRows,
		const int* p_rowStarts,
		const int* p_rowLengths,
		const int* p_columnIndices) :
		m_integerFlags(p_integerColumns)
	{
		_classifyColumns();
		for (int row = 0; row < p_numberOfRows; ++row)
		{
			_classifyRow(row, p_columnIndices + p_rowStarts[row], p_rowLengths[row]);
		}
	}

	bool FMTLagrangianPartition::isDecomposable() const noexcept
	{
		return !m_continuousColumns.empty() && !m_integerColumns.empty() && !m_linkingRows.empty();
	}

	int FMTLagrangianPartition::getPositionInSubproblem(int p_column) const
	{
		return m_columnPositions.at(static_cast<std::size_t>(p_column));
	}

	bool FMTLagrangianPartition::isIntegerColumn(int p_column) const
	{
		return m_integerFlags.at(static_cast<std::size_t>(p_column));
	}

	void FMTLagrangianPartition::_classifyColumns()
	{
		m_columnPositions.assign(m_integerFlags.size(), 0);
		for (std::size_t column = 0; column < m_integerFlags.size(); ++column)
		{
			std::vector<int>& kind = m_integerFlags[column] ? m_integerColumns : m_continuousColumns;
			m_columnPositions[column] = static_cast<int>(kind.size());
			kind.push_back(static_cast<int>(column));
		}
	}

	void FMTLagrangianPartition::_classifyRow(int p_row, const int* p_columns, int p_length)
	{
		bool hasInteger = false;
		bool hasContinuous = false;
		for (int position = 0; position < p_length; ++position)
		{
			if (isIntegerColumn(p_columns[position]))
			{
				hasInteger = true;
			}
			else
			{
				hasContinuous = true;
			}
		}
		if (hasInteger && hasContinuous)
		{
			m_linkingRows.push_back(p_row);
		}
		else if (hasInteger)
		{
			m_integerRows.push_back(p_row);
		}
		else
		{
			m_continuousRows.push_back(p_row);
		}
	}
}
