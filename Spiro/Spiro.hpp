#ifndef SPIRO_HPP
#define SPIRO_HPP

#include <iostream>
#include <cmath>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Params.hpp"
#include "Trace.hpp"

namespace Spiro {

class Spiro {
    static double T;
    static Trace trace;

    sf::CircleShape circle;
    sf::Vertex line[2];
    sf::Vector2f tip, pos;
    ParStruct par;
    Spiro* child = NULL;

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
Trace Spiro::trace;

// Window sz should be incorporated into Spiro to fit total Spiro into screen

/////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS
/////////////////////////////////////////////////////////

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
    else trace.init();
}

void Spiro::update(bool t) {
    if (t) T += Params::DT;
    setRotation(T);
    if (child) {
        child->setPosition(tip);
        child->update(false);
    } else {
        trace.update(tip);
    }
}

void Spiro::draw(sf::RenderWindow *w) {
    w->draw(circle);
    w->draw(line, 2, sf::Lines);

    if (child)
        child->draw(w);
    else
        trace.draw(w);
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

/////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS
/////////////////////////////////////////////////////////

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

}

#endif
