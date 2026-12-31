/*
Copyright (c) 2019 Gouvernement du Qu�bec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/


#include <vector>
#ifdef FMT_WITH_OSI
	#include "FMTTaskHandler.h"
	#include "FMTPlanningTask.h"
	#include "FMTLpModel.h"
	#include "FMTNssModel.h"
	#include "FMTFreeExceptionHandler.h"
	#include "FMTModelParser.h"
#include "FMTDefaultLogger.h"
#endif

int main(int argc, char *argv[])
	{
	
	#ifdef FMT_WITH_OSI
	Logging::FMTDefaultLogger().logStamp();
	std::vector<bool> playback;
	std::vector<std::string> allscenarios;
	std::string primlocation;
	std::string outputlocation;
	std::string scenario_name;
	int length;
	unsigned int n_threads = 1;
	// Test arg : RunPlanningTask;prim_location|scenario_name;outputm_location;length
	if (argc > 1) {
		const std::string vals = argv[1];
		std::vector<std::string> results;
		boost::split(results, vals, boost::is_any_of("|"));
		primlocation = results[0];
		for (std::size_t i = 1; i < results.size(); ++i) {
			allscenarios.push_back(results[i]);
			playback.push_back(true);
		}
		outputlocation = argv[2];
		length = std::stoi(argv[3]);
	}else
	{
		primlocation = "C:\\Users\\Admlocal\\Documents\\issues\\09371\\PC_9718_U09371_4_Vg4_2023_v2DESJOB.pri";
		outputlocation = "C:\\Users\\Admlocal\\Documents\\SCRAP";
		length = 5;
		scenario_name = "6001_Determination_avsp";
		playback.push_back(true);
		allscenarios.push_back(scenario_name);
	}

	Parser::FMTModelParser modelparser;
	modelparser.setDefaultExceptionHandler();
	std::vector<Exception::FMTexc> errors;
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
	errors.push_back(Exception::FMTexc::FMTdeathwithlock);
	errors.push_back(Exception::FMTexc::FMTempty_schedules);
	modelparser.setErrorsToWarnings(errors);
	std::vector<std::string> layersoptions;
	layersoptions.push_back("SEPARATOR=SEMICOLON");
	//Si on fournit la localisation du fichier primaire � la task il �crira la schedule pour tous les sc�narios.
	Parallel::FMTPlanningTask newplanningtask(0, length, outputlocation, "CSV", layersoptions, Core::FMToutputlevel::totalonly, primlocation);
	const std::vector<Models::FMTModel> models = modelparser.readproject(primlocation, allscenarios);
	const std::vector<std::vector<Core::FMTSchedule>> schedules = modelparser.readSchedules(primlocation, models);
	for (size_t modelid = 0; modelid<models.size(); ++modelid)
		{
		#ifdef FMT_WITH_MOSEK
			Models::FMTLpModel lpmodel(models.at(modelid),
			 Models::FMTSolverInterface::MOSEK);
		#else
			Models::FMTLpModel lpmodel(models.at(modelid),
			 Models::FMTSolverInterface::CLP);
		#endif
		lpmodel.setParameter(Models::FMTintmodelparameters::LENGTH, length);
		lpmodel.setParameter(Models::FMTintmodelparameters::NUMBER_OF_THREADS, n_threads);
		lpmodel.FMTModel::setParameter(Models::FMTdblmodelparameters::TOLERANCE, 0.01);
		std::vector<Core::FMTOutput> selectedoutputs;
		for (const Core::FMTOutput& output : lpmodel.getOutputs())
		{
			if (
				output.getName() == "OVOLTOTREC" 
				//|| output.getName() == "OVOLREC" 
				//|| output.getName() == "OSUPBRULER_ORI"
				//|| output.getName() == "OSUPREGECO_HARTIF25UTR"
				//|| output.getName() == "OSUPREGECO_HARAT100UTR"
				//|| output.getName() == "OSUPJEUNEALERTEREGECO"
				)
			{
				selectedoutputs.push_back(output);
			}
		}
		lpmodel.setParameter(Models::FMTboolmodelparameters::FORCE_PARTIAL_BUILD, playback.at(modelid));
		//lpmodel.setOutputs(selectedoutputs);
		newplanningtask.push_back(lpmodel, schedules.at(modelid), selectedoutputs);
		}
	Parallel::FMTTaskHandler handler(newplanningtask, 1);
	//handler.setQuietLogger();
	//handler.onDemandRun();
	handler.conccurentRun();
	
	#endif
	return 0;
	}

