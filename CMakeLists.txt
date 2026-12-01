cmake_minimum_required(VERSION 3.21)

project(agv_pathplanner
    VERSION 0.1.0
    DESCRIPTION "Grid path planning for automated guided vehicles (AGV/FTS)"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(AGV_BUILD_TESTS "Build unit tests" ON)
option(AGV_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(AGV_ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan (GCC/Clang)" OFF)

include(cmake/CompilerWarnings.cmake)
include(cmake/Sanitizers.cmake)

# --- core library -----------------------------------------------------------
add_library(agv_core
    src/grid.cpp
    src/astar.cpp
    src/render.cpp)
add_library(agv::core ALIAS agv_core)

target_include_directories(agv_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_compile_features(agv_core PUBLIC cxx_std_20)
agv_set_warnings(agv_core)
agv_enable_sanitizers(agv_core)

# --- command line demo ------------------------------------------------------
add_executable(agv_plan app/main.cpp)
target_link_libraries(agv_plan PRIVATE agv::core)
agv_set_warnings(agv_plan)
agv_enable_sanitizers(agv_plan)

# --- tests ------------------------------------------------------------------
if(AGV_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
