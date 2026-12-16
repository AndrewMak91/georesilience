find_package(GTest QUIET)
if(NOT GTest_FOUND)
  include(FetchContent)
  FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
endif()

include(GoogleTest)

add_executable(georesilience_tests
  unit/test_gdal_env.cpp
  unit/test_vector_info.cpp
  unit/test_raster_info.cpp
  unit/test_file_kind.cpp
  unit/test_report.cpp)
  target_compile_definitions(georesilience_tests PRIVATE
  GEORESILIENCE_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
target_link_libraries(georesilience_tests PRIVATE georesilience_core georesilience_cli GTest::gtest_main)
gtest_discover_tests(georesilience_tests)
