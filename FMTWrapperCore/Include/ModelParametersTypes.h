/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef FMTWRAPPERCORE_MODELPARAMETERSTYPES_HEADER
#define FMTWRAPPERCORE_MODELPARAMETERSTYPES_HEADER

namespace FMTWrapper::Backend
{
    /**
     * @brief Integer parameters of a scenario.
     *
     * Each value mirrors a Models::FMTintmodelparameters of FMTlib, which the interface
     * cannot see. The conversion lives in ModelParameters.cpp, where a static_assert fails the
     * build when FMTlib gains a parameter that is not mirrored here.
     */
    enum class IntegerModelParameter
    {
        Length,                 ///< Number of periods to optimize or simulate, at least 1.
        Seed,                   ///< Seed of the stochastic processes.
        NumberOfIterations,     ///< Iterations of the greedy reference build.
        PresolveIterations,     ///< Iterations of the presolve.
        NumberOfThreads,        ///< Threads used by the solver.
        MatrixType,             ///< Matrix type of the forest model: 1, 2 or 3.
        Update,                 ///< Period at which the update stops (excluded).
        MaxMoves,               ///< Maximal number of moves of the annealing.
        MaxAcceptedCycleMoves,  ///< Maximal number of accepted moves per cycle.
        MaxCycleMoves,          ///< Maximal number of moves per cycle.
        WarmUpIterations,       ///< Iterations of the annealing warm up.
        MinimalAcceptedMoves,   ///< Minimal number of accepted moves per cycle.
        UpdatePeriodFactor,     ///< Multiplicator factor of period 1.
        SolutionMergeIterations,///< Iterations of the greedy merge.
        MaxNonAcceptedMovesForTabou, ///< Non accepted moves before a move becomes tabou.
        TabouFlush,             ///< Iterations before the tabou list is flushed.
        MoveSizeFactor          ///< Factor applied to the size of a move.
    };

    /** @brief Real parameters of a scenario, mirror of Models::FMTdblmodelparameters. */
    enum class RealModelParameter
    {
        Tolerance,                  ///< Tolerance of the planning.
        GoalingScheduleWeight,      ///< Weight used to goal a schedule.
        InitialAcceptanceProbability, ///< Initial acceptance probability of the annealing.
        AnnealingRate               ///< Cooling rate of the annealing.
    };

    /** @brief Boolean parameters of a scenario, mirror of Models::FMTboolmodelparameters. */
    enum class BooleanModelParameter
    {
        ForcePartialBuild,          ///< Partial build of the graph when schedules are given.
        StrictlyPositive,           ///< Outputs used in constraints and objective are >= 0.
        Postsolve,                  ///< The planning returns a postsolved model.
        ShowLockInSchedules,        ///< Shows the locks in the schedules.
        PresolveCanRemoveStaticThemes, ///< The presolve may remove static themes in use.
        DebugMatrix,                ///< Writes the matrix when a solve fails.
        SetSolutionThrow,           ///< setSolution throws on an invalid solution.
        QuietLogging                ///< Silences the logging.
    };

    /** @brief Text parameters of a scenario, mirror of Models::FMTstrmodelparameters. */
    enum class TextModelParameter
    {
        SolverColdStart,            ///< Cold start parameters, in the scenario folder.
        SolverWarmStart,            ///< Warm start parameters, in the scenario folder.
        WorkingDirectory            ///< Working directory of the annealing.
    };
}

#endif
