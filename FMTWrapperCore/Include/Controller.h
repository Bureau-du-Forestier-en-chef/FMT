#ifndef FMTWRAPPERCORE_CONTROLLER_HEADER
#define FMTWRAPPERCORE_CONTROLLER_HEADER

#include <set>
#include <string>
#include <vector>

#include "AreaVariabilityTypes.h"
#include "Events.h"
#include "FMTWrapperCoreExport.h"
#include "ModelParametersTypes.h"
#include "OperatingAreaTypes.h"
#include "PlanningTypes.h"
#include "RasterizationTypes.h"
#include "SESTypes.h"
#include "SessionTypes.h"

namespace FMTWrapper::Backend
{
    /**
     * @brief Facade controller (GRASP): the wrapper's single entry point into the Core.
     *
     * Each method matches a system operation of FMTForm. It receives std types, DTOs and
     * scenario indexes, and delegates to a use case: SessionUseCases, ScenarioUseCases,
     * QueryUseCases, TransformationUseCases, SpatialUseCases or PlanningUseCases, and to
     * Environment for what needs no scenario. A use case resolves the scenario indexes in
     * ModelCache and calls the services, whose pure entry points the tests call directly,
     * without going through the cache.
     *
     * The controller holds no logic of its own, and no FMT header reaches its
     * implementation.
     *
     * No FMTlib type appears in this interface: the wrapper includes only this header, and
     * therefore cannot handle any FMT object.
     *
     * The controller is stateless. The session state (loaded scenarios, interface logger
     * and exception handler) lives in ModelCache.
     *
     * Every operation that takes a scenario index raises an FMTrangeerror exception if the
     * cache is empty, except getOutputsNames, which then returns an empty list.
     */
    class FMT_WRAPPER_CORE_EXPORT Controller
    {
    public:
        // Session: log, errors and loaded scenarios.

        /**
         * @brief Subscribes to the events of the session: log messages and errors.
         *
         * The subscriber runs on the thread that publishes, which may be a worker thread of
         * FMT, and must not outlive what it calls.
         *
         * @param p_handler Called for every event until it is removed.
         * @return The identifier needed to remove it, never zero.
         */
        static SubscriptionId subscribe(EventHandler p_handler);

        /**
         * @brief Removes a subscriber. An unknown identifier is ignored.
         * @param p_subscription Identifier returned by subscribe.
         */
        static void unsubscribe(SubscriptionId p_subscription);

        /**
         * @brief Installs the interface logger.
         * @param p_logFilePath Log file. Its messages reach the subscribers as LogEvent.
         */
        static void initializeLogger(const std::string& p_logFilePath);

        /**
         * @brief Rebuilds the logger and the exception handler after a crash, with the
         *        configuration kept by ModelCache. Subscribers are kept.
         */
        static void recoverLoggerAndHandler();

        /**
         * @brief Closes the log file.
         */
        static void closeLogger();

        /**
         * @brief Installs the interface exception handler.
         * @param p_exceptionIds Exceptions to treat as warnings, Exception::FMTexc values.
         * @param p_maxWarnings Number of warnings before they are silenced;
         *        DEFAULT_MAX_WARNINGS if the value is not positive.
         */
        static void setErrorsToWarnings(
            const std::vector<int>& p_exceptionIds,
            int p_maxWarnings);

        /**
         * @brief Logs the exception being handled.
         *
         * To be called from a catch block: the error stack is rebuilt from the current
         * exception. It is written to the log, or directly to its file if the interface
         * logger is not installed.
         *
         * @param p_text Message to add to the stack.
         * @param p_method Method where the exception was caught.
         * @param p_line Line where the exception was caught.
         * @param p_file File where the exception was caught.
         * @return The formatted error stack, to send back to the interface.
         */
        static std::string logCurrentException(
            const std::string& p_text,
            const std::string& p_method,
            int p_line,
            const std::string& p_file);

