#pragma once
#include "Loader/IGridLoader.h"

class TextGridLoader : public IGridLoader {
public:
    Grid loadFromFile(const std::string& filename) override;
};
