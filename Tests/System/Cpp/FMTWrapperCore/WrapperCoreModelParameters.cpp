/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "Controller.h"
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
    void require(bool p_condition, const std::string& p_message)
    {
        if (!p_condition)
        {
            throw std::runtime_error(p_message);
        }
    }

    template<typename TAction>
    void requireException(TAction p_action, const std::string& p_message)
    {
        bool caught = false;
        try
        {
            p_action();
        }
        catch (...)
        {
            caught = true;
        }
        require(caught, p_message);
    }
}

int main(int argc, char* argv[])
{
    using FMTWrapper::Backend::BooleanModelParameter;
    using FMTWrapper::Backend::Controller;
    using FMTWrapper::Backend::IntegerModelParameter;
    using FMTWrapper::Backend::RealModelParameter;
    using FMTWrapper::Backend::TextModelParameter;

    if (argc < 3)
    {
        std::cerr << "Expected a project path and scenario name." << std::endl;
        return 1;
    }

    try
    {
        // Parameter metadata is available without loading a scenario.
        require(
            Controller::getModelParameterName(IntegerModelParameter::Length) == "Length",
            "The integer parameter name is incorrect.");
        require(
            Controller::getModelParameterDescription(IntegerModelParameter::Length) ==
                "Number of periods to optimize or simulate.",
            "The default parameter description is not English.");
        require(
            Controller::getModelParameterDescription(IntegerModelParameter::Length, true) ==
                "Nombre de périodes à optimiser ou à simuler.",
            "The French parameter description is incorrect.");
        require(
            Controller::getModelParameterName(RealModelParameter::Tolerance) == "Tolerance" &&
                !Controller::getModelParameterDescription(RealModelParameter::Tolerance).empty(),
            "Real parameter metadata is missing.");
        require(
            Controller::getModelParameterName(BooleanModelParameter::QuietLogging) ==
                "Quiet logging" &&
                !Controller::getModelParameterDescription(
                    BooleanModelParameter::QuietLogging, true).empty(),
            "Boolean parameter metadata is missing.");
        require(
            Controller::getModelParameterName(TextModelParameter::WorkingDirectory) ==
                "Working directory" &&
                !Controller::getModelParameterDescription(
                    TextModelParameter::WorkingDirectory).empty(),
            "Text parameter metadata is missing.");
        requireException(
            [&]() {
                static_cast<void>(Controller::getModelParameterName(
                    static_cast<IntegerModelParameter>(999)));
            },
            "An unknown parameter name was accepted.");

        // Every supported parameter must have a display name and both descriptions.
        for (const IntegerModelParameter PARAMETER : {
                 IntegerModelParameter::Length,
                 IntegerModelParameter::Seed,
                 IntegerModelParameter::NumberOfIterations,
                 IntegerModelParameter::PresolveIterations,
                 IntegerModelParameter::NumberOfThreads,
                 IntegerModelParameter::MatrixType,
                 IntegerModelParameter::Update,
                 IntegerModelParameter::MaxMoves,
                 IntegerModelParameter::MaxAcceptedCycleMoves,
                 IntegerModelParameter::MaxCycleMoves,
                 IntegerModelParameter::WarmUpIterations,
                 IntegerModelParameter::MinimalAcceptedMoves,
                 IntegerModelParameter::UpdatePeriodFactor,
                 IntegerModelParameter::SolutionMergeIterations,
                 IntegerModelParameter::MaxNonAcceptedMovesForTabou,
                 IntegerModelParameter::TabouFlush,
                 IntegerModelParameter::MoveSizeFactor })
        {
            require(
                !Controller::getModelParameterName(PARAMETER).empty() &&
                    !Controller::getModelParameterDescription(PARAMETER).empty() &&
                    !Controller::getModelParameterDescription(PARAMETER, true).empty(),
                "Integer parameter metadata is incomplete.");
        }
        for (const RealModelParameter PARAMETER : {
                 RealModelParameter::Tolerance,
                 RealModelParameter::GoalingScheduleWeight,
                 RealModelParameter::InitialAcceptanceProbability,
                 RealModelParameter::AnnealingRate })
        {
            require(
                !Controller::getModelParameterName(PARAMETER).empty() &&
                    !Controller::getModelParameterDescription(PARAMETER).empty() &&
                    !Controller::getModelParameterDescription(PARAMETER, true).empty(),
                "Real parameter metadata is incomplete.");
        }
        for (const BooleanModelParameter PARAMETER : {
                 BooleanModelParameter::ForcePartialBuild,
                 BooleanModelParameter::StrictlyPositive,
                 BooleanModelParameter::Postsolve,
                 BooleanModelParameter::ShowLockInSchedules,
                 BooleanModelParameter::PresolveCanRemoveStaticThemes,
                 BooleanModelParameter::DebugMatrix,
                 BooleanModelParameter::SetSolutionThrow,
                 BooleanModelParameter::QuietLogging,
                 BooleanModelParameter::UseBranchAndBound })
        {
            require(
                !Controller::getModelParameterName(PARAMETER).empty() &&
                    !Controller::getModelParameterDescription(PARAMETER).empty() &&
                    !Controller::getModelParameterDescription(PARAMETER, true).empty(),
                "Boolean parameter metadata is incomplete.");
        }
        for (const TextModelParameter PARAMETER : {
                 TextModelParameter::SolverColdStart,
                 TextModelParameter::SolverWarmStart,
                 TextModelParameter::WorkingDirectory })
        {
            require(
                !Controller::getModelParameterName(PARAMETER).empty() &&
                    !Controller::getModelParameterDescription(PARAMETER).empty() &&
                    !Controller::getModelParameterDescription(PARAMETER, true).empty(),
                "Text parameter metadata is incomplete.");
        }

        // Arrange
        Controller::setErrorsToWarnings({}, 10);
        Controller::addScenarios(argv[1], { argv[2], argv[2] });

        const int ORIGINAL_LENGTH =
            Controller::getModelParameter(0, IntegerModelParameter::Length);
        const int ORIGINAL_SECOND_SEED =
            Controller::getModelParameter(1, IntegerModelParameter::Seed);

        // Act
        Controller::setModelParameter(0, IntegerModelParameter::Seed, 471);
        Controller::setModelParameter(0, RealModelParameter::Tolerance, 0.0125);
        Controller::setModelParameter(0, BooleanModelParameter::QuietLogging, true);
        Controller::setModelParameter(0, BooleanModelParameter::UseBranchAndBound, true);
        Controller::setModelParameter(
            0, TextModelParameter::WorkingDirectory, "issue-471-working-directory");

        // Assert
        require(
            Controller::getModelParameter(0, IntegerModelParameter::Seed) == 471,
            "The integer parameter was not retained.");
        require(
            Controller::getModelParameter(0, RealModelParameter::Tolerance) == 0.0125,
            "The real parameter was not retained.");
        require(
            Controller::getModelParameter(0, BooleanModelParameter::QuietLogging),
            "The boolean parameter was not retained.");
        require(
            Controller::getModelParameter(0, BooleanModelParameter::UseBranchAndBound),
            "The branch-and-bound parameter was not retained.");
        require(
            Controller::getModelParameter(0, TextModelParameter::WorkingDirectory) ==
                "issue-471-working-directory",
            "The text parameter was not retained.");

        require(
            Controller::getModelParameter(1, IntegerModelParameter::Seed) == ORIGINAL_SECOND_SEED,
            "Updating scenario 0 changed scenario 1.");
        require(
            Controller::getModelParameter(0, IntegerModelParameter::Length) == ORIGINAL_LENGTH,
            "Changing the seed changed Length.");

        // Act and assert rejected boundary values without changing the cached value.
        for (const int INVALID_LENGTH : { 0, -1 })
        {
            requireException(
                [&]() {
                    Controller::setModelParameter(
                        0, IntegerModelParameter::Length, INVALID_LENGTH);
                },
                "An invalid Length was accepted.");
            require(
                Controller::getModelParameter(0, IntegerModelParameter::Length) == ORIGINAL_LENGTH,
                "A rejected Length changed the stored value.");
        }

        // Act and assert invalid enum values and scenario indexes.
        const IntegerModelParameter INVALID_PARAMETER =
            static_cast<IntegerModelParameter>(999);
        requireException(
            [&]() { Controller::getModelParameter(0, INVALID_PARAMETER); },
            "An unknown integer parameter was accepted for reading.");
        requireException(
            [&]() { Controller::setModelParameter(0, INVALID_PARAMETER, 1); },
            "An unknown integer parameter was accepted for writing.");

        for (const int INVALID_INDEX : { 2, -1 })
        {
            requireException(
                [&]() {
                    static_cast<void>(
                        Controller::getModelParameter(INVALID_INDEX, IntegerModelParameter::Seed));
                },
                "An out-of-range scenario index was accepted for reading.");
            requireException(
                [&]() {
                    Controller::setModelParameter(
                        INVALID_INDEX, IntegerModelParameter::Seed, 1);
                },
                "An out-of-range scenario index was accepted for writing.");
        }

        Controller::clearScenarios();
        std::cout << "WrapperCoreModelParameters passed." << std::endl;
        return 0;
    }
    catch (const std::exception& ERROR)
    {
        Controller::clearScenarios();
        std::cerr << ERROR.what() << std::endl;
        return 1;
    }
    catch (...)
    {
        Controller::clearScenarios();
        std::cerr << "Unexpected exception in WrapperCoreModelParameters." << std::endl;
        return 1;
    }
}
