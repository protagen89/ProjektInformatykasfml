#pragma once
#include <SFML/Graphics.hpp> 
#include "Paletka.h"

class Pilka
{
public:
    Pilka(float x_in, float y_in, float vx_in, float vy_in, float r_in);
    
    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    void draw(sf::RenderTarget& target);
    
    float getX() const { return x; };
    float getY() const { return y; };
    float getRadius() const { return radius; };

private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;
};