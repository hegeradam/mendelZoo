//
// Created by Eliška Chylíková on 16.11.2026.
//

#include "DockingRing.h"

#include "IncidentLog.h"

#include <iostream>
#include <ostream>

DockingRing::DockingRing(int capacity) {
    if (capacity > 0) {
        m_capacity = capacity;
    } else {
        m_capacity = -1;
        IncidentLog::instance()->report("DockingRing", "the capacity must be positive", Incident::s_warning);
    }
}

void DockingRing::dock(Ship* ship) { // zaparkovani lodi
    if (ship->isDestroyed()) {
        IncidentLog::instance()->report("DockingRing", "the ship " + ship->getName() + " is destroyed and cannot dock", Incident::s_minor);
    } else if (findShip(ship) != -1) {
        IncidentLog::instance()->report("DockingRing", "the ship " + ship->getName() + " is already present at the dock", Incident::s_minor);
    } else if (getShipCount() >= m_capacity) {
        IncidentLog::instance()->report("DockingRing", "there is no free dock for the ship " + ship->getName(), Incident::s_minor);
    } else {
        m_ships.push_back(ship); // zaparkuji lod pokud neplati zadna z podminek
    }
}

void DockingRing::undock(Ship* ship) { // odpluti lodi
    int index = findShip(ship);

    if (index != -1) {
        m_ships.erase(m_ships.begin() + index);
    }
}

float DockingRing::collectFees() const { // soucet vsech poplatku lodi
    float total = 0;

    for (Ship* ship : m_ships) {
        total += ship->calculateDockingFee(); // pro kazdou lod zjistime poplatek
    }

    return total;
}

void DockingRing::repairAll(int percent) {
    for (Ship* ship : m_ships) {
        ship->repair(percent); // kazdou lod opravim o dany pocet procent
    }
}

void DockingRing::printAllShips() const {
    for (Ship* ship : m_ships) {
        ship->printInfo();
    }
}

int DockingRing::getShipCount() const {
    return m_ships.size();
}

int DockingRing::findShip(Ship* ship) const {
    for (int i = 0; i < getShipCount(); ++i) {
        if (m_ships.at(i) == ship) {
            return i;
        }
    }
    return -1; // lod nebyla nalezena
}