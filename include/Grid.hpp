#pragma once
#include <vector>
#include <stdexcept>
#include <string>
#include <sstream>
#include "Coordinate.hpp"

template<typename T>
class Grid {
private:
    int width_;
    int height_;
    std::vector<std::vector<T>> data_;

public:
    Grid(int w, int h, const T& defaultVal = T()) 
        : width_(w), height_(h) {
        if (w <= 0 || h <= 0) {
            throw std::runtime_error("Invalid grid dimensions");
        }
        data_ = std::vector<std::vector<T>>(h, std::vector<T>(w, defaultVal));
    }
    
    Grid(const Grid&) = default;
    Grid& operator=(const Grid&) = default;
    Grid(Grid&&) noexcept = default;
    Grid& operator=(Grid&&) noexcept = default;
    ~Grid() = default;
    
    int width() const { return width_; }
    int height() const { return height_; }
    
    bool inBounds(const Coordinate& c) const {
        return c.x() >= 0 && c.x() < width_ && c.y() >= 0 && c.y() < height_;
    }
    
    T& at(const Coordinate& c) {
        if (!inBounds(c)) {
            throw std::runtime_error("Coordinate out of bounds: " + c.toString());
        }
        return data_[c.y()][c.x()];
    }
    
    const T& at(const Coordinate& c) const {
        if (!inBounds(c)) {
            throw std::runtime_error("Coordinate out of bounds: " + c.toString());
        }
        return data_[c.y()][c.x()];
    }
    
    T safeGet(const Coordinate& c, const T& defaultValue = T()) const {
        return inBounds(c) ? data_[c.y()][c.x()] : defaultValue;
    }
    
    T& operator()(int x, int y) { return at(Coordinate(x, y)); }
    const T& operator()(int x, int y) const { return at(Coordinate(x, y)); }
    T& operator()(const Coordinate& c) { return at(c); }
    const T& operator()(const Coordinate& c) const { return at(c); }
    
    auto begin() { return data_.begin(); }
    auto end() { return data_.end(); }
    auto begin() const { return data_.begin(); }
    auto end() const { return data_.end(); }
    auto cbegin() const { return data_.cbegin(); }
    auto cend() const { return data_.cend(); }
};