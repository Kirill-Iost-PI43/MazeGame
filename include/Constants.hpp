#pragma once

#include <string>

namespace Constants {
    namespace Maze {
        constexpr int DEFAULT_WIDTH = 79;
        constexpr int DEFAULT_HEIGHT = 23;
        constexpr int MIN_SIZE = 5;
        constexpr int MAX_SIZE = 79;
    }

    namespace Console {
        constexpr int ERROR_BOX_WIDTH = 24;
        constexpr int STATS_BOX_WIDTH = 20;
    }

    namespace Controls {
        constexpr char MOVE_UP = 'w';
        constexpr char MOVE_UP_CAPS = 'W';
        constexpr char MOVE_DOWN = 's';
        constexpr char MOVE_DOWN_CAPS = 'S';
        constexpr char MOVE_LEFT = 'a';
        constexpr char MOVE_LEFT_CAPS = 'A';
        constexpr char MOVE_RIGHT = 'd';
        constexpr char MOVE_RIGHT_CAPS = 'D';

        constexpr char QUIT = 'q';
        constexpr char QUIT_CAPS = 'Q';
        constexpr char PAUSE = 'p';
        constexpr char PAUSE_CAPS = 'P';

        constexpr char MENU_OPTION_1 = '1';
        constexpr char MENU_OPTION_2 = '2';
        constexpr char MENU_OPTION_3 = '3';
        constexpr char MENU_OPTION_4 = '4';
    }

    namespace Symbols {
        constexpr char WALL = '#';
        constexpr char EMPTY = ' ';
        constexpr char START = 'S';
        constexpr char EXIT = 'E';
        constexpr char PLAYER = 'P';
        constexpr char UNKNOWN = '?';
    }

    namespace Generators {
        constexpr const char* RECURSIVE_BACKTRACKER = "Recursive Backtracker";
        constexpr const char* PRIMS_ALGORITHM = "Prim's Algorithm";
        constexpr const char* UNKNOWN = "Unknown";
    }

    inline bool isValidMazeSize(int width, int height) {
        return width >= Maze::MIN_SIZE &&
            height >= Maze::MIN_SIZE &&
            width <= Maze::MAX_SIZE &&
            height <= Maze::MAX_SIZE &&
            (width % 2) == 1 &&
            (height % 2) == 1;
    }
}