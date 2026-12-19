#[[
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

# The unit tests of the solver independent classes of the Lagrangian relaxation, labelled unit;heuristics, in the GoogleTest
# executable UnitHeuristics: the partition of a MIP and the multipliers of the dualized rows. Each source holds the suite of
# one class, named after that class (Documentation/CodingStandards.md, Test names); every .cpp file of this folder is built at
# the next configuration.

#A function, so that its variables stay out of the variables exported to the install scripts.
function(createheuristicsunittests)
	file(GLOB FMTTESTSsources "${CMAKE_CURRENT_LIST_DIR}/*.cpp")
	registergoogletests(UnitHeuristics Unit heuristics ${FMTTESTSsources})
endfunction(createheuristicsunittests)

createheuristicsunittests()
