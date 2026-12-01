#include "Cruiser.h"

#include "IncidentLog.h"

#include <iostream>

Cruiser::Cruiser(std::string name, std::string yards, std::string model, int price) : Ship(name) {
	m_yards = yards;
	m_model = model;

	if (price >= 0) {
		m_price = price;
	} else {
		m_price = 0;
		IncidentLog::instance()->report("Cruiser", "the price cannot be negative", Incident::s_warning);
	}
}


float Cruiser::calculateDockingFee() const {
	return 0; // cruiser nic neplati
}

void Cruiser::printInfo() const {
	std::cout << "Cruiser ";

	Ship::printInfo(); // volam metodu z rodice

	std::cout << "Model:" << m_model << "\n"
	<< "Yards:" << m_yards << "\n"
	<< "Price:" << m_price << std::endl;
}

