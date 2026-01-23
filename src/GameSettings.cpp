#include "GameSettings.hpp"
#include "RecursiveBacktrackerGenerator.hpp"
#include "PrimGenerator.hpp"
#include <memory>

GameSettings::GameSettings()
    : width(Constants::Maze::DEFAULT_WIDTH),
    height(Constants::Maze::DEFAULT_HEIGHT),
    generator(std::make_unique<RecursiveBacktrackerGenerator>()) {
}

GameSettings::GameSettings(int w, int h, std::unique_ptr<IMazeGenerator> gen)
    : width(w), height(h), generator(std::move(gen)) {
}

std::string GameSettings::getGeneratorName() const {
    return generator ? generator->getName() : Constants::Generators::UNKNOWN;
}

void GameSettings::setWidth(int w) {
    using namespace Constants;
    if (isValidMazeSize(w, height)) {
        width = w;
    }
}

void GameSettings::setHeight(int h) {
    using namespace Constants;
    if (isValidMazeSize(width, h)) {
        height = h;
    }
}

void GameSettings::setGenerator(std::unique_ptr<IMazeGenerator> gen) {
    if (gen) {
        generator = std::move(gen);
    }
}

std::unique_ptr<IMazeGenerator> GameSettings::createGenerator() const {
    if (generator) {
        return generator->clone();
    }
    return std::make_unique<RecursiveBacktrackerGenerator>();
}

bool GameSettings::isValid() const {
    using namespace Constants;
    return width >= Maze::MIN_SIZE &&
        height >= Maze::MIN_SIZE &&
        width <= Maze::MAX_SIZE &&
        height <= Maze::MAX_SIZE &&
        (width % 2) == 1 &&
        (height % 2) == 1 &&
        generator != nullptr;
}