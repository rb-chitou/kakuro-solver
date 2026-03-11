#pragma once
#include "Grid.h"
#include <string>

class IGridLoader {
public:
    virtual Grid loadFromFile(const std::string& filename) = 0;
    virtual ~IGridLoader() = default;
};
