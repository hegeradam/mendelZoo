#pragma once

#include <string>
#include <vector>

#include "Shipment.h"

// Composition: the warehouse registers the shipments, so it owns them and deletes them.
class Warehouse {
	std::vector<Shipment*> m_shipments;

public:
	~Warehouse();

	Shipment* registerShipment(std::string destination, float weight);
	int getShipmentCount() const;
	Shipment* findHeaviestShipment() const;
	Shipment* findShipmentById(int id) const;
};
