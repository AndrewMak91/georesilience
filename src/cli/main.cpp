// GeoResilience CLI entry point.
// M0 smoke test only: proves the toolchain and GDAL link work.
// Week 3 adds: `georesilience info <path>` (vector + raster metadata).

#include <iostream>
#include <stdexcept>
#include <string_view>

#include "georesilience/io/gdal_env.hpp"
#include "georesilience/io/vector_info.hpp"
#include "georesilience/version.hpp"

namespace {

void print_usage() { std::cout << "Usage: georesilience [--version | --help | info <path>]\n"; }

}  // namespace

int main(int argc, char* argv[]) {
  georesilience::io::initialize_gdal();

  if (argc < 2) {
    print_usage();
    return 0;
  }

  const std::string_view arg{argv[1]};
  if (arg == "--version") {
    std::cout << "georesilience " << georesilience::kVersion << '\n'
              << "GDAL " << georesilience::io::gdal_version() << " ("
              << georesilience::io::gdal_driver_count() << " drivers)\n";
    return 0;
  }
  if (arg == "--help" || arg == "-h") {
    print_usage();
    return 0;
  }

  if (arg == "info") {
    if (argc < 3) {
      print_usage();
      return 2;
    }

    try {
      const std::string path{argv[2]};
      const auto info = georesilience::io::read_vector_info(path);
      std::cout << "Driver: " << info.driver << '\n' << "Layers: " << info.layers.size() << '\n';

      /*Initalize the counter before the loop*/
      int i = 0;
      for (const auto& layer : info.layers) {
        std::cout << "Layer " << i << ": " << layer.name << '\n'
                  << "    Features: " << layer.feature_count << '\n'
                  << "    Geometry: " << layer.geometry_type << '\n';
        if (!layer.crs.empty()) {
          std::cout << "    CRS: " << layer.crs << '\n';
        } else {
          std::cout << "    CRS is not defined.\n";
        }
        ++i;
      }
    } catch (const std::runtime_error& e) {
      std::cerr << e.what() << '\n';
      return 1;
    }
    return 0;
  }

  std::cerr << "Unknown argument: " << arg << '\n';
  print_usage();
  return 2;
}
