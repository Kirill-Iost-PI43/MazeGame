#pragma once
#include "IRenderer.hpp"
#include <vector>
#include <string>
#include <memory>

class Maze;
class Player;

class ConsoleRenderer : public IRenderer {
public:
    ConsoleRenderer() = default;
    ~ConsoleRenderer() override = default;
    
    void clear() const override;
    void renderGame(const Maze& maze, const Player& player) const override;
    void showMessage(const std::string& message) const override;
    void showError(const std::string& error) const override;
    void showWinMessage(int steps) const override;
    void showGameOver() const override;
    void showMainMenu() const override;
    void showSettingsMenu(int currentWidth, int currentHeight, 
                         const std::string& currentGenerator) const override;
    void showPauseMenu() const override;
    void newLine() const override;

private:
    void drawMaze(const Maze& maze, const Player& player) const;
    void printAsciiText(const std::vector<std::string>& asciiArt) const;
};