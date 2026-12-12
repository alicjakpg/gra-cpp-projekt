#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "postac.h"
#include "kulka.h"
#include "gamestate.h"

class Game {
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;

    sf::Font m_font;
    sf::Text m_tekstWynik;
    sf::Text m_tekstKoniec;

    Postac m_gracz;
    std::vector<Kulka> m_kulki;
    sf::Clock m_zegarKul;
    GameState m_savedState;

    int m_punkty;
    int m_ostatniWynik;
    int m_rekord;
    bool m_wynikZapisany;

    void aktualizujNapisy();
    void wczytajRekordZPliku();
    void zapiszWynikDoPliku();

public:
    Game();
    void update();
    void render(sf::RenderTarget& target);
    void resetGry();
    bool wczytajGreZPliku();

    int getOstatniWynik() const { return m_ostatniWynik; }
    int getRekord() const { return m_rekord; }
};