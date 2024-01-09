#ifndef SPIRO_UTILS_HPP
#define SPIRO_UTILS_HPP

#include <iostream>
#include <SFML/Graphics.hpp>

namespace Spiro {

const double TAU = 6.28318531;

void error(std::string err) { std::cerr << err << std::endl; exit(0); }

sf::Color random_hue() {
    int rgb[] = {0, 255, std::rand() % 256}, order = std::rand() % 3, r, g, b;
    if (std::rand() > (RAND_MAX / 0.5)) {
        r = rgb[(order + 0) % 3];
        g = rgb[(order + 1) % 3];
        b = rgb[(order + 2) % 3];
    } else {
        r = rgb[(order + 0) % 3];
        g = rgb[(order + 2) % 3];
        b = rgb[(order + 1) % 3];
    }
    return sf::Color(r, g, b);
}

sf::Color read_color(std::ifstream& F) {
    unsigned int cr, cg, cb;
    F >> cr >> cg >> cb;
    return sf::Color(cr, cg, cb);
}

}

#endif
