#pragma once
#include "BaseMazeGenerator.hpp"

class PrimGenerator : public BaseMazeGenerator {
public:
    PrimGenerator() = default;
    
    void generate(Grid<Cell>& grid, const Coordinate& start, const Coordinate& exit) override;
    std::string getName() const override { return Constants::Generators::PRIMS_ALGORITHM; }
    std::unique_ptr<IMazeGenerator> clone() const override {
        return std::make_unique<PrimGenerator>();
    }
};