#pragma once
#include <string>

class Maze;
class Player;
class Coordinate;

class IRenderer {
public:
    virtual ~IRenderer() = default;
    
    virtual void clear() const = 0;
    virtual void renderGame(const Maze& maze, const Player& player) const = 0;
    virtual void showMessage(const std::string& message) const = 0;
    virtual void showError(const std::string& error) const = 0;
    virtual void showWinMessage(int steps) const = 0;
    virtual void showGameOver() const = 0;
    virtual void showMainMenu() const = 0;
    virtual void showSettingsMenu(int currentWidth, int currentHeight, const std::string& currentGenerator) const = 0;
    virtual void showPauseMenu() const = 0;
    virtual void newLine() const = 0;
};