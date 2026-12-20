cmake_minimum_required(VERSION 3.16)

project(SkyFlight LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)

add_executable(game
    src/main.cpp
    src/core/Game.cpp
    src/entities/Player.cpp
    src/entities/Obstacle.cpp
    src/Score.cpp
    src/graphics/Renderer.cpp
    src/entities/Coin.cpp
    src/audio/AudioManager.cpp
    src/ui/Button.cpp
)

target_include_directories(game PRIVATE include)

target_link_libraries(game PRIVATE raylib)