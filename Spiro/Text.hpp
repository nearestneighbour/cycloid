#ifndef SPIRO_TEXT_HPP
#define SPIRO_TEXT_HPP

#include <string>
#include <SFML/Graphics.hpp>
#include "Spiro.hpp"

namespace Spiro {

class SpiroText {
    sf::Font font;
    sf::Text text;
public:

    SpiroText(float x, float y) {
        font.loadFromFile("OpenSans-Semibold.ttf");
        text.setFont(font);
        text.setCharacterSize(10);
        text.setPosition(x, y);
    }

    void update(Spiro *s, float t) {
        std::string str = "";
        while (s) {
            Params p = s->getParams();
            str += std::to_string(p.r) + " " + std::to_string(p.f) + " " + std::to_string(p.a) + "\n";
            s = s->getChild();
        }
        str += std::to_string(t);
        text.setString(str);
    }

    void draw(sf::RenderWindow* w) { w->draw(text); }

};

}

#endif
