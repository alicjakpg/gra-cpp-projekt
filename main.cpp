#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include "game.h"
#include "menu.h"

enum class AppState { Menu, Playing, Scores };

int main() {
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Hello Dodge - Projekt C++");
    window.setFramerateLimit(60);

    // Wspolne rozowe tlo dla Menu, Wynikow i Gry
    sf::Texture tloTekstura;
    sf::Sprite tloSprite(tloTekstura);
    if (tloTekstura.loadFromFile("tlo.jpg")) {
        tloSprite.setTexture(tloTekstura, true);
        tloSprite.setScale({
            WIDTH / tloTekstura.getSize().x,
            HEIGHT / tloTekstura.getSize().y
        });
    }

    // Napis dla ekranu "Ostatnie wyniki"
    sf::Font font;
    sf::Text tekstWyniki(font);
    if (font.openFromFile("arial.ttf")) {
        tekstWyniki.setCharacterSize(30);
        tekstWyniki.setFillColor(sf::Color::White);
        tekstWyniki.setOutlineColor(sf::Color(110, 40, 70));
        tekstWyniki.setOutlineThickness(2.5f);
        tekstWyniki.setPosition({180.f, 200.f});
    }

    Menu menu(WIDTH, HEIGHT);
    Game game;
    AppState currentState = AppState::Menu;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                        menu.przesunG();
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                        menu.przesunD();

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        if (menu.getSelectedItem() == 0) {
                            game.resetGry();
                            currentState = AppState::Playing;
                        }
                        if (menu.getSelectedItem() == 1) {
                            if (game.wczytajGreZPliku()) {
                                currentState = AppState::Playing;
                            }
                        }
                        if (menu.getSelectedItem() == 2) {
                            tekstWyniki.setString(
                                "OSTATNIE WYNIKI:\n\n"
                                "Ostatnia gra: " + std::to_string(game.getOstatniWynik()) + " pkt\n"
                                "Najlepszy rekord: " + std::to_string(game.getRekord()) + " pkt\n\n"
                                "(Nacisnij ESC aby wrocic do Menu)"
                            );
                            currentState = AppState::Scores;
                        }
                        if (menu.getSelectedItem() == 3) {
                            window.close();
                        }
                    }
                }
                else if (currentState == AppState::Playing || currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Playing) {
            game.update();
        }

        window.clear();
        window.draw(tloSprite);

        if (currentState == AppState::Menu) {
            menu.draw(window);
        } else if (currentState == AppState::Playing) {
            game.render(window);
        } else if (currentState == AppState::Scores) {
            window.draw(tekstWyniki);
        }

        window.display();
    }

    return 0;
}