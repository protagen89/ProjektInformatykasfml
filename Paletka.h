#pragma once
#include <SFML/Graphics.hpp> 

class Paletka
{
public:
    Paletka(float x_in, float y_in, float szer_in, float wys_in, float predkosc_in);
    
    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void draw(sf::RenderTarget& target);
    
    
    float getX() const { return x; };
    float getY() const { return y; };
    float getSzerokosc() const { return szerokosc; };
    float getWysokosc() const { return wysokosc; };

private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;
};