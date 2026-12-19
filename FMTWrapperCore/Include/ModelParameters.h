/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef FMTWRAPPERCORE_MODELPARAMETERS_HEADER
#define FMTWRAPPERCORE_MODELPARAMETERS_HEADER

#include <string>

#include "FMTWrapperCoreExport.h"
#include "ModelParametersTypes.h"

namespace Models
{
    class FMTModel;
}

namespace FMTWrapper::Backend
{
    /**
     * @brief Reads, writes and describes typed model parameters.
     *
     * This service has no cache or session dependency. Its interface exposes only wrapper
     * DTOs; FMTlib enum conversion is kept in the implementation.
     */
    class FMT_WRAPPER_CORE_EXPORT ModelParameters
    {
    public:
        // DocString: ModelParameters::setParameter(IntegerModelParameter, int)
        /** @brief Sets an integer parameter on the supplied model. */
        static void setParameter(
            Models::FMTModel& p_model,
            IntegerModelParameter p_parameter,
            int p_value);
        // DocString: ModelParameters::setParameter(RealModelParameter, double)
        /** @brief Sets a real-valued parameter on the supplied model. */
        static void setParameter(
            Models::FMTModel& p_model,
            RealModelParameter p_parameter,
            double p_value);
        // DocString: ModelParameters::setParameter(BooleanModelParameter, bool)
        /** @brief Sets a boolean parameter on the supplied model. */
        static void setParameter(
            Models::FMTModel& p_model,
            BooleanModelParameter p_parameter,
            bool p_value);
        // DocString: ModelParameters::setParameter(TextModelParameter, std::string)
        /** @brief Sets a text parameter on the supplied model. */
        static void setParameter(
            Models::FMTModel& p_model,
            TextModelParameter p_parameter,
            const std::string& p_value);

        // DocString: ModelParameters::getParameter(IntegerModelParameter)
        /** @brief Returns an integer parameter from the supplied model. */
        static int getParameter(
            const Models::FMTModel& p_model,
            IntegerModelParameter p_parameter);
        // DocString: ModelParameters::getParameter(RealModelParameter)
        /** @brief Returns a real-valued parameter from the supplied model. */
        static double getParameter(
            const Models::FMTModel& p_model,
            RealModelParameter p_parameter);
        // DocString: ModelParameters::getParameter(BooleanModelParameter)
        /** @brief Returns a boolean parameter from the supplied model. */
        static bool getParameter(
            const Models::FMTModel& p_model,
            BooleanModelParameter p_parameter);
        // DocString: ModelParameters::getParameter(TextModelParameter)
        /** @brief Returns a text parameter from the supplied model. */
        static std::string getParameter(
            const Models::FMTModel& p_model,
            TextModelParameter p_parameter);
        static std::string getParameterName(IntegerModelParameter p_parameter);
        static std::string getParameterDescription(IntegerModelParameter p_parameter, bool p_french = false);
        static std::string getParameterName(RealModelParameter p_parameter);
        static std::string getParameterDescription(RealModelParameter p_parameter, bool p_french = false);
        static std::string getParameterName(BooleanModelParameter p_parameter);
        static std::string getParameterDescription(BooleanModelParameter p_parameter, bool p_french = false);
        static std::string getParameterName(TextModelParameter p_parameter);
        static std::string getParameterDescription(TextModelParameter p_parameter, bool p_french = false);
    };
}

#endif // FMTWRAPPERCORE_MODELPARAMETERS_HEADER
