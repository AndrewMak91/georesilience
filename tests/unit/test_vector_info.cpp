#include <gtest/gtest.h>

#include <string>

#include "georesilience/io/gdal_env.hpp"
#include "georesilience/io/vector_info.hpp"

/* TEST VECOTR GEOJSON FILE TYPE */
TEST(VectorInfo, LayerCount) {
  std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_points.geojson";
  georesilience::io::initialize_gdal();
  const auto info = georesilience::io::read_vector_info(path);
  EXPECT_EQ(info.layers.size(), 1u);
}

TEST(VectorInfo, FeatureCount) {
  std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_points.geojson";
  georesilience::io::initialize_gdal();
  const auto info = georesilience::io::read_vector_info(path);
  ASSERT_EQ(info.layers.size(), 1);
  EXPECT_EQ(info.layers[0].feature_count, 3);
}

TEST(VectorInfo, GeometryType) {
  std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_points.geojson";
  georesilience::io::initialize_gdal();
  const auto info = georesilience::io::read_vector_info(path);
  ASSERT_EQ(info.layers.size(), 1);
  EXPECT_EQ(info.layers[0].geometry_type, std::string("Point"));
}

TEST(VectorInfo, Crs) {
  std::string path = std::string(GEORESILIENCE_TEST_DATA_DIR) + "/tiny_points.geojson";
  georesilience::io::initialize_gdal();
  const auto info = georesilience::io::read_vector_info(path);
  ASSERT_EQ(info.layers.size(), 1);
  EXPECT_EQ(info.layers[0].crs, std::string("EPSG:4326"));
}