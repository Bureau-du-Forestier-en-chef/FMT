/*
Copyright (c) 2019 Gouvernement du Qu�bec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTQuietLogger.h"
#ifdef FMT_WITH_OSI
#include "FMTSolverLogger.h"
#endif
#include <boost/thread.hpp>

namespace Logging
{

std::unique_ptr <FMTLogger> FMTQuietLogger::Clone() const
	{
	return std::unique_ptr <FMTLogger>(new FMTQuietLogger(*this));
	}

void FMTQuietLogger::_cout(const char* message) const
	{

	}

FMTQuietLogger::FMTQuietLogger():
	FMTLogger()
	{
	#ifdef FMT_WITH_OSI
		m_solverref->setLogLevel(0);
	#endif
	}
#ifdef FMT_WITH_OSI
int FMTQuietLogger::print()
	{
	//boost::lock_guard<boost::recursive_mutex> guard(mtx);
	//return FMTLogger::print();
	return 0;
	}

void FMTQuietLogger::checkSeverity()
	{
	//boost::lock_guard<boost::recursive_mutex> guard(mtx);
	FMTLogger::checkSeverity();
	}

FMTLogger * FMTQuietLogger::clone() const
	{
	boost::lock_guard<boost::recursive_mutex> guard(m_mtx);
	return new FMTQuietLogger(*this);
	}
#endif
}

BOOST_CLASS_EXPORT_IMPLEMENT(Logging::FMTQuietLogger)

