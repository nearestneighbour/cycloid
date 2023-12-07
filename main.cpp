#include <time.h>
#include <SFML/Graphics.hpp>
#include "Spiro/Spiro.hpp"

sf::RenderWindow W;
Spiro::Params *P;
Spiro::Spiro *S;
void handle_events(sf::Event);
std::string fname = "params/array.par";

int main(int argc, char** argv) {
    srand (time(NULL));

    W.create(sf::VideoMode(800, 800), "spiro");
    W.setFramerateLimit(30);

    if (argc > 1) fname = argv[1];
    P = new Spiro::Params(fname);
    S = new Spiro::Spiro(sf::Vector2f(400, 400), *P);

    while (W.isOpen()) {
        sf::Event ev;
        while (W.pollEvent(ev))
            handle_events(ev);

        S->update();
        W.clear(sf::Color(0,0,0));
        S->draw(&W);
        W.display();
    }

    return 0;
}

void handle_events(sf::Event ev) {
    if (ev.type == sf::Event::Closed) {
        W.close();
    } else if (ev.type == sf::Event::MouseButtonPressed) {
        if (ev.mouseButton.button == sf::Mouse::Right) {
            W.close();
        }
    } else if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Space) {
        delete S;
        S = new Spiro::Spiro(sf::Vector2f(400, 400), *P);
    }
}
