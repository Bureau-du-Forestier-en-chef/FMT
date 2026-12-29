/*
Copyright (c) 2019 Gouvernement du Qu�bec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

#ifndef FMT_PY_EXPORT_SPATIAL_H_INCLUDED
#define FMT_PY_EXPORT_SPATIAL_H_INCLUDED

#include "FMTCoordinate.h"
#include "FMTForest.h"
#include "FMTSpatialSchedule.h"
#include "FMTEventContainer.h"
#include "FMTGraph.hpp"
#include "boost/python.hpp"

namespace Python 
{
BOOST_PYTHON_MEMBER_FUNCTION_OVERLOADS(getforestperiod_overloads, getForestPeriod, 1, 2)
BOOST_PYTHON_MEMBER_FUNCTION_OVERLOADS(getconstraintevaluation_overloads,getConstraintEvaluation,2,2)
BOOST_PYTHON_MEMBER_FUNCTION_OVERLOADS(getobjectivevalue_overloads,getObjectiveValue,2,2)
void exportSpatial()
    {
    namespace bp = boost::python;
    bp::object SpatialModule(bp::handle<>(bp::borrowed(PyImport_AddModule("FMT.Spatial"))));
    bp::scope().attr("Spatial") = SpatialModule;
    bp::scope Spatial_scope = SpatialModule;
    bp::scope().attr("__doc__") = ".. module:: Spatial\n"
    "\n"
    "   :platform: Unix, Windows\n"
    "   :synopsis: Spatial module used for Simulation.\n"
    "\n";

    bp::class_<Spatial::FMTCoordinate>("FMTcoordinate", "@DocString(FMTCoordinate)")
        .def(bp::init<unsigned int,unsigned int>())
        .def("__lt__",&Spatial::FMTCoordinate::operator <,
			"@DocString(FMTCoordinate::operator<)")
        .def("getx",&Spatial::FMTCoordinate::getX,
			"@DocString(FMTCoordinate::getx)")
        .def("gety",&Spatial::FMTCoordinate::getY,
			"@DocString(FMTCoordinate::gety)")
        .def("getSpatialCoordinate",&Spatial::FMTCoordinate::getSpatialCoordinate,
			"@DocString(FMTCoordinate::getSpatialCoordinate)")
        .setattr("__hash__",&boost::pyHash<Spatial::FMTCoordinate>);

    define_FMTlayer<Core::FMTDevelopment>();
    //Mainly to iter over FMTForest
    definePyPair<Spatial::FMTCoordinate,Core::FMTDevelopment>();
    definePyPair<Spatial::FMTCoordinate const,Core::FMTDevelopment>();
    definePyPair<Spatial::FMTCoordinate,Graph::FMTLineGraph>();
    definePyPair<Spatial::FMTCoordinate const,Graph::FMTLineGraph>();



	bp::class_<Spatial::FMTForest, bp::bases<Spatial::FMTLayer<Core::FMTDevelopment>>>("FMTforest", "@DocString(FMTForest)")
        .def(bp::init<Spatial::FMTForest>())
        .def("getarea",&Spatial::FMTForest::getArea,
			"@DocString(FMTForest::getarea)")
        .def("grow",&Spatial::FMTForest::grow,
			"@DocString(FMTForest::grow)")
        .def("getage",&Spatial::FMTForest::getAge,
			"@DocString(FMTForest::getage)")
         .def("setperiod",&Spatial::FMTForest::setPeriod,
			"@DocString(FMTForest::setperiod)");


     definePyList<Spatial::FMTForest>();

	bp::class_<Spatial::FMTEventContainer>("FMTeventcontainer", "@DocString(FMTEventContainer)")
		.def(bp::init<Spatial::FMTEventContainer>());

	definePyList<Spatial::FMTEventContainer>();

 

    define_FMTlayer<Graph::FMTLineGraph>();

	bp::class_<Spatial::FMTSpatialSchedule, bp::bases<Spatial::FMTLayer<Graph::FMTLineGraph>>>("FMTSpatialSchedule", "@DocString(FMTSpatialSchedule)")
		.def(bp::init<Spatial::FMTSpatialSchedule>())
		.def("getforestperiod", &Spatial::FMTSpatialSchedule::getForestPeriod, getforestperiod_overloads(bp::args("period","periodstart"),"@DocString(FMTSpatialSchedule::getforestperiod)"))
        .def("getoutputbycoordinate", &Spatial::FMTSpatialSchedule::getOutputByCoordinate, "@DocString(FMTSpatialSchedule::getoutputbycoordinate)")
        .def("getbindingactions", &Spatial::FMTSpatialSchedule::getBindingActions, "@DocString(FMTSpatialSchedule::getbindingactions)")
        .def("operatecoord", &Spatial::FMTSpatialSchedule::operateCoord, "@DocString(FMTSpatialSchedule::operatecoord)")
        .def("getconstraintevaluation", &Spatial::FMTSpatialSchedule::getConstraintEvaluation, getconstraintevaluation_overloads(bp::args("constraint","model"),"@DocString(FMTSpatialSchedule::getconstraintevaluation)"));
	definePyList<Spatial::FMTSpatialSchedule>();

    bp::class_<Spatial::FMTBindingSpatialAction>("FMTbindingspatialaction", "@DocString(FMTBindingSpatialAction)")
        .def("getminimaladjacency", &Spatial::FMTBindingSpatialAction::getMinimalAdjacency,boost::python::return_value_policy<boost::python::copy_const_reference>(),"@DocString(FMTSpatialSchedule::getminimaladjacency)")
        .def("getminimalsize",&Spatial::FMTBindingSpatialAction::getMinimalSize,boost::python::return_value_policy<boost::python::copy_const_reference>(),"@DocString(FMTSpatialSchedule::getminimalsize)")
        .def("getmaximalsize",&Spatial::FMTBindingSpatialAction::getMaximalSize,boost::python::return_value_policy<boost::python::copy_const_reference>(), "@DocString(FMTSpatialSchedule::getmaximalsize)");

	definePyList<Spatial::FMTBindingSpatialAction>();

    }
}

#endif // FMT_PY_EXPORT_SPATIAL_H_INCLUDED
