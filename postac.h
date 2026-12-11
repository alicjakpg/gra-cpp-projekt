#pragma once
#include <SFML/Graphics.hpp>

class Postac {
private:
    float x;
    float y;
    float predkosc;
    int zycia;

    bool jestCzerwona;
    sf::Clock zegarCzerwony;

    const int FRAME_WIDTH = 250;
    const int FRAME_HEIGHT = 294;
    const float SKALA = 0.35f;

    sf::Texture tekstura;
    sf::Sprite sprite;

public:
    Postac(float sx, float sy, float spredkosc)
        : sprite(tekstura)
    {
        x = sx;
        y = sy;
        predkosc = spredkosc;
        zycia = 3;
        jestCzerwona = false;

        if (tekstura.loadFromFile("postac.png")) {
            sprite.setTexture(tekstura);
        }

        ustawWyglad(0);

        sprite.setOrigin({FRAME_WIDTH / 2.f, FRAME_HEIGHT / 2.f});
        sprite.setScale({SKALA, SKALA});
        sprite.setPosition({x, y});
    }

    // 0 = normalna, 1 = czerwona, 2 = smutna
    void ustawWyglad(int numerKlatki) {
        int rectLeft = numerKlatki * FRAME_WIDTH;
        sprite.setTextureRect(sf::IntRect({rectLeft, 0}, {FRAME_WIDTH, FRAME_HEIGHT}));
    }

    // Reakcja na uderzenie zla kulka
    void trafienie() {
        if (zycia <= 0) return;

        zycia--;
        if (zycia <= 0) {
            zycia = 0;
            jestCzerwona = false;
            ustawWyglad(2); // smutna wersja po utracie wszystkich zyc
        } else {
            jestCzerwona = true;
            zegarCzerwony.restart();
            ustawWyglad(1); // czerwona wersja na 3 sekundy
        }
    }

    void dodajZycie() {
        if (zycia > 0 && zycia < 3) {
            zycia++;
        }
    }

    // Sprawdza czy minely 3 sekundy czerwonego wygladu (jak w animacja_smoka.cpp)
    void aktualizujStan() {
        if (jestCzerwona && zycia > 0) {
            if (zegarCzerwony.getElapsedTime().asSeconds() >= 3.0f) {
                jestCzerwona = false;
                ustawWyglad(0);
            }
        }
    }

    void reset(float sx, float sy) {
        x = sx;
        y = sy;
        zycia = 3;
        jestCzerwona = false;
        ustawWyglad(0);
        sprite.setPosition({x, y});
    }

    void moveLeft() {
        x = x - predkosc;
        sprite.setPosition({x, y});
    }

    void moveRight() {
        x = x + predkosc;
        sprite.setPosition({x, y});
    }

    void clampToBounds(float width) {
        float polSzerokosci = getSzerokosc() / 2.f;
        if (x - polSzerokosci < 0) {
            x = polSzerokosci;
            sprite.setPosition({x, y});
        }
        if (x + polSzerokosci > width) {
            x = width - polSzerokosci;
            sprite.setPosition({x, y});
        }
    }

    void draw(sf::RenderTarget& target) {
        target.draw(sprite);
    }

    void setPosition(sf::Vector2f pos) {
        x = pos.x;
        y = pos.y;
        sprite.setPosition({x, y});
    }

    void setZycia(int noweZycia) {
        zycia = noweZycia;
        jestCzerwona = false;
        if (zycia <= 0) {
            zycia = 0;
            ustawWyglad(2);
        } else {
            ustawWyglad(0);
        }
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return FRAME_WIDTH * SKALA; }
    float getWysokosc() const { return FRAME_HEIGHT * SKALA; }
    int getZycia() const { return zycia; }
    bool czyZyje() const { return zycia > 0; }
};