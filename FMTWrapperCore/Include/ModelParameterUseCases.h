/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef FMTWRAPPERCORE_MODELPARAMETERUSECASES_HEADER
#define FMTWRAPPERCORE_MODELPARAMETERUSECASES_HEADER

#include <string>

#include "ModelParametersTypes.h"

namespace FMTWrapper::Backend
{
    /**
    @brief Parameters of a scenario of the session, designated by its index.

    Internal to FMTWrapperCore. Each operation resolves the index in the cache, then calls
    ModelParameters. A change is made in place, on the scenario that the cache holds: every
    later operation on this scenario starts from it. The interface reaches them through
    Controller, which holds no logic of its own.
    */
    class ModelParameterUseCases
    {
    public:
        static void setParameter(
            int p_modelIndex,
            IntegerModelParameter p_key,
            int p_value);

        static void setParameter(
            int p_modelIndex,
            RealModelParameter p_key,
            double p_value);

        static void setParameter(
            int p_modelIndex,
            BooleanModelParameter p_key,
            bool p_value);

        static void setParameter(
            int p_modelIndex,
            TextModelParameter p_key,
            const std::string& p_value);

        static int getParameter(int p_modelIndex, IntegerModelParameter p_key);

        static double getParameter(int p_modelIndex, RealModelParameter p_key);

        static bool getParameter(int p_modelIndex, BooleanModelParameter p_key);

        static std::string getParameter(int p_modelIndex, TextModelParameter p_key);
    };
}

#endif
