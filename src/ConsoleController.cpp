#include "ConsoleController.hpp"
#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <cstdio>
#endif
#include <iostream>

char ConsoleController::readInput() const {
#ifdef _WIN32
    return static_cast<char>(_getch());
#else
    struct termios old_termios, new_termios;
    char ch;

    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
    ch = static_cast<char>(getchar());
    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);
    return ch;
#endif
}

std::optional<Direction> ConsoleController::toDirection(char c) const {
    using namespace Constants;
    
    switch (c) {
        case Controls::MOVE_UP:
        case Controls::MOVE_UP_CAPS:
            return Direction::Up;
        case Controls::MOVE_DOWN:
        case Controls::MOVE_DOWN_CAPS:
            return Direction::Down;
        case Controls::MOVE_LEFT:
        case Controls::MOVE_LEFT_CAPS:
            return Direction::Left;
        case Controls::MOVE_RIGHT:
        case Controls::MOVE_RIGHT_CAPS:
            return Direction::Right;
        default:
            return std::nullopt;
    }
}

char ConsoleController::readMenuInput() const {
    return readInput();
}

std::string ConsoleController::readString() const {
    std::string input;
    std::getline(std::cin, input);
    return input;
}

void ConsoleController::clearInputBuffer() const {
#ifdef _WIN32
    while (_kbhit()) _getch();
#else
    tcflush(STDIN_FILENO, TCIFLUSH);
#endif
}

void ConsoleController::waitForKey() const {
    readInput();
}