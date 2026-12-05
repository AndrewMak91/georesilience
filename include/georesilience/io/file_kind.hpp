#pragma once

#include <string>

namespace georesilience::io {
    enum class FileKind {Raster, Vector, Unsupported};

    FileKind detect_file_kind(const std::string& path);
}