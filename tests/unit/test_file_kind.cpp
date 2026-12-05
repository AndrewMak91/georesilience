#include <gtest/gtest.h>

#include <string>
#include <stdexcept>

#include "georesilience/io/gdal_env.hpp"
#include "georesilience/io/file_kind.hpp"

/* TEST FILE KIND */

/*
TEST to WRITE
RASTER TIF "/tiny_raster.tif"
GRID ASC "/tiny_grid.asc"
VECTOR GEOJSON "/tiny_points.geojson"
NON-GEOSPATIAL FILE KIND ERROR - "/non_geospatial_file.txt"
MISSING PATH - "/no_real_file.json"
*/

TEST(FileKind, RasterTif) {
    std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
    georesilience::io::initialize_gdal();
    const auto kind = georesilience::io::detect_file_kind(path);
    EXPECT_EQ(kind, georesilience::io::FileKind::Raster);
}

TEST(FileKind, GridAsc) {
    std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_grid.asc";
    georesilience::io::initialize_gdal();
    const auto kind = georesilience::io::detect_file_kind(path);
    EXPECT_EQ(kind, georesilience::io::FileKind::Raster);
}

TEST(FileKind, VectorGeoJson) {
    std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_points.geojson";
    georesilience::io::initialize_gdal();
    const auto kind = georesilience::io::detect_file_kind(path);
    EXPECT_EQ(kind, georesilience::io::FileKind::Vector);
}

TEST(FileKind, Unsupported) {
    std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/non_geospatial_file.txt";
    georesilience::io::initialize_gdal();
    EXPECT_THROW(georesilience::io::detect_file_kind(path), std::runtime_error);
}

TEST(FileKind, PathNonExist) {
    std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/no_real_file.json";
    georesilience::io::initialize_gdal();
    EXPECT_THROW(georesilience::io::detect_file_kind(path), std::runtime_error);
}