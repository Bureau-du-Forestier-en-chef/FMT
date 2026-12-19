/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "ModelParameters.h"

#include "FMTException.h"
#include "FMTModel.h"

namespace FMTWrapper::Backend
{
    namespace
    {
        static_assert(
            static_cast<int>(IntegerModelParameter::MoveSizeFactor) + 1 ==
            Models::LastIntModelParam,
            "Update IntegerModelParameter when FMT adds an integer model parameter.");
        static_assert(
            static_cast<int>(RealModelParameter::AnnealingRate) + 1 ==
            Models::LastDblModelParam,
            "Update RealModelParameter when FMT adds a real model parameter.");
        static_assert(
            static_cast<int>(BooleanModelParameter::QuietLogging) + 1 ==
            Models::LastBoolModelParam,
            "Update BooleanModelParameter when FMT adds a boolean model parameter.");
        static_assert(
            static_cast<int>(TextModelParameter::WorkingDirectory) + 1 ==
            Models::LastStrModelParam,
            "Update TextModelParameter when FMT adds a text model parameter.");

        [[noreturn]] void raiseRangeError(
            const Models::FMTModel& p_model,
            const std::string& p_message,
            const char* p_method)
        {
            p_model.getExceptionHandler()->raise(
                Exception::FMTexc::FMTrangeerror,
                p_message,
                p_method,
                __LINE__,
                __FILE__);
        }

        Models::FMTintmodelparameters toFmt(
            const Models::FMTModel& p_model,
            IntegerModelParameter p_parameter)
        {
            switch (p_parameter)
            {
            case IntegerModelParameter::Length: return Models::FMTintmodelparameters::LENGTH;
            case IntegerModelParameter::Seed: return Models::FMTintmodelparameters::SEED;
            case IntegerModelParameter::NumberOfIterations: return Models::FMTintmodelparameters::NUMBER_OF_ITERATIONS;
            case IntegerModelParameter::PresolveIterations: return Models::FMTintmodelparameters::PRESOLVE_ITERATIONS;
            case IntegerModelParameter::NumberOfThreads: return Models::FMTintmodelparameters::NUMBER_OF_THREADS;
            case IntegerModelParameter::MatrixType: return Models::FMTintmodelparameters::MATRIX_TYPE;
            case IntegerModelParameter::Update: return Models::FMTintmodelparameters::UPDATE;
            case IntegerModelParameter::MaxMoves: return Models::FMTintmodelparameters::MAX_MOVES;
            case IntegerModelParameter::MaxAcceptedCycleMoves: return Models::FMTintmodelparameters::MAX_ACCEPTED_CYCLE_MOVES;
            case IntegerModelParameter::MaxCycleMoves: return Models::FMTintmodelparameters::MAX_CYCLE_MOVES;
            case IntegerModelParameter::WarmUpIterations: return Models::FMTintmodelparameters::WARM_UP_ITERATIONS;
            case IntegerModelParameter::MinimalAcceptedMoves: return Models::FMTintmodelparameters::MINIMAL_ACCEPTED_MOVES;
            case IntegerModelParameter::UpdatePeriodFactor: return Models::FMTintmodelparameters::UPDATE_PERIOD_FACTOR;
            case IntegerModelParameter::SolutionMergeIterations: return Models::FMTintmodelparameters::SOLUTION_MERGE_ITERATIONS;
            case IntegerModelParameter::MaxNonAcceptedMovesForTabou: return Models::FMTintmodelparameters::MAX_NON_ACCEPTED_MOVES_FOR_TABOU;
            case IntegerModelParameter::TabouFlush: return Models::FMTintmodelparameters::TABOU_FLUSH;
            case IntegerModelParameter::MoveSizeFactor: return Models::FMTintmodelparameters::MOVE_SIZE_FACTOR;
            default: raiseRangeError(p_model, "Unknown integer model parameter.", "ModelParameters::toFmt");
            }
        }

        Models::FMTdblmodelparameters toFmt(
            const Models::FMTModel& p_model,
            RealModelParameter p_parameter)
        {
            switch (p_parameter)
            {
            case RealModelParameter::Tolerance: return Models::FMTdblmodelparameters::TOLERANCE;
            case RealModelParameter::GoalingScheduleWeight: return Models::FMTdblmodelparameters::GOALING_SCHEDULE_WEIGHT;
            case RealModelParameter::InitialAcceptanceProbability: return Models::FMTdblmodelparameters::INITIAL_ACCEPTANCE_PROBABILITY;
            case RealModelParameter::AnnealingRate: return Models::FMTdblmodelparameters::ANNEALING_RATE;
            default: raiseRangeError(p_model, "Unknown real model parameter.", "ModelParameters::toFmt");
            }
        }

