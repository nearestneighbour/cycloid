#ifndef SPIRO_HPP
#define SPIRO_HPP

#include <iostream>
#include <cmath>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Params.hpp"
#include "LCM.hpp"

namespace Spiro {

unsigned char DECAY = 1;

class Spiro {
    sf::CircleShape circle;
    sf::Vertex line[2];
    sf::Vector2f pos, tip;
    Params par;
    Spiro *child = NULL;

    // For last child only
    std::vector<sf::Vertex> pen;
    sf::VertexArray pp;
    unsigned char penix = 0;
    bool looped = false;

    void init(const sf::Vector2f, const Params);

public:
    Spiro(const sf::Vector2f, unsigned char, const Params);
    Spiro(const sf::Vector2f, unsigned char, const ParGenerate);
    Spiro(const sf::Vector2f, unsigned char, const ParDerive, const Params);
    Spiro(const sf::Vector2f, unsigned char, const Params[]);
    ~Spiro() {delete child;}

    sf::Vector2f getPosition() {return pos;}
    Params getParams() {return par;}
    Spiro *getChild() {return child;}

    void setPosition(sf::Vector2f);
    void setRotation(float);

    void update(float);
    void draw(sf::RenderWindow*);
    double getPeriod();
};

// PUBLIC MEMBERS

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
        pen.assign(256, sf::Vertex(sf::Vector2f(), sf::Color::White));
        pp.setPrimitiveType(sf::Lines); pp.resize(2);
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
    } else {
        for (int i = 0; i < (looped ? 256 : penix+1); i++)
            pen[i].color.a -= DECAY;
        pen[(penix) % 256].position = tip;
        pen[(penix++) % 256].color.a = 255;
        if (penix == 0) {looped = true;}
    }
}

void Spiro::draw(sf::RenderWindow *w) {
    w->draw(circle);
    w->draw(line, 2, sf::Lines);
    if (child)
        child->draw(w);
    else
        if (penix > 0)
            w->draw(&pen[0], penix, sf::LineStrip);
        if (looped) {
            if (penix != 255 && penix != 0) {
                pp[0] = pen[255]; pp[1] = pen[0];
                w->draw(pp);
            }
            if (penix < 255)
                w->draw(&pen[penix], 256 - penix, sf::LineStrip);
        }
}

double Spiro::getPeriod() {
    if (child)
        return lcm(par.f, child->getPeriod());
    return par.f;
}

// CONSTRUCTOR DEFINITIONS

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

}

#endif
