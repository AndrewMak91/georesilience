#include "georesilience/io/vector_info.hpp"

#include <gdal_priv.h>
#include <ogrsf_frmts.h>

#include <stdexcept>

namespace georesilience::io {
VectorInfo read_vector_info(const std::string& path) {
  GDALDatasetUniquePtr dataset(GDALDataset::Open(path.c_str(), GDAL_OF_VECTOR | GDAL_OF_READONLY));
  if (dataset == nullptr) {
    throw std::runtime_error("Cannot open vector file: " + path);
  }

  VectorInfo info;
  info.driver = dataset->GetDriver()->GetDescription();

  for (int i = 0; i < dataset->GetLayerCount(); ++i) {
    OGRLayer* layer = dataset->GetLayer(i);
    if (layer == nullptr) {
      continue;
    }

    VectorLayerInfo layer_info;
    layer_info.name = layer->GetName();
    layer_info.feature_count = layer->GetFeatureCount();
    layer_info.geometry_type = OGRGeometryTypeToName(layer->GetGeomType());

    const OGRSpatialReference* srs = layer->GetSpatialRef();
    if (srs != nullptr) {
      const char* name = srs->GetAuthorityName(nullptr);
      const char* code = srs->GetAuthorityCode(nullptr);
      if (name != nullptr && code != nullptr) {
        layer_info.crs = std::string(name) + ":" + code;
      }
    }
    info.layers.push_back(layer_info);
  }

  return info;
}
}  // namespace georesilience::io