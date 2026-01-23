#pragma once
#include "Maze.hpp"
#include "Player.hpp"
#include "IRenderer.hpp"
#include "IController.hpp"
#include "GameSettings.hpp"
#include "Constants.hpp"
#include "GameMode.hpp"
#include "Game.hpp"
#include "RecursiveBacktrackerGenerator.hpp"
#include "PrimGenerator.hpp"
#include <memory>

class Game {
private:
    GameSettings settings;
    Maze maze;
    Player player;
    std::unique_ptr<IRenderer> renderer;
    std::unique_ptr<IController> controller;
    
    GameMode currentMode;
    bool gameRunning;

    void processMainMenuInput(char input);
    void processSettingsMenuInput(char input);
    void processGameInput(char input);
    void processPauseMenuInput(char input);
    void handleWinCondition();
    
    void startNewGame();
    void applySettings();
    void changeMazeSize(int width, int height);
    void changeGenerator(const std::string& generatorType);

public:
    Game(std::unique_ptr<IRenderer> renderer, 
         std::unique_ptr<IController> controller);
    void run();
};