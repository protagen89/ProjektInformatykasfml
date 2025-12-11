#include "GameState.h"
#include <SFML/Graphics.hpp>
#include <fstream>

void GameStatus::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki) {
   
}

bool GameStatus::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    file << "zapisuj�\n";
    file.close();
    return true;
}