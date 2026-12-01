#include "CrewMember.h"

#include "IncidentLog.h"

#include <iostream>

#include "StationLog.h"

CrewMember::CrewMember(std::string name, float hoursPerWeekContract) {
	m_workedHours = 0;
	setName(name);
	changeContract(hoursPerWeekContract);
}

// The mission is only read, therefore the pointer is const.
void CrewMember::assign(const Mission* mission) {
	m_workedHours += mission->getDurationInHours();
	StationLog::instance()->recordMission(m_name, mission->getTitle(), mission->getDurationInHours());
}

void CrewMember::changeContract(float hoursPerWeek) {
	const float hoursInWeek = 24 * 7;
	const float defaultContractSize = 40;

	if ((hoursPerWeek >= 0) and (hoursPerWeek <= hoursInWeek)) {
		m_hoursPerWeekContract = hoursPerWeek;
	} else {
		m_hoursPerWeekContract = defaultContractSize;
		IncidentLog::instance()->report("CrewMember", "the contract is not valid, the default one is used", Incident::s_warning);
	}
}

void CrewMember::startNewWeek() {
	m_workedHours = 0;
}

std::string CrewMember::getName() const {
	return m_name;
}

void CrewMember::printInfo() const {
	std::cout << "Crew member " << m_name << ": worked " << m_workedHours << " of " << m_hoursPerWeekContract << " hours" << std::endl;
}

void CrewMember::setName(std::string name) {
	if (name != "") {
		m_name = name;
	} else {
		m_name = "No name";
		IncidentLog::instance()->report("CrewMember", "the name cannot be empty", Incident::s_warning);
	}
}
