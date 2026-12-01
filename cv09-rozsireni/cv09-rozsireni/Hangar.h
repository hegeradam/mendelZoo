#pragma once

#include <string>
#include <vector>

#include "CargoPod.h"
#include "Crate.h"

class Hangar {
	std::string m_position;                 // for example the deck of the station
	std::vector<CargoPod*> m_pods;          // Composition: the hangar creates the pods, so it deletes them.

public:
	Hangar(std::string position);
	~Hangar();
	void createPod(std::string podPosition);
	void createPod(std::string podPosition, float maxLoad);
	void removePod(std::string podPosition);
	void storeCrate(Crate* crate, std::string podPosition);
	void unloadCrate(std::string description, std::string podPosition);
	void printStatistics() const;

private:
	int getPodCount() const;
	CargoPod* findPod(std::string podPosition) const;
};
