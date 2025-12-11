#pragma once
#include <SFML/Graphics.hpp> 
#include <vector>
#include <fstream>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER
};

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update(sf::Time dt);
    void render();
    
    void resetRound();
    void resetGame();
    
    void handleMenuInput(sf::Keyboard::Key key);
    void saveGame();
    void loadGame();

private:
    sf::RenderWindow m_window;
    sf::Clock m_clock;
    
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    int m_lives;
    int m_score; 
    GameState m_state;

    sf::Font m_font;
    sf::Text m_textLives;
    sf::Text m_textScore; 
    sf::Text m_textGameOver;

    std::vector<sf::Text> m_menuOptions;
    int m_selectedOptionIndex;
};