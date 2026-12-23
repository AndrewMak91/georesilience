#include <gtest/gtest.h>

#include <sstream>  // std::ostringstream: a stream that writes into a string
#include <string>

#include "georesilience/cli/report.hpp"
#include "georesilience/io/raster_info.hpp"
#include "georesilience/io/vector_info.hpp"

TEST(Report, RasterWithoutNoData) {
  // 1. Arrange: build the input by hand. No file and no GDAL needed.
  georesilience::io::RasterInfo info;
  info.has_nodata = false;

  // 2. Act: print into a string instead of the console.
  std::ostringstream out;
  georesilience::cli::write_raster_info(info, out);
  const std::string text = out.str();

  // 3. Assert: there must be no "NoData:" line.
  //    find() returns std::string::npos when the text is not there (npos means "not found").
  EXPECT_EQ(text.find("NoData:"), std::string::npos);
}

TEST(Report, RasterEmptyCrs) {
  georesilience::io::RasterInfo info;

  std::ostringstream out;
  georesilience::cli::write_raster_info(info, out);
  const std::string text = out.str();

  EXPECT_NE(text.find("CRS is not defined."), std::string::npos);
}

TEST(Report, RasterNoGeotransform) {
  georesilience::io::RasterInfo info;
  info.has_geotransform = false;

  std::ostringstream out;
  georesilience::cli::write_raster_info(info, out);
  const std::string text = out.str();

  EXPECT_NE(text.find("No geotransform"), std::string::npos);
}

TEST(Report, VectorZeroLayer) {
  georesilience::io::VectorInfo info;  // layers is empty by default
  info.driver = "GeoJSON";

  std::ostringstream out;
  georesilience::cli::write_vector_info(info, out);
  const std::string text = out.str();

  // The count line is always printed, and it must say 0.
  EXPECT_NE(text.find("Layers: 0"), std::string::npos);
  // No layer details should be printed at all.
  EXPECT_EQ(text.find("Layer 0:"), std::string::npos);
}

TEST(Report, VectorTwoLayer) {
  georesilience::io::VectorInfo info;
  info.driver = "GeoJSON";

  // Layer 0: has a crs
  georesilience::io::VectorLayerInfo roads;
  roads.name = "roads";
  roads.feature_count = 12;
  roads.geometry_type = "LineString";
  roads.crs = "EPSG:4326";
  info.layers.push_back(roads);

  // Layer 1: CRS left empty on purpose.
  georesilience::io::VectorLayerInfo parks;
  parks.name = "parks";
  parks.feature_count = 12;
  parks.geometry_type = "Polygon";
  parks.crs = "";
  info.layers.push_back(parks);

  std::ostringstream out;
  georesilience::cli::write_vector_info(info, out);
  const std::string text = out.str();

  EXPECT_NE(text.find("Layers: 2"), std::string::npos);
  EXPECT_NE(text.find("Layer 0: roads"), std::string::npos);
  EXPECT_NE(text.find("Layer 1: parks"), std::string::npos);
  EXPECT_NE(text.find("CRS: EPSG:4326"), std::string::npos);
  EXPECT_NE(text.find("CRS is not defined."), std::string::npos);
}