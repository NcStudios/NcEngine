cmake_minimum_required(VERSION 3.20)
project("NcSdk"
        VERSION   "0.1.0"
        LANGUAGES CXX C
)

# Options
option(NC_BUILD_TESTS "Enable building tests." OFF)
option(NC_BUILD_INTEGRATION_TESTS "Enable building integration tests." OFF)
option(NC_BUILD_NCCONVERT "Enable building nc-convert asset converter." ON)
option(NC_RUNTIME_SHADER_COMPILATION "Enable compiling shaders at runtime" ON)
option(NC_PROFILING_ENABLED "Enable profiling" OFF)
set(NC_PROFILER "Tracy" CACHE STRING "Profiler to use (Tracy or Optick)")
set_property(CACHE NC_PROFILER PROPERTY STRINGS "Tracy" "Optick")
option(NC_PROD_BUILD "Only build NcEngine production binaries." OFF)

# Variables
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(NC_COMPILER_FLAGS -Werror
                          -Wfatal-errors
                          -Wall
                          -Wextra
                          -Wpedantic
                          -Wshadow
                          -Wconversion
                          -Wno-cast-function-type
                          -Warray-bounds=0 # would like to have this, but too many false positives right now
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(NC_COMPILER_FLAGS /W4
                          /WX
                          /MP
                          /arch:AVX2
    )

    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
set(NC_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/include")
set(NC_SOURCE_DIR "${PROJECT_SOURCE_DIR}/source/ncengine/")
set(NC_EXTERNAL_DIR "${PROJECT_SOURCE_DIR}/source/external")
if(NC_PROD_BUILD)
    set(NC_COMPILE_DEFINITIONS NC_LOG_LEVEL=1)
    set(NC_ENGINE_LIB "NcEngine")
    if (NOT DEFINED NC_BUILD_NCCONVERT)
        set(NC_BUILD_NCCONVERT OFF CACHE BOOL "" FORCE)
    endif()
    if(NOT DEFINED NC_RUNTIME_SHADER_COMPILATION)
        set(NC_RUNTIME_SHADER_COMPILATION OFF CACHE BOOL "" FORCE)
    endif()
else()
    set(NC_COMPILE_DEFINITIONS NC_LOG_LEVEL=2 NC_EDITOR_ENABLED NC_DEBUG_RENDERING_ENABLED NC_ASSERT_ENABLED)
    set(NC_ENGINE_LIB "NcEngine-dev")
    set(NC_SAMPLE_EXE "Sample")
endif()

if(NC_RUNTIME_SHADER_COMPILATION)
    list(APPEND NC_COMPILE_DEFINITIONS NC_RUNTIME_SHADER_COMPILATION)
endif()

if(NC_PROFILING_ENABLED)
    list(APPEND NC_COMPILE_DEFINITIONS NC_PROFILING_ENABLED)
    if(NC_PROFILER STREQUAL "Tracy")
        list(APPEND NC_COMPILE_DEFINITIONS NC_USE_TRACY)
    elseif(NC_PROFILER STREQUAL "Optick")
        list(APPEND NC_COMPILE_DEFINITIONS NC_USE_OPTICK)
    endif()
endif()

# Get dependencies
include(cmake/FetchDependencies.cmake)

# Add source
add_subdirectory(source)

if(NOT NC_PROD_BUILD)
    add_subdirectory(sample)
endif()

if(NC_BUILD_TESTS)
    add_subdirectory(test)
    enable_testing()
endif()
