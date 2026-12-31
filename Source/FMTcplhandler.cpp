/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTcplhandler.h"
#include "FMTExceptionHandler.h"

namespace Exception
{
	// DocString: FMTCPLErrorHandler
	/**
	This function is used by has a callback in GDAL for handling GDAL errors.
	*/
#if defined FMT_WITH_GDAL
	void CPL_STDCALL FMTCPLErrorHandler(CPLErr eErrClass, CPLErrorNum nError, const char * pszErrorMsg)
	{
		//CPLErr eErrClass, CPLErrorNum nError,
		FMTExceptionHandler* handler = reinterpret_cast<FMTExceptionHandler*>(CPLGetErrorHandlerUserData());
		if (handler)
		{
			handler->handelCplError(eErrClass, nError, pszErrorMsg);
		}
	}
#endif

	
}