#pragma once

#include <string>

#include "Mission.h"

class CrewMember {
	std::string m_name;
	float m_workedHours;
	float m_hoursPerWeekContract;

public:
	CrewMember(std::string name, float hoursPerWeekContract);

	void assign(const Mission* mission);
	void changeContract(float hoursPerWeek);
	void startNewWeek();
	std::string getName() const;
	void printInfo() const;

private:
	void setName(std::string name);
};
