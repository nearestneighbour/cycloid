#ifndef SPIRO_HPP
#define SPIRO_HPP

#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>

namespace Spiro {

struct CircleProp {
    float r, a, f; // radius, angle, frequency
    sf::Color c;
};

typedef CircleProp (*CPFunc)(unsigned char, const CircleProp);

class Spiro {
    float rad, phi, freq;
    sf::Vector2f pos, pos1;
    sf::CircleShape circle;
    sf::Vertex line[2];
    Spiro *child;

    void init(const sf::Vector2f, const CircleProp);

public:
    Spiro(const sf::Vector2f, unsigned char, const CircleProp);
    Spiro(const sf::Vector2f, unsigned char, const CircleProp, const CPFunc);
    Spiro(const sf::Vector2f, unsigned char, const CircleProp[]);

    Spiro *getChild() {return child;}
    float getRadius() {return rad;}
    sf::Vector2f getPosition() {return pos;}
    sf::CircleShape getCircle() {return circle;}

    void setPosition(sf::Vector2f);
    void setRotation(float, bool = true);

    void update(float);
    void draw(sf::RenderWindow*);
};

Spiro::Spiro(const sf::Vector2f p, unsigned char nc, const CircleProp cp) {
    init(p, cp);
    if (nc > 0)
        child = new Spiro(pos + pos1, nc-1, cp);
    else
        child = NULL;
}

Spiro::Spiro(const sf::Vector2f p, unsigned char nc, const CircleProp cp, const CPFunc cpf) {
    init(p, cp);
    if (nc > 0)
        child = new Spiro(pos + pos1, nc-1, cpf(nc-1, cp), cpf); // nc vs nc-1
    else
        child = NULL;
}

Spiro::Spiro(const sf::Vector2f p, unsigned char nc, const CircleProp cp[]) {
    init(p, cp[0]);
    if (nc > 0)
        child = new Spiro(pos + pos1, nc-1, &cp[1]);
    else
        child = NULL;
}

void Spiro::init(const sf::Vector2f p, const CircleProp cp) {
    rad = cp.r;
    phi = cp.a;
    freq = cp.f;
    setPosition(p);
    setRotation(cp.a, false);
    circle.setRadius(cp.r);
    circle.setOutlineColor(cp.c);
    circle.setOrigin(sf::Vector2f(cp.r, cp.r));
    circle.setFillColor(sf::Color::Transparent);
    circle.setOutlineThickness(1);
    //circle.setPointCount(30);
    line[0] = sf::Vertex(pos, cp.c);
    line[1] = sf::Vertex(pos + pos1, cp.c);
}

void Spiro::setPosition(sf::Vector2f p) {
    pos = p;
    circle.setPosition(p);
    line[0].position = p;
}

void Spiro::setRotation(float t, bool ch) {
    pos1.x = rad * cos(freq * t + phi);
    pos1.y = -rad * sin(freq * t + phi);
    line[1].position = pos + pos1;
    if (ch && child)
        child->setPosition(pos + pos1);
}

void Spiro::update(float t) {
    setRotation(t);
    if (child)
        child->update(t);
}

void Spiro::draw(sf::RenderWindow *w) {
    w->draw(circle);
    w->draw(line, 2, sf::Lines);
    if (child)
        child->draw(w);
}

}

#endif
