#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include "postac.h"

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

    // Zwraca true jesli kulka wlasnie minela postac i spadla ponizej ekranu
    bool sprawdzPodloge(float height) {
        if (!m_doUsuniecia && (y - radius > height)) {
            m_doUsuniecia = true;
            return true;
        }
        return false;
    }

    // Kolizja kulki z postacia (ten sam wzor co pilka z blokami Stone w Arkanoidzie!)
    bool czyTrafila(const Postac& p) const {
        if (m_doUsuniecia) return false;

        float lewy = p.getX() - p.getSzerokosc() / 2.f;
        float prawy = p.getX() + p.getSzerokosc() / 2.f;
        float gora = p.getY() - p.getWysokosc() / 2.f;
        float dol = p.getY() + p.getWysokosc() / 2.f;

        if (x + radius >= lewy && x - radius <= prawy &&
            y + radius >= gora && y - radius <= dol) {
            return true;
        }
        return false;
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

inline const std::array<sf::Color, 3> Kulka::m_kolory = {
    sf::Color(155, 89, 182), // typ 0: fioletowa (zwykla)
    sf::Color(231, 76, 60),  // typ 1: czerwona (szybka)
    sf::Color(255, 215, 0)   // typ 2: zlota (bonus)
};