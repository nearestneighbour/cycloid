#ifndef SPIRO_HPP
#define SPIRO_HPP

#include <iostream>
#include <cmath>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Config.hpp"
#include "LoadConfig.hpp"
#include "Trace.hpp"

namespace Spiro {

class Spiro {
    static const Config* CONF;
    static double T, PERIODICITY;
    static Trace trace;

    sf::CircleShape circle;
    sf::Vertex line[2];
    sf::Vector2f pos, tip;
    Params par;
    Spiro* child = NULL;

    Spiro(const Config*, const unsigned char, const sf::Vector2f);
    void setPosition(sf::Vector2f);
    void setRotation(float);
    void normalize();

public:
    Spiro(const Config* c) : Spiro(c, 0, sf::Vector2f(c->WINSZ/2.0, c->WINSZ/2.0)) {};
    ~Spiro() {delete child;}

    void update(bool = true);
    void draw(sf::RenderWindow*);
    double getPeriodicity() { return PERIODICITY; };
};

const Config* Spiro::CONF;
double Spiro::T = 0, Spiro::PERIODICITY;
Trace Spiro::trace;

/////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS
/////////////////////////////////////////////////////////

Spiro::Spiro(const Config* conf, unsigned char ix, const sf::Vector2f po): par(conf->PF(ix)) {
    setPosition(po);
    setRotation(par.a);
    circle.setOutlineColor(par.c);
    circle.setFillColor(sf::Color::Transparent);
    circle.setOutlineThickness(1);
    //circle.setPointCount(30); // should be proportional to r
    line[0].color = par.c;
    line[1].color = par.c;
    if (conf->DEPTH > ix+1) child = new Spiro(conf, ix + 1, tip);
    else trace.init(conf);
    if (ix == 0) { T = 0; CONF = conf; normalize(); }
}

void Spiro::update(bool t) {
    if (t) T += 1.0 / (CONF->FPS * CONF->DURATION);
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
    if (child) child->draw(w);
    else trace.draw(w);
}



/////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS
/////////////////////////////////////////////////////////

int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}
//int gcd(int a, int... b) { return gcd(a, gcd(b...)); }
//int lcm(int a, int b) { return a * b / gcd(a, b)); }
//int lcm(int a, int... b) { return lcm(a, lcm(b...)); }

void Spiro::normalize() {
    Spiro* ch = this;
    int i = 0, decs = 4;
    double freq[CONF->DEPTH], rad[CONF->DEPTH];

    // Store child data in vectors, calculate decs
    while (ch) {
        freq[i] = std::round(ch->par.f * std::pow(10, decs));
        rad[i] = ch->par.r;
        ch = ch->child; i++;
    }

    // Find first nonzero freq
    unsigned int ix = 0;
    while(freq[ix] == 0 && ix < CONF->DEPTH) ix++;
    if (ix == CONF->DEPTH) { std::cerr << "All freqs are zero"; exit(0); }

    // Calculate GCD
    unsigned long long itmp1 = std::abs(freq[ix]), itmp2;
    for (int i=ix+1; i<CONF->DEPTH; i++) {
        if (freq[i] != 0) {
            itmp2 = std::abs(freq[i]);
            itmp1 = gcd(itmp1, itmp2);
        }
    }
    double fgcd = itmp1 * std::pow(10, -decs);

    // Calculate minimum frequency, sum of radii
    double minf = freq[ix], rsum = 0;
    for (int i=0; i<CONF->DEPTH; i++) {
        freq[i] *= std::pow(10, -decs);
        if (freq[i] != 0)
            minf = (std::abs(freq[i]) < minf) ? std::abs(freq[i]) : minf;
        rsum += rad[i];
    }

    // Assign normalized frequencies and radii, calculate periodicity
    ch = this; i = 0;
    while (ch) {
        ch->par.r = rad[i] * (CONF->WINSZ/2.0) / rsum;
        ch->par.f = freq[i] / minf;
        ch->circle.setRadius(ch->par.r);
        ch->circle.setOrigin(sf::Vector2f(ch->par.r, ch->par.r));
        ch = ch->child; i++;
    }
    PERIODICITY = minf / fgcd;
}

void Spiro::setPosition(sf::Vector2f po) {
    pos = po;
    circle.setPosition(po);
    line[0].position = po;
}

void Spiro::setRotation(float t) {
    tip.x = pos.x + par.r * std::cos(TAU * PERIODICITY * (par.f * t + par.a));
    tip.y = pos.y - par.r * std::sin(TAU * PERIODICITY * (par.f * t + par.a));
    line[1].position = tip;
}

}

#endif
