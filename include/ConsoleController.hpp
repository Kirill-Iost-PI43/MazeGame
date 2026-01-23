#pragma once
#include "IController.hpp"
#include "Constants.hpp"

class ConsoleController : public IController {
public:
    char readInput() const override;
    std::optional<Direction> toDirection(char c) const override;
    char readMenuInput() const override;
    std::string readString() const override;
    void clearInputBuffer() const override;
    void waitForKey() const override;
};