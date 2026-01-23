#pragma once
#include "GameObject.hpp"
#include "CellType.hpp"
#include "Constants.hpp"
#include "Direction.hpp"
#include <unordered_map>

class Cell : public GameObject {
private:
    std::unordered_map<Direction, bool> walls_;
    bool visited_;
    CellType cellType_;

public:
    Cell();
    Cell(int x, int y, CellType type = CellType::Wall);
    
    char getSymbol() const override;
    
    bool isVisited() const { return visited_; }
    void setVisited(bool v) { visited_ = v; }
    CellType getCellType() const { return cellType_; }
    void setCellType(CellType t) { cellType_ = t; }
    
    void removeWall(Direction d) { walls_[d] = false; }
    void setAllWalls(bool val);
    
private:
    void initializeWalls();
};