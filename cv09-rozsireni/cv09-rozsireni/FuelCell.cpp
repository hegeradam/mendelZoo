#include "FuelCell.h"

#include "IncidentLog.h"

#include <iostream>

FuelCell::FuelCell(int energy) {
	if (energy >= 0) {
		m_energy = energy;
	} else {
		m_energy = 0;
		IncidentLog::instance()->report("FuelCell", "the energy cannot be negative", Incident::s_warning);
	}
}

int FuelCell::getEnergy() const {
	return m_energy;
}
