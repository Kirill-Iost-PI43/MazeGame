#include "ConsoleRenderer.hpp"
#include "Maze.hpp"
#include "Player.hpp"
#include "Constants.hpp"
#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#else
#include <cstdlib>
#endif

const std::vector<std::string> MAZE_HEADER = {
R"( /$$      /$$                                /$$$$$$                                   
| $$$    /$$$                               /$$__  $$                                  
| $$$$  /$$$$  /$$$$$$  /$$$$$$$$  /$$$$$$ | $$  \__/  /$$$$$$  /$$$$$$/$$$$   /$$$$$$ 
| $$ $$/$$ $$ |____  $$|____ /$$/ /$$__  $$| $$ /$$$$ |____  $$| $$_  $$_  $$ /$$__  $$
| $$  $$$| $$  /$$$$$$$   /$$$$/ | $$$$$$$$| $$|_  $$  /$$$$$$$| $$ \ $$ \ $$| $$$$$$$$
| $$\  $ | $$ /$$__  $$  /$$__/  | $$_____/| $$  \ $$ /$$__  $$| $$ | $$ | $$| $$_____/
| $$ \/  | $$|  $$$$$$$ /$$$$$$$$|  $$$$$$$|  $$$$$$/|  $$$$$$$| $$ | $$ | $$|  $$$$$$$
|__/     |__/ \_______/|________/ \_______/ \______/  \_______/|__/ |__/ |__/ \_______/
                                                                                       
                                                                                       
                                                                                       )"
};

const std::vector<std::string> WIN_HEADER = {
R"( /$$     /$$                        /$$      /$$ /$$          
|  $$   /$$/                       | $$  /$ | $$|__/          
 \  $$ /$$//$$$$$$  /$$   /$$      | $$ /$$$| $$ /$$ /$$$$$$$ 
  \  $$$$//$$__  $$| $$  | $$      | $$/$$ $$ $$| $$| $$__  $$
   \  $$/| $$  \ $$| $$  | $$      | $$$$_  $$$$| $$| $$  \ $$
    | $$ | $$  | $$| $$  | $$      | $$$/ \  $$$| $$| $$  | $$
    | $$ |  $$$$$$/|  $$$$$$/      | $$/   \  $$| $$| $$  | $$
    |__/  \______/  \______/       |__/     \__/|__/|__/  |__/
                                                              
                                                              
                                                              )"
};

const std::vector<std::string> PAUSED_HEADER = {
R"( /$$$$$$$   /$$$$$$  /$$   /$$  /$$$$$$  /$$$$$$$$
| $$__  $$ /$$__  $$| $$  | $$ /$$__  $$| $$_____/
| $$  \ $$| $$  \ $$| $$  | $$| $$  \__/| $$      
| $$$$$$$/| $$$$$$$$| $$  | $$|  $$$$$$ | $$$$$   
| $$____/ | $$__  $$| $$  | $$ \____  $$| $$__/   
| $$      | $$  | $$| $$  | $$ /$$  \ $$| $$      
| $$      | $$  | $$|  $$$$$$/|  $$$$$$/| $$$$$$$$
|__/      |__/  |__/ \______/  \______/ |________/
                                                  
                                                  
                                                  )"
};

const std::vector<std::string> SETTINGS_HEADER = {
R"(  /$$$$$$  /$$$$$$$$ /$$$$$$$$ /$$$$$$$$ /$$$$$$ /$$   /$$  /$$$$$$   /$$$$$$ 
 /$$__  $$| $$_____/|__  $$__/|__  $$__/|_  $$_/| $$$ | $$ /$$__  $$ /$$__  $$
| $$  \__/| $$         | $$      | $$     | $$  | $$$$| $$| $$  \__/| $$  \__/
|  $$$$$$ | $$$$$      | $$      | $$     | $$  | $$ $$ $$| $$ /$$$$|  $$$$$$ 
 \____  $$| $$__/      | $$      | $$     | $$  | $$  $$$$| $$|_  $$ \____  $$
 /$$  \ $$| $$         | $$      | $$     | $$  | $$\  $$$| $$  \ $$ /$$  \ $$
|  $$$$$$/| $$$$$$$$   | $$      | $$    /$$$$$$| $$ \  $$|  $$$$$$/|  $$$$$$/
 \______/ |________/   |__/      |__/   |______/|__/  \__/ \______/  \______/ 
                                                                              
                                                                              
                                                                              )"
};

