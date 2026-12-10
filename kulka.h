#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Kulka : public sf::CircleShape {
private:
    float x;
    float y;
    float vy;
    float radius;
    int m_typ; // 0 = fioletowa zwykla, 1 = czerwona szybka, 2 = zlota bonusowa
    bool m_doUsuniecia;

    static const std::array<sf::Color, 3> m_kolory;

public:
    Kulka(float startX, float startY, int typ)
        : x(startX), y(startY), m_typ(typ), m_doUsuniecia(false)
    {
        if (m_typ == 1) {
            radius = 12.f;
            vy = 6.f;
        } else if (m_typ == 2) {
            radius = 16.f;
            vy = 4.5f;
        } else {
            m_typ = 0;
            radius = 18.f;
            vy = 4.f;
        }

        this->setRadius(radius);
        this->setOrigin({radius, radius});
        this->setPosition({x, y});
        this->setOutlineThickness(2.f);
        this->setOutlineColor(sf::Color::White);

        if (m_typ >= 0 && m_typ < 3) {
            this->setFillColor(m_kolory[m_typ]);
        }
    }

    void move() {
        y = y + vy;
        this->setPosition({x, y});
    }

    void sprawdzPodloge(float height) {
        if (y - radius > height) {
            m_doUsuniecia = true;
        }
    }

    void oznaczDoUsuniecia() {
        m_doUsuniecia = true;
    }

    bool czyUsunac() const {
        return m_doUsuniecia;
    }

    void draw(sf::RenderTarget& target) const {
        if (m_doUsuniecia == false) {
            target.draw(*this);
        }
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getRadius() const { return radius; }
    int getTyp() const { return m_typ; }
};

// Tablica kolorow dla 3 typow kulek (jak m_colorLUT w Stone.h z wykladu 6)
inline const std::array<sf::Color, 3> Kulka::m_kolory = {
    sf::Color(155, 89, 182), // typ 0: fioletowa (zwykla)
    sf::Color(231, 76, 60),  // typ 1: czerwona (szybka)
    sf::Color(255, 215, 0)   // typ 2: zlota (bonus)
};