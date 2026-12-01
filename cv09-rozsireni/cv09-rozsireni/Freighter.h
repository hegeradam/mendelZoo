#pragma once

#include <string>
#include <vector>

#include "FuelCell.h"
#include "Ship.h"
#include "Shipment.h"

class Freighter : public Ship {
	// Composition: the reactor is a part of the freighter.
	class Reactor {
		int m_producedEnergy;

	public:
		Reactor();
		void burn(int energy);
		int getProducedEnergy() const;
	};

	Reactor* m_reactor;
	std::vector<Shipment*> m_cargoBay;      // Aggregation: the shipments belong to the warehouse.

public:
	Freighter(std::string name);
	~Freighter();

	void refuel(const FuelCell* cell);
	void loadCargo(Shipment* shipment);
	void deliverLastShipment();
	void deliverAllShipments();
	Shipment* handOverLastShipment();
	int getCargoCount() const;
	float getCargoWeight() const;
	int getProducedEnergy() const;
	void printCargoBay() const;

	float calculateDockingFee() const override;
	void printInfo() const override;
};
