#[[
Deploy common FMT assets and native runtime dependencies.
]]

set(PATHS_DEPS ${DLLlookuppaths})

# In a vcpkg build, resolve runtime imports against the manifest's own binaries
# before searching the host PATH. The latter may contain unrelated DLLs with the
# same names (for example Arrow, PROJ or GDAL) and silently mix incompatible builds.
if(DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET)
    set(FMT_VCPKG_RUNTIME_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/bin")
    if(EXISTS "${FMT_VCPKG_RUNTIME_DIR}")
        list(REMOVE_ITEM PATHS_DEPS "${FMT_VCPKG_RUNTIME_DIR}")
        list(PREPEND PATHS_DEPS "${FMT_VCPKG_RUNTIME_DIR}")
        message(STATUS "Prioritizing vcpkg runtime dependencies from ${FMT_VCPKG_RUNTIME_DIR}")
    endif()
endif()
set(FMT_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}")
file(MAKE_DIRECTORY "${FMT_OUTPUT_DIRECTORY}")

# Multi-config generators may already have copied a dependency beside FMTlib.
# Reconcile any same-named copies with the selected vcpkg triplet's release bin
# before scanning dependencies: the output directory can otherwise shadow the
# vcpkg search directory (for example, a Debug Arrow DLL can shadow Release Arrow).
if(DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET AND
   EXISTS "${FMT_VCPKG_RUNTIME_DIR}")
    file(GLOB FMT_VCPKG_RUNTIME_DLLS "${FMT_VCPKG_RUNTIME_DIR}/*.dll")
    foreach(FMT_VCPKG_DLL IN LISTS FMT_VCPKG_RUNTIME_DLLS)
        get_filename_component(FMT_VCPKG_DLL_NAME "${FMT_VCPKG_DLL}" NAME)
        set(FMT_OUTPUT_DLL "${FMT_OUTPUT_DIRECTORY}/${FMT_VCPKG_DLL_NAME}")
        if(EXISTS "${FMT_OUTPUT_DLL}")
            file(SIZE "${FMT_OUTPUT_DLL}" FMT_OUTPUT_DLL_SIZE)
            file(SIZE "${FMT_VCPKG_DLL}" FMT_VCPKG_DLL_SIZE)
            execute_process(
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                        "${FMT_VCPKG_DLL}" "${FMT_OUTPUT_DLL}"
                RESULT_VARIABLE FMT_COPY_RESULT
            )
            if(NOT FMT_COPY_RESULT EQUAL 0)
                message(FATAL_ERROR
                    "Unable to reconcile app-local ${FMT_VCPKG_DLL_NAME} with the vcpkg Release DLL")
            endif()
            if(NOT FMT_OUTPUT_DLL_SIZE EQUAL FMT_VCPKG_DLL_SIZE)
                message(STATUS
                    "Replaced app-local ${FMT_VCPKG_DLL_NAME} (${FMT_OUTPUT_DLL_SIZE} bytes) with vcpkg Release DLL (${FMT_VCPKG_DLL_SIZE} bytes)")
            endif()
        endif()
    endforeach()

    # Debug-only vcpkg DLLs can have a distinct filename (for example
    # proj_d.dll or tiffd.dll). They must not remain beside Release binaries:
    # GDAL/Arrow may discover and load them dynamically at runtime.
    set(FMT_VCPKG_DEBUG_RUNTIME_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/debug/bin")
    if(EXISTS "${FMT_VCPKG_DEBUG_RUNTIME_DIR}")
        file(GLOB FMT_VCPKG_DEBUG_RUNTIME_DLLS "${FMT_VCPKG_DEBUG_RUNTIME_DIR}/*.dll")
        foreach(FMT_VCPKG_DEBUG_DLL IN LISTS FMT_VCPKG_DEBUG_RUNTIME_DLLS)
            get_filename_component(FMT_VCPKG_DEBUG_DLL_NAME "${FMT_VCPKG_DEBUG_DLL}" NAME)
            set(FMT_OUTPUT_DLL "${FMT_OUTPUT_DIRECTORY}/${FMT_VCPKG_DEBUG_DLL_NAME}")
            set(FMT_VCPKG_RELEASE_DLL "${FMT_VCPKG_RUNTIME_DIR}/${FMT_VCPKG_DEBUG_DLL_NAME}")
            if(EXISTS "${FMT_OUTPUT_DLL}" AND NOT EXISTS "${FMT_VCPKG_RELEASE_DLL}")
                file(REMOVE "${FMT_OUTPUT_DLL}")
                message(STATUS
                    "Removed Debug-only vcpkg DLL ${FMT_VCPKG_DEBUG_DLL_NAME} from Release output")
            endif()
        endforeach()
    endif()
endif()

foreach(FMT_ASSET IN ITEMS LICENSES CHANGELOG.md CHANGELOG.fr.md)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${FMT_ASSET}")
        file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/${FMT_ASSET}"
             DESTINATION "${FMT_OUTPUT_DIRECTORY}")
    else()
        message(FATAL_ERROR "Required FMT asset is missing: ${CMAKE_CURRENT_SOURCE_DIR}/${FMT_ASSET}")
    endif()
endforeach()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Templates/YieldPredModels")
    file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/Templates/YieldPredModels"
         DESTINATION "${FMT_OUTPUT_DIRECTORY}")
