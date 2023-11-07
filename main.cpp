#include <SFML/Graphics.hpp>
#include "Spiro/Spiro.hpp"
#include "Spiro/Text.hpp"

sf::RenderWindow W;
double t = 0;
Spiro::SpiroText txt(5, 5);
Spiro::Params C {.r = 200, .a = 0, .f = 1, .c = sf::Color::Red};
/*Spiro::CircleProp C[] = {
    {.r = 200, .a = 0, .f = 1, .c = sf::Color::Red},
    {.r = 100, .a = 2, .f = 2, .c = sf::Color::Green},
    {.r = 50, .a = 4, .f = 0, .c = sf::Color::Blue},
};*/
Spiro::ParDerive asdf = [](unsigned char ch, const Spiro::Params pa) {
    Spiro::Params c {
        .r = pa.r / 2,
        .a = pa.a + 3,
        .f = pa.f + 3/2,
        .c = pa.c
    };
    c.c.b += 80;
    return c;
};

int main(int argc, char** argv) {

    W.create(sf::VideoMode(800, 800), "spiro");
    W.setFramerateLimit(30);

    Spiro::Spiro S(sf::Vector2f(400, 400), 3, asdf, C);

    while (W.isOpen()) {
        sf::Event ev;
        while (W.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) {
                W.close();
            } else if (ev.type == sf::Event::MouseButtonPressed) {
                if (ev.mouseButton.button == sf::Mouse::Right) {
                    W.close();
                }
            }
        }

        t += 0.01;
        S.update(t);
        txt.update(&S, t);

        W.clear(sf::Color(0,0,0));
        S.draw(&W);
        txt.draw(&W);
        W.display();
    }

    return 0;
}
