#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "postac.h"
#include "kulka.h"

struct KulkaData {
    float x;
    float y;
    int typ;
};

class GameState {
private:
    sf::Vector2f postacPosition;
    int zycia = 3;
    int punkty = 0;
    std::vector<KulkaData> kulki;

public:
    void capture(const Postac& gracz, int aktualnePunkty, const std::vector<Kulka>& aktywneKulki) {
        postacPosition = {gracz.getX(), gracz.getY()};
        zycia = gracz.getZycia();
        punkty = aktualnePunkty;

        kulki.clear();
        for (const auto& k : aktywneKulki) {
            if (!k.czyUsunac()) {
                KulkaData data;
                data.x = k.getX();
                data.y = k.getY();
                data.typ = k.getTyp();
                kulki.push_back(data);
            }
        }
    }

    bool saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) return false;

        file << "PLAYER " << postacPosition.x << " " << postacPosition.y << "\n";
        file << "STATS " << zycia << " " << punkty << "\n";
        file << "BALLS_COUNT " << kulki.size() << "\n";

        for (const auto& k : kulki) {
            file << k.x << " " << k.y << " " << k.typ << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        std::string label;

        if (!(file >> label >> postacPosition.x >> postacPosition.y))
            return false;

        if (!(file >> label >> zycia >> punkty))
            return false;

        int count = 0;
        if (!(file >> label >> count))
            return false;

        kulki.clear();
        for (int i = 0; i < count; ++i) {
            float x, y;
            int typ;
            file >> x >> y >> typ;
            kulki.push_back({x, y, typ});
        }

        file.close();
        return true;
    }

    void apply(Postac& gracz, int& aktualnePunkty, std::vector<Kulka>& aktywneKulki) {
        gracz.setPosition(postacPosition);
        gracz.setZycia(zycia);
        aktualnePunkty = punkty;

        aktywneKulki.clear();
        for (const auto& data : kulki) {
            aktywneKulki.emplace_back(data.x, data.y, data.typ);
        }
    }
};