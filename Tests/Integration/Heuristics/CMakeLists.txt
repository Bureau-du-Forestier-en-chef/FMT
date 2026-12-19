#[[
Copyright (c) 2026 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

# The integration tests of the Lagrangian relaxation with its real dependency, a solver, labelled integration;heuristics,
# in the GoogleTest executable IntegrationHeuristics. The heuristic and its solver interface are part of FMTlib, which
# registergoogletests links: no other library is needed. Each source holds the suite of one class, named after it
# (Documentation/CodingStandards.md, Test names); every .cpp file of this folder is built at the next configuration.

#A function, so that its variables stay out of the variables exported to the install scripts.
function(createheuristicsintegrationtests)
	file(GLOB FMTTESTSsources "${CMAKE_CURRENT_LIST_DIR}/*.cpp")
	registergoogletests(IntegrationHeuristics Integration heuristics ${FMTTESTSsources})
endfunction(createheuristicsintegrationtests)

createheuristicsintegrationtests()
