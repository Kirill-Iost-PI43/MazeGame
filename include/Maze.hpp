#pragma once
#include "Grid.hpp"
#include "Cell.hpp"
#include "Coordinate.hpp"
#include "IMazeGenerator.hpp"
#include "Constants.hpp"
#include <memory>

class Maze {
private:
    int width;
    int height;
    Grid<Cell> grid;
    Coordinate start;
    Coordinate exit;
    std::unique_ptr<IMazeGenerator> generator;

public:
    Maze(int w = Constants::Maze::DEFAULT_WIDTH, 
         int h = Constants::Maze::DEFAULT_HEIGHT, 
         std::unique_ptr<IMazeGenerator> gen = nullptr);
    void generate();
    bool isWall(const Coordinate& c) const;
    bool isExit(const Coordinate& c) const;
    bool inBounds(const Coordinate& c) const;
    const Cell& cellAt(const Coordinate& c) const;
    Cell& cellAt(const Coordinate& c);

    Coordinate getStart() const { return start; }
    Coordinate getExit() const { return exit; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
    void setGenerator(std::unique_ptr<IMazeGenerator> gen);
    void setSize(int w, int h);
};