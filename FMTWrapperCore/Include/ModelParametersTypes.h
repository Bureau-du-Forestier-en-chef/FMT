/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef FMTWRAPPERCORE_MODELPARAMETERSTYPES_HEADER
#define FMTWRAPPERCORE_MODELPARAMETERSTYPES_HEADER

namespace FMTWrapper::Backend
{
    /** Integer model parameters exposed without FMTlib types. */
    enum class IntegerModelParameter
    {
        Length = 0,
        Seed = 1,
        NumberOfIterations = 2,
        PresolveIterations = 3,
        NumberOfThreads = 4,
        MatrixType = 5,
        Update = 6,
        MaxMoves = 7,
        MaxAcceptedCycleMoves = 8,
        MaxCycleMoves = 9,
        WarmUpIterations = 10,
        MinimalAcceptedMoves = 11,
        UpdatePeriodFactor = 12,
        SolutionMergeIterations = 13,
        MaxNonAcceptedMovesForTabou = 14,
        TabouFlush = 15,
        MoveSizeFactor = 16
    };

    /** Real-valued model parameters exposed without FMTlib types. */
    enum class RealModelParameter
    {
        Tolerance = 0,
        GoalingScheduleWeight = 1,
        InitialAcceptanceProbability = 2,
        AnnealingRate = 3
    };

    /** Boolean model parameters exposed without FMTlib types. */
    enum class BooleanModelParameter
    {
        ForcePartialBuild = 0,
        StrictlyPositive = 1,
        Postsolve = 2,
        ShowLockInSchedules = 3,
        PresolveCanRemoveStaticThemes = 4,
        DebugMatrix = 5,
        SetSolutionThrow = 6,
        QuietLogging = 7,
        UseBranchAndBound = 8
    };

    /** Text model parameters exposed without FMTlib types. */
    enum class TextModelParameter
    {
        SolverColdStart = 0,
        SolverWarmStart = 1,
        WorkingDirectory = 2
    };
}

#endif // FMTWRAPPERCORE_MODELPARAMETERSTYPES_HEADER
