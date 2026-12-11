#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "postac.h"
#include "kulka.h"

class Game {
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;

    sf::RenderWindow m_window;
    sf::Texture m_tloTekstura;
    sf::Sprite m_tloSprite;

    sf::Font m_font;
    sf::Text m_tekstWynik;
    sf::Text m_tekstKoniec;

    Postac m_gracz;
    std::vector<Kulka> m_kulki;
    sf::Clock m_zegarKul;
    int m_punkty;

    void processEvents();
    void update();
    void render();
    void aktualizujNapisy();
    void resetGry();

public:
    Game();
    void run();
};