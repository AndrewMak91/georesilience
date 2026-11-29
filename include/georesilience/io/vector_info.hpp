#pragma once

#include <string>
#include <vector>

namespace georesilience::io {

struct VectorLayerInfo {
    std::string name;
    long long feature_count = 0;
    std::string geometry_type;
    std::string crs; // e.g. "EPSG:4326"; empty if the layer has none
};

struct VectorInfo {
    std::string driver;
    std::vector<VectorLayerInfo> layers; // layers.size() is the layer count
};

// Opens a vector file and returns its metadata.
// Throws std::runtime_error if the file cannot be opened.
VectorInfo read_vector_info(const std::string& path);

} // namespace georesilience::io