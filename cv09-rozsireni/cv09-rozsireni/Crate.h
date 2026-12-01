#pragma once

#include <string>

class Crate {
	std::string m_description;
	float m_weight;     // in kilograms

public:
	Crate(std::string description, float weight);
	std::string getDescription() const;
	float getWeight() const;
};
