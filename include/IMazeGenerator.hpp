#pragma once
#include "Grid.hpp"
#include "Cell.hpp"
#include "Coordinate.hpp"
#include <memory>

class IMazeGenerator {
public:
    virtual ~IMazeGenerator() = default;
    
    virtual void generate(Grid<Cell>& grid, const Coordinate& start, const Coordinate& exit) = 0;
    virtual std::string getName() const = 0;
    virtual std::unique_ptr<IMazeGenerator> clone() const = 0;
    virtual bool canGenerate(int width, int height) const = 0;
};