#include "GridLoaderFactory.h"
#include "TextGridLoader.h"

std::unique_ptr<IGridLoader> GridLoaderFactory::createLoader(const std::string& format) {
    if (format == "text") {
        return std::make_unique<TextGridLoader>();
    }
    return nullptr;
}
