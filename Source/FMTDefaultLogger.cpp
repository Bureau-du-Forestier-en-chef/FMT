/*
Copyright (c) 2019 Gouvernement du Qu�bec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/


#include "FMTDefaultLogger.h"
#if defined FMT_WITH_PYTHON
#include <boost/python.h>
#endif // defined FMT_WITH_PYTHON
#include <iostream>
#ifdef FMT_WITH_OSI
#include "FMTSolverLogger.h"
#endif

namespace Logging
	{

	std::unique_ptr <FMTLogger> FMTDefaultLogger::Clone() const
	{
		return std::unique_ptr <FMTLogger>(new FMTDefaultLogger(*this));
	}


	FMTDefaultLogger::FMTDefaultLogger():
		FMTLogger()
		{
		#ifdef FMT_WITH_OSI
			m_solverref->setLogLevel(1);
		#endif
		}

#ifdef FMT_WITH_OSI
	int FMTDefaultLogger::print()
		{
		return FMTLogger::print();
		}

	void FMTDefaultLogger::checkSeverity()
		{
		FMTLogger::checkSeverity();
		}

	FMTLogger* FMTDefaultLogger::clone() const
		{
		return new FMTDefaultLogger(*this);
		}
#endif

	}

BOOST_CLASS_EXPORT_IMPLEMENT(Logging::FMTDefaultLogger)