/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/


#ifdef FMT_WITH_GDAL
#include "FMTAreaParser.h"
#include "FMTVersion.h"
#include "FMTDefaultLogger.h"
#include "FMTAreaParser.h"
#endif

int main()
{
    #ifdef FMT_WITH_GDAL
        Logging::FMTDefaultLogger().logStamp();
        const std::string modellocation = "../../../../Examples/Models/TWD_land/";
        const std::string	maplocation = modellocation + "/Carte/TWD_land.shp";
        const std::string	writelocation = "../../tests/ConvertVectorFieldToRaster/";
        Parser::FMTAreaParser areaparser;
        areaparser.vectorFieldToRaster(maplocation,writelocation+"AGE.tif",1420,"AGE",true);
        areaparser.vectorFieldToRaster(maplocation,writelocation+"THEME1.tif",1420,"THEME1",true);
    #endif
	return 0;
}
