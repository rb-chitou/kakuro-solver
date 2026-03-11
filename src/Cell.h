#pragma once
#include <string>

class Cell {
public:
    virtual std::string toString() const = 0;
    virtual ~Cell() = default;
};

class BlackCell : public Cell {
public:
    std::string toString() const override { return "#"; }
};

class EmptyCell : public Cell {
    int value;
public:
    EmptyCell() : value(0) {}
    void setValue(int v) { value = v; }
    void clear() { value = 0; }
    int getValue() const { return value; }

    std::string toString() const override {
        return value == 0 ? "_" : std::to_string(value);
    }
};

class FixedValueCell : public Cell {
    int value;
public:
    FixedValueCell(int v) : value(v) {}
    int getValue() const { return value; }

    std::string toString() const override {
        return std::to_string(value);
    }
};

class SumCell : public Cell {
    int right, down;
public:
    SumCell(int r, int d) : right(r), down(d) {}
    int getRight() const { return right; }
    int getDown() const { return down; }

    std::string toString() const override {
        return "(" + std::to_string(right) + "/" + std::to_string(down) + ")";
    }
};
