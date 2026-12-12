#[[
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]

#[[
The pytest suite, one system test per file: test<Domain>.py becomes System.Python.<Domain>, labelled system
and python. Each test runs runTestFile.py, which imports the FMT module of this build, FMT.pyd in the folder
of the executables, rather than the wheel last installed. System.Python.Install separately installs and
tests the wheel in an isolated target directory on vcpkg builds.

The tests are registered where cmake/BaseInstallPython.cmake builds the wheel: a build with the FMT target
and a Python interpreter, without R_DIR or WITHOUT_PYTHONLIB. FMT.pyd needs the DLLs that cmake --install
copies next to it: until then, the tests are skipped. A new test file is registered at the next
configuration.
]]

#A function, so that its variables stay out of the variables exported to the install scripts.
set(binarydirectory "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}")
function(registerpythonsystemtests)
	file(GLOB testfiles LIST_DIRECTORIES false "${CMAKE_CURRENT_LIST_DIR}/test*.py")
	list(SORT testfiles)
	foreach(testfile IN LISTS testfiles)
		get_filename_component(domain "${testfile}" NAME_WE)
		string(REGEX REPLACE "^test" "" domain "${domain}")
		set(testname "System.Python.${domain}")
		registersystemtest("${testname}" "Tests/System/Python/CMakeLists.txt" INTERFACE python
			"${FMT_PYTHON_EXECUTABLE}" "${CMAKE_CURRENT_LIST_DIR}/runTestFile.py" "${binarydirectory}" "${testfile}")
		set_tests_properties("${testname}" PROPERTIES
			ENVIRONMENT "FMT_SOURCE_DIR=${PROJECT_SOURCE_DIR};PYTHONPATH=${binarydirectory};PYTHONDONTWRITEBYTECODE=1"
			)
	endforeach()
endfunction(registerpythonsystemtests)

# Prefer the interpreter shipped by vcpkg: it is the interpreter whose headers and Boost.Python
# library were used to build FMT. Do not silently fall back to a Python found on PATH in a vcpkg build.
set(FMT_PYTHON_EXECUTABLE "${Python_EXECUTABLE}")
if (TARGET FMT AND NOT EXISTS "${R_DIR}" AND NOT DEFINED WITHOUT_PYTHONLIB
		AND DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET)
	set(FMT_VCPKG_PYTHON_ROOT "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/tools/python3")
	find_program(FMT_VCPKG_PYTHON_EXECUTABLE
		NAMES python.exe python3 python "python${Python_VERSION_MAJOR}.${Python_VERSION_MINOR}" "python${Python_VERSION_MAJOR}"
		PATHS "${FMT_VCPKG_PYTHON_ROOT}" "${FMT_VCPKG_PYTHON_ROOT}/bin"
		NO_DEFAULT_PATH
		)
	if (NOT FMT_VCPKG_PYTHON_EXECUTABLE)
		message(FATAL_ERROR "Could not find the vcpkg Python interpreter under ${FMT_VCPKG_PYTHON_ROOT}")
	endif()
	if (DEFINED Python_VERSION_MAJOR AND DEFINED Python_VERSION_MINOR)
		execute_process(
			COMMAND "${FMT_VCPKG_PYTHON_EXECUTABLE}" -c "import sys; print(f'{sys.version_info.major}.{sys.version_info.minor}')"
			OUTPUT_VARIABLE FMT_VCPKG_PYTHON_VERSION
			OUTPUT_STRIP_TRAILING_WHITESPACE
			RESULT_VARIABLE FMT_VCPKG_PYTHON_VERSION_RESULT
			)
		if (NOT FMT_VCPKG_PYTHON_VERSION_RESULT EQUAL 0
				OR NOT FMT_VCPKG_PYTHON_VERSION STREQUAL "${Python_VERSION_MAJOR}.${Python_VERSION_MINOR}")
			message(FATAL_ERROR
				"The vcpkg Python interpreter (${FMT_VCPKG_PYTHON_EXECUTABLE}, ${FMT_VCPKG_PYTHON_VERSION}) "
				"does not match the Python used to build FMT (${Python_VERSION_MAJOR}.${Python_VERSION_MINOR})")
		endif()
	endif()
	set(FMT_PYTHON_EXECUTABLE "${FMT_VCPKG_PYTHON_EXECUTABLE}")
endif()

if (TARGET FMT AND EXISTS "${FMT_PYTHON_EXECUTABLE}" AND NOT EXISTS "${R_DIR}" AND NOT DEFINED WITHOUT_PYTHONLIB)
	registerpythonsystemtests()
	if (DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET)
		registersystemtest("System.Python.Install" "Tests/System/Python/CMakeLists.txt" INTERFACE python
			"${FMT_PYTHON_EXECUTABLE}" "${CMAKE_CURRENT_LIST_DIR}/runInstallTest.py"
			"${binarydirectory}" "${CMAKE_BINARY_DIR}/Testing/pip_target" "${PROJECT_VERSION}")
		set_tests_properties("System.Python.Install" PROPERTIES
			ENVIRONMENT "FMT_SOURCE_DIR=${PROJECT_SOURCE_DIR};PYTHONDONTWRITEBYTECODE=1"
			)
	endif()
endif()
