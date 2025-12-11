#pragma once
#include <vector>
#include <SFML/Graphics.hpp>

#include "Paletka.h" 
#include "Pilka.h"
#include "Stone.h"
#include <fstream>

struct BlockData {
    float x, y;
    int hp;
};

class GameStatus {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki);
    bool saveToFile(const std::string& filename);
    
    const sf::Vector2f& GetpaddlePosition() const { return paddlePosition; }
    const sf::Vector2f& GetballPosition() const { return ballPosition; }
    const sf::Vector2f& GetballVelocity() const { return ballVelocity; }
    const std::vector<BlockData>& Getblocks() const { return blocks; }
};