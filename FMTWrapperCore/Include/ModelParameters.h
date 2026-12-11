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
     * @brief Reads and changes the parameters of an FMT model.
     *
     * Each operation takes the model as a parameter and needs no cache: the C++ tests call
     * it directly. The interface reaches it through Controller, which resolves the scenario
     * in ModelCache from its index.
     *
     * The setters raise an FMTrangeerror exception when the model refuses the value, and
     * leave the model unchanged. The getters raise it for a key that is not a parameter.
     */
    class FMT_WRAPPER_CORE_EXPORT ModelParameters
    {
    public:
        /**
         * @brief Changes an integer parameter.
         * @param p_model Model to change.
         * @param p_key Parameter.
         * @param p_value New value. For Length it must be at least 1: FMTlib resizes the
         *        compress time of its periods from it, which is undefined for a smaller one.
         */
        static void setParameter(
            Models::FMTModel& p_model,
            IntegerModelParameter p_key,
            int p_value);

        /** @brief Changes a real parameter. */
        static void setParameter(
            Models::FMTModel& p_model,
            RealModelParameter p_key,
            double p_value);

        /** @brief Changes a boolean parameter. */
        static void setParameter(
            Models::FMTModel& p_model,
            BooleanModelParameter p_key,
            bool p_value);

        /** @brief Changes a text parameter. */
        static void setParameter(
            Models::FMTModel& p_model,
            TextModelParameter p_key,
            const std::string& p_value);

        /** @brief Value of an integer parameter. */
        static int getParameter(
            const Models::FMTModel& p_model,
            IntegerModelParameter p_key);

        /** @brief Value of a real parameter. */
        static double getParameter(
            const Models::FMTModel& p_model,
            RealModelParameter p_key);

        /** @brief Value of a boolean parameter. */
        static bool getParameter(
            const Models::FMTModel& p_model,
            BooleanModelParameter p_key);

        /** @brief Value of a text parameter. */
        static std::string getParameter(
            const Models::FMTModel& p_model,
            TextModelParameter p_key);
    };
}

#endif
