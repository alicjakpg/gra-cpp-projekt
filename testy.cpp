#include <iostream>
#include <cstdio>
#include <vector>
#include "postac.h"
#include "kulka.h"
#include "gamestate.h"

int main() {
    int zaliczone = 0;
    int wszystkie = 5;

    std::cout << "=== URUCHAMIANIE TESTOW JEDNOSTKOWYCH KLAS ===\n";

    // TEST 1: Ruch postaci i blokada krawedzi ekranu (clampToBounds)
    {
        Postac p(10.f, 520.f, 50.f);
        p.moveLeft(); // probujemy wyjechac za lewa krawedz (< 0)
        p.clampToBounds(800.f);
        if (p.getX() > 0.f && p.getX() == p.getSzerokosc() / 2.f) {
            std::cout << "[OK] Test 1: Postac::clampToBounds zatrzymuje postac na krawedzi.\n";
            zaliczone++;
        } else {
            std::cout << "[BLAD] Test 1 nieudany!\n";
        }
    }

    // TEST 2: System zyc postaci (trafienie i utrata wszystkich zyc)
    {
        Postac p(400.f, 520.f, 7.f);
        p.trafienie(); // 3 -> 2
        bool poJednym = (p.getZycia() == 2 && p.czyZyje() == true);
        p.trafienie(); // 2 -> 1
        p.trafienie(); // 1 -> 0
        bool poTrzech = (p.getZycia() == 0 && p.czyZyje() == false);

        if (poJednym && poTrzech) {
            std::cout << "[OK] Test 2: Postac::trafienie poprawnie odejmuje zycia do 0.\n";
            zaliczone++;
        } else {
            std::cout << "[BLAD] Test 2 nieudany!\n";
        }
    }

    // TEST 3: Ruch kulki w dol i wykrywanie wypadniecia za ekran
    {
        Kulka k(200.f, 615.f, 0);
        float stareY = k.getY();
        k.move();
        bool spadla = k.sprawdzPodloge(600.f);

        if (k.getY() > stareY && spadla && k.czyUsunac()) {
            std::cout << "[OK] Test 3: Kulka::move oraz sprawdzPodloge dzialaja poprawnie.\n";
            zaliczone++;
        } else {
            std::cout << "[BLAD] Test 3 nieudany!\n";
        }
    }

    // TEST 4: Kolizja kulki z postacia w izolacji
    {
        Postac p(400.f, 520.f, 7.f);
        Kulka kTrafiona(400.f, 520.f, 0); // w tym samym miejscu co postac
        Kulka kDaleko(50.f, 50.f, 0);     // z dala od postaci

        if (kTrafiona.czyTrafila(p) == true && kDaleko.czyTrafila(p) == false) {
            std::cout << "[OK] Test 4: Kulka::czyTrafila poprawnie wykrywa zderzenie.\n";
            zaliczone++;
        } else {
            std::cout << "[BLAD] Test 4 nieudany!\n";
        }
    }

    // TEST 5: Zapis i odczyt stanu gry (GameState) w izolacji
    {
        Postac p1(300.f, 520.f, 7.f);
        p1.trafienie(); // zostaja 2 zycia
        int punkty1 = 25;
        std::vector<Kulka> kulki1;
        kulki1.emplace_back(150.f, 200.f, 1);

        GameState zapis;
        zapis.capture(p1, punkty1, kulki1);
        zapis.saveToFile("test_tmp.txt");

        Postac p2(400.f, 520.f, 7.f);
        int punkty2 = 0;
        std::vector<Kulka> kulki2;

        GameState odczyt;
        bool wczytano = odczyt.loadFromFile("test_tmp.txt");
        odczyt.apply(p2, punkty2, kulki2);
        std::remove("test_tmp.txt");

        if (wczytano && p2.getX() == 300.f && p2.getZycia() == 2 &&
            punkty2 == 25 && kulki2.size() == 1) {
            std::cout << "[OK] Test 5: GameState poprawnie zapisuje i odtwarza stan gry.\n";
            zaliczone++;
        } else {
            std::cout << "[BLAD] Test 5 nieudany!\n";
        }
    }

    std::cout << "=== WYNIK: ZALICZONO " << zaliczone << "/" << wszystkie << " TESTOW ===\n";
    return (zaliczone == wszystkie) ? 0 : 1;
}