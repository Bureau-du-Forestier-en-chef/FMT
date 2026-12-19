/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "ModelParameterUseCases.h"

#include "ModelCache.h"
#include "ModelParameters.h"

namespace FMTWrapper::Backend
{
    void ModelParameterUseCases::setModelParameter(
        int p_modelIndex, IntegerModelParameter p_parameter, int p_value)
    {
        ModelParameters::setParameter(
            ModelCache::GetInstance()->getModelForUpdate(p_modelIndex), p_parameter, p_value);
    }

    void ModelParameterUseCases::setModelParameter(
        int p_modelIndex, RealModelParameter p_parameter, double p_value)
    {
        ModelParameters::setParameter(
            ModelCache::GetInstance()->getModelForUpdate(p_modelIndex), p_parameter, p_value);
    }

    void ModelParameterUseCases::setModelParameter(
        int p_modelIndex, BooleanModelParameter p_parameter, bool p_value)
    {
        ModelParameters::setParameter(
            ModelCache::GetInstance()->getModelForUpdate(p_modelIndex), p_parameter, p_value);
    }

    void ModelParameterUseCases::setModelParameter(
        int p_modelIndex, TextModelParameter p_parameter, const std::string& p_value)
    {
        ModelParameters::setParameter(
            ModelCache::GetInstance()->getModelForUpdate(p_modelIndex), p_parameter, p_value);
    }

    int ModelParameterUseCases::getModelParameter(
        int p_modelIndex, IntegerModelParameter p_parameter)
    {
        return ModelParameters::getParameter(
            ModelCache::GetInstance()->getModel(p_modelIndex), p_parameter);
    }

    double ModelParameterUseCases::getModelParameter(
        int p_modelIndex, RealModelParameter p_parameter)
    {
        return ModelParameters::getParameter(
            ModelCache::GetInstance()->getModel(p_modelIndex), p_parameter);
    }

    bool ModelParameterUseCases::getModelParameter(
        int p_modelIndex, BooleanModelParameter p_parameter)
    {
        return ModelParameters::getParameter(
            ModelCache::GetInstance()->getModel(p_modelIndex), p_parameter);
    }

    std::string ModelParameterUseCases::getModelParameter(
        int p_modelIndex, TextModelParameter p_parameter)
    {
        return ModelParameters::getParameter(
            ModelCache::GetInstance()->getModel(p_modelIndex), p_parameter);
    }
    std::string ModelParameterUseCases::getModelParameterName(IntegerModelParameter p_parameter)
    {
        return ModelParameters::getParameterName(p_parameter);
    }

    std::string ModelParameterUseCases::getModelParameterDescription(IntegerModelParameter p_parameter, bool p_french)
    {
        return ModelParameters::getParameterDescription(p_parameter, p_french);
    }

    std::string ModelParameterUseCases::getModelParameterName(RealModelParameter p_parameter)
    {
        return ModelParameters::getParameterName(p_parameter);
    }

    std::string ModelParameterUseCases::getModelParameterDescription(RealModelParameter p_parameter, bool p_french)
    {
        return ModelParameters::getParameterDescription(p_parameter, p_french);
    }

    std::string ModelParameterUseCases::getModelParameterName(BooleanModelParameter p_parameter)
    {
        return ModelParameters::getParameterName(p_parameter);
    }

    std::string ModelParameterUseCases::getModelParameterDescription(BooleanModelParameter p_parameter, bool p_french)
    {
        return ModelParameters::getParameterDescription(p_parameter, p_french);
    }

    std::string ModelParameterUseCases::getModelParameterName(TextModelParameter p_parameter)
    {
        return ModelParameters::getParameterName(p_parameter);
    }

    std::string ModelParameterUseCases::getModelParameterDescription(TextModelParameter p_parameter, bool p_french)
    {
        return ModelParameters::getParameterDescription(p_parameter, p_french);
    }

}
