#include "Paletka.h"

Paletka::Paletka(float x_in, float y_in, float szer_in, float wys_in, float predkosc_in)
    : x(x_in), y(y_in), szerokosc(szer_in), wysokosc(wys_in), predkosc(predkosc_in) 
{
    shape.setSize({ szerokosc, wysokosc });
    shape.setOrigin({ szerokosc / 2.f, wysokosc / 2.f });
    shape.setPosition({ x, y });
    shape.setFillColor(sf::Color::Green);
}

void Paletka::moveLeft() {
    x -= predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x += predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2.f < 0)
        x = szerokosc / 2.f;
    if (x + szerokosc / 2.f > width)
        x = width - szerokosc / 2.f;
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}