cmake_minimum_required(VERSION 3.22)

project(GeoResilience
  VERSION 0.1.0
  DESCRIPTION "Geospatial environmental screening engine"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(GEORES_BUILD_TESTS "Build unit tests" ON)

find_package(GDAL CONFIG QUIET)
if(NOT GDAL_FOUND)
  find_package(GDAL REQUIRED)   # CMake's FindGDAL module
endif()

configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/include/georesilience/version.hpp.in
  ${CMAKE_CURRENT_BINARY_DIR}/generated/georesilience/version.hpp
  @ONLY)

#  Core library (io layer): opens datasets and reads metadata. No CLI code.
add_library(georesilience_core
  src/io/gdal_env.cpp
  src/io/vector_info.cpp
  src/io/raster_info.cpp
  src/io/file_kind.cpp)
target_include_directories(georesilience_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}/generated)
target_link_libraries(georesilience_core PUBLIC GDAL::GDAL)

add_library(georesilience_cli
  src/cli/report.cpp)
target_link_libraries(georesilience_cli PUBLIC georesilience_core)

function(set_project_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()

set_project_warnings(georesilience_core)
set_project_warnings(georesilience_cli)

add_executable(georesilience src/cli/main.cpp)
set_project_warnings(georesilience)
target_link_libraries(georesilience PRIVATE
  georesilience_core
  georesilience_cli)

if(GEORES_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
