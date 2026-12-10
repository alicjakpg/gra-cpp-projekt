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

    Postac m_gracz;
    std::vector<Kulka> m_kulki;
    sf::Clock m_zegarKul;

    void processEvents();
    void update();
    void render();

public:
    Game();
    void run();
};