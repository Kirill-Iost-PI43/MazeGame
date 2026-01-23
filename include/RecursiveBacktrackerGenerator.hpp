#pragma once
#include "BaseMazeGenerator.hpp"
#include <random>
#include <chrono>
#include <stack>

class RecursiveBacktrackerGenerator : public BaseMazeGenerator {
private:
    std::mt19937 rng;
    static Direction getOpposite(Direction d);
    
public:
    RecursiveBacktrackerGenerator() : rng(static_cast<unsigned>(
        std::chrono::steady_clock::now().time_since_epoch().count())) {}
    
    void generate(Grid<Cell>& grid, const Coordinate& start, const Coordinate& exit) override;
    std::string getName() const override { return Constants::Generators::RECURSIVE_BACKTRACKER; }
    std::unique_ptr<IMazeGenerator> clone() const override {
        return std::make_unique<RecursiveBacktrackerGenerator>();
    }
};