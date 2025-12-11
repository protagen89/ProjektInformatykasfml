#include "Game.h"
#include <SFML/Graphics.hpp> 
#include <optional> 
#include <iostream>
#include <fstream>

Game::Game()
    : m_window(sf::VideoMode({800, 600}), "Arkanoid"),
      m_paletka(400.f, 550.f, 100.f, 20.f, 6.f),
      m_pilka(400.f, 400.f, 4.f, 4.f, 8.f),
      m_lives(3),
      m_score(0), 
      m_state(GameState::MENU),
      m_textLives(m_font),
      m_textScore(m_font),
      m_textGameOver(m_font),
      m_selectedOptionIndex(0)
{
    m_window.setFramerateLimit(60);

    
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float SZEROKOSC = 800.f;
    const float ROZMIAR_BLOKU_X = (SZEROKOSC - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

    
    if (!m_font.openFromFile("arial.ttf")) {
        if (!m_font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
             std::cerr << "Nie udalo sie zaladowac czcionki!" << std::endl;
        }
    }

  
    m_textLives.setCharacterSize(20);
    m_textLives.setFillColor(sf::Color::White);
    m_textLives.setPosition({10.f, 570.f});

    
    m_textScore.setCharacterSize(20);
    m_textScore.setFillColor(sf::Color::Yellow);
    m_textScore.setPosition({10.f, 10.f});
    m_textScore.setString("Punkty: 0");

    m_textGameOver.setString("GAME OVER (Space to Menu)");
    m_textGameOver.setCharacterSize(40);
    m_textGameOver.setFillColor(sf::Color::Red);
    sf::FloatRect tr = m_textGameOver.getLocalBounds();
    m_textGameOver.setOrigin({tr.size.x / 2.0f, tr.size.y / 2.0f});
    m_textGameOver.setPosition({400.f, 300.f});

    
    std::vector<std::string> options = {"NOWA GRA", "WCZYTAJ GRE", "WYJSCIE"};
    for (size_t i = 0; i < options.size(); ++i) {
        sf::Text text(m_font);
        text.setString(options[i]);
        text.setCharacterSize(30);
        text.setPosition({300.f, 200.f + i * 50.f});
        m_menuOptions.push_back(text);
    }
}

void Game::run()
{
    while (m_window.isOpen())
    {
        processEvents();
        if (m_state == GameState::PLAYING) {
            sf::Time dt = m_clock.restart();
            update(dt);
        }
        render();
    }
}

void Game::processEvents()
{
    while (const std::optional event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            m_window.close();
        
        if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>())
        {
            if (m_state == GameState::MENU) 
            {
                handleMenuInput(keyEvent->code);
            }
            else if (m_state == GameState::GAME_OVER)
            {
                if (keyEvent->code == sf::Keyboard::Key::Space) {
                    m_state = GameState::MENU;
                }
            }
            else if (m_state == GameState::PLAYING)
            {
                if (keyEvent->code == sf::Keyboard::Key::S) {
                    saveGame();
                    std::cout << "Zapisano gre!" << std::endl;
                }
                if (keyEvent->code == sf::Keyboard::Key::Escape) {
                    m_state = GameState::MENU;
                }
            }
        }
    }
}

void Game::handleMenuInput(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Up) {
        if (m_selectedOptionIndex > 0) m_selectedOptionIndex--;
    }
    else if (key == sf::Keyboard::Key::Down) {
        if (m_selectedOptionIndex < (int)m_menuOptions.size() - 1) m_selectedOptionIndex++;
    }
    else if (key == sf::Keyboard::Key::Enter) {
        if (m_selectedOptionIndex == 0) { 
            resetGame();
            m_state = GameState::PLAYING;
        }
        else if (m_selectedOptionIndex == 1) { 
            loadGame();
            m_state = GameState::PLAYING;
        }
        else if (m_selectedOptionIndex == 2) { 
            m_window.close();
        }
    }
}

void Game::update(sf::Time dt)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        m_paletka.moveLeft();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        m_paletka.moveRight();

    m_paletka.clampToBounds(m_window.getSize().x);

    m_pilka.move();
    m_pilka.collideWalls(m_window.getSize().x, m_window.getSize().y);
    m_pilka.collidePaddle(m_paletka);

    for (auto& block : m_bloki)
    {
        if (!block.isDestroyed())
        {
            sf::FloatRect bounds = block.getGlobalBounds();
            sf::Vector2f ballPos = {m_pilka.getX(), m_pilka.getY()};
            
            if (bounds.contains(ballPos)) 
            {
                m_pilka.bounceY();
                block.trafienie();
                
                
                m_score += 10;
            }
        }
    }

    if (m_pilka.getY() - m_pilka.getRadius() > m_window.getSize().y)
    {
        m_lives--;
        if (m_lives > 0) {
            resetRound();
        } else {
            m_state = GameState::GAME_OVER;
        }
    }
    
   
    m_textLives.setString("Zycia: " + std::to_string(m_lives) + " | [S] Zapisz | [ESC] Menu");
    m_textScore.setString("Punkty: " + std::to_string(m_score)); 
}

void Game::render()
{
    m_window.clear();

    if (m_state == GameState::MENU)
    {
        for (size_t i = 0; i < m_menuOptions.size(); ++i) {
            if ((int)i == m_selectedOptionIndex)
                m_menuOptions[i].setFillColor(sf::Color::Red);
            else
                m_menuOptions[i].setFillColor(sf::Color::White);
            
            m_window.draw(m_menuOptions[i]);
        }
    }
    else if (m_state == GameState::PLAYING)
    {
        for (const auto& block : m_bloki)
            block.draw(m_window);

        m_paletka.draw(m_window);
        m_pilka.draw(m_window);
        m_window.draw(m_textLives);
        m_window.draw(m_textScore); 
    }
    else if (m_state == GameState::GAME_OVER)
    {
        m_window.draw(m_textGameOver);
        
        
        sf::Text finalScore = m_textScore;
        finalScore.setCharacterSize(30);
        finalScore.setPosition({350.f, 400.f});
        m_window.draw(finalScore);
    }

    m_window.display();
}

void Game::resetRound()
{
    m_pilka = Pilka(400.f, 400.f, 4.f, 4.f, 8.f);
}

void Game::resetGame()
{
    m_lives = 3;
    m_score = 0; 
    resetRound();
    
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    int index = 0;
    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            if (index < m_bloki.size()) {
                int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
                m_bloki[index].setHP(L);
            }
            index++;
        }
    }
}

void Game::saveGame()
{
    std::ofstream file("zapis.txt");
    if (file.is_open())
    {
        file << m_lives << "\n";
        file << m_score << "\n"; 
        file << m_pilka.getX() << " " << m_pilka.getY() << "\n";
        for (const auto& block : m_bloki) {
            file << block.getHP() << " ";
        }
        file << "\n";
        file.close();
    }
}

void Game::loadGame()
{
    std::ifstream file("zapis.txt");
    if (file.is_open())
    {
        file >> m_lives;
        file >> m_score; 
        
        float bx, by;
        file >> bx >> by;
        m_pilka = Pilka(bx, by, 4.f, 4.f, 8.f);
        
        int hp;
        for (auto& block : m_bloki) {
            if (file >> hp) {
                block.setHP(hp);
            }
        }
        file.close();
        std::cout << "Wczytano gre!" << std::endl;
    }
    else
    {
        std::cout << "Brak pliku zapisu!" << std::endl;
    }
}