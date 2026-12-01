//
// Created by Eliška Chylíková on 17.11.2026.
//

#include "SectorMap.h"

#include "IncidentLog.h"

#include <iostream>

SectorMap::SectorMap(int width, int height) {
    if ((width <= 0) || (height <= 0)) {
        IncidentLog::instance()->report("SectorMap", "the size must be greater than 0, map defaulted to 1 x 1", Incident::s_warning);
        width = 1;
        height = 1;
    }

    std::vector<Sector*> emptyRow(width, nullptr); // jeden prazdny radek

    for (int row = 0; row < height; ++row) {
        m_grid.push_back(emptyRow); // dame radky pod sebe a vznikne tabulka
    }

}

SectorMap::~SectorMap() {
    for (std::vector<Sector*> row : m_grid) {
        for (Sector* sector : row) {
            delete sector;
        }
    }
}

bool SectorMap::placeSector(int row, int column, Sector* sector) {
    if (not isInside(row, column)) { // policko je mimo nasi mapu
        IncidentLog::instance()->report("SectorMap", "[" + std::to_string(row) + ", " + std::to_string(column) + "] is not inside the map", Incident::s_critical);
        return false;
    }

    if (m_grid.at(row).at(column) != nullptr) { // na policku uz nekdo je
        IncidentLog::instance()->report("SectorMap", "[" + std::to_string(row) + ", " + std::to_string(column) + "] is already occupied", Incident::s_warning);
        return false;
    }

    m_grid.at(row).at(column) = sector; // vse ok = vlozim sektor
    return true;
}

void SectorMap::draw() const {
    for (std::vector<Sector*> row : m_grid) { // prochazeni radku
        for (Sector* sector : row) { // prochazeni konkretnich sektoru
            if (sector != nullptr) { // nejaky sektor tam je
                sector->draw();
            } else { // nic tam neni
                std::cout << ".";
            }
        }
        std::cout << "\n"; // enter
    }
    std::cout << std::flush;
}

int SectorMap::getCreditsPerDayFrom(int row, int column) const {
    if (not isInside(row, column)) { // policko je mimo mapu = 0 kreditu
        IncidentLog::instance()->report("SectorMap", "[" + std::to_string(row) + ", " + std::to_string(column) + "] is not inside the map", Incident::s_critical);
        return 0;
    }

    Sector* sector = m_grid.at(row).at(column); // ziskame policko z mapy a dame do promenne
    if (sector == nullptr) { // na policku nic neni = 0 kreditu
        return 0;
    }

    return sector->getCreditsPerDay(); // vratime kredity z policka
}

int SectorMap::getTotalCreditsPerDay() const {
    int total = 0;

    for (std::vector<Sector*> row : m_grid) {
        for (Sector* sector : row) {
            if (sector != nullptr) {
                total += sector->getCreditsPerDay();
            }
        }
    }

    return total;
}

int SectorMap::getHeight() const {
    return m_grid.size(); // vyska je pocet radku
}

int SectorMap::getWidth() const {
    return m_grid.at(0).size(); // sirku merim na poctu sloupcu v jednom radku
}

bool SectorMap::isInside(int row, int column) const {
    return (row >= 0) and (row < getHeight()) and (column >= 0) and (column < getWidth());
}