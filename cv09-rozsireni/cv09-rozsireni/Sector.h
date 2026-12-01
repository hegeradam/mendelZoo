//
// Created by Eliška Chylíková on 17.11.2026.
//

#ifndef CV08_SECTOR_H
#define CV08_SECTOR_H
#include <string>


class Sector {
    std::string m_symbol;
    int m_creditsPerDay;

    Sector(std::string symbol, int creditsPerDay); // private konstruktor

public:
    // Tovarni metody
    static Sector* createAsteroidField(); // vytvori asteroidove pole
    static Sector* createOreMine(); // vytvori tezebni doly

    void draw() const; // vykresleni symbolu
    int getCreditsPerDay() const;
};


#endif //CV08_SECTOR_H
