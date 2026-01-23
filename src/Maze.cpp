#include "Maze.hpp"
#include "RecursiveBacktrackerGenerator.hpp"
#include <memory>

Maze::Maze(int w, int h, std::unique_ptr<IMazeGenerator> gen)
    : width(w), height(h),
    grid(w, h, Cell(0, 0, CellType::Wall)),
    start(1, 1),
    exit(w - 2, h - 2) {
    
    if (gen) {
        generator = std::move(gen);
    } else {
        generator = std::make_unique<RecursiveBacktrackerGenerator>();
    }
}

void Maze::setGenerator(std::unique_ptr<IMazeGenerator> gen) {
    generator = std::move(gen);
}

void Maze::setSize(int w, int h) {
    width = w;
    height = h;
    grid = Grid<Cell>(w, h, Cell(0, 0, CellType::Wall));
    start = Coordinate(1, 1);
    exit = Coordinate(w - 2, h - 2);
}

void Maze::generate() {
    if (generator) {
        generator->generate(grid, start, exit);
    }
}

bool Maze::isWall(const Coordinate& c) const {
    if (!inBounds(c)) return true;
    const Cell& cell = cellAt(c);
    return cell.getCellType() == CellType::Wall;
}

bool Maze::isExit(const Coordinate& c) const {
    return c == exit;
}

bool Maze::inBounds(const Coordinate& c) const {
    return c.x() >= 0 && c.x() < width && c.y() >= 0 && c.y() < height;
}

const Cell& Maze::cellAt(const Coordinate& c) const {
    return grid(c);
}

Cell& Maze::cellAt(const Coordinate& c) {
    return grid(c);
}