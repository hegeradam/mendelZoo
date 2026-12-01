#pragma once

#include <string>

// One record in the incident log. The log creates it and owns it.
class Incident {
public:
	static const int s_minor = 1;
	static const int s_warning = 2;
	static const int s_critical = 3;

private:
	std::string m_place;
	std::string m_description;
	int m_severity;

public:
	Incident(std::string place, std::string description, int severity);

	int getSeverity() const;
	void print() const;
};