        /**
         * @brief Opens in Notepad++ the file and line quoted by an error stack, if any.
         * @param p_errorStack Stack returned by logCurrentException.
         */
        static void openErrorLocation(const std::string& p_errorStack);

        /**
         * @brief Reads scenarios from a project and adds them to the cache.
         * @param p_primaryFilePath Project .pri file.
         * @param p_scenarioNames Names of the scenarios to read.
         */
        static void addScenarios(
            const std::string& p_primaryFilePath,
            const std::vector<std::string>& p_scenarioNames);

        /**
         * @brief Removes a scenario from the cache.
         * @param p_modelIndex Scenario index.
         */
        static void removeScenario(int p_modelIndex);

        /**
         * @brief Removes every scenario from the cache.
         */
        static void clearScenarios();

        /**
         * @brief Writes every scenario of the cache to a project; the first one is the base.
         * @param p_destinationDirectory Destination directory.
         */
        static void writeScenariosToProject(const std::string& p_destinationDirectory);

        // Environment, without any scenario: see Environment.

        /** @brief See Environment::getAvailableSolvers. */
        static std::vector<int> getAvailableSolvers();

        /** @brief See Environment::getSolverName. */
        static std::string getSolverName(int p_solver);

        /** @brief See Environment::getVectorDriverExtensions. */
        static std::vector<std::string> getVectorDriverExtensions();

        /** @brief See Environment::getChangeLog. */
        static std::string getChangeLog();

        /** @brief See Environment::getExceptionDescription. */
        static std::string getExceptionDescription(int p_exceptionId);

        /** @brief See Environment::getErrorsToIgnore. */
        static std::vector<int> getErrorsToIgnore();

        // Parameters of a cached scenario, designated by its index: see ModelParameters.
        // A change is made in place, on the scenario that the cache holds. Every later
        // operation on it starts from the new value, except for the parameters that the
        // operation sets itself from its own parameters, such as the number of periods of
        // a planning. It must not run while a task works on the scenario.

        /**
         * @brief See ModelParameters::setParameter.
         * @param p_modelIndex Index of the scenario in the cache.
         * @param p_key Parameter.
         * @param p_value New value. For Length, at least 1.
         */
        static void setModelParameter(
            int p_modelIndex,
            IntegerModelParameter p_key,
            int p_value);

        /** @brief See ModelParameters::setParameter. */
        static void setModelParameter(
            int p_modelIndex,
            RealModelParameter p_key,
            double p_value);

        /** @brief See ModelParameters::setParameter. */
        static void setModelParameter(
            int p_modelIndex,
            BooleanModelParameter p_key,
            bool p_value);

        /** @brief See ModelParameters::setParameter. */
        static void setModelParameter(
            int p_modelIndex,
            TextModelParameter p_key,
            const std::string& p_value);

        /** @brief See ModelParameters::getParameter. */
        static int getModelParameter(int p_modelIndex, IntegerModelParameter p_key);

        /** @brief See ModelParameters::getParameter. */
        static double getModelParameter(int p_modelIndex, RealModelParameter p_key);

        /** @brief See ModelParameters::getParameter. */
        static bool getModelParameter(int p_modelIndex, BooleanModelParameter p_key);

        /** @brief See ModelParameters::getParameter. */
        static std::string getModelParameter(int p_modelIndex, TextModelParameter p_key);

        // Queries on a cached scenario, designated by its index: see ModelQuery.

        /** @brief See ModelQuery::getMaxAge. */
        static int getMaxAge(int p_modelIndex);

        /** @brief See ModelQuery::getYield. */
        static double getYield(
            int p_modelIndex,
            const std::string& p_mask,
            const std::string& p_yield,
            int p_age);

        /** @brief See ModelQuery::getAllMasks. */
        static std::set<std::string> getAllMasks(
            int p_modelIndex,
            int p_periods,
            const std::vector<int>& p_themesNumbers,
            const std::string& p_rasterPath);

        /** @brief See ModelQuery::validateMask. */
        static bool validateMask(int p_modelIndex, const std::string& p_mask);

