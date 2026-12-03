#include "georesilience/io/file_kind.hpp"

#include <gdal_priv.h>

#include <filesystem>
#include <stdexcept>

namespace georesilience::io {

FileKind detect_file_kind(const std::string& path) {
  if (!std::filesystem::exists(path)) {
    throw std::runtime_error("File path is missing: " + path);
  }

  GDALDatasetUniquePtr dataset(
      GDALDataset::Open(path.c_str(), GDAL_OF_RASTER | GDAL_OF_VECTOR | GDAL_OF_READONLY));

  if (dataset == nullptr) {
    throw std::runtime_error("File type is not supported: " + path);
  }

  if (dataset->GetRasterCount() > 0) {
    return FileKind::Raster;
  }

  if (dataset->GetLayerCount() > 0) {
    return FileKind::Vector;
  }

  return FileKind::Unsupported;
}
}  // namespace georesilience::io