const std::vector<std::string> GAME_OVER_HEADER = {
R"(  /$$$$$$   /$$$$$$  /$$      /$$ /$$$$$$$$        /$$$$$$  /$$    /$$ /$$$$$$$$ /$$$$$$$ 
 /$$__  $$ /$$__  $$| $$$    /$$$| $$_____/       /$$__  $$| $$   | $$| $$_____/| $$__  $$
| $$  \__/| $$  \ $$| $$$$  /$$$$| $$            | $$  \ $$| $$   | $$| $$      | $$  \ $$
| $$ /$$$$| $$$$$$$$| $$ $$/$$ $$| $$$$$         | $$  | $$|  $$ / $$/| $$$$$   | $$$$$$$/
| $$|_  $$| $$__  $$| $$  $$$| $$| $$__/         | $$  | $$ \  $$ $$/ | $$__/   | $$__  $$
| $$  \ $$| $$  | $$| $$\  $ | $$| $$            | $$  | $$  \  $$$/  | $$      | $$  \ $$
|  $$$$$$/| $$  | $$| $$ \/  | $$| $$$$$$$$      |  $$$$$$/   \  $/   | $$$$$$$$| $$  | $$
 \______/ |__/  |__/|__/     |__/|________/       \______/     \_/    |________/|__/  |__/
                                                                                          
                                                                                          
                                                                                          )"
};

void ConsoleRenderer::clear() const {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void ConsoleRenderer::drawMaze(const Maze& maze, const Player& player) const {
    for (int y = 0; y < maze.getHeight(); ++y) {
        for (int x = 0; x < maze.getWidth(); ++x) {
            Coordinate c(x, y);
            if (player.getPosition() == c) {
                std::cout << Constants::Symbols::PLAYER;
            } else {
                const Cell& cell = maze.cellAt(c);
                std::cout << cell.getSymbol();
            }
        }
        std::cout << std::endl;
    }
}

void ConsoleRenderer::printAsciiText(const std::vector<std::string>& asciiArt) const {
    for (const auto& line : asciiArt) {
        std::cout << line << std::endl;
    }
}

void ConsoleRenderer::renderGame(const Maze& maze, const Player& player) const {
    clear();

    if (maze.getWidth() > Constants::Maze::MAX_SIZE) {
        std::cout << "\n";
        std::cout << "ERROR: Maze is too wide for console display" << std::endl;
        std::cout << "Maximum width is " << Constants::Maze::MAX_SIZE << " characters" << std::endl;
        std::cout << "Current maze width: " + std::to_string(maze.getWidth()) << std::endl;
        std::cout << "\n";
        std::cout << "Press any key to return to menu..." << std::endl;
        return;
    }

    std::cout << "\n";
    printAsciiText(MAZE_HEADER);
    std::cout << "\n";

    drawMaze(maze, player);
    std::cout << std::endl;

    std::string hud = "Legend: ";
    hud += Constants::Symbols::PLAYER;
    hud += "=Player ";
    hud += Constants::Symbols::START;
    hud += "=Start ";
    hud += Constants::Symbols::EXIT;
    hud += "=Exit ";
    hud += Constants::Symbols::WALL;
    hud += "=Wall | ";
    hud += "Steps: ";
    hud += std::to_string(player.getMoveCount());
    hud += " | Controls: ";
    hud += Constants::Controls::MOVE_UP_CAPS;
    hud += "/";
    hud += Constants::Controls::MOVE_LEFT_CAPS;
    hud += "/";
    hud += Constants::Controls::MOVE_DOWN_CAPS;
    hud += "/";
    hud += Constants::Controls::MOVE_RIGHT_CAPS;
    hud += "=Move ";
    hud += Constants::Controls::PAUSE_CAPS;
    hud += "=Paused ";
    hud += Constants::Controls::QUIT_CAPS;
    hud += "=Quit";

    std::cout << hud << std::endl;
}

void ConsoleRenderer::showMessage(const std::string& message) const {
    std::cout << message << std::endl;
}

void ConsoleRenderer::showError(const std::string& error) const {
    std::cout << "\n";
    std::cout << "+----------------------------+" << std::endl;
    std::cout << "|         ERROR!             |" << std::endl;
    std::cout << "+----------------------------+" << std::endl;
    std::cout << "|                            |" << std::endl;
    std::cout << "|  " << error << std::string(Constants::Console::ERROR_BOX_WIDTH - error.length(), ' ') << "  |" << std::endl;
    std::cout << "|                            |" << std::endl;
    std::cout << "+----------------------------+" << std::endl;
    std::cout << "\n";
}

void ConsoleRenderer::showWinMessage(int steps) const {
    clear();

    std::cout << "\n\n\n";
    printAsciiText(WIN_HEADER);
    std::cout << "\n";

    std::cout << "+==========================================+" << std::endl;
    std::cout << "|       CONGRATULATIONS!                   |" << std::endl;
    std::cout << "+==========================================+" << std::endl;
    std::cout << "|                                          |" << std::endl;
    std::cout << "|  You successfully escaped the maze!      |" << std::endl;
    std::cout << "|                                          |" << std::endl;

    std::cout << "+------------------------------------------+" << std::endl;
    std::cout << "|           STATISTICS                     |" << std::endl;
    std::cout << "+------------------------------------------+" << std::endl;
    std::cout << "|                                          |" << std::endl;
    std::cout << "|         Steps taken: " << steps << std::string(Constants::Console::STATS_BOX_WIDTH - std::to_string(steps).length(), ' ') << "|" << std::endl;
    std::cout << "|                                          |" << std::endl;
    std::cout << "+------------------------------------------+" << std::endl;

    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << "Press any key to continue..." << std::endl;
}

void ConsoleRenderer::showGameOver() const {
    clear();

    std::cout << "\n\n\n";
    printAsciiText(GAME_OVER_HEADER);
    std::cout << "\n";

    std::cout << "+==========================================+" << std::endl;
    std::cout << "|                                          |" << std::endl;
    std::cout << "|  Thank you for playing Maze Game!        |" << std::endl;
    std::cout << "|                                          |" << std::endl;
    std::cout << "|  Hope to see you again soon!             |" << std::endl;
    std::cout << "|                                          |" << std::endl;
    std::cout << "+==========================================+" << std::endl;
}

void ConsoleRenderer::showMainMenu() const {
    clear();

    std::cout << "\n\n";
    printAsciiText(MAZE_HEADER);
    std::cout << "\n";

    std::cout << "+==========================================+" << std::endl;
    std::cout << "|            MAIN MENU                     |" << std::endl;
    std::cout << "+==========================================+" << std::endl;
    std::cout << "|                                          |" << std::endl;

    std::cout << "  +------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_1 << "]  NEW GAME              |" << std::endl;
    std::cout << "  +------------------------------+" << std::endl;

    std::cout << "  +------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_2 << "]  SETTINGS              |" << std::endl;
    std::cout << "  +------------------------------+" << std::endl;

    std::cout << "  +------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_3 << "]  EXIT                  |" << std::endl;
    std::cout << "  +------------------------------+" << std::endl;

    std::cout << "|                                          |" << std::endl;
    std::cout << "+==========================================+" << std::endl;

    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << ">>> Select option (" << Constants::Controls::MENU_OPTION_1 << "-" << Constants::Controls::MENU_OPTION_3 << "): ";
    std::cout.flush();
}

