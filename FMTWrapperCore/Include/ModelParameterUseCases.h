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
    /** Internal use cases that resolve a cached scenario before using ModelParameters. */
    class ModelParameterUseCases
    {
    public:
        static void setModelParameter(
            int p_modelIndex, IntegerModelParameter p_parameter, int p_value);
        static void setModelParameter(
            int p_modelIndex, RealModelParameter p_parameter, double p_value);
        static void setModelParameter(
            int p_modelIndex, BooleanModelParameter p_parameter, bool p_value);
        static void setModelParameter(
            int p_modelIndex, TextModelParameter p_parameter, const std::string& p_value);

        static int getModelParameter(
            int p_modelIndex, IntegerModelParameter p_parameter);
        static double getModelParameter(
            int p_modelIndex, RealModelParameter p_parameter);
        static bool getModelParameter(
            int p_modelIndex, BooleanModelParameter p_parameter);
        static std::string getModelParameter(
            int p_modelIndex, TextModelParameter p_parameter);
        static std::string getModelParameterName(IntegerModelParameter p_parameter);
        static std::string getModelParameterName(RealModelParameter p_parameter);
        static std::string getModelParameterName(BooleanModelParameter p_parameter);
        static std::string getModelParameterName(TextModelParameter p_parameter);
        static std::string getModelParameterDescription(IntegerModelParameter p_parameter, bool p_french);
        static std::string getModelParameterDescription(RealModelParameter p_parameter, bool p_french);
        static std::string getModelParameterDescription(BooleanModelParameter p_parameter, bool p_french);
        static std::string getModelParameterDescription(TextModelParameter p_parameter, bool p_french);
    };
}

#endif // FMTWRAPPERCORE_MODELPARAMETERUSECASES_HEADER
