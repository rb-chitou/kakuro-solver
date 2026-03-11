#pragma once
#include "IGridLoader.h"
#include <memory>
#include <string>

class GridLoaderFactory {
public:
    static std::unique_ptr<IGridLoader> createLoader(const std::string& format);
};
