/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "ModelParameters.h"

#include "FMTException.h"
#include "FMTModel.h"

#include <stdexcept>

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
            static_cast<int>(BooleanModelParameter::UseBranchAndBound) + 1 ==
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
            case BooleanModelParameter::UseBranchAndBound: return Models::FMTboolmodelparameters::USE_BRANCH_AND_BOUND;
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
    std::string ModelParameters::getParameterName(IntegerModelParameter p_parameter)
    {
        switch (p_parameter)
        {
        case IntegerModelParameter::Length: return "Length";
        case IntegerModelParameter::Seed: return "Seed";
        case IntegerModelParameter::NumberOfIterations: return "Number of iterations";
        case IntegerModelParameter::PresolveIterations: return "Presolve iterations";
        case IntegerModelParameter::NumberOfThreads: return "Number of threads";
        case IntegerModelParameter::MatrixType: return "Matrix type";
        case IntegerModelParameter::Update: return "Update period";
        case IntegerModelParameter::MaxMoves: return "Maximum moves";
        case IntegerModelParameter::MaxAcceptedCycleMoves: return "Maximum accepted cycle moves";
        case IntegerModelParameter::MaxCycleMoves: return "Maximum cycle moves";
        case IntegerModelParameter::WarmUpIterations: return "Warm-up iterations";
        case IntegerModelParameter::MinimalAcceptedMoves: return "Minimum accepted moves";
        case IntegerModelParameter::UpdatePeriodFactor: return "Update period factor";
        case IntegerModelParameter::SolutionMergeIterations: return "Solution merge iterations";
        case IntegerModelParameter::MaxNonAcceptedMovesForTabou: return "Maximum non-accepted tabu moves";
        case IntegerModelParameter::TabouFlush: return "Tabu flush interval";
        case IntegerModelParameter::MoveSizeFactor: return "Move size factor";
        default: throw std::invalid_argument("Unknown model parameter.");
        }
    }

    std::string ModelParameters::getParameterDescription(IntegerModelParameter p_parameter, bool p_french)
    {
        switch (p_parameter)
        {
        case IntegerModelParameter::Length: return p_french ? "Nombre de périodes à optimiser ou à simuler." : "Number of periods to optimize or simulate.";
        case IntegerModelParameter::Seed: return p_french ? "Graine utilisée par les processus stochastiques." : "Seed used by stochastic processes.";
        case IntegerModelParameter::NumberOfIterations: return p_french ? "Nombre d’itérations de la construction gloutonne de référence de la simulation spatiale." : "Number of iterations in the spatial simulation greedy reference build.";
        case IntegerModelParameter::PresolveIterations: return p_french ? "Nombre d’itérations utilisées lors du prétraitement du modèle." : "Number of iterations used during model presolve.";
        case IntegerModelParameter::NumberOfThreads: return p_french ? "Nombre de fils d’exécution utilisés par le solveur d’optimisation." : "Number of threads used by the optimization solver.";
        case IntegerModelParameter::MatrixType: return p_french ? "Type de matrice du modèle forestier (I, II ou III)." : "Forest model matrix type (I, II or III).";
        case IntegerModelParameter::Update: return p_french ? "Première période exclue de l’horizon de mise à jour de l’optimisation." : "Period at which model updating stops; that period remains in the optimization horizon.";
        case IntegerModelParameter::MaxMoves: return p_french ? "Nombre maximal de mouvements permis par le recuit simulé." : "Maximum number of moves allowed by simulated annealing.";
        case IntegerModelParameter::MaxAcceptedCycleMoves: return p_french ? "Nombre maximal de mouvements acceptés par cycle." : "Maximum number of accepted moves per cycle.";
        case IntegerModelParameter::MaxCycleMoves: return p_french ? "Nombre maximal de mouvements permis par cycle." : "Maximum number of moves allowed per cycle.";
        case IntegerModelParameter::WarmUpIterations: return p_french ? "Nombre d’itérations de la phase de réchauffement du recuit simulé." : "Number of iterations in the simulated annealing warm-up.";
        case IntegerModelParameter::MinimalAcceptedMoves: return p_french ? "Nombre minimal de mouvements acceptés requis avant d’autoriser un autre mouvement." : "Minimum accepted moves required before another move is allowed.";
        case IntegerModelParameter::UpdatePeriodFactor: return p_french ? "Facteur multiplicatif appliqué à la période 1." : "Multiplicative factor applied to period 1.";
        case IntegerModelParameter::SolutionMergeIterations: return p_french ? "Nombre d’itérations utilisées pour fusionner les solutions de façon gloutonne." : "Number of iterations used to merge solutions greedily.";
        case IntegerModelParameter::MaxNonAcceptedMovesForTabou: return p_french ? "Nombre de mouvements refusés avant qu’un mouvement devienne tabou." : "Number of rejected moves before a move becomes tabu.";
        case IntegerModelParameter::TabouFlush: return p_french ? "Nombre d’itérations entre les vidages de la liste tabou." : "Number of iterations between tabu-list flushes.";
        case IntegerModelParameter::MoveSizeFactor: return p_french ? "Facteur appliqué à la taille des mouvements." : "Factor applied to the move size.";
        default: throw std::invalid_argument("Unknown model parameter.");
        }
    }

    std::string ModelParameters::getParameterName(RealModelParameter p_parameter)
    {
        switch (p_parameter)
        {
        case RealModelParameter::Tolerance: return "Tolerance";
        case RealModelParameter::GoalingScheduleWeight: return "Goaling schedule weight";
        case RealModelParameter::InitialAcceptanceProbability: return "Initial acceptance probability";
        case RealModelParameter::AnnealingRate: return "Annealing rate";
        default: throw std::invalid_argument("Unknown model parameter.");
        }
    }

    std::string ModelParameters::getParameterDescription(RealModelParameter p_parameter, bool p_french)
    {
        switch (p_parameter)
        {
        case RealModelParameter::Tolerance: return p_french ? "Tolérance numérique utilisée lors de la planification." : "Numerical tolerance used during planning.";
        case RealModelParameter::GoalingScheduleWeight: return p_french ? "Poids utilisé pour guider un horaire vers les cibles d’un modèle stratégique." : "Weight used to guide a schedule toward a strategic model’s targets.";
        case RealModelParameter::InitialAcceptanceProbability: return p_french ? "Probabilité initiale d’accepter un mouvement lors du recuit simulé." : "Initial probability of accepting a move in simulated annealing.";
        case RealModelParameter::AnnealingRate: return p_french ? "Taux de refroidissement de l’horaire exponentiel du recuit simulé." : "Cooling rate of the simulated annealing exponential schedule.";
        default: throw std::invalid_argument("Unknown model parameter.");
        }
    }

    std::string ModelParameters::getParameterName(BooleanModelParameter p_parameter)
    {
        switch (p_parameter)
        {
        case BooleanModelParameter::ForcePartialBuild: return "Force partial build";
        case BooleanModelParameter::StrictlyPositive: return "Strictly positive";
        case BooleanModelParameter::Postsolve: return "Postsolve";
        case BooleanModelParameter::ShowLockInSchedules: return "Show lock-in schedules";
        case BooleanModelParameter::PresolveCanRemoveStaticThemes: return "Presolve can remove static themes";
        case BooleanModelParameter::DebugMatrix: return "Debug matrix";
        case BooleanModelParameter::SetSolutionThrow: return "Set solution throws";
        case BooleanModelParameter::QuietLogging: return "Quiet logging";
        case BooleanModelParameter::UseBranchAndBound: return "Use branch and bound";
        default: throw std::invalid_argument("Unknown model parameter.");
        }
    }

    std::string ModelParameters::getParameterDescription(BooleanModelParameter p_parameter, bool p_french)
    {
        switch (p_parameter)
        {
        case BooleanModelParameter::ForcePartialBuild: return p_french ? "Force la construction partielle du graphe lorsque des horaires sont fournis à la planification." : "Force a partial graph build when schedules are supplied to planning.";
        case BooleanModelParameter::StrictlyPositive: return p_french ? "Force des bornes matricielles non négatives pour les sorties utilisées avec des coefficients négatifs dans les contraintes ou l’objectif." : "Force non-negative matrix bounds for outputs used with negative constraint or objective coefficients.";
        case BooleanModelParameter::Postsolve: return p_french ? "Retourne un modèle post-traité après la planification." : "Return a postsolved model after planning.";
        case BooleanModelParameter::ShowLockInSchedules: return p_french ? "Affiche l’information de verrouillage dans les horaires." : "Show lock-in information in schedules.";
        case BooleanModelParameter::PresolveCanRemoveStaticThemes: return p_french ? "Permet au prétraitement de retirer les thèmes statiques, même lorsqu’ils sont utilisés." : "Allow presolve to remove static themes, even when they are in use.";
        case BooleanModelParameter::DebugMatrix: return p_french ? "Écrit la matrice d’optimisation lorsque le solveur échoue à l’initialisation ou à la résolution." : "Write the optimization matrix when the solver fails during initial solve or resolve.";
        case BooleanModelParameter::SetSolutionThrow: return p_french ? "Contrôle si setSolution lance une exception lorsqu’il échoue à définir une solution." : "Control whether setSolution throws when setting a solution fails.";
        case BooleanModelParameter::QuietLogging: return p_french ? "Supprime les messages ordinaires du journal du modèle." : "Suppress routine model log messages.";
        case BooleanModelParameter::UseBranchAndBound: return p_french ? "Lance la methode par separation et evaluation apres la phase heuristique des aires d'operation." : "Run branch-and-bound after the operating-area heuristic phase.";
        default: throw std::invalid_argument("Unknown model parameter.");
        }
    }

    std::string ModelParameters::getParameterName(TextModelParameter p_parameter)
    {
        switch (p_parameter)
        {
        case TextModelParameter::SolverColdStart: return "Solver cold start";
        case TextModelParameter::SolverWarmStart: return "Solver warm start";
        case TextModelParameter::WorkingDirectory: return "Working directory";
        default: throw std::invalid_argument("Unknown model parameter.");
        }
    }

    std::string ModelParameters::getParameterDescription(TextModelParameter p_parameter, bool p_french)
    {
        switch (p_parameter)
        {
        case TextModelParameter::SolverColdStart: return p_french ? "Chemin du fichier de paramètres de démarrage à froid du solveur." : "Path to the solver cold-start parameter file.";
        case TextModelParameter::SolverWarmStart: return p_french ? "Chemin du fichier de paramètres de démarrage à chaud du solveur." : "Path to the solver warm-start parameter file.";
        case TextModelParameter::WorkingDirectory: return p_french ? "Répertoire de travail utilisé par le recuit simulé spatial." : "Working directory used by spatial simulated annealing.";
        default: throw std::invalid_argument("Unknown model parameter.");
        }
    }

}
