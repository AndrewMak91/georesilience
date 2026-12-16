// GeoResilience CLI entry point: parses arguments, calls io to read metadata,
// passes the result to cli for printing, and returns an exit code.

#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

#include "georesilience/cli/report.hpp"
#include "georesilience/io/file_kind.hpp"
#include "georesilience/io/gdal_env.hpp"
#include "georesilience/io/raster_info.hpp"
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
      const auto kind = georesilience::io::detect_file_kind(path);

      if (kind == georesilience::io::FileKind::Raster) {
        const auto info = georesilience::io::read_raster_info(path);
        georesilience::cli::write_raster_info(info, std::cout);

      } else if (kind == georesilience::io::FileKind::Vector) {
        const auto info = georesilience::io::read_vector_info(path);
        georesilience::cli::write_vector_info(info, std::cout);

      } else {
        std::cerr << "No file type detected" << '\n';
        return 1;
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
