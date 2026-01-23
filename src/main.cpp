#include "Game.hpp"
#include "ConsoleRenderer.hpp"
#include "ConsoleController.hpp"
#include <iostream>

int main() {
    try {
        std::cout << "Maze Game v1.0" << std::endl;
        std::cout << "==============" << std::endl;
        
        auto renderer = std::make_unique<ConsoleRenderer>();
        auto controller = std::make_unique<ConsoleController>();
        
        Game game(std::move(renderer), std::move(controller));
        game.run();
        
        std::cout << "Goodbye!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}