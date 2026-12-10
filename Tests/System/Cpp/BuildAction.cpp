/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include <vector>
#include "FMTModel.h"
#include "FMTModelParser.h"
#include "FMTScheduleParser.h"
#include <boost/algorithm/string.hpp>
#include <boost/filesystem.hpp>
#include "FMTDefaultLogger.h"
#include "FMTLpModel.h"
#include <boost/filesystem.hpp>
#include <iostream>

std::string CreateModelSubdirectory(const std::string& priFilePath, const std::string& targetDirectory)
{
	boost::filesystem::path filePath(priFilePath);
	boost::filesystem::path newDir = boost::filesystem::path(targetDirectory) / filePath.stem();

	boost::system::error_code ec;
	if (!boost::filesystem::exists(newDir, ec))
	{
		if (!boost::filesystem::create_directories(newDir, ec))
		{
			return "";
		}
	}

	return newDir.string();
}



int main(int argc, char* argv[])
{
		Logging::FMTDefaultLogger().logStamp();
		std::string PRIMARYm_location;
		std::string SCENARIO;
		std::string TARGET_YIELD;
		std::string ACTION_NAME;
		if (argc > 1) {
			const std::string vals = argv[1];
			std::vector<std::string>results;
			boost::split(results, vals, boost::is_any_of("|"));

			PRIMARYm_location =  results.at(0);
			SCENARIO = results.at(1);
			TARGET_YIELD = argv[2];
			ACTION_NAME = argv[3];
		}
		else {
			PRIMARYm_location = "T:/Donnees/02_Courant/01_CPF/01_UA/_2028_2033/05151/40_Phase3/43_ModeleWS/03_Carbone/PC_10116_U05151_2028_MODB01.pri";
			SCENARIO = "200_StratReg_apsp";
			TARGET_YIELD = "YV_S_MORT";
			ACTION_NAME = "TBE";

		}
		const std::string OUTPUT_DIRECTORY = CreateModelSubdirectory(PRIMARYm_location, 
															"../../tests/BuildAction/");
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
		//Models::FMTLpModel optModel1(MODELS.at(0), Models::FMTSolverInterface::MOSEK);
		//optModel1.doPlanning(false, SCHEDULES);
		//Create a addTheme function that add a theme and update all mask taking a vector of string and a default value
		//Detect Yields
		//Split Yields
		//Default mask for first yield
		//Next mask for second yield
		//Add action based on first yield and transition to second yield.
		//Create a schedule based on area detected yield age...
		const Models::FMTModel BUILDED_MODEL = MODELS.at(0).buildAction(ACTION_NAME, TARGET_YIELD);
		ModelParser.writeToProject(OUTPUT_DIRECTORY + SCENARIO + ".pri", BUILDED_MODEL);
		Parser::FMTScheduleParser SCHEDULE_PARSER;
		const std::vector<Core::FMTSchedule> NEW_SCHEDULE = BUILDED_MODEL.buildSchedule(*BUILDED_MODEL.getActions().begin(), 
			MODELS.at(0),TARGET_YIELD, SCHEDULES);
		SCHEDULE_PARSER.write(NEW_SCHEDULE, OUTPUT_DIRECTORY + SCENARIO + ".seq");
		const std::vector<std::string>ROOT(1, "ROOT");
		const std::vector<Models::FMTModel> READMODELS = ModelParser.readproject(OUTPUT_DIRECTORY + SCENARIO + ".pri", ROOT);
		const std::vector<Core::FMTSchedule>READSCHEDULE = ModelParser.readSchedules(OUTPUT_DIRECTORY + SCENARIO + ".pri", READMODELS).at(0);
		//Models::FMTLpModel optModel(READMODELS.at(0), Models::FMTSolverInterface::MOSEK);
		//optModel.doPlanning(true);
	return 0;
}

