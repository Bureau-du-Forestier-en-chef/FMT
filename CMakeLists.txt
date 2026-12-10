#[[
Copyright (c) 2019 Gouvernement du Qu bec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]


set(VCPKG_OVERLAY_PORTS "${CMAKE_SOURCE_DIR}/vcpkg-overlays")


cmake_minimum_required(VERSION 3.20)




project(FMT VERSION 1.5.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(FMT_WITH_HIGHS FALSE CACHE INTERNAL "Whether HiGHS was discovered for this build" FORCE)

string(TIMESTAMP DATE "%Y-%m-%d")
string(TIMESTAMP TIME "%H:%M:%S")
message("On ${DATE} at ${TIME}")

if (MSVC)
	SET(CMAKE_CONFIGURATION_TYPES ${BUILD_TYPE} CACHE STRING "" FORCE)
else()
	if (DEFINED CMAKE_BUILD_TYPE)
		set(BUILD_TYPE "${CMAKE_BUILD_TYPE}")
	endif()
endif(MSVC)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/ConfigFunctions.cmake) 

set(FMTMAJOR "-DFMT_MAJOR=${PROJECT_VERSION_MAJOR}")
add_definitions("${FMTMAJOR}")
set(FMTMINOR "-DFMT_MINOR=${PROJECT_VERSION_MINOR}")
add_definitions("${FMTMINOR}")
set(FMTPATCH "-DFMT_PATCH=${PROJECT_VERSION_PATCH}")
add_definitions("${FMTPATCH}")
message("Generating Build file for FMT ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}")

set(FMTSOURCEDIR "${CMAKE_CURRENT_SOURCE_DIR}/Source/")
set(FMTINCLUDEDIR "${CMAKE_CURRENT_SOURCE_DIR}/Include/")


if (DEFINED CMAKE_TOOLCHAIN_FILE)
	include("${CMAKE_TOOLCHAIN_FILE}")
endif(DEFINED CMAKE_TOOLCHAIN_FILE)

