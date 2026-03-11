#include "Grid.h"
#include "Cell.h"
#include <iostream>
#include <set>
#include <memory>
#include <algorithm>

Grid::Grid(int h, int w) : height(h), width(w) {
    cells.resize(height, std::vector<std::shared_ptr<Cell>>(width));
}

void Grid::setCell(int row, int col, std::shared_ptr<Cell> cell) {
    cells[row][col] = cell;
}

std::shared_ptr<Cell> Grid::getCell(int row, int col) const {
    return cells[row][col];
}

int Grid::getHeight() const { return height; }
int Grid::getWidth() const { return width; }

void Grid::print() const {
    for (const auto& row : cells) {
        for (const auto& cell : row) {
            if (cell) std::cout << cell->toString() << " ";
            else std::cout << "? ";
        }
        std::cout << std::endl;
    }
}

bool checkBlock(const std::vector<std::shared_ptr<Cell>>& cells, int targetSum) {
    std::set<int> seen;
    int sum = 0, empty = 0;

    for (auto& cell : cells) {
        int val = 0;
        if (auto e = std::dynamic_pointer_cast<EmptyCell>(cell)) val = e->getValue();
        else if (auto f = std::dynamic_pointer_cast<FixedValueCell>(cell)) val = f->getValue();

        if (val == 0) { empty++; continue; }
        if (val < 1 || val > 9 || seen.count(val)) return false;
        seen.insert(val);
        sum += val;
    }

    if (sum > targetSum) return false;
    if (empty == 0 && sum != targetSum) return false;
    return true;
}

bool Grid::isValid(int row, int col) const {
    auto cell = cells[row][col];
    if (!cell) return false;

    // Vérifier tous les blocs horizontaux contenant la cellule (row, col)
    for (int j = 0; j < width; ++j) {
        auto sumCell = std::dynamic_pointer_cast<SumCell>(cells[row][j]);
        if (sumCell && sumCell->getRight() > 0) {
            std::vector<std::shared_ptr<Cell>> block;
            for (int k = j + 1; k < width; ++k) {
                auto c = cells[row][k];
                if (std::dynamic_pointer_cast<EmptyCell>(c) ||
                    std::dynamic_pointer_cast<FixedValueCell>(c)) {
                    block.push_back(c);
                } else break;
            }
            if (std::find(block.begin(), block.end(), cell) != block.end()) {
                if (!checkBlock(block, sumCell->getRight())) return false;
            }
        }
    }

    // Vérifier tous les blocs verticaux contenant la cellule (row, col)
    for (int i = 0; i < height; ++i) {
        auto sumCell = std::dynamic_pointer_cast<SumCell>(cells[i][col]);
        if (sumCell && sumCell->getDown() > 0) {
            std::vector<std::shared_ptr<Cell>> block;
            for (int k = i + 1; k < height; ++k) {
                auto c = cells[k][col];
                if (std::dynamic_pointer_cast<EmptyCell>(c) ||
                    std::dynamic_pointer_cast<FixedValueCell>(c)) {
                    block.push_back(c);
                } else break;
            }
            if (std::find(block.begin(), block.end(), cell) != block.end()) {
                if (!checkBlock(block, sumCell->getDown())) return false;
            }
        }
    }

    return true;
}
