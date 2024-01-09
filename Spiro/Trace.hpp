#ifndef TRACE_HPP
#define TRACE_HPP

#include <vector>
#include <SFML/Graphics.hpp>
#include "Config.hpp"

namespace Spiro {

struct Trace {
    std::vector<sf::Vertex> v;
    std::vector<double> a;
    sf::VertexArray endpoints;
    unsigned int len, ix;
    unsigned char respawn;
    double decay;
    bool looped = false;

    Trace() : endpoints(sf::LineStrip, 2) {};

    void init(const BaseConfig* conf) {
        len = conf->TAIL * conf->FPS * conf->DURATION;
        respawn = conf->RESPAWN * 255;
        if (conf->LIFE == 0) decay = 0;
        else decay = 255.0 / (conf->LIFE * conf->FPS * conf->DURATION);
        sf::Color c(conf->TRACE.r, conf->TRACE.g, conf->TRACE.b, 0);
        v.assign(len, sf::Vertex(sf::Vector2f(), c));
        a.assign(len, 0); ix = 0; looped = false;
    }

    void update(sf::Vector2f tip) {
        for (unsigned int i = 0; i < (looped ? len : ix+1); i++) {
            a[i] = a[i] > decay ? a[i] - decay : respawn;
            v[i].color.a = a[i];
        }
        v[ix].position = tip;
        v[ix].color.a = 255;
        a[ix++] = 255;
        ix %= len;
        if (looped == false && ix == 0) looped = true;
    }

    void draw(sf::RenderWindow* w) {
        if (ix > 0)
            w->draw(&v[0], ix, sf::LineStrip);
        if (looped) {
            if (ix != len-1 && ix != 0) {
                endpoints[0] = v[len-1];
                endpoints[1] = v[0];
                w->draw(endpoints);
            }
            if (ix < len - 1)
                w->draw(&v[ix], len - ix, sf::LineStrip);
        }
    }
};

}

#endif
