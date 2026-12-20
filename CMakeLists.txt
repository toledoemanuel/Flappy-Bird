cmake_minimum_required(VERSION 3.16)

project(SkyFlight LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)

add_executable(game
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Obstacle.cpp
    src/Score.cpp
    src/Renderer.cpp
    src/Coin.cpp
    src/AudioManager.cpp
    src/Button.cpp
)

target_include_directories(game PRIVATE include)

target_link_libraries(game PRIVATE raylib)