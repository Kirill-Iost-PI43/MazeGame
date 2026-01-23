cmake_minimum_required(VERSION 3.20)
project(MazeGame)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/ConsoleController.cpp
    src/ConsoleRenderer.cpp
    src/BaseMazeGenerator.cpp
    src/RecursiveBacktrackerGenerator.cpp
    src/PrimGenerator.cpp
    src/GameSettings.cpp
    src/Game.cpp
    src/Coordinate.cpp
    src/GameObject.cpp
    src/Cell.cpp
    src/Player.cpp
    src/Maze.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE include)

if(WIN32)
    target_compile_definitions(${PROJECT_NAME} PRIVATE 
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX)
    target_link_libraries(${PROJECT_NAME} PRIVATE kernel32.lib user32.lib)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()