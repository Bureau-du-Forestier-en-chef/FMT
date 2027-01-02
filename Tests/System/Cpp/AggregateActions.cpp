/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include <vector>
#ifdef FMT_WITH_OSI
	#include "FMTModel.h"
	#include "FMTLpModel.h"
	#include "FMTSesModel.h"
	#include "FMTModelParser.h"
	#include "FMTAreaParser.h"
	#include "FMTScheduleParser.h"
	#include <boost/algorithm/string.hpp>
	#include "FMTVersion.h"
	#include <boost/filesystem.hpp>
	#include "FMTForest.h"
	#include "FMTTransition.h"
	#include "FMTGCBMTransition.h"
#endif
#include "FMTDefaultLogger.h"


int main(int argc, char* argv[])
{
#ifdef FMT_WITH_OSI
	Logging::FMTDefaultLogger().logStamp();

	if (Version::FMTVersion().hasFeature("OSI"))
	{
		std::string PRIMARYm_location;
		std::string CARTE;
		std::string SCENARIO;
		std::vector<std::string>AGGREGATES;
		std::vector<std::string>ORDERING;
		if (argc > 1)
		{
			const std::string vals = argv[1];
			std::vector<std::string>results;
			boost::split(results, vals, boost::is_any_of("|"));
			PRIMARYm_location = results.at(0);
			CARTE = results.at(1);
			SCENARIO = results.at(2);
			boost::split(AGGREGATES, argv[2], boost::is_any_of("|"));
			const std::vector<std::string>ORDERING = {};
		}else {
			PRIMARYm_location = "T:/Donnees/02_Courant/07_Outil_moyen_methode/01_Entretien_developpement/Interne/FMT/Entretien/Modeles_test/02751/PC_9509_U02751_4_Vg2_2023_vRp2.pri";
			CARTE = "Carte/PC_9509_UA_U02751.shp";
			SCENARIO = "14_Sc5_Determin_apsp";

			//PRIMARYm_location = "T:/Donnees/Usagers/PICBR1/2024/Taille_min_bloc/PC9588_U07152_DET/PC_9588_U07152_4_Vg3_2023_vSSP05.pri";
			//CARTE = "Carte/PC_9588_UA_U07152.shp";
			//SCENARIO = "15_Sc5_Determin3_apsp_FoncObj";

			AGGREGATES = { "REGAFIN","REGAPAR","REGAEDU","REGAREG",
						"ATBEMORT","ATBERETARD","ASNAT","AECHEC","AHEGMORT"};
			/*ORDERING = {"ACPIP","ACT","ADEGPL","APL","ASNAT","ACPIL",
						"ACFP","AEDUPL","APLBA","AECHEC","ACPFORT","ACTPL",
						"ANET","APLIN","_DEATH","ACPFAIBL","ACPPTM","ADEGNAT",
						"AREG","AEC","ACRV","AEDUNAT","ASCA","AEC2","ACRS","AEPC",
						"APLLI","AEC3","APLCC","ACJ","ACPJ","ACPROG","ACA","ACA2","ACP" };*/
			}

		
		/*const std::string PRIMARYm_location = "T:/Donnees/02_Courant/07_Outil_moyen_methode/01_Entretien_developpement/Interne/FMT/Entretien/Modeles_test/Prototype_Dec2023_TBE/PC_7002071_UA08152_FINAL.pri";
		const std::string CARTE = "Carte/PC_7002071_UA_U08152.shp";
		const std::string SCENARIO = "20_Regl_prov";
		const std::vector<std::string>AGGREGATES = { "REGAFIN","REGAPAR","REGAEDU","REGAREG","ATBEMORT","ATBERETARD","ASNAT","AECHEC"};
		const std::vector<std::string>ORDERING = {"ACPIP","ACT","ADEGPL","APL","ASNAT","ACPIL",
													"ACFP","AEDUPL","APLBA","AECHEC","ACPFORT","ACTPL",
													"ANET","APLIN","_DEATH","ACPFAIBL","ACPPTM","ADEGNAT",
													"AREG","AEC","ACRV","AEDUNAT","ASCA","AEC2","ACRS","AEPC",
													"APLLI","AEC3","APLCC","ACJ","ACPJ","ACPROG","ACA","ACA2","ACP"};*/
		//const std::string OUTPUT_DIRECTORY = "outputs/";
		const std::string OUTPUT_DIRECTORY = "../../tests/AggregateActions/";
		Parser::FMTModelParser ModelParser;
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
		errors.push_back(Exception::FMTexc::FMTdeathwithlock);
		errors.push_back(Exception::FMTexc::FMTempty_schedules);
		errors.push_back(Exception::FMTexc::FMTinvalid_geometry);
		ModelParser.setErrorsToWarnings(errors);
		const std::vector<std::string>SCENARIOS(1, SCENARIO);
		const std::vector<Models::FMTModel> MODELS = ModelParser.readproject(PRIMARYm_location, SCENARIOS);
		const std::vector<Core::FMTSchedule>SCHEDULES = ModelParser.readSchedules(PRIMARYm_location, MODELS).at(0);
		Models::FMTLpModel Optimization1(MODELS.at(0), Models::FMTSolverInterface::CLP);

		//ModelParser.writeToProject(OUTPUT_DIRECTORY + "test.pri", Optimization1);


		Optimization1.FMTModel::setParameter(Models::FMTdblmodelparameters::TOLERANCE, 0.01);
		Optimization1.FMTModel::setParameter(Models::FMTintmodelparameters::PRESOLVE_ITERATIONS, 10);
		Optimization1.FMTModel::setParameter(Models::FMTintmodelparameters::LENGTH, std::min(static_cast<int>(SCHEDULES.size()), 3));
		Optimization1.doPlanning(false, SCHEDULES);

		if (ORDERING.empty())
			{
			ORDERING = MODELS.at(0).getSchedulesPriorities(SCHEDULES);
			}
		const Models::FMTModel AGGREGATED_MODEL = MODELS.at(0).aggregateAllActions(AGGREGATES, ORDERING);
		ModelParser.writeToProject(OUTPUT_DIRECTORY + SCENARIO +".pri", AGGREGATED_MODEL);
		if (!SCHEDULES.empty())
			{
			Parser::FMTScheduleParser SCHEDULE_PARSER;
			const std::vector<Core::FMTSchedule>NEWSCHEDULE = AGGREGATED_MODEL.aggregateSchedules(SCHEDULES); // agg 2
			SCHEDULE_PARSER.write(NEWSCHEDULE, OUTPUT_DIRECTORY + SCENARIO + ".seq"); // write 3
			}
		const std::vector<std::string>ROOT(1,"ROOT");
		const std::vector<Models::FMTModel> READMODELS = ModelParser.readproject(OUTPUT_DIRECTORY + SCENARIO + ".pri", ROOT);
		const std::vector<Core::FMTSchedule>READSCHEDULE = ModelParser.readSchedules(OUTPUT_DIRECTORY + SCENARIO + ".pri", READMODELS).at(0); //read 1
		Models::FMTSesModel Simulation(READMODELS.at(0));
		Parser::FMTAreaParser areaParser;
		const boost::filesystem::path BASE_PATH = boost::filesystem::path(PRIMARYm_location).parent_path();
		const std::string MAPm_location = (BASE_PATH / boost::filesystem::path(CARTE)).string();
		const int SIZE = 2000;
		const Spatial::FMTForest FOREST = areaParser.vectormaptoFMTforest(MAPm_location, SIZE, Simulation.getThemes(), "AGE", "SUPERFICIE", 1, 0.0001, "STANLOCK");
		Simulation.setInitialMapping(FOREST);
		std::vector<Core::FMTTransition>NewTransitions;
		for (const Core::FMTTransition& TRANSITION : Simulation.getTransitions())
			{
			NewTransitions.push_back(TRANSITION.single());
			}
		Simulation.setTransitions(NewTransitions);
		Simulation.FMTModel::setParameter(Models::FMTintmodelparameters::PRESOLVE_ITERATIONS, 10);
		Simulation.FMTModel::setParameter(Models::FMTintmodelparameters::NUMBER_OF_ITERATIONS, 1);
		Simulation.FMTModel::setParameter(Models::FMTintmodelparameters::LENGTH, std::min(static_cast<int>(READSCHEDULE.size()),3));
		Simulation.doPlanning(true, READSCHEDULE);
		areaParser.writeDisturbances(OUTPUT_DIRECTORY, Simulation.getSpSchedule(),
			Simulation.getActions(), Simulation.getThemes(), 1);

		
	}else {
		Logging::FMTDefaultLogger() << "FMT needs to be compiled with OSI" << "\n";
	}
#endif 
	return 0;
}

