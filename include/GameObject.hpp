#pragma once
#include "Coordinate.hpp"

class GameObject {
protected:
    Coordinate position;

public:
    GameObject(const Coordinate& pos);
    virtual ~GameObject() = default;
    
    virtual char getSymbol() const = 0;

    Coordinate getPosition() const { return position; }
    void setPosition(const Coordinate& newPos) { position = newPos; }
};