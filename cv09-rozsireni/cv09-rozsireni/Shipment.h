#pragma once

#include <string>

class Shipment {
	static int s_shipmentCounter;
	int m_id;
	std::string m_destination;
	float m_weight;     // in tons

public:
	Shipment(std::string destination, float weight);

	int getId() const;
	std::string getDestination() const;
	float getWeight() const;
};
