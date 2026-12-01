#include "Shipment.h"

#include "IncidentLog.h"

#include <iostream>

int Shipment::s_shipmentCounter = 0;

Shipment::Shipment(std::string destination, float weight) {
	if (destination != "") {
		m_destination = destination;
	} else {
		m_destination = "Unknown";
		IncidentLog::instance()->report("Shipment", "the destination cannot be empty", Incident::s_warning);
	}

	if (weight >= 0) {
		m_weight = weight;
	} else {
		m_weight = 0;
		IncidentLog::instance()->report("Shipment", "the weight cannot be negative", Incident::s_warning);
	}

	s_shipmentCounter++;
	m_id = s_shipmentCounter;
}

int Shipment::getId() const {
	return m_id;
}

std::string Shipment::getDestination() const {
	return m_destination;
}

float Shipment::getWeight() const {
	return m_weight;
}
