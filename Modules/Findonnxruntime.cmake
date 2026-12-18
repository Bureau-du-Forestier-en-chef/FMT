#[[
Copyright (c) 2019 Gouvernement du Québec

SPDX-License-Identifier: LiLiQ-R-1.1
License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt
]]
# This will define the following variables:
#   onnxruntime_FOUND        -- True if the system has the onnxruntime library
#   onnxruntime_INCLUDE_DIRS -- The include directories for onnxruntime
#   onnxruntime_LIBRARIES    -- Libraries to link againsts
#   onnxruntime_DLLs

include(FindPackageHandleStandardArgs)

if(DEFINED FMT_ONNXRUNTIME_ROOT)
    # Use a prebuilt ONNX Runtime distribution without requiring vcpkg to
    # compile the runtime from source. The Linux release archive contains the
    # public C/C++ headers and the shared library under include/ and lib/.
    find_path(onnxruntime_INCLUDE_DIR
        NAMES onnxruntime_cxx_api.h
        PATHS
            "${FMT_ONNXRUNTIME_ROOT}/include/onnxruntime/core/session"
            "${FMT_ONNXRUNTIME_ROOT}/include/onnxruntime"
            "${FMT_ONNXRUNTIME_ROOT}/include"
        NO_DEFAULT_PATH
    )
    find_library(onnxruntime_LIBRARY
        NAMES onnxruntime
        PATHS "${FMT_ONNXRUNTIME_ROOT}/lib"
        NO_DEFAULT_PATH
    )
    set(onnxruntime_INCLUDE_DIRS "${onnxruntime_INCLUDE_DIR}")
    set(onnxruntime_LIBRARIES "${onnxruntime_LIBRARY}")
    set(onnxruntime_DLLs "")
