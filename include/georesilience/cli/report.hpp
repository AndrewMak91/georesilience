#pragma once

#include <ostream>

#include "georesilience/io/raster_info.hpp"
#include "georesilience/io/vector_info.hpp"

namespace georesilience::cli {

/* Writes out the raster file type metadata */
void write_raster_info(const georesilience::io::RasterInfo& raster_data_info, std::ostream& out);

/* Writes out the vector file type metadata */
void write_vector_info(const georesilience::io::VectorInfo& vector_data_info, std::ostream& out);

}  // namespace georesilience::cli
