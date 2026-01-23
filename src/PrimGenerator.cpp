// ВНИМАНИЕ: Данная реализация не является классическим алгоритмом Прима.
// В текущей версии создаётся только прямой проход от старта к выходу.
// Для создания настоящего лабиринта требуется реализовать алгоритм Прима
// со списком активных рёбер и случайным выбором стен для удаления.

#include "PrimGenerator.hpp"
#include <algorithm>

void PrimGenerator::generate(Grid<Cell>& grid, const Coordinate& start, const Coordinate& exit) {
    int w = grid.width();
    int h = grid.height();

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            Cell& cell = grid(Coordinate(x, y));
            cell.setAllWalls(true);
            cell.setVisited(false);
            cell.setCellType(CellType::Wall);
        }
    }

 
    int currentX = start.x();
    int currentY = start.y();
    
    while (currentX != exit.x()) {
        if (currentX < exit.x()) {
            currentX++;
        } else {
            currentX--;
        }
        if (currentX >= 0 && currentX < w && currentY >= 0 && currentY < h) {
            grid(Coordinate(currentX, currentY)).setCellType(CellType::Empty);
            grid(Coordinate(currentX, currentY)).setVisited(true);
        }
    }
    
   
    while (currentY != exit.y()) {
        if (currentY < exit.y()) {
            currentY++;
        } else {
            currentY--;
        }
        if (currentX >= 0 && currentX < w && currentY >= 0 && currentY < h) {
            grid(Coordinate(currentX, currentY)).setCellType(CellType::Empty);
            grid(Coordinate(currentX, currentY)).setVisited(true);
        }
    }

    if (start.x() > 0 && start.x() < w - 1 && start.y() > 0 && start.y() < h - 1) {
        grid(start).setCellType(CellType::Start);
        grid(start).setVisited(true);
    }

    if (exit.x() > 0 && exit.x() < w - 1 && exit.y() > 0 && exit.y() < h - 1) {
        grid(exit).setCellType(CellType::Exit);
        grid(exit).setVisited(true);
    }
}