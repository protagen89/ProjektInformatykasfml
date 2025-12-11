#include "Pilka.h"
#include <cmath> 

Pilka::Pilka(float x_in, float y_in, float vx_in, float vy_in, float r_in)
    : x(x_in), y(y_in), vx(vx_in), vy(vy_in), radius(r_in) 
{
    shape.setRadius(radius);
    shape.setOrigin({ radius, radius }); 
    shape.setPosition({ x, y });
    shape.setFillColor(sf::Color::White);
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width, float height) {
    
    if (x - radius <= 0 && vx < 0) bounceX();
    if (x + radius >= width && vx > 0) bounceX();
    
   
    if (y - radius <= 0 && vy < 0) bounceY();
    
    
}

bool Pilka::collidePaddle(const Paletka& p) {
    float pX = p.getX();
    float pY = p.getY();
    float pW = p.getSzerokosc();
    float pH = p.getWysokosc();

   
    bool conditionX = (x >= pX - pW / 2.f) && (x <= pX + pW / 2.f);
    
    
    bool conditionY = (y + radius >= pY - pH / 2.f) && (y - radius < pY - pH / 2.f);

    if (conditionX && conditionY)
    {
       
        if (vy > 0) 
        {
            vy = -std::abs(vy);
            
            y = pY - pH / 2.f - radius - 1.f;
            shape.setPosition({x, y});
            return true;
        }
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target) { 
    target.draw(shape); 
}