#include <SFML/Graphics.hpp>
#include <optional>
#include "postac.h"

int main() {
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Gra C++ - Etap 1");
    window.setFramerateLimit(60);

    sf::Texture tloTekstura;
    sf::Sprite tloSprite(tloTekstura);
    if (tloTekstura.loadFromFile("tlo.jpg")) {
        tloSprite.setTexture(tloTekstura, true);
        tloSprite.setScale({
            WIDTH / tloTekstura.getSize().x,
            HEIGHT / tloTekstura.getSize().y
        });
    }
    Postac gracz(400.f, 520.f, 7.f);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            gracz.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            gracz.moveRight();
        }
        gracz.clampToBounds(WIDTH);

        window.clear();
        window.draw(tloSprite);
        gracz.draw(window);
        window.display();
    }

    return 0;
}