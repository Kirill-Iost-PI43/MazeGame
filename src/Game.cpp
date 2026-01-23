#include "Game.hpp"
#include <iostream>
#include <limits>
#include <string>

Game::Game(std::unique_ptr<IRenderer> renderer,
    std::unique_ptr<IController> controller)
    : settings(),
    maze(settings.getWidth(), settings.getHeight(), settings.createGenerator()),
    player(maze.getStart()),
    renderer(std::move(renderer)),
    controller(std::move(controller)),
    currentMode(GameMode::MainMenu),
    gameRunning(true) {

    maze.generate();
}

void Game::processMainMenuInput(char input) {
    using namespace Constants;

    switch (input) {
    case Controls::MENU_OPTION_1:
        startNewGame();
        break;
    case Controls::MENU_OPTION_2:
        currentMode = GameMode::SettingsMenu;
        break;
    case Controls::MENU_OPTION_3:
        currentMode = GameMode::Exiting;
        gameRunning = false;
        renderer->showGameOver();
        break;
    default:
        renderer->showError("Invalid menu choice");
        controller->waitForKey();
        break;
    }
}

void Game::processSettingsMenuInput(char input) {
    using namespace Constants;

    switch (input) {
    case Controls::MENU_OPTION_1: {
        std::string message = "Enter new maze width (must be odd, minimum ";
        message = message + std::to_string(Constants::Maze::MIN_SIZE);
        message = message + "): ";
        renderer->showMessage(message);

        try {
            std::string inputStr = controller->readString();
            int newWidth = std::stoi(inputStr);
            changeMazeSize(newWidth, settings.getHeight());
            renderer->showMessage("Width changed to " + std::to_string(newWidth));
            controller->waitForKey();
        }
        catch (...) {
            renderer->showError("Invalid width");
            controller->waitForKey();
        }
        break;
    }
    case Controls::MENU_OPTION_2: {
        std::string message = "Enter new maze height (must be odd, minimum ";
        message = message + std::to_string(Constants::Maze::MIN_SIZE);
        message = message + "): ";
        renderer->showMessage(message);

        try {
            std::string inputStr = controller->readString();
            int newHeight = std::stoi(inputStr);
            changeMazeSize(settings.getWidth(), newHeight);
            renderer->showMessage("Height changed to " + std::to_string(newHeight));
            controller->waitForKey();
        }
        catch (...) {
            renderer->showError("Invalid height");
            controller->waitForKey();
        }
        break;
    }
    case Controls::MENU_OPTION_3: {
        renderer->showMessage("Select generator:");
        renderer->showMessage(std::string(1, Controls::MENU_OPTION_1) + ". " + Generators::RECURSIVE_BACKTRACKER);
        renderer->showMessage(std::string(1, Controls::MENU_OPTION_2) + ". " + Generators::PRIMS_ALGORITHM);
        char genChoice = controller->readMenuInput();
        if (genChoice == Controls::MENU_OPTION_1) {
            changeGenerator(Generators::RECURSIVE_BACKTRACKER);
            renderer->showMessage("Generator changed to " + std::string(Generators::RECURSIVE_BACKTRACKER));
        }
        else if (genChoice == Controls::MENU_OPTION_2) {
            changeGenerator(Generators::PRIMS_ALGORITHM);
            renderer->showMessage("Generator changed to " + std::string(Generators::PRIMS_ALGORITHM));
        }
        else {
            renderer->showError("Invalid generator choice");
        }
        controller->waitForKey();
        break;
    }
    case Controls::MENU_OPTION_4:
        currentMode = GameMode::MainMenu;
        break;
    default:
        renderer->showError("Invalid menu choice");
        controller->waitForKey();
        break;
    }
}

void Game::processGameInput(char input) {
    using namespace Constants;

    if (input == Controls::PAUSE || input == Controls::PAUSE_CAPS) {
        currentMode = GameMode::Paused;
    }
    else if (input == Controls::QUIT || input == Controls::QUIT_CAPS) {
        currentMode = GameMode::MainMenu;
    }
    else {
        auto direction = controller->toDirection(input);
        if (direction) {
            player.move(*direction, maze);
            if (player.getPosition() == maze.getExit()) {
                handleWinCondition();
            }
        }
    }
}

void Game::processPauseMenuInput(char input) {
    using namespace Constants;

    switch (input) {
    case Controls::MENU_OPTION_1:
        currentMode = GameMode::Playing;
        break;
    case Controls::MENU_OPTION_2:
        startNewGame();
        break;
    case Controls::MENU_OPTION_3:
        currentMode = GameMode::MainMenu;
        break;
    default:
        renderer->showError("Invalid menu choice");
        controller->waitForKey();
        break;
    }
}

void Game::handleWinCondition() {
    renderer->showWinMessage(player.getMoveCount());
    controller->waitForKey();
    currentMode = GameMode::MainMenu;
}

void Game::startNewGame() {
    applySettings();
    maze.generate();
    player.reset(maze.getStart());
    currentMode = GameMode::Playing;
}

void Game::applySettings() {
    maze.setSize(settings.getWidth(), settings.getHeight());
    maze.setGenerator(settings.createGenerator());
}

void Game::changeMazeSize(int width, int height) {
    using namespace Constants;

    if (isValidMazeSize(width, height)) {
        settings.setWidth(width);
        settings.setHeight(height);
        applySettings();
    }
    else {
        std::string error = "Invalid dimensions. Width and height must be odd numbers between ";
        error += std::to_string(Constants::Maze::MIN_SIZE);
        error += " and ";
        error += std::to_string(Constants::Maze::MAX_SIZE);
        renderer->showError(error);
    }
}

void Game::changeGenerator(const std::string& generatorType) {
    using namespace Constants;

    if (generatorType == Generators::RECURSIVE_BACKTRACKER) {
        settings.setGenerator(std::make_unique<RecursiveBacktrackerGenerator>());
    }
    else if (generatorType == Generators::PRIMS_ALGORITHM) {
        settings.setGenerator(std::make_unique<PrimGenerator>());
    }
    applySettings();
}

void Game::run() {
    while (gameRunning) {
        switch (currentMode) {
        case GameMode::MainMenu: {
            renderer->showMainMenu();
            char mainMenuInput = controller->readMenuInput();
            processMainMenuInput(mainMenuInput);
            break;
        }

        case GameMode::SettingsMenu: {
            renderer->showSettingsMenu(settings.getWidth(), settings.getHeight(),
                settings.getGeneratorName());
            char settingsInput = controller->readMenuInput();
            processSettingsMenuInput(settingsInput);
            break;
        }

        case GameMode::Playing: {
            renderer->renderGame(maze, player);
            char gameInput = controller->readInput();
            processGameInput(gameInput);
            break;
        }

        case GameMode::Paused: {
            renderer->showPauseMenu();
            char pauseInput = controller->readMenuInput();
            processPauseMenuInput(pauseInput);
            break;
        }

        case GameMode::Exiting:
            gameRunning = false;
            break;
        }
    }
}