        /** @brief See ModelQuery::getConstraintsAsText. */
        static std::vector<std::string> getConstraintsAsText(int p_modelIndex);

        /**
         * @brief See ModelQuery::getOutputsNames.
         *
         * Returns an empty list if the cache is empty: the interface fills its output list
         * before any scenario is loaded.
         */
        static std::vector<std::string> getOutputsNames(int p_modelIndex);

        /** @brief See ModelQuery::getActionsNames. */
        static std::vector<std::string> getActionsNames(int p_modelIndex);

        /** @brief See ModelQuery::getAggregates. */
        static std::vector<std::string> getAggregates(int p_modelIndex);

        /** @brief See ModelQuery::getYieldsNames. */
        static std::vector<std::string> getYieldsNames(int p_modelIndex);

        /** @brief See ModelQuery::getThemesCount. */
        static int getThemesCount(int p_modelIndex);

        /** @brief See ModelQuery::getThemeAttributes. */
        static std::vector<std::string> getThemeAttributes(int p_modelIndex, int p_themeIndex);

        /** @brief See ModelQuery::getPeriodsCount. */
        static int getPeriodsCount(const std::string& p_primaryFilePath, int p_modelIndex);

        // Transformations: see Transformation. The produced scenario is added to the cache.

        /** @brief See Transformation::aggregateAllActions. */
        static void aggregateAllActions(
            int p_modelIndex,
            const std::vector<std::string>& p_aggregates,
            const std::vector<std::string>& p_order,
            const std::string& p_primaryFilePath,
            const std::string& p_scenarioName);

        /** @brief See Transformation::splitActions. */
        static void splitActions(
            int p_modelIndex,
            const std::string& p_primaryFilePath,
            const std::vector<std::string>& p_splitted,
            const std::vector<std::string>& p_splittedMasks,
            const std::string& p_scenarioName);

        /** @brief See Transformation::buildAction. */
        static void buildAction(
            int p_modelIndex,
            const std::string& p_actionName,
            const std::string& p_targetYield,
            const std::string& p_primaryFilePath,
            const std::string& p_scenarioName);

        // Processing on a cached scenario.

        /** @brief See SES::RunSES(const SESParameters&, const Models::FMTModel&). */
        static SESResults runSpatialSimulation(const SESParameters& p_params, int p_modelIndex);

        /** @brief See SES::RunOptimization. */
        static SAResults runSpatialOptimization(const SAParameters& p_params, int p_modelIndex);

        /** @brief See Rasterization::rasterize. */
        static void rasterize(const RasterizationParameters& p_params, int p_modelIndex);

        /** @brief See OperatingArea::schedule. */
        static OperatingAreaResults scheduleOperatingAreas(
            const OperatingAreaParameters& p_params,
            int p_modelIndex);

        /** @brief See AreaVariability::run. */
        static AreaVariabilityResults runAreaVariability(
            const AreaVariabilityParameters& p_params,
            int p_modelIndex);

        /**
         * @brief See Planning::plan.
         *
         * A failed schedule read for playback is logged like any interface error
         * (logCurrentException, openErrorLocation), and the planning goes on.
         *
         * @param p_params Planning parameters.
         * @param p_modelIndexes Indexes of the scenarios to plan.
         * @param p_playback Playback flag of each scenario, by position.
         */
        static void plan(
            const PlanningParameters& p_params,
            const std::vector<int>& p_modelIndexes,
            const std::vector<bool>& p_playback);

        /**
         * @brief See Planning::replan.
         * @param p_params Replanning parameters.
         * @param p_strategicModelIndex Index of the strategic (global) scenario.
         * @param p_stochasticModelIndex Index of the stochastic scenario.
         * @param p_tacticalModelIndex Index of the tactical (local) scenario.
         */
        static void replan(
            const ReplanningParameters& p_params,
            int p_strategicModelIndex,
            int p_stochasticModelIndex,
            int p_tacticalModelIndex);
    };
}

#endif // FMTWRAPPERCORE_CONTROLLER_HEADER
