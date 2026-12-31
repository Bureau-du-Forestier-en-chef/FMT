/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include <vector>
#ifdef FMT_WITH_OSI
#include "FMTLpModel.h"
#include "FMTModelParser.h"
#include "FMTScheduleParser.h"
#include "FMTVersion.h"
#include "FMTDefaultLogger.h"
#include "FMTConstraint.h"
#include "FMTFreeExceptionHandler.h"
#include <boost/algorithm/string.hpp>
#include "FMTMask.h"
#include "FMTSerie.h"
#endif


int main(int argc, char* argv[])
{
#ifdef FMT_WITH_OSI
	Logging::FMTDefaultLogger().logStamp();

	if (Version::FMTVersion().hasFeature("OSI"))
	{
		const std::string vals = argv[1];
		std::vector<std::string>results;
		boost::split(results, vals, boost::is_any_of("|"));
		const std::string primarylocation =  results.at(0);
		const std::string scenario = results.at(1);
		const int length =  std::stoi(argv[2]);
		const int rotation_length =  std::stoi(argv[3]);
		/*const std::string primarylocation = "T:/Donnees/02_Courant/07_Outil_moyen_methode/03_Modele_de_base/09_Prototypes_2023/08_ModWS/08152/prototype_81-52/PC_7002071_UA08152_FINAL.pri";
		const std::string scenario = "test";
		const int length = 20;
		const int rotation_length = 100;*/
		Parser::FMTModelParser modelparser;
		std::vector<Exception::FMTexc>errors;
		errors.push_back(Exception::FMTexc::FMTmissingyield);
		errors.push_back(Exception::FMTexc::FMToutput_missing_operator);
		errors.push_back(Exception::FMTexc::FMToutput_too_much_operator);
		errors.push_back(Exception::FMTexc::FMTinvalidyield_number);
		errors.push_back(Exception::FMTexc::FMTundefinedoutput_attribute);
		errors.push_back(Exception::FMTexc::FMToveridedyield);
		errors.push_back(Exception::FMTexc::FMTsourcetotarget_transition);
		errors.push_back(Exception::FMTexc::FMTsame_transitiontargets);
		errors.push_back(Exception::FMTexc::FMTunclosedforloop);
		errors.push_back(Exception::FMTexc::FMToutofrangeyield);
		modelparser.setErrorsToWarnings(errors);
		const std::vector<std::string>scenarios(1, scenario);
		const std::vector<Models::FMTModel> models = modelparser.readproject(primarylocation, scenarios);
		Models::FMTLpModel optimizationmodel(models.at(0), Models::FMTSolverInterface::MOSEK);
		optimizationmodel.setParameter(Models::FMTintmodelparameters::LENGTH, length);
		optimizationmodel.FMTModel::setParameter(Models::FMTboolmodelparameters::STRICTLY_POSITIVE, true);
		optimizationmodel.setParameter(Models::FMTintmodelparameters::PRESOLVE_ITERATIONS, 10);
		optimizationmodel.setParameter(Models::FMTintmodelparameters::NUMBER_OF_THREADS, 2);
		optimizationmodel.doPlanning(false);//No solve!
		std::string fullmask;
		for (size_t thid = 0; thid < optimizationmodel.getThemes().size(); ++thid)
		{
			fullmask += "? ";
		}
		fullmask.pop_back();
		const Core::FMTMask mainmask(fullmask, optimizationmodel.getThemes());
		const std::set<Core::FMTSerie>rotations = optimizationmodel.getRotations(mainmask, "REGAPRE");
			if (static_cast<int>(rotations.size()) != rotation_length)
			{
				Exception::FMTFreeExceptionHandler().raise(Exception::FMTexc::FMTfunctionfailed, "Wrong value",
					"presolvetest", __LINE__, primarylocation);
			}
		}else {
		Logging::FMTDefaultLogger() << "FMT needs to be compiled with OSI" << "\n";
	}
#endif 
	return 0;
}

