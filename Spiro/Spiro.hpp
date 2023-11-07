#ifndef SPIRO_HPP
#define SPIRO_HPP

#include <iostream>
#include <cmath>
#include <SFML/Graphics.hpp>

namespace Spiro {

struct Params {
    float r, a, f; // radius, angle, frequency
    sf::Color c;
};

typedef Params (*ParGenerate)(unsigned char);
typedef Params (*ParDerive)(unsigned char, const Params);

class Spiro {
    sf::CircleShape circle;
    sf::Vertex line[2];
    sf::Vector2f pos, tip;
    Params par;
    Spiro *child = NULL;
    sf::VertexArray *pen = NULL;

    void init(const sf::Vector2f, const Params);

public:
    Spiro(const sf::Vector2f, unsigned char, const Params);
    Spiro(const sf::Vector2f, unsigned char, const ParGenerate);
    Spiro(const sf::Vector2f, unsigned char, const ParDerive, const Params);
    Spiro(const sf::Vector2f, unsigned char, const Params[]);

    sf::Vector2f getPosition() {return pos;}
    sf::Vector2f getTipPosition() {return pos + tip;}
    Params getParams() {return par;}
    Spiro *getChild() {return child;}

    void setPosition(sf::Vector2f);
    void setRotation(float);

    void update(float);
    void draw(sf::RenderWindow*);
};

Spiro::Spiro(const sf::Vector2f po, unsigned char ch, const Params pa) {
    init(po, pa);
    if (ch > 0)
        child = new Spiro(tip, ch-1, pa);
}

Spiro::Spiro(const sf::Vector2f po, unsigned char ch, const ParGenerate paf) {
    init(po, paf(ch));
    if (ch > 0)
        child = new Spiro(tip, ch-1, paf);
}

Spiro::Spiro(const sf::Vector2f po, unsigned char ch, const ParDerive paf, const Params pa) {
    init(po, pa);
    if (ch > 0)
        child = new Spiro(tip, ch-1, paf, paf(ch-1, pa));
}

Spiro::Spiro(const sf::Vector2f po, unsigned char ch, const Params pa[]) {
    init(po, pa[0]);
    if (ch > 0)
        child = new Spiro(tip, ch-1, &pa[1]);
}

void Spiro::init(const sf::Vector2f po, const Params pa) {
    par = pa;
    setPosition(po);
    setRotation(par.a);
    circle.setRadius(par.r);
    circle.setOutlineColor(par.c);
    circle.setOrigin(sf::Vector2f(par.r, par.r));
    circle.setFillColor(sf::Color::Transparent);
    circle.setOutlineThickness(1);
    //circle.setPointCount(30);
    line[0].color = par.c;
    line[1].color = par.c;
    if (!child)
        pen = new sf::VertexArray(sf::LineStrip, 0);
}

void Spiro::setPosition(sf::Vector2f po) {
    pos = po;
    circle.setPosition(po);
    line[0].position = po;
}

void Spiro::setRotation(float t) {
    tip.x = pos.x + par.r * cos(par.f * t + par.a);
    tip.y = pos.y - par.r * sin(par.f * t + par.a);
    line[1].position = tip;
}

void Spiro::update(float t) {
    setRotation(t);
    if (child) {
        child->setPosition(tip);
        child->update(t);
    } else if (t < 6.5) { // top after 2 pi (full round)
        pen->append(sf::Vertex(tip, sf::Color::White));
    }
}

void Spiro::draw(sf::RenderWindow *w) {
    w->draw(circle);
    w->draw(line, 2, sf::Lines);
    if (child)
        child->draw(w);
    else
        w->draw(*pen);
}

}

#endif
