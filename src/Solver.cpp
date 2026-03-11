#include "Solver.h"
#include "Cell.h"
#include <memory>

bool Solver::solve(Grid& grid) {
    for (int i = 0; i < grid.getHeight(); ++i) {
        for (int j = 0; j < grid.getWidth(); ++j) {
            auto cell = grid.getCell(i, j);
            auto empty = std::dynamic_pointer_cast<EmptyCell>(cell);
            if (empty && empty->getValue() == 0) {
                for (int val = 1; val <= 9; ++val) {
                    empty->setValue(val);
                    if (grid.isValid(i, j)) {
                        if (solve(grid)) return true;
                    }
                    empty->clear();
                }
                return false;
            }
        }
    }

    for (int i = 0; i < grid.getHeight(); ++i) {
        for (int j = 0; j < grid.getWidth(); ++j) {
            auto cell = grid.getCell(i, j);
            if (std::dynamic_pointer_cast<EmptyCell>(cell) ||
                std::dynamic_pointer_cast<FixedValueCell>(cell)) {
                if (!grid.isValid(i, j)) return false;
            }
        }
    }

    return true;
}
