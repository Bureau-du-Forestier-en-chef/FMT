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
#endif

int main(int argc, char* argv[])
{
#ifdef FMT_WITH_GDAL
    Logging::FMTDefaultLogger().logStamp();
    std::string primarylocation;
    std::string scenario;
    int side;//196
    std::string	maplocation;// modellocation + "/Carte/TWD_land.shp";
    std::string	writelocation;
    if (argc > 1)
    {
        std::string vals = argv[1];
        std::vector<std::string>results;
        boost::split(results, vals, boost::is_any_of("|"));
        primarylocation = results.at(0);
        scenario = results.at(1);
        side = std::stoi(results.at(2));//196
        maplocation = argv[2];// modellocation + "/Carte/TWD_land.shp";
        writelocation = argv[3];// "../../tests/MapToForest/";
    }else {
        primarylocation = "T:/Donnees/Usagers/PICBR1/PC9424_U08551_DET/PC_9424_U08551_4_Vg1_2023_vSSP03.pri";
        scenario = "14_Sc5_Determin_apsp";
        side = 196;
        maplocation = "T:/Donnees/Usagers/PICBR1/PC9424_U08551_DET/Carte/PC_9424_UA_U08551.shp";// modellocation + "/Carte/TWD_land.shp";
        writelocation =  "../../tests/MapToForest/";
    }
   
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
    errors.push_back(Exception::FMTexc::FMTinvalid_geometry);
    mparser.setErrorsToWarnings(errors);
    const std::vector<std::string>scenarios(1, scenario);
    const std::vector<Models::FMTModel> models = mparser.readproject(primarylocation, scenarios);
    const std::vector<Core::FMTTheme> themes = models.at(0).getThemes();
    Parser::FMTAreaParser areaparser;
    //areaparser.setDefaultExceptionHandler();
    Spatial::FMTForest forest = areaparser.vectormaptoFMTforest(maplocation,side,themes,"AGE","SUPERFICIE",1,0.0001, lockfield,0.0,writelocation,false);
    areaparser.write(forest.getArea(), writelocation + "area.are");
#endif
	return 0;
}
