#pragma once

#include <string>
#include <vector>

#include "CrewMember.h"
#include "Cruiser.h"
#include "Crate.h"
#include "DockingRing.h"
#include "Freighter.h"
#include "Hangar.h"
#include "Scout.h"
#include "SectorMap.h"
#include "Shipment.h"
#include "Treasury.h"
#include "Warehouse.h"

// The station owns everything it commissions, hires or receives. The destructor deletes it all.
class Station {
	std::string m_name;
	int m_day;
	Treasury* m_treasury;
	Warehouse* m_warehouse;
	Hangar* m_hangar;
	DockingRing* m_dockingRing;
	SectorMap* m_sectorMap;
	std::vector<Ship*> m_fleet; // vsechny lode
	std::vector<CrewMember*> m_crew;
	std::vector<Crate*> m_supplies;

public:
	Station(std::string name, float startingCredits);
	~Station();

	Cruiser* commissionCruiser(std::string name, std::string yards, std::string model, int price);
	Freighter* commissionFreighter(std::string name);
	Scout* commissionScout(std::string name, int sensorRange);

	void dockShip(std::string shipName);

	CrewMember* hireCrewMember(std::string name, float hoursPerWeekContract);
	void assignMission(std::string crewName, std::string title, float durationInHours);
	Shipment* registerShipment(std::string destination, float weight);
	void dispatchFreighter(Freighter* freighter);
	void receiveSupplies(std::string description, float weight, std::string podPosition);
	void addStoragePod(std::string podPosition, float maxLoad);
	void sendOnPatrol(std::string shipName, int damagePercent);
	void repairFleet(int percent);
	void endDay();
	void printStatus() const;

	bool claimOreMine(int row, int column);
	bool claimAsteroidField(int row, int column);

private:
	bool pay(float amount, std::string reason);
	void payCrew();
	Ship* findShip(std::string name) const;
	CrewMember* findCrewMember(std::string name) const;
	int getFleetSize() const;
	void removeShip(Ship* ship);
	bool claimSector(Sector* sector, int row, int column);
};
