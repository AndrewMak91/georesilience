#pragma once

#include <array>
#include <string>

namespace georesilience::io {
    
    struct RasterInfo {
        int width = 0;
        int height = 0;
        int band_count = 0;
        std::string data_type; // data type of band 1, e.g. "Float32"
        bool has_nodata = false;
        double nodata_value = 0.0;
        std::string crs; // e.g. "EPSG:4326"; empty if none
        bool has_geotransform = false;
        // [0] top-left x, [1] pixel width, [2] row rotation,
        // [3] top-left y, [4] column rotation, [5] pixel height (negative)
        std::array<double, 6> geotransform{};
    };

    // Opens a raster file and returns its metadata.
    // Throws std::runtime_error if the file cannot be opened.
    RasterInfo read_raster_info(const std::string& path);

} // namespace georesilience::io