#pragma once

#include <string>
#include <vector>

#include "DiagnosticsSettings.h"
#include "Incident.h"

// Singleton: there is one log of incidents in the whole station.
class IncidentLog {
	static IncidentLog* s_instance;

	std::vector<Incident*> m_incidents;         // Composition: the log creates the incidents, so it owns them.
	DiagnosticsSettings* m_diagnostics;

	IncidentLog();

public:
	static IncidentLog* instance();

	// The single point where every incident goes through. Here we decide what happens to it.
	void report(std::string place, std::string description, int severity);

	void printAll() const;
	void printWithSeverity(int severity) const;
};
