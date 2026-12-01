//
// Created by Eliška Chylíková on 17.11.2026.
//

#include "Sector.h"

#include "IncidentLog.h"

#include <iostream>

Sector::Sector(std::string symbol, int creditsPerDay) {
    if (symbol != "") {
        m_symbol = symbol;
    } else {
        m_symbol = "X";
        IncidentLog::instance()->report("Sector", "symbol cannot be empty", Incident::s_warning);
    }
    m_creditsPerDay = creditsPerDay;
}

Sector* Sector::createAsteroidField() {
    return new Sector("A", 0);
}

Sector* Sector::createOreMine() {
    return new Sector("M", 10);
}


void Sector::draw() const {
    std::cout << m_symbol;
}

int Sector::getCreditsPerDay() const {
    return m_creditsPerDay;
}