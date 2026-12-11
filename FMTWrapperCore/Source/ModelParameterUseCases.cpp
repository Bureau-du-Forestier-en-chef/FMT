/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#include "ModelParameterUseCases.h"

#include "ModelCache.h"
#include "ModelParameters.h"

#include <string>

namespace FMTWrapper::Backend
{
    void ModelParameterUseCases::setParameter(
        int p_modelIndex,
        IntegerModelParameter p_key,
        int p_value)
    {
        ModelParameters::setParameter(
            ModelCache::GetInstance()->getModelForUpdate(p_modelIndex), p_key, p_value);
    }

    void ModelParameterUseCases::setParameter(
        int p_modelIndex,
        RealModelParameter p_key,
        double p_value)
    {
        ModelParameters::setParameter(
            ModelCache::GetInstance()->getModelForUpdate(p_modelIndex), p_key, p_value);
    }

    void ModelParameterUseCases::setParameter(
        int p_modelIndex,
        BooleanModelParameter p_key,
        bool p_value)
    {
        ModelParameters::setParameter(
            ModelCache::GetInstance()->getModelForUpdate(p_modelIndex), p_key, p_value);
    }

    void ModelParameterUseCases::setParameter(
        int p_modelIndex,
        TextModelParameter p_key,
        const std::string& p_value)
    {
        ModelParameters::setParameter(
            ModelCache::GetInstance()->getModelForUpdate(p_modelIndex), p_key, p_value);
    }

    int ModelParameterUseCases::getParameter(int p_modelIndex, IntegerModelParameter p_key)
    {
        return ModelParameters::getParameter(
            ModelCache::GetInstance()->getModel(p_modelIndex), p_key);
    }

    double ModelParameterUseCases::getParameter(int p_modelIndex, RealModelParameter p_key)
    {
        return ModelParameters::getParameter(
            ModelCache::GetInstance()->getModel(p_modelIndex), p_key);
    }

    bool ModelParameterUseCases::getParameter(int p_modelIndex, BooleanModelParameter p_key)
    {
        return ModelParameters::getParameter(
            ModelCache::GetInstance()->getModel(p_modelIndex), p_key);
    }

    std::string ModelParameterUseCases::getParameter(int p_modelIndex, TextModelParameter p_key)
    {
        return ModelParameters::getParameter(
            ModelCache::GetInstance()->getModel(p_modelIndex), p_key);
    }
}
