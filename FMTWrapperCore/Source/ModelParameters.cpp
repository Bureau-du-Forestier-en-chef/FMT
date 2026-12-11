/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "ModelParameters.h"

#include "FMTException.h"
#include "FMTFreeExceptionHandler.h"
#include "FMTModel.h"
#include "FMTModelParameters.h"

#include <string>

namespace FMTWrapper::Backend
{
    namespace
    {
        // When one of these fails, FMTlib gained a parameter: mirror it in
        // ModelParametersTypes.h and in the conversions below.
        static_assert(static_cast<int>(Models::LastIntModelParam) == 17,
            "A Models::FMTintmodelparameters value is not mirrored by IntegerModelParameter");
        static_assert(static_cast<int>(Models::LastDblModelParam) == 4,
            "A Models::FMTdblmodelparameters value is not mirrored by RealModelParameter");
        static_assert(static_cast<int>(Models::LastBoolModelParam) == 8,
            "A Models::FMTboolmodelparameters value is not mirrored by BooleanModelParameter");
        static_assert(static_cast<int>(Models::LastStrModelParam) == 3,
            "A Models::FMTstrmodelparameters value is not mirrored by TextModelParameter");

        // A value outside the enumeration, which only a cast can build, gives the end marker
        // of FMTlib: it is not a parameter, and the model refuses it.

        Models::FMTintmodelparameters toFmt(IntegerModelParameter p_key)
        {
            switch (p_key)
            {
            case IntegerModelParameter::Length: return Models::LENGTH;
            case IntegerModelParameter::Seed: return Models::SEED;
            case IntegerModelParameter::NumberOfIterations: return Models::NUMBER_OF_ITERATIONS;
            case IntegerModelParameter::PresolveIterations: return Models::PRESOLVE_ITERATIONS;
            case IntegerModelParameter::NumberOfThreads: return Models::NUMBER_OF_THREADS;
            case IntegerModelParameter::MatrixType: return Models::MATRIX_TYPE;
            case IntegerModelParameter::Update: return Models::UPDATE;
            case IntegerModelParameter::MaxMoves: return Models::MAX_MOVES;
            case IntegerModelParameter::MaxAcceptedCycleMoves: return Models::MAX_ACCEPTED_CYCLE_MOVES;
            case IntegerModelParameter::MaxCycleMoves: return Models::MAX_CYCLE_MOVES;
            case IntegerModelParameter::WarmUpIterations: return Models::WARM_UP_ITERATIONS;
            case IntegerModelParameter::MinimalAcceptedMoves: return Models::MINIMAL_ACCEPTED_MOVES;
            case IntegerModelParameter::UpdatePeriodFactor: return Models::UPDATE_PERIOD_FACTOR;
            case IntegerModelParameter::SolutionMergeIterations: return Models::SOLUTION_MERGE_ITERATIONS;
            case IntegerModelParameter::MaxNonAcceptedMovesForTabou: return Models::MAX_NON_ACCEPTED_MOVES_FOR_TABOU;
            case IntegerModelParameter::TabouFlush: return Models::TABOU_FLUSH;
            case IntegerModelParameter::MoveSizeFactor: return Models::MOVE_SIZE_FACTOR;
            }
            return Models::LastIntModelParam;
        }

        Models::FMTdblmodelparameters toFmt(RealModelParameter p_key)
        {
            switch (p_key)
            {
            case RealModelParameter::Tolerance: return Models::TOLERANCE;
            case RealModelParameter::GoalingScheduleWeight: return Models::GOALING_SCHEDULE_WEIGHT;
            case RealModelParameter::InitialAcceptanceProbability: return Models::INITIAL_ACCEPTANCE_PROBABILITY;
            case RealModelParameter::AnnealingRate: return Models::ANNEALING_RATE;
            }
            return Models::LastDblModelParam;
        }