else()
    message(FATAL_ERROR "YieldPredModels directory is missing")
endif()

if(GDAL_FOUND)
    if(NOT EXISTS "${FMT_OUTPUT_DIRECTORY}/GDAL_DATA")
        if(NOT EXISTS "${GDAL_DATA}")
            message(FATAL_ERROR "GDAL data directory is missing: ${GDAL_DATA}")
        endif()
        file(COPY "${GDAL_DATA}" DESTINATION "${FMT_OUTPUT_DIRECTORY}")
        if(EXISTS "${FMT_OUTPUT_DIRECTORY}/${GDAL_DATA_NAME}")
            file(RENAME "${FMT_OUTPUT_DIRECTORY}/${GDAL_DATA_NAME}"
                        "${FMT_OUTPUT_DIRECTORY}/GDAL_DATA")
        elseif(NOT EXISTS "${FMT_OUTPUT_DIRECTORY}/GDAL_DATA")
            message(FATAL_ERROR "Unable to normalize the copied GDAL_DATA directory")
        endif()
    endif()

    if(NOT EXISTS "${FMT_OUTPUT_DIRECTORY}/proj" AND EXISTS "${PROJDIR}")
        file(COPY "${PROJDIR}" DESTINATION "${FMT_OUTPUT_DIRECTORY}")
        if(NOT EXISTS "${FMT_OUTPUT_DIRECTORY}/proj" AND
           EXISTS "${FMT_OUTPUT_DIRECTORY}/${PROJDIRNAME}")
            file(RENAME "${FMT_OUTPUT_DIRECTORY}/${PROJDIRNAME}"
                        "${FMT_OUTPUT_DIRECTORY}/proj")
        endif()
    endif()
endif()

set(DEPENDENCIES ${FMTDEPENDENCIES})

file(GLOB_RECURSE FMTlibLocations
     "${FMT_OUTPUT_DIRECTORY}/*FMTlib${CMAKE_SHARED_LIBRARY_SUFFIX}")
list(LENGTH FMTlibLocations FMTLIB_COUNT)
if(FMTLIB_COUNT EQUAL 0)
    message(FATAL_ERROR "Unable to locate FMTlib under ${FMT_OUTPUT_DIRECTORY}")
endif()
list(GET FMTlibLocations 0 FMTloc)

file(GET_RUNTIME_DEPENDENCIES
    RESOLVED_DEPENDENCIES_VAR DEPENDENCIESfound
    UNRESOLVED_DEPENDENCIES_VAR deps_unresolved
    CONFLICTING_DEPENDENCIES_PREFIX deps_conflicts
    PRE_EXCLUDE_REGEXES
        "api-ms-.*" "ext-ms-.*" "Azure.*" "HvsiFileTrust.*"
    POST_EXCLUDE_REGEXES
        ".*system32/.*\\.dll"
        ".*[Ww][Ii][Nn][Dd][Oo][Ww][Ss]/[Ss][Yy][Ss][Tt][Ee][Mm]32/.*\\.dll"
        ".*[Ww][Ii][Nn][Dd][Oo][Ww][Ss]/[Ss][Yy][Ss][Ww][Oo][Ww]64/.*\\.dll"
    LIBRARIES "${FMTloc}"
    DIRECTORIES ${PATHS_DEPS}
)

