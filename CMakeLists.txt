cmake_minimum_required(VERSION 3.10)
project(run_for_love11)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optionnel : organiser les sorties
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(SFML 2.6 REQUIRED COMPONENTS graphics window system)

# Votre dossier include perso (pas nécessaire pour SFML)
include_directories(include)

add_executable(game
    src/main.cpp
    src/AssetLoader.cpp
    src/Player.cpp
    src/Obstacle.cpp
    src/Coin.cpp
    src/HUD.cpp
    src/Game.cpp
)

# Lier les cibles officielles SFML
target_link_libraries(game
    SFML::Graphics
    SFML::Window
    SFML::System
)