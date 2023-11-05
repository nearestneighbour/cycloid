#ifndef SPIRO_TEXT_HPP
#define SPIRO_TEXT_HPP

#include <string>
#include <SFML/Graphics.hpp>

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

    sf::Text update(Spiro *s) {
        std::string str = "";
        while (s) {
            sf::Vector2f p = s->getCircle().getPosition();
            float r = s->getRadius();
            str += std::to_string(p.x) + " " + std::to_string(p.y) + " " + std::to_string(r) + "\n";
            s = s->getChild();
        }
        text.setString(str);
        return text;
    }

};

}

#endif
