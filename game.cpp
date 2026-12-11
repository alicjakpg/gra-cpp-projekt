#include "game.h"
#include <optional>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>

Game::Game()
    : m_window(sf::VideoMode({800, 600}), "Gra C++ - Etap 3"),
      m_tloSprite(m_tloTekstura),
      m_tekstWynik(m_font),
      m_tekstKoniec(m_font),
      m_gracz(400.f, 520.f, 7.f),
      m_punkty(0)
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

    // Ladowanie czcionki jak w menu.cpp profesora
    if (m_font.openFromFile("arial.ttf")) {
        m_tekstWynik.setCharacterSize(26);
        m_tekstWynik.setFillColor(sf::Color::White);
        m_tekstWynik.setOutlineColor(sf::Color(110, 40, 70));
        m_tekstWynik.setOutlineThickness(2.f);
        m_tekstWynik.setPosition({20.f, 15.f});

        m_tekstKoniec.setCharacterSize(32);
        m_tekstKoniec.setFillColor(sf::Color::White);
        m_tekstKoniec.setOutlineColor(sf::Color(110, 40, 70));
        m_tekstKoniec.setOutlineThickness(3.f);
        m_tekstKoniec.setPosition({160.f, 220.f});
    }

    aktualizujNapisy();
}

void Game::resetGry() {
    m_punkty = 0;
    m_kulki.clear();
    m_gracz.reset(400.f, 520.f);
    m_zegarKul.restart();
    aktualizujNapisy();
}

void Game::aktualizujNapisy() {
    m_tekstWynik.setString(
        "Zycia: " + std::to_string(m_gracz.getZycia()) +
        "   Punkty: " + std::to_string(m_punkty)
    );

    if (!m_gracz.czyZyje()) {
        m_tekstKoniec.setString(
            "KONIEC GRY! Wynik: " + std::to_string(m_punkty) +
            "\nNacisnij R aby zagrac ponownie"
        );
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
    // Jesli postac stracila wszystkie zycia (smutny kotek) - czekamy na klawisz R
    if (!m_gracz.czyZyje()) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
            resetGry();
        }
        return;
    }

    // Odliczanie 3 sekund czerwonej wersji postaci
    m_gracz.aktualizujStan();

    // 1. Sterowanie postacia
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_gracz.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_gracz.moveRight();
    }
    m_gracz.clampToBounds(WIDTH);

    // 2. Dodawanie nowej spadajacej kulki co 0.7 sekundy
    if (m_zegarKul.getElapsedTime().asSeconds() > 0.7f) {
        float losoweX = 30.f + (rand() % 740);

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

    // 3. Ruch kulek, sprawdzanie kolizji z postacia i podloga
    for (auto& kulka : m_kulki) {
        kulka.move();

        if (kulka.czyTrafila(m_gracz)) {
            if (kulka.getTyp() == 2) {
                // Zlota kulka-bonus: +10 punktow i +1 zycie (max 3)
                m_punkty += 10;
                m_gracz.dodajZycie();
            } else {
                // Zla kulka: -1 zycie i czerwony kotek na 3 sekundy (lub smutny gdy 0)
                m_gracz.trafienie();
            }
            kulka.oznaczDoUsuniecia();
            aktualizujNapisy();
        }
        else if (kulka.sprawdzPodloge(HEIGHT)) {
            // Za kazda ominieta zla kulke gracz dostaje +1 punkt
            if (kulka.getTyp() != 2) {
                m_punkty += 1;
                aktualizujNapisy();
            }
        }
    }

    // 4. Jesli po trafieniu zycia spadly do 0 - czyscimy kulki z ekranu
    if (!m_gracz.czyZyje()) {
        m_kulki.clear();
        aktualizujNapisy();
        return;
    }

    // 5. Usuwanie trafionych i spadnietych kulek (erase-remove)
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
    m_window.draw(m_tekstWynik);

    if (!m_gracz.czyZyje()) {
        m_window.draw(m_tekstKoniec);
    }

    m_window.display();
}