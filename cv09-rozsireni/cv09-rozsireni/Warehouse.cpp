#include "Warehouse.h"

#include "IncidentLog.h"

#include <iostream>

Warehouse::~Warehouse() {
	for (Shipment* shipment : m_shipments) {
		delete shipment;
	}
}

Shipment* Warehouse::registerShipment(std::string destination, float weight) {
	Shipment* shipment = new Shipment(destination, weight);
	m_shipments.push_back(shipment);
	return shipment;
}

int Warehouse::getShipmentCount() const {
	return m_shipments.size();
}

// returns nullptr if the warehouse is empty
Shipment* Warehouse::findHeaviestShipment() const {
	Shipment* heaviest = nullptr;

	for (Shipment* shipment : m_shipments) {
		if ((heaviest == nullptr) or (shipment->getWeight() > heaviest->getWeight())) {
			heaviest = shipment;
		}
	}

	return heaviest;
}

// returns nullptr if there is no shipment with such id
Shipment* Warehouse::findShipmentById(int id) const {
	for (Shipment* shipment : m_shipments) {
		if (shipment->getId() == id) {
			return shipment;
		}
	}

	IncidentLog::instance()->report("Warehouse", "there is no shipment with id " + std::to_string(id), Incident::s_warning);
	return nullptr;
}
