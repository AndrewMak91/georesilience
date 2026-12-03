#include "georesilience/io/raster_info.hpp"

#include <gdal_priv.h>

#include <stdexcept>

namespace georesilience::io {

RasterInfo read_raster_info(const std::string& path) {
  GDALDatasetUniquePtr dataset(GDALDataset::Open(path.c_str(), GDAL_OF_RASTER | GDAL_OF_READONLY));
  if (dataset == nullptr) {
    throw std::runtime_error("Cannot open raster file: " + path);
  }

  RasterInfo info;
  info.width = dataset->GetRasterXSize();
  info.height = dataset->GetRasterYSize();
  info.band_count = dataset->GetRasterCount();

  if (info.band_count > 0) {
    GDALRasterBand* band = dataset->GetRasterBand(1);
    if (band != nullptr) {
      info.data_type = GDALGetDataTypeName(band->GetRasterDataType());

      int has_nodata = 0;
      const double nodata = band->GetNoDataValue(&has_nodata);
      info.has_nodata = has_nodata;
      info.nodata_value = nodata;
    }
  }

  const OGRSpatialReference* srs = dataset->GetSpatialRef();
  if (srs != nullptr) {
    const char* name = srs->GetAuthorityName(nullptr);
    const char* code = srs->GetAuthorityCode(nullptr);
    if (name != nullptr && code != nullptr) {
      info.crs = std::string(name) + ":" + code;
    }
  }
  // geotransform (dataset-level)
  double gt[6];
  if (dataset->GetGeoTransform(gt) == CE_None) {
    for (int i = 0; i <= 5; ++i) {
      info.geotransform[i] = gt[i];
    }
    info.has_geotransform = true;
  }

  return info;
}
}  // namespace georesilience::io