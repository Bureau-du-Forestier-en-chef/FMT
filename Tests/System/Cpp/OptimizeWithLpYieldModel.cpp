/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include <vector>
#ifdef FMT_WITH_ONNX_RUNTIME
	#ifdef FMT_WITH_GDAL
		#include "FMTLpModel.h"
		#include "FMTModelParser.h"
		#include "FMTVersion.h"
	#endif
#endif

	int main()
	{
	#ifdef FMT_WITH_ONNX_RUNTIME
		#ifdef FMT_WITH_GDAL
				const std::string modellocation = "../../../../Examples/Models/TWD_land/";
				const std::string	primarylocation = modellocation + "TWD_land.pri";
				Parser::FMTModelParser mparser;
				const std::vector<std::string>scenarios(1, "LPPredictors");
				const std::vector<Models::FMTModel> models = mparser.readproject(primarylocation, scenarios);
				Models::FMTLpModel optimizationmodel(models.at(0),Models::FMTSolverInterface::CLP);
				optimizationmodel.setParameter(Models::FMTintmodelparameters::LENGTH, 10);
				optimizationmodel.doPlanning(true);
		#endif
	#endif  
	return 0;
	}
