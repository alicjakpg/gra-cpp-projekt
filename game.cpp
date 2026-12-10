#include "game.h"
#include <optional>
#include <algorithm>
#include <cstdlib>
#include <ctime>

Game::Game()
    : m_window(sf::VideoMode({800, 600}), "Gra C++ - Etap 2"),
      m_tloSprite(m_tloTekstura),
      m_gracz(400.f, 520.f, 7.f)
{
    m_window.setFramerateLimit(60);
    srand(time(NULL));

    if (m_tloTekstura.loadFromFile("tlo.jpg")) {
        m_tloSprite.setTexture(m_tloTekstura, true);
        m_tloSprite.setScale({
            WIDTH / m_tloTekstura.getSize().x,
            HEIGHT / m_tloTekstura.getSize().y
        });
    }
}

void Game::run() {
    while (m_window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
    }
}

void Game::update() {
    // Sterowanie postacia
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_gracz.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_gracz.moveRight();
    }
    m_gracz.clampToBounds(WIDTH);

    //  Dodawanie nowej spadajacej kulki co 0.7 sekundy
    if (m_zegarKul.getElapsedTime().asSeconds() > 0.7f) {
        float losoweX = 30.f + (rand() % 740);

        // Losowanie typu: 0 (zwykla), 1 (szybka), rzadko 2 (zlota bonusowa)
        int los = rand() % 10;
        int typ = 0;
        if (los >= 6 && los <= 8) {
            typ = 1;
        } else if (los == 9) {
            typ = 2;
        }

        m_kulki.emplace_back(losoweX, -20.f, typ);
        m_zegarKul.restart();
    }

    // 3. Przesuwanie wszystkich kulek w dol
    for (auto& kulka : m_kulki) {
        kulka.move();
        kulka.sprawdzPodloge(HEIGHT);
    }

    // 4. Usuwanie kulek, ktore spadly ponizej ekranu 
    m_kulki.erase(
        std::remove_if(m_kulki.begin(), m_kulki.end(),
            [](const Kulka& k) { return k.czyUsunac(); }),
        m_kulki.end()
    );
}

void Game::render() {
    m_window.clear();
    m_window.draw(m_tloSprite);
    for (const auto& kulka : m_kulki) {
        kulka.draw(m_window);
    }
    m_gracz.draw(m_window);
    m_window.display();
}