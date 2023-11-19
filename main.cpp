#include <time.h>
#include <SFML/Graphics.hpp>
#include "Spiro/Spiro.hpp"
#include "Spiro/Text.hpp"

sf::RenderWindow W;
double t = 0;
Spiro::SpiroText txt(5, 5);
Spiro::Spiro *S;
void handle_events(sf::Event);

int main(int argc, char** argv) {
    Spiro::DECAY = 1;
    srand (time(NULL));

    W.create(sf::VideoMode(800, 800), "spiro");
    W.setFramerateLimit(30);

    S = new Spiro::Spiro(sf::Vector2f(400, 400), 3, Spiro::RandomDiscrete);

    while (W.isOpen()) {
        sf::Event ev;
        while (W.pollEvent(ev)) {
            handle_events(ev);
        }

        t += 0.01;
        S->update(t);
        txt.update(S, t);

        W.clear(sf::Color(0,0,0));
        S->draw(&W);
        txt.draw(&W);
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
        S = new Spiro::Spiro(sf::Vector2f(400, 400), 3, Spiro::RandomDiscrete);
        t = 0;
    }
}
