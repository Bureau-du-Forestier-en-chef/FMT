/*
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifdef FMTWITHOSI
#include "FMTAction.h"
#include "FMTLpModel.h"
#include "FMTModelParameters.h"
#include "FMTModelParser.h"
#include "FMTDefaultLogger.h"
#include "FMTOutputNode.h"
#include "FMTMask.h"
#include "FMTTheme.h"
#include "FMTOpAreaSchedulerTask.h"
#include "FMTOperatingAreaScheduler.h"
#include "FMTTaskHandler.h"
#include "FMTSchedule.h"
#include "FMTFreeExceptionHandler.h"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>
#endif

int main(int argc, char* argv[])
{
#ifdef FMTWITHOSI
    const bool useBranchAndBound = argc > 1 && std::string(argv[1]) == "true";
    const std::string modelFolder("../../../../Examples/Models/TWD_land/");
    const std::string primaryLocation = modelFolder + "TWD_land.pri";
    const std::vector<std::string> scenarios(1, "cos_pass");

    Parser::FMTModelParser modelParser;
    modelParser.setDefaultExceptionHandler();
    const std::vector<Models::FMTModel> models = modelParser.readproject(primaryLocation, scenarios);
    Models::FMTLpModel optimizationModel(models.at(0), Models::FMTSolverInterface::CLP);
    optimizationModel.setParameter(Models::FMTintmodelparameters::LENGTH, 5);
    optimizationModel.setParameter(Models::FMTintmodelparameters::NUMBER_OF_THREADS, 1);
    optimizationModel.setParameter(Models::FMTboolmodelparameters::STRICTLY_POSITIVE, true);

    if (useBranchAndBound)
    {
        optimizationModel.setParameter(Models::FMTboolmodelparameters::USE_BRANCH_AND_BOUND, true);
    }
    else if (optimizationModel.getParameter(Models::FMTboolmodelparameters::USE_BRANCH_AND_BOUND))
    {
        Exception::FMTFreeExceptionHandler().raise(
            Exception::FMTexc::FMTfunctionfailed,
            "USE_BRANCH_AND_BOUND must be false by default",
            "RunOpAreaSchedulerBranchAndBound", __LINE__, primaryLocation);
    }

    // The public TWD_land/cos_pass scenario defines YOUVERT and has an action that uses it.
    const std::string aggregateName("~BFECOPTOUTPUTYOUVERT~");
    const std::vector<Core::FMTTheme> themes = optimizationModel.getThemes();
    std::vector<Core::FMTAction> actions;
    std::vector<std::string> operatingAreaAttributes;
    bool foundYouvertAction = false;
    for (Core::FMTAction action : optimizationModel.getActions())
    {
        if (action.useYield("YOUVERT"))
        {
            foundYouvertAction = true;
            const std::vector<std::string> aggregates = action.getAggregates();
            if (std::find(aggregates.begin(), aggregates.end(), aggregateName) != aggregates.end())
            {
                Exception::FMTFreeExceptionHandler().raise(
                    Exception::FMTexc::FMTfunctionfailed,
                    "The reserved operating-area aggregate already exists",
                    "RunOpAreaSchedulerBranchAndBound", __LINE__, primaryLocation);
            }
            action.pushAggregate(aggregateName);

            // Only create operating areas for masks whose specifications actually use YOUVERT.
            for (const auto& specification : action)
            {
                const std::vector<std::string>& yields = specification.second.getYlds();
                if (std::find(yields.begin(), yields.end(), "YOUVERT") == yields.end())
                {
                    continue;
                }
                const std::string& attribute = specification.first.getAttribute(themes.at(0));
                if (attribute == "?")
                {
                    // A wildcard covers every narrower first-theme mask.
                    operatingAreaAttributes.assign(1, "?");
                }
                else if (attribute != "NA" &&
                    std::find(operatingAreaAttributes.begin(), operatingAreaAttributes.end(), "?")
                        == operatingAreaAttributes.end() &&
                    std::find(operatingAreaAttributes.begin(), operatingAreaAttributes.end(), attribute)
                        == operatingAreaAttributes.end())
                {
                    operatingAreaAttributes.push_back(attribute);
                }
            }
        }
        actions.push_back(action);
    }
    if (!foundYouvertAction)
    {
        Exception::FMTFreeExceptionHandler().raise(
            Exception::FMTexc::FMTfunctionfailed,
            "The test scenario must contain an action using YOUVERT",
            "RunOpAreaSchedulerBranchAndBound", __LINE__, primaryLocation);
    }
    optimizationModel.setActions(actions);

    if (operatingAreaAttributes.empty())
    {
        Exception::FMTFreeExceptionHandler().raise(
            Exception::FMTexc::FMTfunctionfailed,
            "The test scenario must define a usable operating-area mask for YOUVERT",
            "RunOpAreaSchedulerBranchAndBound", __LINE__, primaryLocation);
    }

    const std::vector<std::string> wildcardMask(themes.size(), "?");
    const Core::FMTOutputNode outputNode(Core::FMTMask(wildcardMask, themes), aggregateName);

    // Build non-overlapping operating areas from the actual YOUVERT specifications.
    std::vector<Heuristics::FMTOperatingAreaScheme> operatingAreas;
    const int startingPeriod = optimizationModel.getParameter(Models::FMTintmodelparameters::UPDATE);
    for (const std::string& attribute : operatingAreaAttributes)
    {
        std::vector<std::string> mask(themes.size(), "?");
        mask.at(0) = attribute;
        const Core::FMTMask operatingAreaMask(mask, themes);
        operatingAreas.emplace_back(
            Heuristics::FMTOperatingArea(operatingAreaMask, 0.0),
            2, 6, 6, 3, 0, startingPeriod, 0.0);
    }

    const std::string outputLocation("../../tests/RunOpAreaSchedulerBranchAndBound/cos_pass");
    std::unique_ptr<Parallel::FMTTask> mainTask(new Parallel::FMTOpAreaSchedulerTask(
        optimizationModel,
        operatingAreas,
        outputNode,
        outputLocation,
        "YOUVERT",
        1,
        120));
    Parallel::FMTTaskHandler handler(mainTask, 1);
    handler.setTaskLogger();
    handler.conccurentRun();
    mainTask->finalize();

    // Verify that the task wrote a readable model and schedule for both parameter values.
    const std::vector<Models::FMTModel> resultModels = modelParser.readproject(
        outputLocation + ".pri", std::vector<std::string>(1, "ROOT"));
    Models::FMTLpModel resultModel(resultModels.at(0), Models::FMTSolverInterface::CLP);
    resultModel.setParameter(Models::FMTintmodelparameters::LENGTH, 5);
    resultModel.setParameter(Models::FMTboolmodelparameters::STRICTLY_POSITIVE, true);
    resultModel.setParameter(Models::FMTdblmodelparameters::TOLERANCE, 0.01);
    const std::vector<Core::FMTSchedule> schedules = modelParser.readSchedules(
        outputLocation + ".pri", resultModels).at(0);
    if (!resultModel.doPlanning(false, schedules))
    {
        Exception::FMTFreeExceptionHandler().raise(
            Exception::FMTexc::FMTfunctionfailed,
            "The operating-area scheduler did not write a readable schedule",
            "RunOpAreaSchedulerBranchAndBound", __LINE__, primaryLocation);
    }
#else
    (void)argc;
    (void)argv;
    return 77;
#endif
    return 0;
}
