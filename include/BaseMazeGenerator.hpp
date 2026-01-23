#pragma once
#include "IMazeGenerator.hpp"
#include "Grid.hpp"
#include "Cell.hpp"
#include "Coordinate.hpp"
#include "Direction.hpp"
#include "Constants.hpp"

class BaseMazeGenerator : public IMazeGenerator {
protected:
    BaseMazeGenerator() = default;
    
public:
    virtual ~BaseMazeGenerator() = default;
    
protected:
    bool isInBounds(const Coordinate& c, int width, int height) const;
    
public:
    bool canGenerate(int width, int height) const override;
};