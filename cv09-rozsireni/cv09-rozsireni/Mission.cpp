#include "Mission.h"

#include "IncidentLog.h"

#include <iostream>

int Mission::s_missionCounter = 0;

Mission::Mission(std::string title, float durationInHours) {
	setTitle(title);
	setDurationInHours(durationInHours);
	s_missionCounter++;
	m_id = s_missionCounter;
}

Mission::Mission(std::string title) : Mission(title, 1) {
}

int Mission::getId() const {
	return m_id;
}

std::string Mission::getTitle() const {
	return m_title;
}

float Mission::getDurationInHours() const {
	return m_durationInHours;
}

void Mission::setTitle(std::string title) {
	if (title != "") {
		m_title = title;
	} else {
		m_title = "No title";
		IncidentLog::instance()->report("Mission", "the title cannot be empty", Incident::s_warning);
	}
}

void Mission::setDurationInHours(float durationInHours) {
	if (durationInHours >= 0) {
		m_durationInHours = durationInHours;
	} else {
		m_durationInHours = 0;
		IncidentLog::instance()->report("Mission", "the duration cannot be negative", Incident::s_warning);
	}
}
