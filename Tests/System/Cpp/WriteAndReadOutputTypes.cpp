/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "FMTModelParser.h"
#include "FMTFreeExceptionHandler.h"
#ifdef FMT_WITH_OSI
#include "FMTLpModel.h"
#endif

int main(int argc, char* argv[])
{
#ifdef FMT_WITH_OSI
	const std::string primarylocation = std::string(argv[1]);
	const std::vector<std::string>scenarios(1, std::string(argv[2]));
	const size_t N_OUTPUT = static_cast<size_t>(std::stoi(std::string(argv[3])));
	//const std::vector<std::string>scenarios(1, "output_type");
	//const std::string primarylocation = "../../../../Examples/Models/TWD_land/TWD_land.pri";
	//const std::string primarylocation = "D:/CC_modele_feu/WS_CC/Feux_2023_ouest_V01.pri";
	Parser::FMTModelParser modelparser;
	modelparser.setDefaultExceptionHandler();
	const std::string outdir = "../../tests/WriteAndReadOutputTypes/";
	std::vector<Exception::FMTexc>errors;
	errors.push_back(Exception::FMTexc::FMTmissingyield);
	errors.push_back(Exception::FMTexc::FMToutput_too_much_operator);
	errors.push_back(Exception::FMTexc::FMTinvalidyield_number);
	errors.push_back(Exception::FMTexc::FMToveridedyield);
	errors.push_back(Exception::FMTexc::FMTdeathwithlock);
	modelparser.setErrorsToWarnings(errors);
	//const std::vector<std::string>scenarios(1, "tactique");
	//const std::vector<std::string>scenarios(1, "strategique");
	const std::vector<Models::FMTModel> models = modelparser.readproject(primarylocation, scenarios);
	//optmodel.writeLp("D:/FMT/build/release/tests/testmodelwriter/strategic");
	//return 0;
	modelparser.write(models.at(0), outdir); // On va chercher le modèle
	const std::vector<Models::FMTModel> rereadmodels = modelparser.readproject(outdir + models.at(0).getName() + ".pri", std::vector<std::string>(1, "ROOT"));
	
	#ifdef FMT_WITH_MOSEK
			Models::FMTLpModel optmodel = Models::FMTLpModel(rereadmodels.at(0), 
				Models::FMTSolverInterface::MOSEK);
		#else
		Models::FMTLpModel optmodel = Models::FMTLpModel(rereadmodels.at(0), 
			Models::FMTSolverInterface::CLP);
		#endif
	//modelparser.write(optmodel, outdir+"other/");
	if (optmodel.getOutputs().size() != N_OUTPUT)
	{
		std::cout << "ok" << std::endl;
		Exception::FMTFreeExceptionHandler().raise(Exception::FMTexc::FMTfunctionfailed, "Mauvais output",
			"FMTsetsolution", __LINE__, primarylocation);
	}
#endif
	return 0;
}
