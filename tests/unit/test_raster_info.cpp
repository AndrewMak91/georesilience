#include <gtest/gtest.h>

#include <string>

#include "georesilience/io/gdal_env.hpp"
#include "georesilience/io/raster_info.hpp"

/* TEST RASTER TIF AND GRID ASC FILE TYPES */

TEST(RasterInfo, Width_Height) {
  std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
  georesilience::io::initialize_gdal();
  const auto dataset = georesilience::io::read_raster_info(path);
  EXPECT_EQ(dataset.width, 4);
  EXPECT_EQ(dataset.height, 3);
}

TEST(RasterInfo, BandCount) {
    std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_EQ(dataset.band_count, 1);
}

TEST (RasterInfo, DataType) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_EQ(dataset.data_type, std::string("Float32"));
}

TEST(RasterInfo, HasNoData) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_TRUE(dataset.has_nodata);
}

TEST(RasterInfo, NoData) {
    std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_DOUBLE_EQ(dataset.nodata_value, -9999);
}

TEST(RasterInfo, Crs) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_EQ(dataset.crs, std::string("EPSG:4326"));
}

TEST(RasterInfo, HasGeoTransformation) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_TRUE(dataset.has_geotransform);
}

TEST(RasterInfo, GeoTransformation) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_raster.tif";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_DOUBLE_EQ(dataset.geotransform[0], -118.3);
    EXPECT_DOUBLE_EQ(dataset.geotransform[1], 0.05);
    EXPECT_DOUBLE_EQ(dataset.geotransform[2], 0);
    EXPECT_DOUBLE_EQ(dataset.geotransform[3], 34.15);
    EXPECT_DOUBLE_EQ(dataset.geotransform[4], 0);
    EXPECT_DOUBLE_EQ(dataset.geotransform[5], -0.05);
}

TEST(GridInfo, Band_Width_Height) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_grid.asc";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_EQ(dataset.band_count, 1);
    EXPECT_EQ(dataset.width, 4);
    EXPECT_EQ(dataset.height, 3);
}

TEST(GridInfo, DataType) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_grid.asc";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_EQ(dataset.data_type, std::string("Int32"));
}

TEST(GridInfo, HasNoData) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_grid.asc";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_TRUE(dataset.has_nodata);
}

TEST(GridInfo, NoDataValue) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_grid.asc";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_DOUBLE_EQ(dataset.nodata_value, -9999);
}

TEST(GridInfo, Crs) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_grid.asc";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_TRUE(dataset.crs.empty());
}

TEST(GridInfo, GeoTransformation) {
    std::string path = std::string (GEORESILIENCE_TEST_DATA_DIR) + "/tiny_grid.asc";
    georesilience::io::initialize_gdal();
    const auto dataset = georesilience::io::read_raster_info(path);
    EXPECT_NEAR(dataset.geotransform[0], -118.3, 1e-9);
    EXPECT_NEAR(dataset.geotransform[1], 0.05, 1e-9);
    EXPECT_NEAR(dataset.geotransform[2], 0, 1e-9);
    EXPECT_NEAR(dataset.geotransform[3], 34.15, 1e-9);
    EXPECT_NEAR(dataset.geotransform[4], 0, 1e-9);
    EXPECT_NEAR(dataset.geotransform[5], -0.05, 1e-9);
}