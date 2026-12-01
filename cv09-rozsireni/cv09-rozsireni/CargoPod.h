#pragma once

#include <string>
#include <vector>

#include "Crate.h"

class CargoPod {
	std::string m_position;
	float m_maxLoad;                    // in kilograms
	std::vector<Crate*> m_crates;       // Aggregation: the crates belong to somebody else.

public:
	CargoPod(std::string position, float maxLoad);
	void storeCrate(Crate* crate);
	void unloadCrate(std::string description);
	std::string getPosition() const;
	std::string getCratesDescriptions() const;
	float getCratesWeight() const;

private:
	int getCrateCount() const;
	int findCrate(std::string description) const;
};
