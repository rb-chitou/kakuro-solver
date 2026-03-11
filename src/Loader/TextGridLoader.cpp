#include "TextGridLoader.h"
#include "../Cell.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

Grid TextGridLoader::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("Fichier introuvable : " + filename);

    int height, width;
    file >> height >> width;
    file.ignore();

    Grid grid(height, width);
    std::string line;
    for (int i = 0; i < height; ++i) {
        std::getline(file, line);
        std::istringstream iss(line);
        for (int j = 0; j < width; ++j) {
            std::string token;
            iss >> token;
            if (token == "#") {
                grid.setCell(i, j, std::make_shared<BlackCell>());
            } else if (token == "_") {
                grid.setCell(i, j, std::make_shared<EmptyCell>());
            } else if (token.find("/") != std::string::npos) {
                size_t slash = token.find("/");
                int right = 0, down = 0;
                if (slash > 0) right = std::stoi(token.substr(0, slash));
                if (slash < token.size() - 1) down = std::stoi(token.substr(slash + 1));
                grid.setCell(i, j, std::make_shared<SumCell>(right, down));
            } else {
                grid.setCell(i, j, std::make_shared<FixedValueCell>(std::stoi(token)));
            }
        }
    }

    return grid;
}
