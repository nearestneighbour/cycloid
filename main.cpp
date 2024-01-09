#include <time.h>
#include <string>
#include <SFML/Graphics.hpp>
#include "Spiro/Config.hpp"
#include "Spiro/Spiro.hpp"

sf::RenderWindow W;
Spiro::BaseConfig* C;
Spiro::Spiro* S;
void handle_events(sf::Event);
std::string fname = "params/array.par";

int main(int argc, char** argv) {
    std::srand(time(NULL));

    if (argc > 1) fname = argv[1];
    C = Spiro::LoadConfig(fname);

    W.create(sf::VideoMode(C->WINSZ, C->WINSZ), "spiro");
    W.setFramerateLimit(C->FPS);
    S = new Spiro::Spiro(C);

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
        S = new Spiro::Spiro(C);
    }
}