elseif(DEFINED VCPKG_TARGET_TRIPLET)
    # vcpkg exports ONNX Runtime as an imported CMake target. Prefer that
    # package interface so its include paths and transitive link requirements
    # are preserved (the package may not install a bare libonnxruntime name
    # in the layout expected by the legacy finder).
    find_package(onnxruntime CONFIG QUIET NO_MODULE)

    if(TARGET onnxruntime::onnxruntime)
        set(onnxruntime_LIBRARIES onnxruntime::onnxruntime)
        get_target_property(onnxruntime_INCLUDE_DIRS
            onnxruntime::onnxruntime INTERFACE_INCLUDE_DIRECTORIES)

        # Some vcpkg ONNX Runtime config packages export the library target
        # without propagating its installed headers. Recover the actual header
        # directory while retaining the imported target for transitive linking.
        # get_target_property() returns a *-NOTFOUND sentinel when the
        # imported target does not publish this property. That sentinel is a
        # non-empty string, so a plain NOT check does not catch it.
        if(NOT onnxruntime_INCLUDE_DIRS
            OR onnxruntime_INCLUDE_DIRS MATCHES "-NOTFOUND$")
            set(_onnx_vcpkg_include
                "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/include")
            find_path(_onnx_vcpkg_include_dir
                NAMES onnxruntime_c_api.h
                PATHS "${_onnx_vcpkg_include}"
                PATH_SUFFIXES onnxruntime/core/session onnxruntime
                NO_DEFAULT_PATH
            )
            if(_onnx_vcpkg_include_dir)
                set(onnxruntime_INCLUDE_DIRS "${_onnx_vcpkg_include_dir}")
                message(STATUS
                    "ONNX Runtime: recovered include directory: ${onnxruntime_INCLUDE_DIRS}")
            else()
                set(onnxruntime_INCLUDE_DIRS "")
                message(STATUS
                    "ONNX Runtime target exists, but its headers were not found under ${_onnx_vcpkg_include}")
            endif()
        endif()

        set(onnxruntime_DLLs "")
        if(WIN32)
            set(_onnx_vcpkg_bin
                "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/bin")
            file(GLOB onnxruntime_DLLs "${_onnx_vcpkg_bin}/*.dll")
        endif()
    else()
        # Some vcpkg ONNX Runtime config packages fail while resolving their
        # optional/transitive CMake dependencies. The port also installs an
        # authoritative pkg-config module; use it before the legacy fallback.
        set(_onnx_pkgconfig_dir
            "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/lib/pkgconfig")
        if(EXISTS "${_onnx_pkgconfig_dir}/libonnxruntime.pc")
            if(DEFINED ENV{PKG_CONFIG_PATH} AND NOT "$ENV{PKG_CONFIG_PATH}" STREQUAL "")
                set(ENV{PKG_CONFIG_PATH}
                    "${_onnx_pkgconfig_dir}:$ENV{PKG_CONFIG_PATH}")
            else()
                set(ENV{PKG_CONFIG_PATH} "${_onnx_pkgconfig_dir}")
            endif()
        endif()

        find_package(PkgConfig QUIET)
        if(PkgConfig_FOUND OR PKG_CONFIG_FOUND)
            message(STATUS "ONNX Runtime: pkg-config executable: ${PKG_CONFIG_EXECUTABLE}")
            message(STATUS "ONNX Runtime: pkg-config search path: $ENV{PKG_CONFIG_PATH}")
            pkg_check_modules(ONNXRUNTIME QUIET IMPORTED_TARGET libonnxruntime)
        else()
            message(STATUS "ONNX Runtime: pkg-config was not found")
        endif()

        set(_onnx_pkgconfig_file "${_onnx_pkgconfig_dir}/libonnxruntime.pc")
        if(EXISTS "${_onnx_pkgconfig_file}")
            set(_onnx_pkgconfig_file_exists TRUE)
        else()
            set(_onnx_pkgconfig_file_exists FALSE)
        endif()
        message(STATUS "ONNX Runtime: vcpkg pkg-config file: ${_onnx_pkgconfig_file}")
        message(STATUS "ONNX Runtime: vcpkg pkg-config file exists: ${_onnx_pkgconfig_file_exists}")
        message(STATUS "ONNX Runtime: pkg-config module found: ${ONNXRUNTIME_FOUND}")
        message(STATUS "ONNX Runtime: pkg-config include directories: ${ONNXRUNTIME_INCLUDE_DIRS}")
        message(STATUS "ONNX Runtime: pkg-config library directories: ${ONNXRUNTIME_LIBRARY_DIRS}")
        message(STATUS "ONNX Runtime: pkg-config libraries: ${ONNXRUNTIME_LINK_LIBRARIES}")

        if(TARGET PkgConfig::ONNXRUNTIME)
            set(onnxruntime_LIBRARIES PkgConfig::ONNXRUNTIME)
            set(onnxruntime_INCLUDE_DIRS "${ONNXRUNTIME_INCLUDE_DIRS}")
            set(onnxruntime_DLLs "")
            if(WIN32)
                file(GLOB onnxruntime_DLLs
                    "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/bin/*.dll")
            endif()
        else()
            # Keep a filesystem fallback for vcpkg triplets/versions that do
            # not provide either the imported CMake target or pkg-config file.
            set(_onnx_search_include "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/include")
            set(_onnx_search_lib "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/lib")
            set(_onnx_search_debug_lib "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/debug/lib")
            set(_onnx_search_bin "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/bin")
            set(_onnx_search_debug_bin "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/debug/bin")

            find_path(onnxruntime_INCLUDE_DIR
                NAMES onnxruntime_c_api.h core/session/onnxruntime_c_api.h
                PATHS ${_onnx_search_include}
                PATH_SUFFIXES onnxruntime
            )
            set(onnxruntime_INCLUDE_DIRS "${onnxruntime_INCLUDE_DIR}")
            find_library(onnxruntime_RELEASE_LIBRARY
                NAMES onnxruntime
                PATHS ${_onnx_search_lib}
                NO_DEFAULT_PATH
            )
            find_library(onnxruntime_DEBUG_LIBRARY
                NAMES onnxruntime onnxruntimed
                PATHS ${_onnx_search_debug_lib}
                NO_DEFAULT_PATH
            )
            set(onnxruntime_LIBRARIES "")
            if(onnxruntime_RELEASE_LIBRARY AND onnxruntime_DEBUG_LIBRARY)
                list(APPEND onnxruntime_LIBRARIES
                    optimized "${onnxruntime_RELEASE_LIBRARY}"
                    debug "${onnxruntime_DEBUG_LIBRARY}")
            elseif(onnxruntime_RELEASE_LIBRARY)
                list(APPEND onnxruntime_LIBRARIES "${onnxruntime_RELEASE_LIBRARY}")
            elseif(onnxruntime_DEBUG_LIBRARY)
                list(APPEND onnxruntime_LIBRARIES "${onnxruntime_DEBUG_LIBRARY}")
            endif()
            set(onnxruntime_DLLs "")
            if(WIN32)
                file(GLOB _release_dlls "${_onnx_search_bin}/*.dll")
                file(GLOB _debug_dlls "${_onnx_search_debug_bin}/*.dll")
                list(APPEND onnxruntime_DLLs ${_release_dlls} ${_debug_dlls})
            endif()
            endif()
    endif()
