#pragma once

#include <string>

// Singleton: there is exactly one log of the missions of the station.
class StationLog {
	std::string m_log;
	static StationLog* s_instance;

	StationLog();

public:
	static StationLog* instance();

	void recordMission(std::string crewName, std::string missionTitle, float durationInHours);
	void print() const;
};
