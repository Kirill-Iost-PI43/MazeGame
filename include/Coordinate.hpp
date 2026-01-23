#pragma once
#include <string>
#include "Direction.hpp"

class Coordinate {
private:
    int x_, y_;

public:
    constexpr Coordinate(int x = 0, int y = 0) noexcept : x_(x), y_(y) {}
    
    [[nodiscard]] int x() const noexcept { return x_; }
    [[nodiscard]] int y() const noexcept { return y_; }
    
    void setX(int x) { x_ = x; }
    void setY(int y) { y_ = y; }
    
    [[nodiscard]] Coordinate neighbor(Direction d) const;
    [[nodiscard]] std::string toString() const;
    
    [[nodiscard]] Coordinate operator+(const Coordinate& other) const noexcept {
        return Coordinate(x_ + other.x_, y_ + other.y_);
    }
    
    [[nodiscard]] Coordinate operator-(const Coordinate& other) const noexcept {
        return Coordinate(x_ - other.x_, y_ - other.y_);
    }
    
    Coordinate& operator+=(const Coordinate& other) noexcept {
        x_ += other.x_;
        y_ += other.y_;
        return *this;
    }
    
    Coordinate& operator-=(const Coordinate& other) noexcept {
        x_ -= other.x_;
        y_ -= other.y_;
        return *this;
    }
    
    [[nodiscard]] bool operator==(const Coordinate& o) const noexcept {
        return x_ == o.x_ && y_ == o.y_;
    }
    
    [[nodiscard]] bool operator!=(const Coordinate& o) const noexcept {
        return !(*this == o);
    }
    
    [[nodiscard]] bool operator<(const Coordinate& o) const noexcept {
        return (x_ < o.x_) || (x_ == o.x_ && y_ < o.y_);
    }
    
    [[nodiscard]] int manhattanDistance(const Coordinate& other) const;
    [[nodiscard]] bool isAdjacent(const Coordinate& other) const;
};