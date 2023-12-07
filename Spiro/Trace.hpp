#ifndef TRACE_HPP
#define TRACE_HPP

#include <vector>
#include <SFML/Graphics.hpp>
#include "Params.hpp"
#include <iostream>

namespace Spiro {

struct Trace {
    std::vector<double> a;
    std::vector<sf::Vertex> v;
    sf::VertexArray endpoints;
    unsigned int ix = 0;
    bool looped = false;
    sf::Color c;

    Trace() : endpoints(sf::LineStrip, 2), c(255, 255, 255) {};

    void init() {
        v.assign(Params::TAIL, sf::Vertex());
        a.assign(Params::TAIL, 0);
    }

    void update(sf::Vector2f tip) {
        for (int i = 0; i < (looped ? Params::TAIL : ix+1); i++) {
            a[i] = a[i] > Params::DECAY ? a[i] - Params::DECAY : 0;
            v[i].color.a = a[i];
        }
        v[ix].position = tip;
        v[ix].color.a = 255;
        a[ix++] = 255;
        ix %= Params::TAIL;
        if (looped == false && ix == 0) looped = true;
    }

    void draw(sf::RenderWindow* w) {
        if (ix > 0)
            w->draw(&v[0], ix, sf::LineStrip);
        if (looped) {
            if (ix != (Params::TAIL-1) && ix != 0) {
                endpoints[0] = v[Params::TAIL-1];
                endpoints[1] = v[0];
                w->draw(endpoints);
            }
            if (ix < Params::TAIL-1)
                w->draw(&v[ix], Params::TAIL - ix, sf::LineStrip);
        }
    }
};

}

#endif
