#include "Coordinate.hpp"
#include <sstream>
#include <cmath>

Coordinate Coordinate::neighbor(Direction d) const {
    switch (d) {
        case Direction::Up: return Coordinate(x_, y_ - 1);
        case Direction::Down: return Coordinate(x_, y_ + 1);
        case Direction::Left: return Coordinate(x_ - 1, y_);
        case Direction::Right: return Coordinate(x_ + 1, y_);
        default: return *this;
    }
}

std::string Coordinate::toString() const {
    std::ostringstream ss;
    ss << "(" << x_ << "," << y_ << ")";
    return ss.str();
}

int Coordinate::manhattanDistance(const Coordinate& other) const {
    return std::abs(x_ - other.x_) + std::abs(y_ - other.y_);
}

bool Coordinate::isAdjacent(const Coordinate& other) const {
    return manhattanDistance(other) == 1;
}