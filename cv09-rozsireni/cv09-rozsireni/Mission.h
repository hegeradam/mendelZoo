#pragma once

#include <string>

class Mission {
	static int s_missionCounter;
	int m_id;
	std::string m_title;
	float m_durationInHours;

public:
	Mission(std::string title, float durationInHours);
	Mission(std::string title);

	int getId() const;
	std::string getTitle() const;
	float getDurationInHours() const;

private:
	void setTitle(std::string title);
	void setDurationInHours(float durationInHours);
};
