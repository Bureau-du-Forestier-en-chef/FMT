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
		#include "FMTOutput.h"
	#endif
#endif
#include "FMTDefaultLogger.h"

	int main()
	{
#ifdef FMT_WITH_ONNX_RUNTIME
	#ifdef FMT_WITH_GDAL
			const std::string modellocation = "../../../../Examples/Models/TWD_land/";
			const std::string	primarylocation = modellocation + "TWD_land.pri";
			Parser::FMTModelParser mparser;
			const std::vector<std::string>scenarios(1, "Predictors");
			const std::vector<Models::FMTModel> models = mparser.readproject(primarylocation, scenarios);
			Models::FMTLpModel optimizationmodel(models.at(0),Models::FMTSolverInterface::CLP);
			optimizationmodel.setParameter(Models::FMTintmodelparameters::LENGTH, 10);
			if (optimizationmodel.doPlanning(true))
				{
				for (const Core::FMTOutput& output : optimizationmodel.getOutputs())
					{
					if (output.getName().find("_") != std::string::npos)
						{
						for (int period = 1; period < 11; ++period)
							{
							Logging::FMTDefaultLogger() << "output value "<< output.getName() <<" " << optimizationmodel.getOutput(output, period, Core::FMToutputlevel::totalonly).at("Total") << " at period " << period << "\n";
							}
						//break;
						}
					}
				}
			#endif
#endif
			return 0;
	}
        
