#pragma once
#include <optional>
#include <string>
#include "Direction.hpp"

class IController {
public:
    virtual ~IController() = default;
    
    virtual char readInput() const = 0;
    virtual std::optional<Direction> toDirection(char c) const = 0;
    virtual char readMenuInput() const = 0;
    virtual std::string readString() const = 0;
    virtual void clearInputBuffer() const = 0;
    virtual void waitForKey() const = 0;
};