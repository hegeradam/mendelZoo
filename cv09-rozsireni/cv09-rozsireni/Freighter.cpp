#include "Freighter.h"

#include <iostream>

Freighter::Reactor::Reactor() {
	m_producedEnergy = 0;
}

void Freighter::Reactor::burn(int energy) {
	m_producedEnergy += energy;
}

int Freighter::Reactor::getProducedEnergy() const {
	return m_producedEnergy;
}

Freighter::Freighter(std::string name) : Ship(name) {
	m_reactor = new Reactor();
}

Freighter::~Freighter() {
	// Only the reactor is ours. The shipments in the cargo bay belong to the warehouse.
	delete m_reactor;
}

// Association: the freighter gets the fuel cell only for the moment of refuelling.
void Freighter::refuel(const FuelCell* cell) {
	m_reactor->burn(cell->getEnergy());
}

void Freighter::loadCargo(Shipment* shipment) {
	m_cargoBay.push_back(shipment);
}

void Freighter::deliverLastShipment() {
	if (getCargoCount() == 0) {
		std::cout << getName() << " has an empty cargo bay." << std::endl;
		return;
	}

	Shipment* last = m_cargoBay.at(getCargoCount() - 1);
	std::cout << getName() << " delivered " << last->getWeight() << " t to " << last->getDestination() << "." << std::endl;
	m_cargoBay.pop_back();
}

void Freighter::deliverAllShipments() {
	for (Shipment* shipment : m_cargoBay) {
		std::cout << getName() << " delivered " << shipment->getWeight() << " t to " << shipment->getDestination() << "." << std::endl;
	}
	// clear() removes only the pointers. The shipments belong to the warehouse.
	m_cargoBay.clear();
}

// The freighter gives the last shipment away, so it disappears from the cargo bay.
Shipment* Freighter::handOverLastShipment() {
	if (getCargoCount() == 0) {
		return nullptr;
	}

	Shipment* last = m_cargoBay.at(getCargoCount() - 1);
	m_cargoBay.pop_back();
	return last;
}

int Freighter::getCargoCount() const {
	return m_cargoBay.size();
}

float Freighter::getCargoWeight() const {
	float totalWeight = 0;

	for (Shipment* shipment : m_cargoBay) {
		totalWeight += shipment->getWeight();
	}

	return totalWeight;
}

int Freighter::getProducedEnergy() const {
	return m_reactor->getProducedEnergy();
}

void Freighter::printCargoBay() const {
	std::cout << getName() << "'s cargo bay:";
	for (Shipment* shipment : m_cargoBay) {
		std::cout << " " << shipment->getWeight() << " t";
	}
	std::cout << std::endl;
}

float Freighter::calculateDockingFee() const {
	// freighter plati 50 + 2 za kazdou tunu
	const float baseFee = 50;
	const float feePerTon = 2;
	return baseFee + feePerTon * getCargoWeight();
}

void Freighter::printInfo() const {
	std::cout << "Freighter ";

	Ship::printInfo(); // volam metodu z rodice

	std::cout << "Cargo: " << getCargoWeight() << "t" << std::endl;
	std::cout << "Cargo count: " << getCargoCount() << " shipments." << std::endl;
}