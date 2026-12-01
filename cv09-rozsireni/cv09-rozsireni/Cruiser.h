#pragma once

#include <string>

#include "Ship.h"

// A patrol cruiser of the station.
class Cruiser : public Ship { // dedicnost ze Ship
	std::string m_yards;
	std::string m_model;
	int m_price;

public:
	Cruiser(std::string name, std::string yards, std::string model, int price);

	float calculateDockingFee() const override;
	void printInfo() const override;
};
