/*
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
*/

// Changes and reads back the parameters of a scenario through the Controller, the single
// entry point of the interface, with two copies of the same scenario in the cache.

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "Controller.h"

using FMTWrapper::Backend::BooleanModelParameter;
using FMTWrapper::Backend::Controller;
using FMTWrapper::Backend::IntegerModelParameter;
using FMTWrapper::Backend::RealModelParameter;
using FMTWrapper::Backend::TextModelParameter;

namespace
{
	int failures = 0;

	void check(bool p_condition, const std::string& p_message)
	{
		if (!p_condition)
		{
			std::cout << "FAILED: " << p_message << std::endl;
			++failures;
		}
	}

	template <typename Callable>
	bool raises(Callable p_call)
	{
		try
		{
			p_call();
		}
		catch (...)
		{
			return true;
		}
		return false;
	}
}

int main(int argc, char* argv[])
{
	if (argc < 3)
	{
		std::cout << "usage: WrapperCoreModelParameters <primary file> <scenario>" << std::endl;
		return 1;
	}
	const std::string PRIMARY_FILE = argv[1];
	const std::string SCENARIO = argv[2];

	try
	{
		Controller::setErrorsToWarnings({}, 0);
		Controller::clearScenarios();
		Controller::addScenarios(PRIMARY_FILE, { SCENARIO });
		Controller::addScenarios(PRIMARY_FILE, { SCENARIO });

		// Integer: the change is read back, and stays on the scenario it targets.
		const int INITIAL_LENGTH = Controller::getModelParameter(0, IntegerModelParameter::Length);
		Controller::setModelParameter(0, IntegerModelParameter::Length, INITIAL_LENGTH + 3);
		check(Controller::getModelParameter(0, IntegerModelParameter::Length) == INITIAL_LENGTH + 3,
			"the length of scenario 0 is the one that was set");
		check(Controller::getModelParameter(1, IntegerModelParameter::Length) == INITIAL_LENGTH,
			"the length of scenario 1 is not changed");

		// Another parameter does not move the first one.
		Controller::setModelParameter(0, IntegerModelParameter::Seed, 42);
		check(Controller::getModelParameter(0, IntegerModelParameter::Seed) == 42,
			"the seed is the one that was set");
		check(Controller::getModelParameter(0, IntegerModelParameter::Length) == INITIAL_LENGTH + 3,
			"setting the seed does not change the length");

		// Real, boolean and text.
		Controller::setModelParameter(0, RealModelParameter::Tolerance, 0.125);
		check(std::abs(Controller::getModelParameter(0, RealModelParameter::Tolerance) - 0.125) < 1e-12,
			"the tolerance is the one that was set");

		const bool QUIET_BEFORE = Controller::getModelParameter(0, BooleanModelParameter::QuietLogging);
		Controller::setModelParameter(0, BooleanModelParameter::QuietLogging, !QUIET_BEFORE);
		check(Controller::getModelParameter(0, BooleanModelParameter::QuietLogging) == !QUIET_BEFORE,
			"the quiet logging is the one that was set");
		check(Controller::getModelParameter(1, BooleanModelParameter::QuietLogging) == QUIET_BEFORE,
			"the quiet logging of scenario 1 is not changed");

		Controller::setModelParameter(0, TextModelParameter::WorkingDirectory, "ModelParametersTest");
		check(Controller::getModelParameter(0, TextModelParameter::WorkingDirectory) == "ModelParametersTest",
			"the working directory is the one that was set");

		// Refused values leave the scenario as it was.
		check(raises([]() { Controller::setModelParameter(0, IntegerModelParameter::Length, 0); }),
			"a length of 0 is refused");
		check(raises([]() { Controller::setModelParameter(0, IntegerModelParameter::Length, -1); }),
			"a negative length is refused");
		check(raises([]() { Controller::setModelParameter(0, static_cast<IntegerModelParameter>(999), 1); }),
			"a key that is not a parameter is refused");
		check(Controller::getModelParameter(0, IntegerModelParameter::Length) == INITIAL_LENGTH + 3,
			"the length is unchanged after the refused values");

		// A scenario that is not in the cache.
		check(raises([]() { Controller::getModelParameter(2, IntegerModelParameter::Length); }),
			"reading a parameter of an index past the cache raises");
		check(raises([]() { Controller::setModelParameter(2, IntegerModelParameter::Length, 5); }),
			"changing a parameter of an index past the cache raises");
		check(raises([]() { Controller::setModelParameter(-1, IntegerModelParameter::Length, 5); }),
			"changing a parameter of a negative index raises");
	}
	catch (...)
	{
		std::cout << "FAILED: an exception reached the test" << std::endl;
		Controller::clearScenarios();
		return 1;
	}

	Controller::clearScenarios();
	if (failures == 0)
	{
		std::cout << "test WrapperCoreModelParameters passed!" << std::endl;
	}
	return failures;
}
