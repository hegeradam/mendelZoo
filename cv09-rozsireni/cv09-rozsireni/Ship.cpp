//
// Created by xchyliko on 09.11.2026.
//

#include "Ship.h"

#include "IncidentLog.h"

#include <iostream>
#include <ostream>

Ship::Ship(std::string name) {
    if (name != "") {
        m_name = name;
    } else {
        m_name = "Unnamed";
        IncidentLog::instance()->report("Ship", "the name cannot be empty", Incident::s_warning);
    }
    m_hull = 100; // bez poskozeni
}

bool Ship::isAmountValid(int percent) const {
    return (percent >= 0 && percent <= 100); // procento je mezi 0 a 100
}

void Ship::takeDamage(int percent) {
    if (not isAmountValid(percent)) {
        IncidentLog::instance()->report("Ship::takeDamage", "the amount is not valid", Incident::s_warning);
        return;
    }

    m_hull -= percent;
    if (m_hull < 0) { // stav v procentech nemuze byt mensi nez 0
        m_hull = 0;
    }
}

void Ship::repair(int percent) {
    if (not isAmountValid(percent)) {
        IncidentLog::instance()->report("Ship::repair", "the amount is not valid", Incident::s_warning);
        return;
    }

    m_hull += percent;
    if (m_hull > 100) {
        m_hull = 100;
    }
}

bool Ship::isDestroyed() const {
    return (m_hull == 0);
}

std::string Ship::getName() const {
    return m_name;
}

// neznamy typ lodi plati hodnotu 100
float Ship::calculateDockingFee() const {
    const float standardFee = 100; // const = nemeni se
    return standardFee;
}

// vypis pro defaultni typ lodi
void Ship::printInfo() const {
    std::cout << "Ship name: " << m_name << std::endl;
    std::cout << "Hull: " << m_hull << " %" << std::endl;
}

Ship::~Ship() {} // pozor na destruktor, musi se definovat