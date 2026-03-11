#pragma once
#include <vector>
#include <memory>
#include <string>

class Cell;

class Grid {
public:
    Grid(int height, int width);
    void setCell(int row, int col, std::shared_ptr<Cell> cell);
    std::shared_ptr<Cell> getCell(int row, int col) const;
    int getHeight() const;
    int getWidth() const;
    void print() const;
    bool isValid(int row, int col) const;

private:
    int height, width;
    std::vector<std::vector<std::shared_ptr<Cell>>> cells;
};
