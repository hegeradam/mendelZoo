#include "CargoPod.h"

#include "IncidentLog.h"

#include <iostream>

CargoPod::CargoPod(std::string position, float maxLoad) {
	if (position != "") {
		m_position = position;
	} else {
		m_position = "Unknown";
		IncidentLog::instance()->report("CargoPod", "the position cannot be empty", Incident::s_warning);
	}

	if (maxLoad > 0) {
		m_maxLoad = maxLoad;
	} else {
		m_maxLoad = 0;
		IncidentLog::instance()->report("CargoPod", "the maximal load must be positive", Incident::s_warning);
	}
}

void CargoPod::storeCrate(Crate* crate) {
	// the weight of the new crate plus the weight of everything that is already inside
	float newWeight = getCratesWeight() + crate->getWeight();

	if (newWeight <= m_maxLoad) {
		m_crates.push_back(crate);
	} else {
		IncidentLog::instance()->report("CargoPod " + m_position, "the crate is too heavy", Incident::s_minor);
	}
}

// The pod only forgets the crate. The crate itself still exists and belongs to its creator.
void CargoPod::unloadCrate(std::string description) {
	int crateIndex = findCrate(description);

	if (crateIndex != -1) {
		// erase() needs an iterator, so we move from the beginning by the index.
		// What an iterator is we will learn in a later course. Using erase() is enough for now.
		m_crates.erase(m_crates.begin() + crateIndex);
	} else {
		IncidentLog::instance()->report("CargoPod " + m_position, "there is no crate '" + description + "'", Incident::s_warning);
	}
}

std::string CargoPod::getPosition() const {
	return m_position;
}

std::string CargoPod::getCratesDescriptions() const {
	std::string descriptions = "";

	for (Crate* crate : m_crates) {
		descriptions += crate->getDescription() + ", ";
	}

	return descriptions;
}

float CargoPod::getCratesWeight() const {
	float totalWeight = 0;

	for (Crate* crate : m_crates) {
		totalWeight += crate->getWeight();
	}

	return totalWeight;
}

int CargoPod::getCrateCount() const {
	return m_crates.size();
}

// returns the index of the first crate with the description, or -1 if there is none
int CargoPod::findCrate(std::string description) const {
	for (int i = 0; i < getCrateCount(); ++i) {
		if (m_crates.at(i)->getDescription() == description) {
			return i;
		}
	}

	return -1;
}
