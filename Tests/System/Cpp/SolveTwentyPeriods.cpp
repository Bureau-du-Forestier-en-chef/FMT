/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include <vector>
#include <cmath>
#ifdef FMT_WITH_OSI
	#include "FMTVersion.h"
	#include "FMTDefaultLogger.h"
	#include "FMTModelParser.h"
    #include "FMTLpModel.h"
    #include "FMTConstraint.h"
    #include "FMTFreeExceptionHandler.h"
    #include "FMTException.h"
#endif



int roundobjectivevalue(const double& value)
{
    return static_cast<int>((value < 0) ? std::floor(value) : std::ceil(value));
}

int main(int argc, char *argv[])
	{
	#ifdef FMT_WITH_OSI
	Logging::FMTDefaultLogger().logStamp();
    std::string primarylocation;
    std::string scenario;
	double objvalue;
	if (argc > 1)
		{
		primarylocation = argv[1];
		scenario = argv[2];
		objvalue = std::stod(argv[3]);
		}else {
		primarylocation = "T:/Donnees/02_Courant/07_Outil_moyen_methode/01_Entretien_developpement/Interne/FMT/Entretien/Modeles_test/FM/PC_7001892_U03772_SSP02.pri";
		scenario = "03_sc1a_bfecopt";
		objvalue = 216707.9809;
		}
	std::vector<Exception::FMTexc>errors;
	errors.push_back(Exception::FMTexc::FMTmissingyield);
	errors.push_back(Exception::FMTexc::FMToutput_missing_operator);
	errors.push_back(Exception::FMTexc::FMToutput_too_much_operator);
	errors.push_back(Exception::FMTexc::FMTinvalidyield_number);
	errors.push_back(Exception::FMTexc::FMTundefinedoutput_attribute);
	errors.push_back(Exception::FMTexc::FMToveridedyield);
	Parser::FMTModelParser modelparser;
	modelparser.setDefaultExceptionHandler();
	modelparser.setErrorsToWarnings(errors);
    const std::vector<std::string>scenarios(1, scenario);
    const std::vector<Models::FMTModel> models = modelparser.readproject(primarylocation, scenarios);
   
		Models::FMTSolverInterface solverinterface = Models::FMTSolverInterface::CLP;
        if(Version::FMTVersion::hasFeature("MOSEK"))
        {
			solverinterface = Models::FMTSolverInterface::MOSEK;
        }
		Models::FMTLpModel optimizationmodel(models.at(0), solverinterface);
        optimizationmodel.setStrictlyPositivesOutputsMatrix();
		for (size_t period = 0; period < 20; ++period)
		{
			optimizationmodel.buildPeriod();
		}
		std::vector<Core::FMTConstraint>constraints = optimizationmodel.getConstraints();
		const Core::FMTConstraint objective = constraints.at(0);
		constraints.erase(constraints.begin());
		for (const Core::FMTConstraint& constraint : constraints)
		{
			optimizationmodel.setConstraint(constraint);
		}
		optimizationmodel.setObjective(objective);
		if (optimizationmodel.initialSolve())
			{
                const double modelobjvalue = optimizationmodel.getObjValue();
                if(roundobjectivevalue(objvalue) != roundobjectivevalue(modelobjvalue)) 
                {
                    std::string message = "Optimizing the model gave a different goal value than expected : \n\tResult : "+std::to_string(roundobjectivevalue(modelobjvalue))+"\n\tExpected : "+std::to_string(roundobjectivevalue(objvalue));
                    //Logging::FMTLogger()<< message <<"\n";
					Exception::FMTFreeExceptionHandler().raise(Exception::FMTexc::FMTfunctionfailed, message,
						"TestSimpleplanning20p", 48, primarylocation);
                }
			}else{
			std::string message = "The model is unsolvable.";
				Exception::FMTFreeExceptionHandler().raise(Exception::FMTexc::FMTfunctionfailed, message,
					"TestSimpleplanning20p", 46, primarylocation);
            }
	#endif
	return 0;
	}

