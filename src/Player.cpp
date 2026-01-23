#include "Player.hpp"
#include "Direction.hpp"
#include "Constants.hpp"

Player::Player(const Coordinate& start)
    : GameObject(start), moveCount_(0) {}

char Player::getSymbol() const {
    return Constants::Symbols::PLAYER;
}

void Player::move(Direction dir, const Maze& maze) {
    Coordinate newPos = getPosition().neighbor(dir);
    
    if (isValidMove(newPos, maze)) {
        setPosition(newPos);
        ++moveCount_;
    }
}

bool Player::isValidMove(const Coordinate& newPos, const Maze& maze) const {
    return maze.inBounds(newPos) && !maze.isWall(newPos);
}

void Player::reset(const Coordinate& start) {
    setPosition(start);
    moveCount_ = 0;
}