#include "Incident.h"

#include <iostream>

Incident::Incident(std::string place, std::string description, int severity) {
	m_place = place;
	m_description = description;

	if ((severity >= s_minor) and (severity <= s_critical)) {
		m_severity = severity;
	} else {
		m_severity = s_critical;    // an unknown severity is better taken seriously
	}
}

int Incident::getSeverity() const {
	return m_severity;
}

void Incident::print() const {
	std::cerr << "[" << m_severity << "] " << m_place << ": " << m_description << "\n";
}
