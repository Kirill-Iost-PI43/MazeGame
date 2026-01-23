#pragma once
#include "GameObject.hpp"
#include "Maze.hpp"

class Player : public GameObject {
private:
    int moveCount_;

public:
    explicit Player(const Coordinate& start);
    
    char getSymbol() const override;
    
    void move(Direction dir, const Maze& maze);
    int getMoveCount() const { return moveCount_; }
    void reset(const Coordinate& start);
    
private:
    bool isValidMove(const Coordinate& newPos, const Maze& maze) const;
};