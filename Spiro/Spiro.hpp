#ifndef SPIRO_HPP
#define SPIRO_HPP

#include <iostream>
#include <cmath>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Params.hpp"

namespace Spiro {

class Spiro {
    //static struct {} pen; for future reference
    static double T;
    sf::CircleShape circle;
    sf::Vertex line[2];
    sf::Vector2f tip, pos;
    ParStruct par;
    Spiro* child = NULL;

    // For last child only -- move to struct? e.g. Struccie *pen = NULL;
    std::vector<double> alpha;
    std::vector<sf::Vertex> pen;
    sf::VertexArray pp;
    unsigned int penix = 0;
    bool looped = false;

    Spiro(const sf::Vector2f, Params&, unsigned char);
    void setPosition(sf::Vector2f);
    void setRotation(float);

public:
    Spiro(const sf::Vector2f po, Params pa) : Spiro::Spiro(po, pa, 0) {}; // change pos to dep on winsize
    ~Spiro() {delete child;}

    void update(bool = true);
    void draw(sf::RenderWindow*);
    double getPeriod();
    //Spiro* getTip() // change to return struct
};

double Spiro::T = 0;

// Window sz should be incorporated into Spiro to fit total Spiro into screen

Spiro::Spiro(const sf::Vector2f po, Params& pa, unsigned char ix): pos(po), par(pa(ix)) {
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
    if (Params::DEPTH > ix+1) child = new Spiro(tip, pa, ix + 1);
    if (!child) {
        pen.assign(Params::TAIL, sf::Vertex(sf::Vector2f(), sf::Color::White));
        pp.setPrimitiveType(sf::Lines); pp.resize(2);
        alpha.assign(Params::TAIL, 0);
    }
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

void Spiro::update(bool t) {
    if (t) T += Params::DT;
    setRotation(T);
    if (child) {
        child->setPosition(tip);
        child->update(false);
    } else {
        for (int i = 0; i < (looped ? Params::TAIL : penix+1); i++) {
            alpha[i] = (alpha[i] > Params::DECAY) ? (alpha[i] - Params::DECAY) : 0;
            pen[i].color.a = alpha[i];
        }
        pen[penix].position = tip;
        alpha[penix] = 255;
        pen[penix++].color.a = 255;
        penix %= Params::TAIL;
        if (looped == false && penix == 0) looped = true;
    }
}

/*void Spiro::update() {
    T += Params::DT;
    setRotation(T);
    Spiro* ch = child;
    while (ch) {
        ch->setPosition(tip);
        ch = ch->child;
        if (!ch) {
            ch->drawtipo();
        }
    }
}*/

void Spiro::draw(sf::RenderWindow *w) {
    w->draw(circle);
    w->draw(line, 2, sf::Lines);
    if (child) {
        child->draw(w);
    } else {
        if (penix > 0)
            w->draw(&pen[0], penix, sf::LineStrip);
        if (looped) {
            if (penix != (Params::TAIL-1) && penix != 0) {
                pp[0] = pen[Params::TAIL-1]; pp[1] = pen[0];
                w->draw(pp);
            }
            if (penix < Params::TAIL-1)
                w->draw(&pen[penix], Params::TAIL - penix, sf::LineStrip);
        }
    }
}

unsigned int gcd(unsigned int a, unsigned int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

double Spiro::getPeriod() {
    if (child) {
        double p = child->getPeriod();
        return 1.0 / (p * par.f / gcd(par.f, p));
    }
    return (1.0 / par.f);
}

}

#endif
