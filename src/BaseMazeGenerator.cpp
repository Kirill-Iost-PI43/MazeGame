#include "BaseMazeGenerator.hpp"

bool BaseMazeGenerator::isInBounds(const Coordinate& c, int width, int height) const {
    return c.x() > 0 && c.x() < width - 1 && c.y() > 0 && c.y() < height - 1;
}

bool BaseMazeGenerator::canGenerate(int width, int height) const {
    return Constants::isValidMazeSize(width, height);
}