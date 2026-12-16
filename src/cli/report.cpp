#include "georesilience/cli/report.hpp"

#include <ostream>

#include "georesilience/io/raster_info.hpp"
#include "georesilience/io/vector_info.hpp"

namespace georesilience::cli {

void write_raster_info(const georesilience::io::RasterInfo& info, std::ostream& out) {
  out << "Size: " << info.width << " x " << info.height << '\n'
      << "Bands: " << info.band_count << '\n'
      << "Data type: " << info.data_type << '\n';
  if (info.has_nodata) {
    out << "NoData: " << info.nodata_value << '\n';
  }
  if (!info.crs.empty()) {
    out << "CRS: " << info.crs << '\n';
  } else {
    out << "CRS is not defined." << '\n';
  }
  if (info.has_geotransform) {
    out << "Geotransform: ";
    for (int g = 0; g <= 5; ++g) {
      out << info.geotransform[g];
      if (g < 5) {
        out << ", ";
      }
    }
    out << '\n';
  } else {
    out << "No geotransform" << '\n';
  }
}

void write_vector_info(const georesilience::io::VectorInfo& info, std::ostream& out) {
  out << "Driver: " << info.driver << '\n' << "Layers: " << info.layers.size() << '\n';

  int i = 0;
  for (const auto& layer : info.layers) {
    out << "Layer " << i << ": " << layer.name << '\n'
        << "    Features: " << layer.feature_count << '\n'
        << "    Geometry: " << layer.geometry_type << '\n';
    if (!layer.crs.empty()) {
      out << "    CRS: " << layer.crs << '\n';
    } else {
      out << "    CRS is not defined.\n";
    }
    ++i;
  }
}

}  // namespace georesilience::cli