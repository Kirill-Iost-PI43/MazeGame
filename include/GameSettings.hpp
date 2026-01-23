#pragma once
#include <memory>
#include "IMazeGenerator.hpp"
#include "Constants.hpp"

class GameSettings {
private:
    int width;
    int height;
    std::unique_ptr<IMazeGenerator> generator;
    
public:
    GameSettings();
    GameSettings(int w, int h, std::unique_ptr<IMazeGenerator> gen);
    
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    std::string getGeneratorName() const;
    
    void setWidth(int w);
    void setHeight(int h);
    void setGenerator(std::unique_ptr<IMazeGenerator> gen);
    
    std::unique_ptr<IMazeGenerator> createGenerator() const;
    bool isValid() const;
};