void ConsoleRenderer::showSettingsMenu(int currentWidth, int currentHeight, const std::string& currentGenerator) const {
    clear();

    std::cout << "\n\n";
    printAsciiText(SETTINGS_HEADER);
    std::cout << "\n";

    std::cout << "+==========================================+" << std::endl;
    std::cout << "|       CURRENT SETTINGS                   |" << std::endl;
    std::cout << "+==========================================+" << std::endl;
    std::cout << "|                                          |" << std::endl;

    std::cout << "  Maze Size: " + std::to_string(currentWidth) + " x " + std::to_string(currentHeight) << std::endl;
    std::cout << "  Generator: " + currentGenerator << std::endl;

    std::cout << "|                                          |" << std::endl;
    std::cout << "+==========================================+" << std::endl;
    std::cout << "|       SETTINGS MENU                      |" << std::endl;
    std::cout << "+==========================================+" << std::endl;
    std::cout << "|                                          |" << std::endl;

    std::cout << "  +--------------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_1 << "]  Change Maze Width             |" << std::endl;
    std::cout << "  +--------------------------------------+" << std::endl;

    std::cout << "  +--------------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_2 << "]  Change Maze Height            |" << std::endl;
    std::cout << "  +--------------------------------------+" << std::endl;

    std::cout << "  +--------------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_3 << "]  Change Generator              |" << std::endl;
    std::cout << "  +--------------------------------------+" << std::endl;

    std::cout << "  +--------------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_4 << "]  Back to Main Menu             |" << std::endl;
    std::cout << "  +--------------------------------------+" << std::endl;

    std::cout << "|                                          |" << std::endl;
    std::cout << "+==========================================+" << std::endl;

    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << ">>> Select option (" << Constants::Controls::MENU_OPTION_1 << "-" << Constants::Controls::MENU_OPTION_4 << "): ";
    std::cout.flush();
}

void ConsoleRenderer::showPauseMenu() const {
    clear();

    std::cout << "\n\n";
    printAsciiText(PAUSED_HEADER);
    std::cout << "\n";

    std::cout << "+==========================================+" << std::endl;
    std::cout << "|          GAME PAUSED                     |" << std::endl;
    std::cout << "+==========================================+" << std::endl;
    std::cout << "|                                          |" << std::endl;

    std::cout << "  +--------------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_1 << "]  RESUME GAME                   |" << std::endl;
    std::cout << "  +--------------------------------------+" << std::endl;

    std::cout << "  +--------------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_2 << "]  RESTART LEVEL                 |" << std::endl;
    std::cout << "  +--------------------------------------+" << std::endl;

    std::cout << "  +--------------------------------------+" << std::endl;
    std::cout << "  |   [" << Constants::Controls::MENU_OPTION_3 << "]  MAIN MENU                     |" << std::endl;
    std::cout << "  +--------------------------------------+" << std::endl;

    std::cout << "|                                          |" << std::endl;
    std::cout << "+==========================================+" << std::endl;

    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << ">>> Select option (" << Constants::Controls::MENU_OPTION_1 << "-" << Constants::Controls::MENU_OPTION_3 << "): ";
    std::cout.flush();
}

void ConsoleRenderer::newLine() const {
    std::cout << std::endl;
}