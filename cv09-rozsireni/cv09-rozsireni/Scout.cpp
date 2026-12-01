//
// Created by xchyliko on 09.11.2026.
//

#include "Scout.h"

#include "IncidentLog.h"

#include <iostream>
#include <ostream>

Scout::Scout(std::string name, int sensorRange) : Ship(name) {
    if (sensorRange >= 0) {
        m_sensorRange = sensorRange;
    } else {
        m_sensorRange = 0;
        IncidentLog::instance()->report("Scout", "sensor range is not valid", Incident::s_warning);
    }
}

float Scout::calculateDockingFee() const {
    // Scout plati 20 kreditu vzdy
    return 20;
}

void Scout::printInfo() const {
    std::cout << "Scout ";

    Ship::printInfo(); // volam metodu z rodice

    std::cout << "Sensor range: " << m_sensorRange << " thousand km" << std::endl;
}
