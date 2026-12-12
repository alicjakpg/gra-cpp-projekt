#include "game.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>

Game::Game()
    : m_tekstWynik(m_font),
      m_tekstKoniec(m_font),
      m_gracz(400.f, 520.f, 7.f),
      m_punkty(0),
      m_ostatniWynik(0),
      m_rekord(0),
      m_wynikZapisany(false)
{
    srand(time(NULL));

    if (m_font.openFromFile("arial.ttf")) {
        m_tekstWynik.setCharacterSize(24);
        m_tekstWynik.setFillColor(sf::Color::White);
        m_tekstWynik.setOutlineColor(sf::Color(110, 40, 70));
        m_tekstWynik.setOutlineThickness(2.f);
        m_tekstWynik.setPosition({20.f, 15.f});

        m_tekstKoniec.setCharacterSize(30);
        m_tekstKoniec.setFillColor(sf::Color::White);
        m_tekstKoniec.setOutlineColor(sf::Color(110, 40, 70));
        m_tekstKoniec.setOutlineThickness(3.f);
        m_tekstKoniec.setPosition({150.f, 210.f});
    }

    wczytajRekordZPliku();
    aktualizujNapisy();
}

void Game::wczytajRekordZPliku() {
    std::ifstream file("wyniki.txt");
    if (file.is_open()) {
        file >> m_ostatniWynik >> m_rekord;
        file.close();
    }
}

void Game::zapiszWynikDoPliku() {
    m_ostatniWynik = m_punkty;
    if (m_punkty > m_rekord) {
        m_rekord = m_punkty;
    }

    std::ofstream file("wyniki.txt");
    if (file.is_open()) {
        file << m_ostatniWynik << " " << m_rekord << "\n";
        file.close();
    }
}

void Game::resetGry() {
    m_punkty = 0;
    m_wynikZapisany = false;
    m_kulki.clear();
    m_gracz.reset(400.f, 520.f);
    m_zegarKul.restart();
    aktualizujNapisy();
}

bool Game::wczytajGreZPliku() {
    GameState state;
    if (state.loadFromFile("zapis.txt")) {
        state.apply(m_gracz, m_punkty, m_kulki);
        m_wynikZapisany = !m_gracz.czyZyje();
        m_zegarKul.restart();
        aktualizujNapisy();
        std::cout << "Gra wczytana!\n";
        return true;
    }
    std::cout << "Brak pliku zapis.txt!\n";
    return false;
}

void Game::aktualizujNapisy() {
    m_tekstWynik.setString(
        "Zycia: " + std::to_string(m_gracz.getZycia()) +
        "   Punkty: " + std::to_string(m_punkty) +
        "   (P - zapisz, ESC - menu)"
    );

    if (!m_gracz.czyZyje()) {
        m_tekstKoniec.setString(
            "KONIEC GRY! Wynik: " + std::to_string(m_punkty) +
            "\nRekord: " + std::to_string(m_rekord) +
            "\nNacisnij R aby zagrac ponownie lub ESC (Menu)"
        );
    }
}

void Game::update() {
    if (!m_gracz.czyZyje()) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
            resetGry();
        }
        return;
    }

    // Zapis stanu gry do pliku pod klawiszem P lub F5
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F5)) {
        m_savedState.capture(m_gracz, m_punkty, m_kulki);
        if (m_savedState.saveToFile("zapis.txt")) {
            std::cout << "Gra zapisana! Punkty: " << m_punkty
                      << " Zycia: " << m_gracz.getZycia() << "\n";
        }
    }

    m_gracz.aktualizujStan();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_gracz.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_gracz.moveRight();
    }
    m_gracz.clampToBounds(WIDTH);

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

    for (auto& kulka : m_kulki) {
        kulka.move();

        if (kulka.czyTrafila(m_gracz)) {
            if (kulka.getTyp() == 2) {
                m_punkty += 10;
                m_gracz.dodajZycie();
            } else {
                m_gracz.trafienie();
            }
            kulka.oznaczDoUsuniecia();
            aktualizujNapisy();
        }
        else if (kulka.sprawdzPodloge(HEIGHT)) {
            if (kulka.getTyp() != 2) {
                m_punkty += 1;
                aktualizujNapisy();
            }
        }
    }

    if (!m_gracz.czyZyje()) {
        m_kulki.clear();
        if (!m_wynikZapisany) {
            zapiszWynikDoPliku();
            m_wynikZapisany = true;
        }
        aktualizujNapisy();
        return;
    }

    m_kulki.erase(
        std::remove_if(m_kulki.begin(), m_kulki.end(),
            [](const Kulka& k) { return k.czyUsunac(); }),
        m_kulki.end()
    );
}

void Game::render(sf::RenderTarget& target) {
    for (const auto& kulka : m_kulki) {
        kulka.draw(target);
    }
    m_gracz.draw(target);
    target.draw(m_tekstWynik);

    if (!m_gracz.czyZyje()) {
        target.draw(m_tekstKoniec);
    }
}