if (DEFINED VCPKG_TARGET_TRIPLET)
	set(OSI_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/") #Cbc and osi doest not have a .cmake files.
	if (NOT DEFINED PYTHON_DIR)
		set(PYTHON_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/tools/python3/") #Presume Python3
	else()
		set(Python_INCLUDE_DIR "${PYTHON_DIR}include")
		set(PYTHON "${PYTHON_DIR}python.exe")
	endif(NOT DEFINED PYTHON_DIR)
	set(GDAL_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/")
	set(GEOS_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/")
	set(ONNXR_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/")
	set(Boost_NO_WARN_NEW_VERSIONS 1) #Silence Boost
endif(DEFINED VCPKG_TARGET_TRIPLET)

if (DEFINED ENV_PREFIX)
	set(sub_path  "${CMAKE_CURRENT_SOURCE_DIR}/../../${ENV_PREFIX}/")
	cmake_path(ABSOLUTE_PATH sub_path NORMALIZE)
	set(GDAL_DIR "${sub_path}")
	set(GEOS_DIR "${sub_path}")
	#set(ONNXR_DIR "${sub_path}")
	set(OSI_DIR "${sub_path}")
endif(DEFINED ENV_PREFIX)

set(DLLlookuppaths "${CMAKE_SYSTEM_LIBRARY_PATH}")
if (DEFINED ENV{PATH})
	list(APPEND DLLlookuppaths $ENV{PATH})
	string(REPLACE "\\" "/" DLLlookuppaths "${DLLlookuppaths}")
endif(DEFINED ENV{PATH})

TargetDependency(OSI_DIR DLLlookuppaths)

TargetDependency(Mosek_DIR DLLlookuppaths)

if (DEFINED ENV{Mosek_DIR})
	list(APPEND DLLlookuppaths ${Mosek_DIR})
endif(DEFINED ENV{Mosek_DIR})


TargetDependency(BOOST_DIR DLLlookuppaths)
TargetDependency(GDAL_DIR DLLlookuppaths)
TargetDependency(R_DIR DLLlookuppaths)
TargetDependency(GEOS_DIR DLLlookuppaths)
TargetDependency(PYTHON_DIR DLLlookuppaths)
TargetDependency(ONNXR_DIR DLLlookuppaths)



if (MSVC)
	add_definitions("-DFMT_EXPORTS")
	add_definitions("-D_WINDOWS")
	add_definitions("-D_USRDLL")
	add_definitions("/bigobj")
	add_definitions("-D_CRT_SECURE_NO_WARNINGS")
	add_compile_options(/GS-)
	if (MSVC_VERSION GREATER_EQUAL 1914)
		string(APPEND CMAKE_CXX_FLAGS " /Zc:__cplusplus")
	endif(MSVC_VERSION GREATER_EQUAL 1914)
	string(REPLACE "/EHsc" "/EHa" CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS})
else()
	add_definitions("-Wa,-mbig-obj")
endif(MSVC)

add_definitions("-DBOOST_DYNAMIC_BITSET_DONT_USE_FRIENDS")
add_definitions("-DHAVE_SNPRINTF")
add_definitions("-DBOOST_FILESYSTEM_NO_DEPRECATED")

FILE(GLOB FMTSOURCEFILES ${FMTSOURCEDIR}FMT*.cpp)
FILE(GLOB FMTHEADERFILES ${FMTINCLUDEDIR}FMT*.h*)
#list (APPEND FMTHEADERFILES "${FMTINCLUDEDIR}/resource.h")
#set(FMTPYNRSOURCEFILES "${FMTSOURCEFILES}")
#list(APPEND FMTPYNRSOURCEFILES "${FMTSOURCEDIR}/main.cpp")
set(FMTPYNRSOURCEFILES "${FMTSOURCEDIR}/main.cpp")
#################################################################################################
####################################THE LIB######################################################
#################################################################################################
add_library(FMTlib SHARED ${FMTSOURCEFILES} ${FMTHEADERFILES})

target_include_directories(FMTlib PRIVATE "${FMTINCLUDEDIR}")
#include_directories("${FMTINCLUDEDIR}")
	SetBinaryLocation(FMTlib)
	set_property(TARGET FMTlib PROPERTY CXX_STANDARD 17)
	set_property(TARGET FMTlib PROPERTY CXX_STANDARD_REQUIRED ON)
	target_compile_definitions(FMTlib PRIVATE "-DFMTSHAREDLIB")
#if (MSVC)
#		set_target_properties(FMTlib PROPERTIES COMMON_LANGUAGE_RUNTIME "")
#endif(MSVC)
##################################################################################################
##################################################################################################
##################################################################################################

#mimalloc serves the executables only with -DWITH_MIMALLOC=ON, which links it first (createexecutable);
#FMTlib does not load it.
find_package(mimalloc CONFIG)
if(mimalloc_FOUND)
    message(STATUS "mimalloc was found successfully!")
    message(STATUS "mimalloc version: ${mimalloc_VERSION}")
	if (MSVC AND WITH_MIMALLOC)
		message(STATUS "WITH_MIMALLOC is set: mimalloc replaces the C runtime heap of the executables")
	elseif(MSVC)
		message(STATUS "The executables use the C runtime heap, -DWITH_MIMALLOC=ON puts them on mimalloc")
	endif(MSVC AND WITH_MIMALLOC)
else()
    message(WARNING "mimalloc was NOT found. Falling back to default allocator.")
endif(mimalloc_FOUND)




if (NOT MSVC AND DEFINED ENV{R_DIR})
	list (APPEND FMTPYNRSOURCEFILES ${FMTSOURCEFILES})
	add_library(FMT SHARED ${FMTPYNRSOURCEFILES})
elseif(NOT DEFINED WITHOUT_PYTHONLIB)
	add_library(FMT SHARED ${FMTPYNRSOURCEFILES})
	target_link_libraries(FMT PRIVATE FMTlib)
	target_compile_definitions(FMT PRIVATE "-DFMTLIBIMPORT")
endif(NOT MSVC AND DEFINED ENV{R_DIR})


if (NOT DEFINED WITHOUT_PYTHONLIB)
	set_target_properties(FMT PROPERTIES PREFIX "")
endif(NOT DEFINED WITHOUT_PYTHONLIB)

if (MSVC AND (${CMAKE_VERSION} VERSION_GREATER 3.8.0) AND NOT DEFINED WITHOUT_PYTHONLIB)
	set_target_properties(
   		FMT PROPERTIES
    		VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}")
endif(MSVC AND (${CMAKE_VERSION} VERSION_GREATER 3.8.0) AND NOT DEFINED WITHOUT_PYTHONLIB)

set( CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin )
set( CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin )

#Create a include directory for the lib
#file(REMOVE_RECURSE "${CMAKE_BINARY_DIR}/include")
#foreach(includedfile ${FMTHEADERFILES})
#	file(COPY "${includedfile}" DESTINATION "${CMAKE_BINARY_DIR}/include")
#endforeach()
#include_directories("${CMAKE_BINARY_DIR}/include")
#include_directories("${FMTINCLUDEDIR}")
#Create R/PY API include need to call python to do that
if (DEFINED PYTHON_DIR OR DEFINED R_DIR)
	message("Generating comments in R and Python API")
	file(REMOVE_RECURSE "${CMAKE_BINARY_DIR}/PYNRinclude")
	if (DEFINED PYTHON_DIR)#Use python add comments to R and Python
		find_program(PYTHON python PATHS ${PYTHON_DIR})
		execute_process(
			COMMAND "${PYTHON}" commentsPythonandR.py "${CMAKE_BINARY_DIR}/PYNRinclude"
			WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Documentation"
			)
	else()
		message(WARNING "Cannot find Python R classes wont be documented ")
		FILE(GLOB FMTPYNRINCLUDE ${FMTINCLUDEDIR}/PY*.h* ${FMTINCLUDEDIR}/R*.h*)
		foreach(includedfile ${FMTPYNRINCLUDE})
			file(COPY "${includedfile}" DESTINATION "${CMAKE_BINARY_DIR}/PYNRinclude")
		endforeach()
	endif(DEFINED PYTHON_DIR)
	if (NOT DEFINED WITHOUT_PYTHONLIB)
		target_include_directories(FMT PRIVATE "${CMAKE_BINARY_DIR}/PYNRinclude")
		target_include_directories(FMT PRIVATE "${FMTINCLUDEDIR}")
	endif(NOT DEFINED WITHOUT_PYTHONLIB)
endif(DEFINED PYTHON_DIR OR DEFINED R_DIR)


SetBinaryLocation(FMT)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/Modules")

if (DEFINED ONNXR_DIR)
	find_package(onnxruntime)
	if (onnxruntime_FOUND)
		message("Found Onnxruntime")
		target_lib("${onnxruntime_LIBRARIES}")
		target_include("${onnxruntime_INCLUDE_DIRS}")
		set(FMTWITHONNXR "-DFMTWITHONNXR")
		add_definitions("${FMTWITHONNXR}")
		list (APPEND FMTDEPENDENCIES ${onnxruntime_DLLs})
		foreach(onnx_DLL ${onnxruntime_DLLs})
			get_filename_component(ONNX_DLLm_location "${onnx_DLL}" DIRECTORY)
			list(APPEND DLLlookuppaths ${ONNX_DLLm_location})
		endforeach()
		
	endif(onnxruntime_FOUND)
endif(DEFINED ONNXR_DIR)



if (NOT DEFINED WITHOUT_PYTHONLIB)
	set_property(TARGET FMT PROPERTY CXX_STANDARD 17)
	set_property(TARGET FMT PROPERTY CXX_STANDARD_REQUIRED ON)
endif(NOT DEFINED WITHOUT_PYTHONLIB)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS "4.9.0")
    message(FATAL_ERROR "Insufficient g++ version you need at least 4.9.0")
  endif()
endif()

if (NOT MSVC AND DEFINED ENV{R_DIR})
	find_package(R REQUIRED)
	if (R_FOUND)
		message("Found R include here: ${R_INCLUDE_DIR}")
		set(FMTWITHR "-DFMTWITHR")
		#add_definitions("${FMTWITHR}")
		target_compile_definitions(FMT PRIVATE "${FMTWITHR}")
		#target_compile_definitions(FMTlib PRIVATE "${FMTWITHR}")
		#include_directories(${R_INCLUDE_DIR})
		target_include_directories(FMT PRIVATE ${R_INCLUDE_DIR})
		#target_include_directories(FMTlib PRIVATE ${R_INCLUDE_DIR})
		set(ENV{RCPP_DIR} "$ENV{R_DIR}")
		find_program(REXEC R PATHS "${R_DIR}/bin/x64")
		execute_process(COMMAND "${REXEC}" -e "version[['version.string']]"  OUTPUT_VARIABLE RFULL_VERSION)
		string(REGEX MATCH "([0-9].[0-9].[0-9])" _ "${RFULL_VERSION}")
		set(RVERSION  "${CMAKE_MATCH_1}")
		message ("R version is ${RVERSION}")
		find_package(RCPP REQUIRED)
		if (RCPP_FOUND)
			message("Found Rcpp include here: ${RCPP_INCLUDE_DIR}")
			#include_directories(${RCPP_INCLUDE_DIR})
			target_include_directories(FMT PRIVATE ${RCPP_INCLUDE_DIR})
			#target_include_directories(FMTlib PRIVATE ${RCPP_INCLUDE_DIR})
			get_filename_component(R_DLL_DIR ${R_DLL} DIRECTORY)
			#target_link_libraries(FMT "-L${R_DLL_DIR}")
			target_link_libraries(FMT PRIVATE "-L${R_DLL_DIR}")
			#target_link_libraries(FMTlib PRIVATE "-L${R_DLL_DIR}")
			foreach(linkerflags ${R_LINKER_FLAGS})
				target_link_libraries(FMT PRIVATE ${linkerflags})
				#target_link_libraries(FMTlib PRIVATE ${linkerflags})
			endforeach()
			set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--gc-sections")
			set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--export-all-symbols")
			#set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/Templates/Rpackage/FMTRcpplinkerscript.txt")
			target_link_libraries(FMT PRIVATE "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/Templates/Rpackage/FMTRcpplinkerscript.txt")
			target_link_libraries(FMTlib PRIVATE "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/Templates/Rpackage/FMTliblinkerscript.txt")	
			set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--allow-multiple-definition")
			set(CMAKE_EXE_LINKER_FLAGS  "${CMAKE_EXE_LINKER_FLAGS} -Wl,--allow-multiple-definition")
			file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/Templates/Rpackage/FMT" DESTINATION "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}")
			configure_file("${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}/FMT/DESCRIPTION"
                    "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}/FMT/DESCRIPTION" @ONLY
                )
			if (DEFINED PYTHON_DIR)
			find_program(PYTHON python PATHS ${PYTHON_DIR})
				execute_process(
					COMMAND "${PYTHON}" ExposeEnum.py "${FMTINCLUDEDIR}" "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}/FMT/R"
					WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Templates/Rpackage"
					)
				else()
					message(WARNING "Cannot find Python, enum and enum class exists as list.")
			endif(DEFINED PYTHON_DIR)
		endif()
	endif()
endif()

if ((NOT DEFINED ENV{R_DIR}) AND (DEFINED ENV{PYTHON_DIR}) AND NOT DEFINED WITHOUT_PYTHONLIB)
	#Check if python dir fit with found python.... in case of python2...
	execute_process(COMMAND "$ENV{PYTHON_DIR}python.exe" --version
          		 WORKING_DIRECTORY "$ENV{PYTHON_DIR}"
			 OUTPUT_VARIABLE PYVER
			 ERROR_VARIABLE PYVER
       			 )
	if ("${PYVER}" MATCHES "Python 2.")
		set(Python2_FIND_STRATEGY VERSION)
		set(Python_EXECUTABLE "$ENV{PYTHON_DIR}python.exe")
		set(PYMAJ 2)
	else()
		set(PYMAJ 3)
	endif("${PYVER}" MATCHES "Python 2.")
	
	find_package(Python "${PYMAJ}" EXACT COMPONENTS Interpreter Development)
	if (Python_FOUND)
		set(PYTHONNAMING "python${Python_VERSION_MAJOR}${Python_VERSION_MINOR}")
		set(PYTHONMAJOR "${Python_VERSION_MAJOR}")
		set(PYTHONMINOR "${Python_VERSION_MINOR}")
		set(FMTWITHPYTHON "-DFMTWITHPYTHON")
		#add_definitions("${FMTWITHPYTHON}")
		target_compile_definitions(FMT PRIVATE "${FMTWITHPYTHON}")
		message("Found Python include here: ${Python_INCLUDE_DIRS}")
		set(PYTHON_LIBRARIES "optimized;${Python_LIBRARIES}")
		if(PYTHON_DEBUG_LIBRARIES)
			LIST(APPEND PYTHON_LIBRARIES "debug;${Python_DEBUG_LIBRARIES}")
		endif(PYTHON_DEBUG_LIBRARIES)
		message("Found Python library: ${Python_LIBRARIES}")
		#include_directories(${PYTHON_INCLUDE_DIRS})
		target_include_directories(FMT PRIVATE ${Python_INCLUDE_DIRS})
		if(WIN32 AND MSVC)
			target_link_libraries(FMT PRIVATE ${Python_LIBRARY_RELEASE})
		else()
			target_link_libraries(FMT PRIVATE ${Python_LIBRARIES})
		endif()
		if (NOT CYGWIN)
			set_target_properties(FMT PROPERTIES SUFFIX ".pyd")
		endif(NOT CYGWIN)
		configure_file("${CMAKE_CURRENT_SOURCE_DIR}/Templates/__init__.py.in"
                    "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}/__init__.py" @ONLY
                )
        configure_file("${CMAKE_CURRENT_SOURCE_DIR}/Templates/setup.py.in"
                    "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}/setup.py" @ONLY
                )
	else()
		message("Python not found")
	endif(Python_FOUND)
endif()

#Try to find a dynamic boost lib
if (DEFINED PYTHONNAMING AND NOT ENV_PREFIX)
		
        #if("${PYTHONMAJOR}" STREQUAL "2")
        #    set(BPY "python27")
       	#else()
        set(BPY ${PYTHONNAMING})
        #endif("${PYTHONMAJOR}" STREQUAL "2")
		if(MSVC)
        	find_package(Boost COMPONENTS system filesystem serialization iostreams regex thread "${BPY}" OPTIONAL_COMPONENTS zlib)
		else()
			find_package(Boost COMPONENTS system filesystem serialization iostreams regex thread "${BPY}" OPTIONAL_COMPONENTS zlib) 
		endif(MSVC)
    else()
		if(MSVC)
			find_package(Boost COMPONENTS system filesystem iostreams regex serialization thread OPTIONAL_COMPONENTS zlib)
		else()
			find_package(Boost COMPONENTS system filesystem iostreams regex serialization thread wserialization OPTIONAL_COMPONENTS zlib) 
		endif(MSVC)
endif(DEFINED PYTHONNAMING AND NOT ENV_PREFIX)

#If you have a dynamic boost lib then go take the .dll
if (Boost_FOUND)
	if (MSVC)
        #Go find the DLL
		if(BUILD_TYPE MATCHES Release)
			if (DEFINED CMAKE_TOOLCHAIN_FILE)#if vcpkg
				get_filename_component(boost_bin ${Boost_FILESYSTEM_LIBRARY_RELEASE} DIRECTORY)
				set(boost_bin "${boost_bin}/bin")
			else()
				set(boost_bin "${Boost_FILESYSTEM_LIBRARY_RELEASE}")
			endif(DEFINED CMAKE_TOOLCHAIN_FILE)
		else()
			if (DEFINED CMAKE_TOOLCHAIN_FILE)#if vcpkg
					get_filename_component(boost_bin ${Boost_FILESYSTEM_LIBRARY_DEBUG} DIRECTORY)
					set(boost_bin "${boost_bin}/bin")
				else()
					set(boost_bin "${Boost_FILESYSTEM_LIBRARY_DEBUG}")
				endif(DEFINED CMAKE_TOOLCHAIN_FILE)
		endif(BUILD_TYPE MATCHES Release)
		FILE(GLOB_RECURSE BOOST_DLL ${boost_bin}/*.dll)
		list(APPEND DLLlookuppaths ${boost_bin})
		foreach(boostdll ${BOOST_DLL})
			if("${boostdll}" MATCHES "x64")
				if(BUILD_TYPE MATCHES Debug)
					if ("${boostdll}" MATCHES "gd-x64")
						LIST(APPEND FMTDEPENDENCIES "${boostdll}")
					endif("${boostdll}" MATCHES "gd-x64")
				elseif(BUILD_TYPE MATCHES Release)
					if (NOT "${boostdll}" MATCHES "gd-x64")
						LIST(APPEND FMTDEPENDENCIES "${boostdll}")
					endif(NOT "${boostdll}" MATCHES "gd-x64")
				endif(BUILD_TYPE MATCHES Debug)
			endif("${boostdll}" MATCHES "x64")
		endforeach()
		#LIST(APPEND FMTDEPENDENCIES ${BOOST_DLL})
	endif(MSVC)
		#New for Rtools42 
		if (MSVC)
			set(Boost_USE_STATIC_LIBS OFF)
			add_definitions("-DBOOST_ALL_DYN_LINK")
			add_definitions("-DBOOST_THREAD_DYN_LINK")
		endif(MSVC)
		#New for Rtools42
endif(Boost_FOUND)



#If you dont have a dynamic boost lib try to find the static
if (NOT Boost_FOUND)#here try to find a dynamic boost llib
	set(Boost_USE_STATIC_LIBS ON) #By default try to find a static lib
	if (DEFINED PYTHONNAMING)
        	#if("${PYTHONMAJOR}" STREQUAL "2")
            #	set(BPY "python")
        	#else()
            set(BPY ${PYTHONNAMING})
        	#endif("${PYTHONMAJOR}" STREQUAL "2")
        	if(MSVC)
				find_package(Boost COMPONENTS system filesystem serialization iostreams regex thread "${BPY}" OPTIONAL_COMPONENTS zlib)
			else()
				find_package(Boost COMPONENTS system filesystem serialization iostreams regex thread "${BPY}" OPTIONAL_COMPONENTS zlib) 
			endif(MSVC)
    	else()
		if(MSVC)
			find_package(Boost COMPONENTS system filesystem serialization iostreams regex thread "${BPY}" OPTIONAL_COMPONENTS zlib)
		else()
			find_package(Boost COMPONENTS system filesystem serialization iostreams regex thread "${BPY}" OPTIONAL_COMPONENTS zlib) 
		endif(MSVC)
	endif(DEFINED PYTHONNAMING)
	if (Boost_FOUND)
		add_definitions("-DBOOST_PYTHON_STATIC_LIB")
	endif(Boost_FOUND)
endif(NOT Boost_FOUND)


#the hard way
if (NOT Boost_FOUND AND NOT MSVC)
    find_package(Boost REQUIRED)
    file(GLOB_RECURSE Boost_LIBRARIES_PATHS $ENV{BOOSTROOT}*${CMAKE_STATIC_LIBRARY_SUFFIX})
    foreach(boostlibpath ${Boost_LIBRARIES_PATHS})
        get_filename_component(libname ${boostlibpath} NAME)
        if( NOT ("${libname}" MATCHES ".dll.a") AND
        ("${libname}" MATCHES "libboost" AND NOT "${libname}" MATCHES "-s") AND
        (("${libname}" MATCHES "zlib") OR
        ("${libname}" MATCHES "system") OR
        ("${libname}" MATCHES "serialization") OR
        ("${libname}" MATCHES "iostreams") OR
	("${libname}" MATCHES "regex") OR
	("${libname}" MATCHES "thread") OR
        (PythonLibs_FOUND AND "${libname}" MATCHES "${PYTHONNAMING}"))
        )
	   if ("${libname}" MATCHES "gd-x64" OR "${libname}" MATCHES "d-x64-")
		list(APPEND Boost_LIBRARIES "debug")
                list(APPEND Boost_LIBRARIES ${boostlibpath})
                set(Complete_boost "complete")
           elseif("${libname}" MATCHES "-x64")
		list(APPEND Boost_LIBRARIES "optimized")
                list(APPEND Boost_LIBRARIES ${boostlibpath})
           endif()
        endif()
    endforeach()
endif(NOT Boost_FOUND AND NOT MSVC)


if (NOT Boost_FOUND)
	message(FATAL_ERROR "Boost not found!")
endif(NOT Boost_FOUND)


message("Found Boost include here: ${Boost_INCLUDE_DIRS}")
#include_directories(${Boost_INCLUDE_DIRS})
target_include_directories(FMTlib PRIVATE ${Boost_INCLUDE_DIRS})
message("Found Boost libraries here: ${Boost_LIBRARIES}")
target_link_libraries(FMTlib PRIVATE ${Boost_LIBRARIES})
#link_libraries(${Boost_LIBRARIES})

if (NOT DEFINED WITHOUT_PYTHONLIB)
	target_include_directories(FMT PRIVATE ${Boost_INCLUDE_DIRS})
	target_link_libraries(FMT PRIVATE ${Boost_LIBRARIES})
endif(NOT DEFINED WITHOUT_PYTHONLIB)



if (DEFINED ENV{GDAL_DIR})
    find_package(GDAL)
    if(GDAL_FOUND)
		if (NOT MSVC AND DEFINED ENV{R_DIR})
			if (NOT GDAL_CONFIG)
				FILE(GLOB_RECURSE GDAL_configm_locations $ENV{GDAL_DIR}gdal-config)
				list(GET GDAL_configm_locations 0 GDAL_CONFIG)
			endif(NOT GDAL_CONFIG)
			set(gdaldeparg "--dep-libs")
			set(gdalliarg "--libs")
			set(gdalverarg "--version")
			set(gdaldataarg "--datadir")
			if (NOT CYGWIN)
				execute_process(COMMAND bash "${GDAL_CONFIG}" --dep-libs OUTPUT_VARIABLE GDAL_LINKER_FLAGS) #Cygwin does not like linker flags ?
				execute_process(COMMAND bash "${GDAL_CONFIG}" --libs OUTPUT_VARIABLE GDAL_LIBRARIES) #Cygwin does not like gdallibrary 
			endif(NOT CYGWIN)
			execute_process(COMMAND bash "${GDAL_CONFIG}" --version OUTPUT_VARIABLE GDAL_FULLVERSION)
			string(REGEX REPLACE "-lshell32.lib" "-lshell32"  GDAL_LIBRARIES "${GDAL_LIBRARIES}")
			string(REGEX REPLACE "-lole32.lib" "-lole32"  GDAL_LIBRARIES "${GDAL_LIBRARIES}")
			if ("${GDAL_FULLVERSION}" VERSION_LESS "2.3")
				 message(WARNING "You need at least GDAL 2.3 to get GDAL functionalities")
				 unset(GDAL_FOUND)
			endif()
		endif(NOT MSVC AND DEFINED ENV{R_DIR})
		
		if(GDAL_FOUND)
			set(potdata "/usr/share/gdal/")
			FILE(GLOB_RECURSE GDAL_POTDLL ${potdata}gt_ellips.csv)
			if (NOT GDAL_POTDLL)
				FILE(GLOB_RECURSE GDAL_POTDLL $ENV{GDAL_DIR}gt_ellips.csv)
			endif(NOT GDAL_POTDLL)
            list(GET GDAL_POTDLL 0 GDAL_elip)
            get_filename_component(GDAL_DATA "${GDAL_elip}" DIRECTORY)
            if(MSVC)
                #Go find the DLL
                FILE(GLOB_RECURSE GDAL_POTDLL $ENV{GDAL_DIR}gdal*.dll)
                list(GET GDAL_POTDLL 0 GDAL_DLL)
				get_filename_component(GDAL_DLLm_location "${GDAL_DLL}" DIRECTORY)
				list(APPEND DLLlookuppaths ${GDAL_DLLm_location})
            endif(MSVC)
        endif(GDAL_FOUND)
    #else()
    #    find_package(GDALCUSTOM)
    endif(GDAL_FOUND)
        if (GDAL_FOUND)
            set(FMTWITHGDAL "-DFMTWITHGDAL")
            message("Found GDAL include here: ${GDAL_INCLUDE_DIR}")
            add_definitions("${FMTWITHGDAL}")
            #include_directories(${GDAL_INCLUDE_DIR})
			#target_include_directories(FMTlib PRIVATE ${GDAL_INCLUDE_DIR})
			target_include("${GDAL_INCLUDE_DIR}")
            message("Found GDAL library here: ${GDAL_LIBRARY}")
            #target_link_libraries(FMT ${GDAL_LIBRARY})
			#target_link_libraries(FMTlib PRIVATE ${GDAL_LIBRARY})
			target_lib("${GDAL_LIBRARY}")
			#link_libraries(${GDAL_LIBRARY})
			if (GDAL_LIBRARIES)
				foreach(linkerflags ${GDAL_LIBRARIES})
					if ((MSVC AND "${linkerflags}" MATCHES "::") OR NOT MSVC)
						target_lib("${linkerflags}")
					endif((MSVC AND "${linkerflags}" MATCHES "::") OR NOT MSVC)
                endforeach()
			endif(GDAL_LIBRARIES)
            if (NOT MSVC AND GDAL_LINKER_FLAGS)
                foreach(linkerflags ${GDAL_LINKER_FLAGS})
					target_lib("${linkerflags}")
                endforeach()
				FILE(GLOB_RECURSE CURL_configm_locations $ENV{GDAL_DIR}curl-config)
				if (CURL_configm_locations)
					list(GET CURL_configm_locations 0 CURL_CONFIG)
					execute_process(COMMAND bash "${CURL_CONFIG}" --libs OUTPUT_VARIABLE CURL_LIBRARIES)
					foreach(linkerflags ${CURL_LIBRARIES})
						target_lib("${linkerflags}")
					endforeach()
				endif(CURL_configm_locations)
            endif(NOT MSVC AND GDAL_LINKER_FLAGS)
            if (WIN32 AND DEFINED GDAL_DLL)
				get_filename_component(GDAL_DLLm_location "${GDAL_DLL}" DIRECTORY)
				list(APPEND DLLlookuppaths ${GDAL_DLLm_location})
                message("GDAL DLL found here: ${GDAL_DLL}")
                LIST(APPEND FMTDEPENDENCIES ${GDAL_DLL})
            endif()
            link_directories(${GDAL_LIBRARY_DIRS})
			FILE(GLOB_RECURSE Projdbs $ENV{GDAL_DIR}proj.db)#Might be somewhere else
			if (NOT Projdbs)
				FILE(GLOB_RECURSE Projdbs $ENV{PROJ_LIB}proj.db)#Might be somewhere else
			endif(NOT Projdbs)
			if(Projdbs)
				list(GET Projdbs 0 Projdb)
				get_filename_component(PROJDIR "${Projdb}" DIRECTORY)
				get_filename_component(PROJDIRNAME "${PROJDIR}" NAME)
				message("Found proj here ${PROJDIR}")
			else()
				message(WARNING "No proj directory found")
			endif(Projdbs)



            if (((NOT GDAL_CONFIG_LIBS OR (NOT "${GDAL_CONFIG_LIBS}" MATCHES "lgeos_c")) AND (GDAL_LINKER_FLAGS AND (NOT "${GDAL_LINKER_FLAGS}" MATCHES "lgeos_c"))) OR MSVC)
				find_package(GEOS)
                if (GEOS_FOUND)
                    message("Found GEOS libraries here: ${GEOS_LIBRARIES}")
                    #target_link_libraries(FMTlib PRIVATE ${GEOS_LIBRARIES})
					target_lib("${GEOS_LIBRARIES}")
					#target_link_libraries(FMT ${GEOS_LIBRARIES})
					#link_libraries(${GEOS_LIBRARIES})
                    if (WIN32 AND DEFINED GEOS_DLL)
                        message("GEOS DLL found here: ${GEOS_DLL}")
                        LIST(APPEND FMTDEPENDENCIES ${GEOS_DLL})
						get_filename_component(GEOS_DLLm_location "${GEOS_DLL}" DIRECTORY)
						list(APPEND DLLlookuppaths ${GEOS_DLLm_location})
                    endif()
                endif(GEOS_FOUND)
            endif()
        else()
            message("GDAL not found take a look at (https://github.com/OSGeo/gdal)")
            message("Compile GDAL with GEOS for more functionalities (https://github.com/libgeos/geos)")
        endif(GDAL_FOUND)
endif(DEFINED ENV{GDAL_DIR})




if (DEFINED ENV{OSI_DIR})
	find_package(OSI)
	if (OSI_FOUND)
		set(FMTWITHOSI "-DFMTWITHOSI")
		add_definitions("${FMTWITHOSI}")
		message("Found OSI include here: ${OSI_INCLUDE_DIRS}")
		target_include("${OSI_INCLUDE_DIRS}")
		message("Found OSI library here: ${OSI_LIBRARIES}")
		target_lib("${OSI_LIBRARIES}")
		if (NOT MSVC)
			foreach(linkerflags ${OSI_LINKER_FLAGS})
				target_lib("${linkerflags}")
			endforeach()
		endif(NOT MSVC)
		if (DEFINED ENV{Mosek_DIR})#AND (MSVC OR OSI_MSK_LIBRARY_RELEASE)
            find_package(Mosek)
			if (Mosek_FOUND)
				set(FMTWITHMOSEK "-DFMTWITHMOSEK")
				add_definitions("${FMTWITHMOSEK}")
				message("Found Mosek include here: ${Mosek_INCLUDE_DIR}")
				target_include("${Mosek_INCLUDE_DIR}")
				message("Found Mosek library here: ${Mosek_LIB}")
				target_lib("${Mosek_LIB}")
				if (NOT MSVC)
					foreach(linkerflags ${Mosek_LINKER_FLAGS})
						target_lib("${linkerflags}")
					endforeach()
					target_include("${OSIMSK_INCLUDE}")
					target_sources(FMT PRIVATE ${OSIMSK_DEFINITION})
					target_sources(FMTlib PRIVATE ${OSIMSK_DEFINITION})
					list(APPEND sourcefile "${OSIMSK_DEFINITION}")
				endif(NOT MSVC)
				if (NOT CYGWIN AND DEFINED Mosek_DLL)
					message("MOSEK DLL found here: ${Mosek_DLL}")
					LIST(APPEND FMTDEPENDENCIES ${Mosek_DLL})
					get_filename_component(Mosek_DLLm_location "${Mosek_DLL}" DIRECTORY)
					list(APPEND DLLlookuppaths ${Mosek_DLLm_location})
				endif(NOT CYGWIN AND DEFINED Mosek_DLL)
			endif(Mosek_FOUND)
		endif(DEFINED ENV{Mosek_DIR})# AND (MSVC OR OSI_MSK_LIBRARY_RELEASE))
	else()
		message("Get OSI and CLP throught CBC project: (https://github.com/coin-or/Cbc)")
	endif(OSI_FOUND)
endif(DEFINED ENV{OSI_DIR})


# HiGHS is optional. Its availability is controlled by the dependency environment
# (the vcpkg "highs" feature or the Rtools private COIN-OR stack), never by
# a user-facing FMT option.
set(_FMT_HIGHS_FOUND FALSE)
set(_FMT_HIGHS_INCLUDE_DIRS "")
set(FMT_HIGHS_TARGET "")

if(OSI_FOUND)
	if(OSI_USING_RTOOLS_BUILD)
		# FindOSI builds HiGHS together with the matching Osi/CoinUtils stack.
		# That private build intentionally does not install a HiGHS package config.
		if(HIGHS_INCLUDE_DIR AND HIGHS_LIBRARIES)
			add_library(FMT_HIGHS_RTOOLS INTERFACE)
			target_include_directories(FMT_HIGHS_RTOOLS INTERFACE "${HIGHS_INCLUDE_DIR}")
			# Keep libhighs_extras after libhighs; FindOSI defines this order.
			target_link_libraries(FMT_HIGHS_RTOOLS INTERFACE ${HIGHS_LIBRARIES})
			set(FMT_HIGHS_TARGET FMT_HIGHS_RTOOLS)
			set(_FMT_HIGHS_INCLUDE_DIRS "${HIGHS_INCLUDE_DIR}")
			set(_FMT_HIGHS_FOUND TRUE)
		else()
			message(STATUS "FindOSI did not expose the private Rtools HiGHS headers and libraries")
		endif()
	else()
		list(APPEND CMAKE_PREFIX_PATH "${OSI_DIR}")

		# HiGHS 1.6.0's package config uses FAST_BUILD to select its exported target.
		# The vcpkg port is built in FAST_BUILD mode.
		if(DEFINED FAST_BUILD)
			set(_FMT_HIGHS_FAST_BUILD_WAS_DEFINED TRUE)
			set(_FMT_HIGHS_PREVIOUS_FAST_BUILD "${FAST_BUILD}")
		else()
			set(_FMT_HIGHS_FAST_BUILD_WAS_DEFINED FALSE)
		endif()
		set(FAST_BUILD ON)
		find_package(highs CONFIG QUIET HINTS
			"${OSI_DIR}"
			"${OSI_DIR}/lib/cmake"
			"${OSI_DIR}/lib/cmake/highs"
			"${OSI_DIR}/lib/cmake/HiGHS")
		if(_FMT_HIGHS_FAST_BUILD_WAS_DEFINED)
			set(FAST_BUILD "${_FMT_HIGHS_PREVIOUS_FAST_BUILD}")
		else()
			unset(FAST_BUILD)
		endif()

		if(highs_FOUND OR HIGHS_FOUND OR Highs_FOUND)
			if(TARGET highs::highs)
				set(FMT_HIGHS_TARGET highs::highs)
			elseif(TARGET highs)
				set(FMT_HIGHS_TARGET highs)
			elseif(TARGET libhighs)
				set(FMT_HIGHS_TARGET libhighs)
			else()
				message(FATAL_ERROR
					"HiGHS was found, but its CMake package did not export a highs::highs, highs or libhighs target.")
			endif()

			if(HIGHS_INCLUDE_DIRS)
				list(APPEND _FMT_HIGHS_INCLUDE_DIRS ${HIGHS_INCLUDE_DIRS})
			endif()
			if(HIGHS_INCLUDE_DIR)
				list(APPEND _FMT_HIGHS_INCLUDE_DIRS "${HIGHS_INCLUDE_DIR}")
			endif()
			# Some package-config variants expose include directories only on the target.
			if(NOT _FMT_HIGHS_INCLUDE_DIRS)
				get_target_property(_FMT_HIGHS_TARGET_INCLUDE_DIRS
					"${FMT_HIGHS_TARGET}" INTERFACE_INCLUDE_DIRECTORIES)
				if(_FMT_HIGHS_TARGET_INCLUDE_DIRS
				   AND NOT _FMT_HIGHS_TARGET_INCLUDE_DIRS MATCHES "-NOTFOUND$")
					list(APPEND _FMT_HIGHS_INCLUDE_DIRS ${_FMT_HIGHS_TARGET_INCLUDE_DIRS})
				endif()
			endif()
			set(_FMT_HIGHS_FOUND TRUE)
		endif()
	endif()
endif()

if(OSI_FOUND AND _FMT_HIGHS_FOUND)
	# Validate the ABI at configure time. The real dependency link is performed
	# by FMTlib below; making this probe a static-library try-compile avoids
	# false failures from compiler/linker combinations used by clang-tidy.
	include(CheckCXXSourceCompiles)
	set(_FMT_HIGHS_SAVED_REQUIRED_INCLUDES "${CMAKE_REQUIRED_INCLUDES}")
	if(DEFINED CMAKE_TRY_COMPILE_TARGET_TYPE)
		set(_FMT_HIGHS_TRY_COMPILE_TYPE_WAS_DEFINED TRUE)
		set(_FMT_HIGHS_SAVED_TRY_COMPILE_TARGET_TYPE "${CMAKE_TRY_COMPILE_TARGET_TYPE}")
	else()
		set(_FMT_HIGHS_TRY_COMPILE_TYPE_WAS_DEFINED FALSE)
	endif()

	set(CMAKE_REQUIRED_INCLUDES
		"${_FMT_HIGHS_INCLUDE_DIRS};${_FMT_HIGHS_INCLUDE_DIRS}/highs;${OSI_INCLUDE_DIRS}")
	list(REMOVE_DUPLICATES CMAKE_REQUIRED_INCLUDES)
	set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
	unset(FMT_HIGHS_INDEX_TYPES_COMPATIBLE CACHE)
	unset(FMT_HIGHS_INDEX_TYPES_COMPATIBLE)
	check_cxx_source_compiles([=[
#include <type_traits>
#include <Highs.h>
#include <CoinTypes.h>
#include <OsiClpSolverInterface.hpp>

static_assert(std::is_same<HighsInt, int>::value,
              "HiGHS must use 32-bit indices for the FMT Osi adapter");
static_assert(std::is_same<CoinBigIndex, int>::value,
              "CoinUtils must use 32-bit indices for the FMT Osi adapter");

int main()
{
    Highs highs;
    OsiClpSolverInterface osi;
    (void)highs;
    (void)osi;
    return 0;
}
]=] FMT_HIGHS_INDEX_TYPES_COMPATIBLE)

	set(CMAKE_REQUIRED_INCLUDES "${_FMT_HIGHS_SAVED_REQUIRED_INCLUDES}")
	if(_FMT_HIGHS_TRY_COMPILE_TYPE_WAS_DEFINED)
		set(CMAKE_TRY_COMPILE_TARGET_TYPE "${_FMT_HIGHS_SAVED_TRY_COMPILE_TARGET_TYPE}")
	else()
		unset(CMAKE_TRY_COMPILE_TARGET_TYPE)
	endif()
	unset(_FMT_HIGHS_SAVED_REQUIRED_INCLUDES)
	unset(_FMT_HIGHS_SAVED_TRY_COMPILE_TARGET_TYPE)
	unset(_FMT_HIGHS_TRY_COMPILE_TYPE_WAS_DEFINED)

	if(NOT FMT_HIGHS_INDEX_TYPES_COMPATIBLE)
		message(FATAL_ERROR
			"HiGHS and CoinUtils must both use 32-bit indices: "
			"FMT requires HighsInt == int and CoinBigIndex == int.")
	endif()

	message(STATUS "HiGHS and COIN-OR headers are compatible with 32-bit indices")
	set(FMT_WITH_HIGHS TRUE CACHE INTERNAL "Whether HiGHS was discovered for this build" FORCE)
	target_include("${_FMT_HIGHS_INCLUDE_DIRS}")
	target_lib("${FMT_HIGHS_TARGET}")
	target_sources(FMTlib PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source/OsiHiGHSSolverInterface.cpp")
	if(TARGET FMT)
		target_sources(FMT PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source/OsiHiGHSSolverInterface.cpp")
	endif()
	set(FMTWITHHIGHS "-DFMTWITHHIGHS")
	add_definitions("${FMTWITHHIGHS}")
endif()

if(NOT FMT_WITH_HIGHS)
	message(STATUS "HiGHS was not discovered; the optional HiGHS adapter and tests are disabled")
endif()

unset(_FMT_HIGHS_FOUND)
unset(_FMT_HIGHS_INCLUDE_DIRS)
unset(FMT_HIGHS_TARGET)
if (NOT MSVC)
	#target_link_libraries(FMT "-lbz2")
	#link_libraries("-lbz2")
	#target_link_libraries(FMT "-lz")
	#link_libraries("-lz")
	#target_link_libraries(FMTlib PRIVATE "-lbz2")
	#target_link_libraries(FMTlib PRIVATE "-lz")
	target_lib("-lbz2")
	target_lib("-lz")
ENDIF(NOT MSVC)



if (DEFINED CMAKE_TOOLCHAIN_FILE)
	FILE(GLOB_RECURSE VCPKG_DLL ${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/bin/*.dll)
	list (APPEND FMTDEPENDENCIES ${VCPKG_DLL})
	list( REMOVE_DUPLICATES FMTDEPENDENCIES)
	list(APPEND DLLlookuppaths "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/bin/")
endif(DEFINED CMAKE_TOOLCHAIN_FILE)


get_filename_component(GDAL_DATA_NAME "${GDAL_DATA}" NAME)

set(ignoreMe "${WITHOUT_TESTS}${WITHOUT_PYTHONLIB}${COVERAGE}")

#The one switch of the tests, read by its value everywhere: ON (or TRUE) configures no test and no test
#executable, OFF configures them all.
option(WITHOUT_TESTS "Configure without the tests and their executables" OFF)
#Former name of the switch. A normal variable rather than the cache, so that the install scripts receive
#it through ExportAllVariablesToInstall, and that WITHOUT_TESTING set back to OFF gives the tests back.
if (WITHOUT_TESTING)
	message(DEPRECATION "WITHOUT_TESTING is deprecated, use WITHOUT_TESTS instead")
	set(WITHOUT_TESTS ON)
endif(WITHOUT_TESTING)

include(${CMAKE_CURRENT_SOURCE_DIR}/Excel/CMakeLists.txt) #will polulate Excel wrapper
include(${CMAKE_CURRENT_SOURCE_DIR}/FMTWrapperCore/CMakeLists.txt) #will polulate FMTWrapperCore

#The tests come after Excel/ and FMTWrapperCore/: the C++ system tests link to their libraries, and the
#include_directories of FMTWrapperCore/ comes first in the include directories of the targets created
#after it (last in those of the targets created before).
if (NOT WITHOUT_TESTS)
	enable_testing()
	if(DEFINED COVERAGE AND CMAKE_COMPILER_IS_GNUCXX)
		SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
		SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
		SET(TEST_COVERAGE "-T Coverage")
		include(CTest)
	endif(DEFINED COVERAGE AND CMAKE_COMPILER_IS_GNUCXX)
	include(${CMAKE_CURRENT_SOURCE_DIR}/Tests/CMakeLists.txt) #registration, fixture, test levels and benchmarks
endif (NOT WITHOUT_TESTS)

#add_subdirectory(FMTWrapperCore) # Supposed better than include but directory Header have not .h
include(${CMAKE_CURRENT_SOURCE_DIR}/UI/CMakeLists.txt) #will polulate UI

if (NOT DEFINED PARALLEL_TESTS)
	set(PARALLEL_TESTS 1)
endif(NOT DEFINED PARALLEL_TESTS)

# Tests that cmake --install runs: public (all but the private tests, whose name holds T:/),
# all, or none. The private campaign runs apart: ctest --preset system-private.
set(INSTALL_TEST_SUITE "public" CACHE STRING "Tests run by cmake --install: public, all or none")
set_property(CACHE INSTALL_TEST_SUITE PROPERTY STRINGS public all none)
if (NOT INSTALL_TEST_SUITE MATCHES "^(public|all|none)$")
	message(FATAL_ERROR "INSTALL_TEST_SUITE must be public, all or none, not ${INSTALL_TEST_SUITE}")
endif()

list( REMOVE_DUPLICATES DLLlookuppaths)

###EXTRALINKERFLAGS
if (DEFINED EXTRALINKERFLAGS)
	target_link_libraries(FMT PRIVATE "${EXTRALINKERFLAGS}")
	target_link_libraries(FMTlib PRIVATE "${EXTRALINKERFLAGS}")
endif(DEFINED EXTRALINKERFLAGS)

ExportAllVariablesToInstall()
install(SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/cmake/BaseInstall.cmake")
if (GENERATE_RELEASE_PACKAGE)
	install(SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ReleaseInstall.cmake")
endif(GENERATE_RELEASE_PACKAGE)


