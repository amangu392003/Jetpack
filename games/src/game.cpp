#include "../include/game.hpp"
#include <iostream>
#include <fstream>

Game::Game() {}

Game::~Game() {}

void Game::loadMap(const std::string& map_filename) {
    std::ifstream map_file(map_filename);
    if (map_file.is_open()) {
        std::getline(map_file, current_map, '\0');
        map_file.close();
    }
}

void Game::startGame() {
    std::cout << "Game started!" << std::endl;
}

void Game::endGame() {
    std::cout << "Game ended!" << std::endl;
}
