#include "Cell.hpp"
#include "Direction.hpp"

Cell::Cell()
    : GameObject(Coordinate(0, 0)),
    visited_(false),
    cellType_(CellType::Wall) {
    initializeWalls();
}

Cell::Cell(int x, int y, CellType type)
    : GameObject(Coordinate(x, y)),
    visited_(false),
    cellType_(type) {
    initializeWalls();
}

void Cell::initializeWalls() {
    walls_[Direction::Up] = true;
    walls_[Direction::Down] = true;
    walls_[Direction::Left] = true;
    walls_[Direction::Right] = true;
}

char Cell::getSymbol() const {
    using namespace Constants;

    switch (cellType_) {
    case CellType::Empty: return Symbols::EMPTY;
    case CellType::Wall: return Symbols::WALL;
    case CellType::Start: return Symbols::START;
    case CellType::Exit: return Symbols::EXIT;
    default: return Symbols::UNKNOWN;
    }
}

void Cell::setAllWalls(bool val) {
    walls_[Direction::Up] = val;
    walls_[Direction::Down] = val;
    walls_[Direction::Left] = val;
    walls_[Direction::Right] = val;
}