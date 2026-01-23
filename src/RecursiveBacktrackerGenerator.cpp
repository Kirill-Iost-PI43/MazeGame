#include "RecursiveBacktrackerGenerator.hpp"
#include <algorithm>

Direction RecursiveBacktrackerGenerator::getOpposite(Direction d) {
    switch(d) {
        case Direction::Up: return Direction::Down;
        case Direction::Down: return Direction::Up;
        case Direction::Left: return Direction::Right;
        case Direction::Right: return Direction::Left;
    }
    return Direction::Up;
}

void RecursiveBacktrackerGenerator::generate(Grid<Cell>& grid, const Coordinate& start, const Coordinate& exit) {
    int w = grid.width();
    int h = grid.height();
    
    // Инициализация всей сетки как стен
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            Cell& cell = grid(Coordinate(x, y));
            cell.setAllWalls(true);
            cell.setVisited(false);
            cell.setCellType(CellType::Wall);
        }
    }
    
    std::stack<Coordinate> st;
    Coordinate current = start;
    
    grid(current).setVisited(true);
    grid(current).setCellType(CellType::Empty);
    st.push(current);
    
    std::vector<Direction> dirs = {Direction::Up, Direction::Right, Direction::Down, Direction::Left};
    
    while (!st.empty()) {
        current = st.top();
        std::vector<Direction> neighbors;
        
        for (auto d : dirs) {
            Coordinate n = current.neighbor(d);
            Coordinate nn = n.neighbor(d);
            
            if (BaseMazeGenerator::isInBounds(nn, w, h) && !grid(nn).isVisited()) {
                neighbors.push_back(d);
            }
        }
        
        if (!neighbors.empty()) {
            std::shuffle(neighbors.begin(), neighbors.end(), rng);
            Direction d = neighbors.front();
            Coordinate n = current.neighbor(d);
            Coordinate nn = n.neighbor(d);
            
            grid(n).setCellType(CellType::Empty);
            grid(nn).setCellType(CellType::Empty);
            grid(n).setVisited(true);
            grid(nn).setVisited(true);
            
            grid(current).removeWall(d);
            grid(nn).removeWall(getOpposite(d));
            
            st.push(nn);
        } else {
            st.pop();
        }
    }
    
    // Установка стартовой и выходной точек
    if (start.x() > 0 && start.x() < w - 1 && start.y() > 0 && start.y() < h - 1) {
        grid(start).setCellType(CellType::Start);
    }
    
    if (exit.x() > 0 && exit.x() < w - 1 && exit.y() > 0 && exit.y() < h - 1) {
        grid(exit).setCellType(CellType::Exit);
    }
}