        Models::FMTboolmodelparameters toFmt(
            const Models::FMTModel& p_model,
            BooleanModelParameter p_parameter)
        {
            switch (p_parameter)
            {
            case BooleanModelParameter::ForcePartialBuild: return Models::FMTboolmodelparameters::FORCE_PARTIAL_BUILD;
            case BooleanModelParameter::StrictlyPositive: return Models::FMTboolmodelparameters::STRICTLY_POSITIVE;
            case BooleanModelParameter::Postsolve: return Models::FMTboolmodelparameters::POSTSOLVE;
            case BooleanModelParameter::ShowLockInSchedules: return Models::FMTboolmodelparameters::SHOW_LOCK_IN_SCHEDULES;
            case BooleanModelParameter::PresolveCanRemoveStaticThemes: return Models::FMTboolmodelparameters::PRESOLVE_CAN_REMOVE_STATIC_THEMES;
            case BooleanModelParameter::DebugMatrix: return Models::FMTboolmodelparameters::DEBUG_MATRIX;
            case BooleanModelParameter::SetSolutionThrow: return Models::FMTboolmodelparameters::SETSOLUTION_THROW;
            case BooleanModelParameter::QuietLogging: return Models::FMTboolmodelparameters::QUIET_LOGGING;
            default: raiseRangeError(p_model, "Unknown boolean model parameter.", "ModelParameters::toFmt");
            }
        }

        Models::FMTstrmodelparameters toFmt(
            const Models::FMTModel& p_model,
            TextModelParameter p_parameter)
        {
            switch (p_parameter)
            {
            case TextModelParameter::SolverColdStart: return Models::FMTstrmodelparameters::SOLVER_COLD_START;
            case TextModelParameter::SolverWarmStart: return Models::FMTstrmodelparameters::SOLVER_WARM_START;
            case TextModelParameter::WorkingDirectory: return Models::FMTstrmodelparameters::WORKING_DIRECTORY;
            default: raiseRangeError(p_model, "Unknown text model parameter.", "ModelParameters::toFmt");
            }
        }
    }

    void ModelParameters::setParameter(
        Models::FMTModel& p_model,
        IntegerModelParameter p_parameter,
        int p_value)
    {
        if (p_parameter == IntegerModelParameter::Length && p_value < 1)
        {
            raiseRangeError(p_model, "Length must be at least 1.", "ModelParameters::setParameter");
        }

        if (!p_model.setParameter(toFmt(p_model, p_parameter), p_value))
        {
            raiseRangeError(p_model, "The model rejected the integer parameter value.", "ModelParameters::setParameter");
        }
    }

    void ModelParameters::setParameter(
        Models::FMTModel& p_model,
        RealModelParameter p_parameter,
        double p_value)
    {
        if (!p_model.setParameter(toFmt(p_model, p_parameter), p_value))
        {
            raiseRangeError(p_model, "The model rejected the real parameter value.", "ModelParameters::setParameter");
        }
    }

    void ModelParameters::setParameter(
        Models::FMTModel& p_model,
        BooleanModelParameter p_parameter,
        bool p_value)
    {
        if (!p_model.setParameter(toFmt(p_model, p_parameter), p_value))
        {
            raiseRangeError(p_model, "The model rejected the boolean parameter value.", "ModelParameters::setParameter");
        }
    }

    void ModelParameters::setParameter(
        Models::FMTModel& p_model,
        TextModelParameter p_parameter,
        const std::string& p_value)
    {
        if (!p_model.setParameter(toFmt(p_model, p_parameter), p_value))
        {
            raiseRangeError(p_model, "The model rejected the text parameter value.", "ModelParameters::setParameter");
        }
    }

    int ModelParameters::getParameter(
        const Models::FMTModel& p_model,
        IntegerModelParameter p_parameter)
    {
        return p_model.getParameter(toFmt(p_model, p_parameter));
    }

    double ModelParameters::getParameter(
        const Models::FMTModel& p_model,
        RealModelParameter p_parameter)
    {
        return p_model.getParameter(toFmt(p_model, p_parameter));
    }

    bool ModelParameters::getParameter(
        const Models::FMTModel& p_model,
        BooleanModelParameter p_parameter)
    {
        return p_model.getParameter(toFmt(p_model, p_parameter));
    }

    std::string ModelParameters::getParameter(
        const Models::FMTModel& p_model,
        TextModelParameter p_parameter)
    {
        return p_model.getParameter(toFmt(p_model, p_parameter));
    }
}
