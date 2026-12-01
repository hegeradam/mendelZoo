#include "Crate.h"

#include "IncidentLog.h"

#include <iostream>

Crate::Crate(std::string description, float weight) {
	if (description != "") {
		m_description = description;
	} else {
		m_description = "No description";
		IncidentLog::instance()->report("Crate", "the description cannot be empty", Incident::s_warning);
	}

	if (weight >= 0) {
		m_weight = weight;
	} else {
		m_weight = 0;
		IncidentLog::instance()->report("Crate", "the weight cannot be negative", Incident::s_warning);
	}
}

std::string Crate::getDescription() const {
	return m_description;
}

float Crate::getWeight() const {
	return m_weight;
}
