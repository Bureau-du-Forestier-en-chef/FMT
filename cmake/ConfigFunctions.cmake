function(SetBinaryLocation LibName)
  if (NOT MSVC)
		set_target_properties( ${LibName}
			PROPERTIES
			ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}"
			LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}"
			RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}"
		)
	elseif(NOT DEFINED WITHOUT_PYTHONLIB)
		set_target_properties( ${LibName}
			PROPERTIES
			ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
			LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
			RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
		)
	endif(NOT MSVC)
endfunction(SetBinaryLocation LibName)

function(target_lib libtotarget)
	string(STRIP "${libtotarget}" libtotarget)
		target_link_libraries(FMTlib PRIVATE ${libtotarget})
		if (NOT MSVC AND DEFINED ENV{R_DIR})
			target_link_libraries(FMT PRIVATE ${libtotarget})
		endif(NOT MSVC AND DEFINED ENV{R_DIR})
endfunction(target_lib libtotarget)

function(target_include includetotarget)
	target_include_directories(FMTlib PRIVATE ${includetotarget})
	if (NOT MSVC AND DEFINED ENV{R_DIR})
		target_include_directories(FMT PRIVATE ${includetotarget})
	endif(NOT MSVC AND DEFINED ENV{R_DIR})
endfunction(target_include  includetotarget)

#Creates the executable named after its source file <executablecpplocation> (createnamedexecutable)
function(createexecutable executablecpplocation executablename)
  get_filename_component(executablename "${executablecpplocation}" NAME_WE)
  SET(executablename "${executablename}" PARENT_SCOPE)
  createnamedexecutable(${executablename} "${executablecpplocation}")
endfunction(createexecutable executablecpplocation)

#Creates the test executable <executablename> from the sources that follow, linked to FMTlib and written to
#the folder of the FMT binaries, where it finds its DLLs
function(createnamedexecutable executablename)
  message("Generating build for ${executablename}")
  add_executable(${executablename} ${ARGN})
  #The executables run on the C runtime heap, like FMT in Python, Excel and the .NET interface, which load
  #FMTlib.dll too late for mimalloc. WITH_MIMALLOC puts them on mimalloc, to measure what it would bring.
  #mimalloc replaces the C runtime heap only when mimalloc-redirect.dll starts before ucrtbase.dll, that is
  #when mimalloc.dll is the first import of the executable: it is linked before anything else, and
  #mi_version is referenced so that the linker keeps it.
  if (MSVC AND TARGET mimalloc AND WITH_MIMALLOC)
    target_link_libraries(${executablename} PRIVATE mimalloc)
    target_link_options(${executablename} PRIVATE "/INCLUDE:mi_version")
  endif(MSVC AND TARGET mimalloc AND WITH_MIMALLOC)
  target_include_directories(${executablename} PRIVATE ${Boost_INCLUDE_DIRS})
  target_link_libraries(${executablename} PRIVATE ${Boost_LIBRARIES})
  target_compile_definitions(${executablename} PRIVATE "-DFMT_LIB_IMPORT")
  target_link_libraries(${executablename} PRIVATE FMTlib)
  target_include_directories(${executablename} PRIVATE ${FMTINCLUDEDIR})
  #Shared tools of the test executables (Tests/Support/TestTools.h)
  target_include_directories(${executablename} PRIVATE "${PROJECT_SOURCE_DIR}/Tests/Support")
  SetBinaryLocation(${executablename})
	if (MSVC AND (${CMAKE_VERSION} VERSION_GREATER 3.8.0))
	set_target_properties(
   		${executablename} PROPERTIES
    		VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${BUILD_TYPE}")
	endif(MSVC AND (${CMAKE_VERSION} VERSION_GREATER 3.8.0))
	set_property(TARGET ${executablename} PROPERTY CXX_STANDARD 17)
	set_property(TARGET ${executablename} PROPERTY CXX_STANDARD_REQUIRED ON)
	#if (MOSEK_FOUND AND MSVC)
	#	target_sources(${executablename} PRIVATE ${OSIMSK_DEFINITION})
	#endif(MOSEK_FOUND AND MSVC)
endfunction(createnamedexecutable executablename)

function(TargetDependency DependencyDirectory DllList)
    if (DEFINED ${DependencyDirectory})
        if (EXISTS "${${DependencyDirectory}}")
            set("ENV{${DependencyDirectory}}" "${${DependencyDirectory}}")
            list(APPEND ${DllList} "${${DependencyDirectory}}")
            set(${DllList} "${${DllList}}" PARENT_SCOPE)
        else()
            message(WARNING "${DependencyDirectory} is not a valid directory")
        endif(EXISTS "${${DependencyDirectory}}")
    endif(DEFINED ${DependencyDirectory})
endfunction(TargetDependency DependencyDirectory DllList)

function (ExportAllVariablesToInstall)
    get_cmake_property(_variableNames VARIABLES)
    list(SORT _variableNames)
    foreach(_variableName ${_variableNames})
    if(NOT "${_variableName}" MATCHES "REGEX")
        if("${${_variableName}}" MATCHES "\\\\")
            # Ignorer les valeurs multi-lignes qui corrompent le script d'installation
            if("${${_variableName}}" MATCHES "[\r\n]")
                continue()
            endif()
            
            string(REPLACE "\\" "\\\\" ${_variableName} "${${_variableName}}")
            string(REGEX REPLACE "[\r\n]+" "" ${_variableName} "${${_variableName}}")
        endif()
        
        # CORRECTIF : Échapper les guillemets internes pour éviter de casser la syntaxe du fichier généré
        string(REPLACE "\"" "\\\"" _safeValue "${${_variableName}}")
        install(CODE "set(\"${_variableName}\" \"${_safeValue}\")")
    endif()
endforeach()
endfunction(ExportAllVariablesToInstall)
