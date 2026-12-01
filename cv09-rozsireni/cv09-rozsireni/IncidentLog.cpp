#include "IncidentLog.h"

IncidentLog* IncidentLog::s_instance = nullptr;

IncidentLog::IncidentLog() {
	m_diagnostics = new DiagnosticsSettings();
}

IncidentLog* IncidentLog::instance() {
	if (s_instance == nullptr) {
		s_instance = new IncidentLog();
	}
	return s_instance;
}

void IncidentLog::report(std::string place, std::string description, int severity) {
	Incident* incident = new Incident(place, description, severity);
	m_incidents.push_back(incident);

	if (m_diagnostics->isReportingImmediately()) {
		incident->print();
	}
}

void IncidentLog::printAll() const {
	for (Incident* incident : m_incidents) {
		incident->print();
	}
}

void IncidentLog::printWithSeverity(int severity) const {
	for (Incident* incident : m_incidents) {
		if (incident->getSeverity() == severity) {
			incident->print();
		}
	}
}