else()

	FILE(GLOB_RECURSE ONNX_POTENTIALbin $ENV{ONNXR_DIR}/onnxruntime${CMAKE_STATIC_LIBRARY_SUFFIX})

	foreach(includepath ${ONNX_POTENTIALbin})
		get_filename_component(potfolder ${includepath} DIRECTORY)
		string(TOLOWER "${includepath}" lowercase)
		if ("${lowercase}" MATCHES "debug")
			set(ONNXLIBDEBUG_DIR "${potfolder}")
		else()
			set(ONNXLIB_DIR "${potfolder}")
		endif("${lowercase}" MATCHES "debug")
	endforeach()

	#Needs to be for debug and release here!
	get_filename_component(ONNXRBUILD_DIR ${ONNXLIB_DIR} DIRECTORY)

	set(onnxruntime_INCLUDE_DIRS "$ENV{ONNXR_DIR}cmake/external/eigen;${ONNXRBUILD_DIR}/onnx;${ONNXRBUILD_DIR};$ENV{ONNXR_DIR}cmake/external/protobuf/src;$ENV{ONNXR_DIR}cmake/external/onnx;$ENV{ONNXR_DIR}cmake/external/SageInt;$ENV{ONNXR_DIR}/onnxruntime;$ENV{ONNXR_DIR}/include/onnxruntime/core/session;$ENV{ONNXR_DIR}/include/onnxruntime;$ENV{ONNXR_DIR}/include")



	#look for libprotobuf
	FILE(GLOB_RECURSE ONNX_POTENTIALprotobin ${ONNXRBUILD_DIR}/libprotobuf${CMAKE_STATIC_LIBRARY_SUFFIX})
	list(GET ONNX_POTENTIALprotobin 0 FIRSTbin)
	get_filename_component(PROTOLIB_DIR ${FIRSTbin} DIRECTORY)

	#look for re2
	FILE(GLOB_RECURSE ONNX_POTENTIALre2bin ${ONNXRBUILD_DIR}/re2${CMAKE_STATIC_LIBRARY_SUFFIX})
	list(GET ONNX_POTENTIALre2bin 0 FIRSTbin)
	get_filename_component(RE2LIB_DIR ${FIRSTbin} DIRECTORY)

	#look for onnx and onnx_proto
	FILE(GLOB_RECURSE ONNX_POTENTIALonnxproto ${ONNXRBUILD_DIR}/onnx${CMAKE_STATIC_LIBRARY_SUFFIX})
	list(GET ONNX_POTENTIALonnxproto 0 FIRSTbin)
	get_filename_component(onnxproto_DIR ${FIRSTbin} DIRECTORY)



	find_library(onnxruntime_LIBRARY onnxruntime
		PATHS "${ONNXLIB_DIR}"
	)

	find_library(win_getopt_wide_LIBRARY win_getopt_wide
		PATHS "${ONNXLIB_DIR}"
	)

	find_library(onnxruntime_session_LIBRARY onnxruntime_session
		PATHS "${ONNXLIB_DIR}"
	)

	find_library(onnxruntime_optimizer_LIBRARY onnxruntime_optimizer
		PATHS "${ONNXLIB_DIR}"
	)

	find_library(onnxruntime_providers_LIBRARY onnxruntime_providers
		PATHS "${ONNXLIB_DIR}"
	)
	find_library(onnxruntime_util_LIBRARY onnxruntime_util
		PATHS "${ONNXLIB_DIR}"
	)
	find_library(onnxruntime_framework_LIBRARY onnxruntime_framework
		PATHS "${ONNXLIB_DIR}"
	)
	find_library(onnxruntime_graph_LIBRARY onnxruntime_graph
		PATHS "${ONNXLIB_DIR}"
	)
	find_library(onnxruntime_common_LIBRARY onnxruntime_common
		PATHS "${ONNXLIB_DIR}"
	)
	find_library(onnxruntime_mlas_LIBRARY onnxruntime_mlas
		PATHS "${ONNXLIB_DIR}"
	)

	find_library(PROTOLIB_LIBRARY libprotobuf-lite
		PATHS "${PROTOLIB_DIR}"
	)



	find_library(RE2_LIBRARY re2
		PATHS "${RE2LIB_DIR}"
	)
	find_library(ONNXP_LIBRARY onnx
		PATHS "${onnxproto_DIR}"
	)
	find_library(ONNXPROTO_LIBRARY onnx_proto
		PATHS "${onnxproto_DIR}"
	)



	set(onnxruntime_LIBRARIES "optimized;${onnxruntime_LIBRARY};optimized;${win_getopt_wide_LIBRARY};optimized;${onnxruntime_session_LIBRARY};optimized;${onnxruntime_optimizer_LIBRARY};optimized;${onnxruntime_providers_LIBRARY};optimized;${onnxruntime_util_LIBRARY};optimized;${onnxruntime_framework_LIBRARY};optimized;${onnxruntime_graph_LIBRARY};optimized;${onnxruntime_common_LIBRARY};optimized;${onnxruntime_mlas_LIBRARY};optimized;${PROTOLIB_LIBRARY};optimized;${RE2_LIBRARY};optimized;${ONNXP_LIBRARY};optimized;${ONNXPROTO_LIBRARY}")
	if (DEFINED VCPKG_TARGET_TRIPLET)
		set(onnxruntime_DEBUGLIBRARIES "debug;${onnxruntime_LIBRARY};debug;${win_getopt_wide_LIBRARY};debug;${onnxruntime_session_LIBRARY};debug;${onnxruntime_optimizer_LIBRARY};debug;${onnxruntime_providers_LIBRARY};debug;${onnxruntime_util_LIBRARY};debug;${onnxruntime_framework_LIBRARY};debug;${onnxruntime_graph_LIBRARY};debug;${onnxruntime_common_LIBRARY};debug;${onnxruntime_mlas_LIBRARY};debug;${PROTOLIB_LIBRARY};debug;${RE2_LIBRARY};debug;${ONNXP_LIBRARY};debug;${ONNXPROTO_LIBRARY}")
	endif(DEFINED VCPKG_TARGET_TRIPLET)
	list (APPEND onnxruntime_LIBRARIES ${onnxruntime_DEBUGLIBRARIES})

	FILE(GLOB_RECURSE onnxruntime_DLLs ${ONNXLIB_DIR}/*.dll)

	#Onnxruntime broken in debug...
	if (NOT DEFINED VCPKG_TARGET_TRIPLET)
	if (DEFINED ONNXLIBDEBUG_DIR)#If got debug
		#Needs to be for debug and release here!
		get_filename_component(ONNXRDEBUGBUILD_DIR ${ONNXLIBDEBUG_DIR} DIRECTORY)
		#set (onnxdebuginclude "$ENV{ONNXR_DIR}cmake/external/eigen;${ONNXRDEBUGBUILD_DIR}/onnx;${ONNXRDEBUGBUILD_DIR};$ENV{ONNXR_DIR}cmake/external/protobuf/src;$ENV{ONNXR_DIR}cmake/external/onnx;$ENV{ONNXR_DIR}cmake/external/SageInt;$ENV{ONNXR_DIR}/onnxruntime;$ENV{ONNXR_DIR}/include/onnxruntime/core/session;$ENV{ONNXR_DIR}/include/onnxruntime;$ENV{ONNXR_DIR}/include")
		#list (APPEND onnxdebuginclude ${onnxruntime_INCLUDE_DIRS})
		FILE(GLOB_RECURSE onnxdebugruntime_DLLs ${ONNXLIBDEBUG_DIR}/*.dll)
		if(BUILD_TYPE MATCHES Debug)
			list (APPEND onnxruntime_DLLs ${onnxdebugruntime_DLLs})
		endif(BUILD_TYPE MATCHES Debug)
		#look for libprotobuf
		FILE(GLOB_RECURSE ONNX_POTENTIALprotobin ${ONNXRDEBUGBUILD_DIR}/libprotobufd${CMAKE_STATIC_LIBRARY_SUFFIX})
		list(GET ONNX_POTENTIALprotobin 0 FIRSTbin)
		get_filename_component(PROTODEBUGLIB_DIR ${FIRSTbin} DIRECTORY)
		#look for re2
		FILE(GLOB_RECURSE ONNX_POTENTIALre2bin ${ONNXRDEBUGBUILD_DIR}/re2${CMAKE_STATIC_LIBRARY_SUFFIX})
		list(GET ONNX_POTENTIALre2bin 0 FIRSTbin)
		get_filename_component(RE2DEBUGLIB_DIR ${FIRSTbin} DIRECTORY)
		#look for onnx and onnx_proto
		FILE(GLOB_RECURSE ONNX_POTENTIALonnxproto ${ONNXRDEBUGBUILD_DIR}/onnx${CMAKE_STATIC_LIBRARY_SUFFIX})
		list(GET ONNX_POTENTIALonnxproto 0 FIRSTbin)
		get_filename_component(onnxprotoDEBUG_DIR ${FIRSTbin} DIRECTORY)
		find_library(onnxruntimedebug_LIBRARY onnxruntime
		 PATHS "${ONNXLIBDEBUG_DIR}"
		)
		find_library(win_getopt_widedebug_LIBRARY win_getopt_wide
			PATHS "${ONNXLIBDEBUG_DIR}"
		)

		find_library(onnxruntime_sessiondebug_LIBRARY onnxruntime_session
			PATHS "${ONNXLIBDEBUG_DIR}"
		)

		find_library(onnxruntime_optimizerdebug_LIBRARY onnxruntime_optimizer
			PATHS "${ONNXLIBDEBUG_DIR}"
		)

		find_library(onnxruntime_providersdebug_LIBRARY onnxruntime_providers
			PATHS "${ONNXLIBDEBUG_DIR}"
		)
		find_library(onnxruntime_utildebug_LIBRARY onnxruntime_util
			PATHS "${ONNXLIBDEBUG_DIR}"
		)
		find_library(onnxruntime_frameworkdebug_LIBRARY onnxruntime_framework
			PATHS "${ONNXLIBDEBUG_DIR}"
		)
		find_library(onnxruntime_graphdebug_LIBRARY onnxruntime_graph
			PATHS "${ONNXLIBDEBUG_DIR}"
		)
		find_library(onnxruntime_commondebug_LIBRARY onnxruntime_common
			PATHS "${ONNXLIBDEBUG_DIR}"
		)
		find_library(onnxruntime_mlasdebug_LIBRARY onnxruntime_mlas
			PATHS "${ONNXLIBDEBUG_DIR}"
		)

		find_library(PROTOLIBdebug_LIBRARY libprotobuf-lited
			PATHS "${PROTODEBUGLIB_DIR}"
		)



		find_library(RE2debug_LIBRARY re2
			PATHS "${RE2DEBUGLIB_DIR}"
		)
		find_library(ONNXPdebug_LIBRARY onnx
			PATHS "${onnxprotoDEBUG_DIR}"
		)
		find_library(ONNXPROTOdebug_LIBRARY onnx_proto
			PATHS "${onnxprotoDEBUG_DIR}"
		)
		set(onnxruntime_DEBUGLIBRARIES "debug;${onnxruntimedebug_LIBRARY};debug;${win_getopt_widedebug_LIBRARY};debug;${onnxruntime_sessiondebug_LIBRARY};debug;${onnxruntime_optimizerdebug_LIBRARY};debug;${onnxruntime_providersdebug_LIBRARY};debug;${onnxruntime_utildebug_LIBRARY};debug;${onnxruntime_frameworkdebug_LIBRARY};debug;${onnxruntime_graphdebug_LIBRARY};debug;${onnxruntime_commondebug_LIBRARY};debug;${onnxruntime_mlasdebug_LIBRARY};debug;${PROTOLIBdebug_LIBRARY};debug;${RE2debug_LIBRARY};debug;${ONNXPdebug_LIBRARY};debug;${ONNXPROTOdebug_LIBRARY}")
		list (APPEND onnxruntime_LIBRARIES ${onnxruntime_DEBUGLIBRARIES})
		if(BUILD_TYPE MATCHES Debug)
			FILE(GLOB_RECURSE onnxruntime_DLLs ${ONNXLIBDEBUG_DIR}/*.dll)
		endif(BUILD_TYPE MATCHES Debug)
	else()
		FILE(GLOB_RECURSE onnxruntime_DLLs ${ONNXLIB_DIR}/*.dll)
	endif(DEFINED ONNXLIBDEBUG_DIR)
	endif(NOT DEFINED VCPKG_TARGET_TRIPLET)
endif(DEFINED VCPKG_TARGET_TRIPLET)

# Runtime DLLs are deployment artifacts on Windows, not a prerequisite for linking.
# Linux and other Unix platforms use the shared library returned by find_library().
set(_onnxruntime_required_vars onnxruntime_LIBRARIES onnxruntime_INCLUDE_DIRS)
if(WIN32)
    list(APPEND _onnxruntime_required_vars onnxruntime_DLLs)
endif()

find_package_handle_standard_args(onnxruntime
    REQUIRED_VARS ${_onnxruntime_required_vars}
)

mark_as_advanced(onnxruntime_FOUND onnxruntime_LIBRARIES onnxruntime_INCLUDE_DIRS onnxruntime_CXX_FLAGS onnxruntime_DLLs)