#ifndef SPIRO_PARAMS_HPP
#define SPIRO_PARAMS_HPP

#include <cstdlib>
#include <cmath>
#include <SFML/Graphics.hpp>

#define PI 3.14159265

namespace Spiro {

struct Params {
    double r, a, f; // radius, angle, frequency
    sf::Color c;
};

typedef Params (*ParGenerate)(unsigned char);
typedef Params (*ParDerive)(unsigned char, const Params);

// PREDEFINED CONFIGURATIONS

ParGenerate RandomDiscrete = [](unsigned char ch) {
    Params p {
        .r = 150 * (rand() / (RAND_MAX + 1.0)),
        .a = 2 * PI * (rand() / (RAND_MAX + 1.0)),
        .f = std::round(10 * (rand() / (RAND_MAX + 1.0))),
        //.c = sf::Color(255, ch*50, ch*50),
        .c = sf::Color(0, 0, 128)
    };
    return p;
};

ParGenerate RandomContinuous = [](unsigned char ch) {
    Params p {
        .r = 150 * (rand() / (RAND_MAX + 1.0)),
        .a = 2 * PI * (rand() / (RAND_MAX + 1.0)),
        .f = 10 * (rand() / (RAND_MAX + 1.0)),
        .c = sf::Color(0, 0, 128)
    };
    return p;
};

}

// EXAMPLE CONFIGURATIONS

Spiro::Params basic_params {.r = 200, .a = 0, .f = 1, .c = sf::Color::Red};
//Usage: Spiro::Spiro S(position, n_children, basic_params);

Spiro::Params array_params[] = {
    {.r = 200, .a = 0, .f = 1, .c = sf::Color::Red},
    {.r = 100, .a = 2, .f = 2, .c = sf::Color::Green},
    {.r = 50, .a = 4, .f = 0, .c = sf::Color::Blue},
};
//Usage: Spiro::Spiro S(position, 2, basic_params);

Spiro::ParDerive basic_derive = [](unsigned char ch, const Spiro::Params pa) {
    Spiro::Params c {
        .r = pa.r / 2,
        .a = pa.a + 3,
        .f = pa.f + 3/2,
        .c = pa.c
    };
    c.c.b += 80;
    return c;
};
//Usage: Spiro::Spiro S(position, n_children, basic_derive, basic_params);

#endif
