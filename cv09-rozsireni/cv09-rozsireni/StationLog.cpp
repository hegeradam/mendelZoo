#include "StationLog.h"

#include <iostream>

StationLog* StationLog::s_instance = nullptr;

StationLog::StationLog() {
	m_log = "Station log:\n";
}

StationLog* StationLog::instance() {
	if (s_instance == nullptr) {
		s_instance = new StationLog();
	}
	return s_instance;
}

void StationLog::recordMission(std::string crewName, std::string missionTitle, float durationInHours) {
	m_log += crewName + ": " + missionTitle + " (" + std::to_string(durationInHours) + " hours)\n";
}

void StationLog::print() const {
	std::cout << m_log << std::endl;
}
