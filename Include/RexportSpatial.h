/*
Copyright (c) 2019 Gouvernement du Qu�bec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef REXPORTSPATIAL_H_INCLUDED
#define REXPORTSPATIAL_H_INCLUDED

#include <Rcpp.h>
#include "FMTCoordinate.h"
#include "FMTForest.h"
#include "FMTSpatialSchedule.h"
#include "FMTSaSchedule.h"
#include "FMTGraph.hpp"
#include "FMTLineGraph.h"
#include "Rdefinitions.h"
#include "FMTEvent.h"
#include "FMTDevelopment.h"


RCPP_EXPOSED_WRAP(Spatial::FMTCoordinate);
RCPP_EXPOSED_AS(Spatial::FMTCoordinate);

RCPP_DEFINEMAP(Spatial::FMTCoordinate,Core::FMTDevelopment);//for FMTLayer
RCPP_EXPOSED_WRAP(Spatial::FMTLayer<Core::FMTDevelopment>);
RCPP_EXPOSED_AS(Spatial::FMTLayer<Core::FMTDevelopment>);

RCPP_EXPOSED_WRAP(Spatial::FMTForest);
RCPP_EXPOSED_AS(Spatial::FMTForest);
RCPP_DEFINEVECTOR(Spatial::FMTForest);// For vector

RCPP_EXPOSED_WRAP(Spatial::FMTSpatialSchedule);
RCPP_EXPOSED_AS(Spatial::FMTSpatialSchedule);

RCPP_EXPOSED_WRAP(Graph::FMTLineGraph);
RCPP_EXPOSED_AS(Graph::FMTLineGraph);
RCPP_DEFINEMAP(Spatial::FMTCoordinate,Graph::FMTLineGraph);//For FMTLayer


RCPP_EXPOSED_WRAP(Spatial::FMTEvent);
RCPP_EXPOSED_AS(Spatial::FMTEvent);


namespace R 
{

void exportSpatial()
    {


	Rcpp::class_<Spatial::FMTCoordinate>("FMTcoordinate","@DocString(FMTCoordinate)")
		.constructor("@DocString(FMTCoordinate())")
        .constructor<unsigned int,unsigned int>("@DocString(FMTCoordinate(unsigned int,unsigned int))")
        .method("lt",&Spatial::FMTCoordinate::operator <,
			"@DocString(FMTCoordinate::operator<)")
		.method("getx",&Spatial::FMTCoordinate::getX,
			"@DocString(FMTCoordinate::getx)")
		.method("gety",&Spatial::FMTCoordinate::getY,
			"@DocString(FMTCoordinate::gety)");


	define_FMTlayer<Core::FMTDevelopment>("FMTdevelopmentlayer");


	Rcpp::class_<Spatial::FMTForest>("FMTforest", "@DocString(FMTForest)")
		.derives<Spatial::FMTLayer<Core::FMTDevelopment>>("FMTdevelopmentlayer")
		.constructor("@DocString(FMTForest())")
		.constructor<Spatial::FMTForest>("@DocString(FMTForest(Spatial::FMTForest))")
		.method("getarea",&Spatial::FMTForest::getArea,
			"@DocString(FMTForest(Spatial::getarea))")
		.method("grow",&Spatial::FMTForest::grow,
			"@DocString(FMTForest(Spatial::grow))");


	Rcpp::class_<Spatial::FMTSpatialSchedule>("FMTSpatialSchedule", "@DocString(FMTSpatialSchedule)")
		.constructor("@DocString(FMTSpatialSchedule())");



	define_FMTlayer<Graph::FMTLineGraph>("FMTgraphlayer");


    }
}

#endif // PYEXPORTSPATIAL_H_INCLUDED
