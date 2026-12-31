/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include <vector>
#ifdef FMT_WITH_GDAL
    #include "FMTForest.h"
    #include "FMTModelParser.h"
    #include "FMTAreaParser.h"
    #include "FMTVersion.h"
    #include "FMTDefaultLogger.h"
    #include "FMTAreaParser.h"
    #include "FMTForest.h"
    #include "FMTModel.h"
    #include "FMTTheme.h"
    #include <boost/filesystem.hpp>
#endif

int main(int argc, char* argv[])
{
    #ifdef FMT_WITH_GDAL
        Logging::FMTDefaultLogger().logStamp();
        std::string primarylocation;
        std::string scenario;
        int side;
        std::string	maplocation;
        std::string TARGET_YIELD;
        std::string ACTION_NAME;
        if (argc> 1)
        {
            const std::string vals = argv[1];
            std::vector<std::string>results;
            boost::split(results, vals, boost::is_any_of("|"));
            primarylocation = results.at(0);
            scenario = results.at(1);
            side = std::stoi(results.at(2));
            maplocation = results.at(3);
            TARGET_YIELD = argv[2];
            ACTION_NAME = argv[3];
        }else {
               primarylocation = "T:/Donnees/02_Courant/07_Outil_moyen_methode/01_Entretien_developpement/Interne/FMT/Entretien/Modeles_test/Prototype_Dec2023_TBE/PC_7002071_UA08152_FINAL.pri";
               scenario = "20_Regl_prov";
               side = 1420;
               maplocation = "Carte/PC_7002071_UA_U08152.shp";
               TARGET_YIELD = "YV_S_MORT";
               ACTION_NAME = "TBE";
            }
        const boost::filesystem::path BASE_PATH = boost::filesystem::path(primarylocation).parent_path();
        const std::string MAPm_location = (BASE_PATH / boost::filesystem::path(maplocation)).string();
        const std::string	writelocation =  "../../tests/BuildActionOnMap/";
        std::string lockfield;
        if (primarylocation.find("TWD_land")==std::string::npos)
        {
            lockfield = "STANLOCK";
        }
        Parser::FMTModelParser mparser;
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
        mparser.setErrorsToWarnings(errors);
        const std::vector<std::string>scenarios(1, scenario);
        const std::vector<Models::FMTModel> MODELS = mparser.readproject(primarylocation, scenarios);
        const Models::FMTModel BUILDED_MODEL = MODELS.at(0).buildAction(ACTION_NAME, TARGET_YIELD);
        const std::vector<Core::FMTTheme> themes = BUILDED_MODEL.getThemes();
        Parser::FMTAreaParser areaparser;
        //areaparser.setDefaultExceptionHandler();
        Spatial::FMTForest forest = areaparser.vectormaptoFMTforest(MAPm_location,side,themes,"AGE","SUPERFICIE",1,0.0001, lockfield,0.0);
        areaparser.writeForestExtended(forest,
            MAPm_location, themes, BUILDED_MODEL.getArea(), writelocation);

#endif
	return 0;
}