        Models::FMTboolmodelparameters toFmt(BooleanModelParameter p_key)
        {
            switch (p_key)
            {
            case BooleanModelParameter::ForcePartialBuild: return Models::FORCE_PARTIAL_BUILD;
            case BooleanModelParameter::StrictlyPositive: return Models::STRICTLY_POSITIVE;
            case BooleanModelParameter::Postsolve: return Models::POSTSOLVE;
            case BooleanModelParameter::ShowLockInSchedules: return Models::SHOW_LOCK_IN_SCHEDULES;
            case BooleanModelParameter::PresolveCanRemoveStaticThemes: return Models::PRESOLVE_CAN_REMOVE_STATIC_THEMES;
            case BooleanModelParameter::DebugMatrix: return Models::DEBUG_MATRIX;
            case BooleanModelParameter::SetSolutionThrow: return Models::SETSOLUTION_THROW;
            case BooleanModelParameter::QuietLogging: return Models::QUIET_LOGGING;
            }
            return Models::LastBoolModelParam;
        }

        Models::FMTstrmodelparameters toFmt(TextModelParameter p_key)
        {
            switch (p_key)
            {
            case TextModelParameter::SolverColdStart: return Models::SOLVER_COLD_START;
            case TextModelParameter::SolverWarmStart: return Models::SOLVER_WARM_START;
            case TextModelParameter::WorkingDirectory: return Models::WORKING_DIRECTORY;
            }
            return Models::LastStrModelParam;
        }

        // FMTModel::setParameter returns false for the end marker, and also when it caught
        // an exception: either way the value did not change.
        template <typename FmtKey, typename Value>
        void apply(
            Models::FMTModel& p_model,
            FmtKey p_key,
            const Value& p_value)
        {
            if (!p_model.setParameter(p_key, p_value))
            {
                Exception::FMTFreeExceptionHandler().raise(
                    Exception::FMTexc::FMTrangeerror,
                    "the model refused the parameter " + std::to_string(static_cast<int>(p_key)),
                    "ModelParameters::setParameter",
                    __LINE__,
                    __FILE__);
            }
        }
    }

    void ModelParameters::setParameter(
        Models::FMTModel& p_model,
        IntegerModelParameter p_key,
        int p_value)
    {
        // FMTModelParameters::setIntParameter resizes the compress time from Length, and
        // reads the back of an empty vector, or iterates before its begin, under 1.
        if (p_key == IntegerModelParameter::Length && p_value < 1)
        {
            Exception::FMTFreeExceptionHandler().raise(
                Exception::FMTexc::FMTrangeerror,
                "the length must be at least 1 period, not " + std::to_string(p_value),
                "ModelParameters::setParameter",
                __LINE__,
                __FILE__);
            return;
        }

        apply(p_model, toFmt(p_key), p_value);
    }

    void ModelParameters::setParameter(
        Models::FMTModel& p_model,
        RealModelParameter p_key,
        double p_value)
    {
        apply(p_model, toFmt(p_key), p_value);
    }

    void ModelParameters::setParameter(
        Models::FMTModel& p_model,
        BooleanModelParameter p_key,
        bool p_value)
    {
        apply(p_model, toFmt(p_key), p_value);
    }

    void ModelParameters::setParameter(
        Models::FMTModel& p_model,
        TextModelParameter p_key,
        const std::string& p_value)
    {
        apply(p_model, toFmt(p_key), p_value);
    }

    int ModelParameters::getParameter(
        const Models::FMTModel& p_model,
        IntegerModelParameter p_key)
    {
        return p_model.getParameter(toFmt(p_key));
    }

    double ModelParameters::getParameter(
        const Models::FMTModel& p_model,
        RealModelParameter p_key)
    {
        return p_model.getParameter(toFmt(p_key));
    }

    bool ModelParameters::getParameter(
        const Models::FMTModel& p_model,
        BooleanModelParameter p_key)
    {
        return p_model.getParameter(toFmt(p_key));
    }

    std::string ModelParameters::getParameter(
        const Models::FMTModel& p_model,
        TextModelParameter p_key)
    {
        return p_model.getParameter(toFmt(p_key));
    }
}
