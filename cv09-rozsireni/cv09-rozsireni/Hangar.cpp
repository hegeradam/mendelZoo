#include "Hangar.h"

#include "IncidentLog.h"

#include <iostream>

Hangar::Hangar(std::string position) {
	if (position != "") {
		m_position = position;
	} else {
		m_position = "Unknown";
		IncidentLog::instance()->report("Hangar", "the position cannot be empty", Incident::s_warning);
	}
}

Hangar::~Hangar() {
	for (CargoPod* pod : m_pods) {
		delete pod;
	}
}

// The pod is created inside the hangar. Nobody passes it from outside.
void Hangar::createPod(std::string podPosition) {
	const float defaultMaxLoad = 500;
	createPod(podPosition, defaultMaxLoad);
}

void Hangar::createPod(std::string podPosition, float maxLoad) {
	if (findPod(podPosition) == nullptr) {
		m_pods.push_back(new CargoPod(podPosition, maxLoad));
	} else {
		IncidentLog::instance()->report("Hangar " + m_position, "the position " + podPosition + " is already taken", Incident::s_warning);
	}
}

void Hangar::removePod(std::string podPosition) {
	for (int i = 0; i < getPodCount(); ++i) {
		if (m_pods.at(i)->getPosition() == podPosition) {
			delete m_pods.at(i);                    // the pod is ours, so we delete the object itself ...
			m_pods.erase(m_pods.begin() + i);       // ... and remove the pointer to the deleted pod from the vector
			return;
		}
	}

	IncidentLog::instance()->report("Hangar " + m_position, "there is no pod at " + podPosition, Incident::s_warning);
}

// The hangar only passes the request on. The pod decides whether the crate fits.
void Hangar::storeCrate(Crate* crate, std::string podPosition) {
	CargoPod* pod = findPod(podPosition);

	if (pod != nullptr) {
		pod->storeCrate(crate);
	} else {
		IncidentLog::instance()->report("Hangar " + m_position, "there is no pod at " + podPosition, Incident::s_warning);
	}
}

void Hangar::unloadCrate(std::string description, std::string podPosition) {
	CargoPod* pod = findPod(podPosition);

	if (pod != nullptr) {
		pod->unloadCrate(description);
	} else {
		IncidentLog::instance()->report("Hangar " + m_position, "there is no pod at " + podPosition, Incident::s_warning);
	}
}

void Hangar::printStatistics() const {
	std::cout << "Hangar " << m_position << ":\n";

	for (CargoPod* pod : m_pods) {
		std::cout << "  Pod " << pod->getPosition() << " (" << pod->getCratesWeight() << " kg): "
				  << pod->getCratesDescriptions() << "\n";
	}
	std::cout << std::flush;
}

int Hangar::getPodCount() const {
	return m_pods.size();
}

// returns nullptr if there is no pod at the position
CargoPod* Hangar::findPod(std::string podPosition) const {
	for (CargoPod* pod : m_pods) {
		if (pod->getPosition() == podPosition) {
			return pod;
		}
	}

	return nullptr;
}