if(deps_unresolved)
    message(FATAL_ERROR "Unresolved runtime dependencies: ${deps_unresolved}")
endif()

# Keep the resolved paths visible in the install log: these are the exact DLLs
# copied beside FMTlib and the test executables.
foreach(FMTdep IN LISTS DEPENDENCIESfound)
    message(STATUS "Resolved runtime dependency: ${FMTdep}")
endforeach()

if(deps_conflicts_FILENAMES)
    foreach(_fmt_conflict_name IN LISTS deps_conflicts_FILENAMES)
        set(_fmt_conflict_variable "deps_conflicts_${_fmt_conflict_name}")
        message(WARNING
            "Conflicting runtime dependency ${_fmt_conflict_name}: ${${_fmt_conflict_variable}}")
    endforeach()
endif()

list(APPEND DEPENDENCIES ${DEPENDENCIESfound})
list(REMOVE_DUPLICATES DEPENDENCIES)

foreach(FMTdep IN LISTS DEPENDENCIES)
    if(EXISTS "${FMTdep}")
        file(COPY "${FMTdep}" DESTINATION "${FMT_OUTPUT_DIRECTORY}")
    else()
        message(WARNING "Skipping missing runtime dependency: ${FMTdep}")
    endif()
endforeach()

# Dependency staging above can copy a same-named Debug DLL from a generator
# output directory after the initial reconciliation. Enforce the selected vcpkg
# Release binaries one final time, after all runtime dependencies are staged.
    # Staging may also reintroduce Debug-only DLLs with distinct filenames.
    # Repeat the initial cleanup after all dependency copies have completed.
    if(EXISTS "${FMT_VCPKG_DEBUG_RUNTIME_DIR}")
        foreach(FMT_VCPKG_DEBUG_DLL IN LISTS FMT_VCPKG_DEBUG_RUNTIME_DLLS)
            get_filename_component(FMT_VCPKG_DEBUG_DLL_NAME "${FMT_VCPKG_DEBUG_DLL}" NAME)
            set(FMT_OUTPUT_DLL "${FMT_OUTPUT_DIRECTORY}/${FMT_VCPKG_DEBUG_DLL_NAME}")
            set(FMT_VCPKG_RELEASE_DLL "${FMT_VCPKG_RUNTIME_DIR}/${FMT_VCPKG_DEBUG_DLL_NAME}")
            if(EXISTS "${FMT_OUTPUT_DLL}" AND NOT EXISTS "${FMT_VCPKG_RELEASE_DLL}")
                file(REMOVE "${FMT_OUTPUT_DLL}")
                message(STATUS
                    "Removed Debug-only vcpkg DLL ${FMT_VCPKG_DEBUG_DLL_NAME} from Release output after runtime staging")
            endif()
        endforeach()
    endif()

if(DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET AND
   EXISTS "${FMT_VCPKG_RUNTIME_DIR}")
    foreach(FMT_VCPKG_DLL IN LISTS FMT_VCPKG_RUNTIME_DLLS)
        get_filename_component(FMT_VCPKG_DLL_NAME "${FMT_VCPKG_DLL}" NAME)
        set(FMT_OUTPUT_DLL "${FMT_OUTPUT_DIRECTORY}/${FMT_VCPKG_DLL_NAME}")
        if(EXISTS "${FMT_OUTPUT_DLL}")
            execute_process(
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                        "${FMT_VCPKG_DLL}" "${FMT_OUTPUT_DLL}"
                RESULT_VARIABLE FMT_COPY_RESULT
            )
            if(NOT FMT_COPY_RESULT EQUAL 0)
                message(FATAL_ERROR
                    "Unable to enforce vcpkg Release DLL ${FMT_VCPKG_DLL_NAME} in runtime output")
            endif()
            file(SHA256 "${FMT_VCPKG_DLL}" FMT_VCPKG_DLL_SHA256)
            file(SHA256 "${FMT_OUTPUT_DLL}" FMT_OUTPUT_DLL_SHA256)
            if(NOT FMT_OUTPUT_DLL_SHA256 STREQUAL FMT_VCPKG_DLL_SHA256)
                message(FATAL_ERROR
                    "Runtime output ${FMT_VCPKG_DLL_NAME} does not match its vcpkg Release binary")
            endif()
        endif()
    endforeach()
endif()
