#pragma once
#include <SFML/Graphics.hpp>

class Postac {
private:
    float x;
    float y;
    float predkosc;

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

        if (tekstura.loadFromFile("postac.png")) {
            sprite.setTexture(tekstura);
        }

        ustawWyglad(0);

        sprite.setOrigin({FRAME_WIDTH / 2.f, FRAME_HEIGHT / 2.f});
        sprite.setScale({SKALA, SKALA});
        sprite.setPosition({x, y});
    }

    void ustawWyglad(int numerKlatki) {
        int rectLeft = numerKlatki * FRAME_WIDTH;
        sprite.setTextureRect(sf::IntRect({rectLeft, 0}, {FRAME_WIDTH, FRAME_HEIGHT}));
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

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return FRAME_WIDTH * SKALA; }
    float getWysokosc() const { return FRAME_HEIGHT * SKALA; }
};