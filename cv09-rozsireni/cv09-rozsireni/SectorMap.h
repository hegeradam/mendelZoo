//
// Created by Eliška Chylíková on 17.11.2026.
//

#ifndef CV08_SECTORMAP_H
#define CV08_SECTORMAP_H
#include <vector>

#include "Sector.h"


class SectorMap {
    std::vector<std::vector<Sector*>> m_grid;

public:
    SectorMap(int width, int height);
    ~SectorMap();

    bool placeSector(int row, int column, Sector* sector); // umisteni sektoru na nejakou pozici
    void draw() const; // vykresleni cele mapy

    int getCreditsPerDayFrom(int row, int column) const; // ziskani kreditu z konkretnich souradnic
    int getTotalCreditsPerDay() const; // soucet kreditu za vsechna policka v mape

private:
    int getHeight() const;
    int getWidth() const;
    bool isInside(int row, int column) const; // jestli je pole uvnitr mapy
};


#endif //CV08_SECTORMAP_H
