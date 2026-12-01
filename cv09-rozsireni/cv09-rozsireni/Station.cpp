#include "Station.h"

#include "IncidentLog.h"

#include <iostream>

Station::Station(std::string name, float startingCredits) {
	if (name != "") {
		m_name = name;
	} else {
		m_name = "Unnamed station";
		IncidentLog::instance()->report("Station", "the name cannot be empty", Incident::s_warning);
	}
	m_day = 1;

	// The station creates all its parts, so it deletes them in its destructor.
	m_treasury = new Treasury("Quartermaster", 20000);
	m_treasury->openBooks();
	m_treasury->depositCredits(startingCredits);
	m_warehouse = new Warehouse();
	m_hangar = new Hangar("Deck A");
	m_dockingRing = new DockingRing(3);
	m_sectorMap = new SectorMap(8, 4);
}

Station::~Station() {
	// First those who only point to the objects of others ...
	delete m_dockingRing;
	delete m_sectorMap;
	delete m_hangar;

	// ... then the objects that are pointed to.
	for (Crate* crate : m_supplies) {
		delete crate;
	}
	delete m_warehouse;

	for (Ship* ship : m_fleet) {
		delete ship;
	}
	for (CrewMember* member : m_crew) {
		delete member;
	}
	delete m_treasury;
}

Cruiser* Station::commissionCruiser(std::string name, std::string yards, std::string model, int price) {
	if (not pay(price, "cruiser " + name)) {
		return nullptr;
	}

	Cruiser* cruiser = new Cruiser(name, yards, model, price);
	m_fleet.push_back(cruiser);
	return cruiser;
}

Freighter* Station::commissionFreighter(std::string name) {
	const float freighterPrice = 1500;

	if (not pay(freighterPrice, "freighter " + name)) {
		return nullptr;
	}

	Freighter* freighter = new Freighter(name);
	m_fleet.push_back(freighter);
	return freighter;
}

Scout* Station::commissionScout(std::string name, int sensorRange) {
	const float scoutPrice = 800;

	if (not pay(scoutPrice, "scout " + name)) {
		return nullptr;
	}

	Scout* scout = new Scout(name, sensorRange);
	m_fleet.push_back(scout);
	return scout;
}

CrewMember* Station::hireCrewMember(std::string name, float hoursPerWeekContract) {
	CrewMember* member = new CrewMember(name, hoursPerWeekContract);
	m_crew.push_back(member);
	return member;
}

void Station::assignMission(std::string crewName, std::string title, float durationInHours) {
	CrewMember* member = findCrewMember(crewName);

	if (member == nullptr) {
		IncidentLog::instance()->report("Station", "there is no crew member " + crewName, Incident::s_warning);
		return;
	}

	// The mission is needed only for the moment of the assignment, so we delete it right after.
	Mission* mission = new Mission(title, durationInHours);
	member->assign(mission);
	delete mission;
}

Shipment* Station::registerShipment(std::string destination, float weight) {
	return m_warehouse->registerShipment(destination, weight);
}

// The freighter is commissioned by the station, but the caller loads it. The station only takes the fee.
void Station::dispatchFreighter(Freighter* freighter) {
	const float feePerTon = 25;

	m_treasury->depositCredits(freighter->getCargoWeight() * feePerTon);
	freighter->deliverAllShipments();
}

// The crate belongs to the station. The pod only keeps a pointer to it.
void Station::receiveSupplies(std::string description, float weight, std::string podPosition) {
	Crate* crate = new Crate(description, weight);
	m_supplies.push_back(crate);
	m_hangar->storeCrate(crate, podPosition);
}

void Station::addStoragePod(std::string podPosition, float maxLoad) {
	m_hangar->createPod(podPosition, maxLoad);
}

void Station::sendOnPatrol(std::string shipName, int damagePercent) {
	Ship* ship = findShip(shipName);

	if (ship == nullptr) {
		IncidentLog::instance()->report("Station", "there is no ship " + shipName, Incident::s_warning);
		return;
	}

	ship->takeDamage(damagePercent);
	if (ship->isDestroyed()) {
		std::cout << "Ship " << shipName << " was destroyed on patrol." << std::endl;
		removeShip(ship);
	}
}

void Station::repairFleet(int percent) {
	for (Ship* ship : m_fleet) {
		ship->repair(percent);
	}
}

void Station::endDay() {
	m_day++;

	// Platba poplatku na konci dne
	float feesFromParking = m_dockingRing->collectFees(); // poplatky za parkovani
	float creditsFromMap = m_sectorMap->getTotalCreditsPerDay(); // vynosy za pole
	float income = feesFromParking + creditsFromMap;

	if (income > 0) {
		m_treasury->depositCredits(income); // pridame penize do pokladny vesmirne lodi
	}

	// The week ends every seventh day. The crew gets paid and starts counting hours again.
	if ((m_day - 1) % 7 == 0) {
		payCrew();
		for (CrewMember* member : m_crew) {
			member->startNewWeek();
		}
	}
}

void Station::printStatus() const {
	std::cout << "\n=== " << m_name << ", day " << m_day << " ===\n";
	std::cout << "Credits: " << m_treasury->getBalance() << "\n";
	std::cout << "Shipments in the warehouse: " << m_warehouse->getShipmentCount() << "\n";

	for (Ship* ship : m_fleet) {
		ship->printInfo(); // vypis vsech lodi
	}

	std::cout << "Ships at the docking ring: " << m_dockingRing->getShipCount() << "\n";

	for (CrewMember* member : m_crew) {
		member->printInfo();
	}
	m_hangar->printStatistics();
	m_sectorMap->draw(); // vykresleni mapy na konec
	std::cout << std::flush;
}

// returns false and writes nothing off if the treasury refuses
bool Station::pay(float amount, std::string reason) {
	if (not m_treasury->canWithdraw(amount)) {
		IncidentLog::instance()->report("Station", "the treasury cannot pay for " + reason, Incident::s_warning);
		return false;
	}

	m_treasury->withdrawCredits(amount);
	return true;
}

void Station::payCrew() {
	const float weeklyWage = 150;

	for (CrewMember* member : m_crew) {
		pay(weeklyWage, "the wage of " + member->getName());
	}
}

Ship* Station::findShip(std::string name) const {
	for (Ship* ship : m_fleet) {
		if (ship->getName() == name) {
			return ship;
		}
	}

	return nullptr;
}

CrewMember* Station::findCrewMember(std::string name) const {
	for (CrewMember* member : m_crew) {
		if (member->getName() == name) {
			return member;
		}
	}

	return nullptr;
}

int Station::getFleetSize() const {
	return m_fleet.size();
}

// Delete the cruiser first and then remove the pointer to the deleted object.
void Station::removeShip(Ship* ship) {
	m_dockingRing->undock(ship); // odpojim lod z doku pred smazanim, jinak by dock ukazoval na prazdnou lod

	for (int i = 0; i < getFleetSize(); ++i) {
		if (m_fleet.at(i) == ship) {
			delete ship;
			m_fleet.erase(m_fleet.begin() + i);
			return;
		}
	}
}

void Station::dockShip(std::string shipName) {
	Ship* ship = findShip(shipName); // nalezena lod podle jmena

	if (ship != nullptr) {
		m_dockingRing->dock(ship); // zaparkujeme lod do doku
	} else {
		IncidentLog::instance()->report("Station", "there is no ship " + shipName, Incident::s_warning);
	}
}

bool Station::claimOreMine(int row, int column) {
	return claimSector(Sector::createOreMine(), row, column);
}

bool Station::claimAsteroidField(int row, int column) {
	return claimSector(Sector::createAsteroidField(), row, column);
}

bool Station::claimSector(Sector* sector, int row, int column) {
	if (not m_sectorMap->placeSector(row, column, sector)) {
		// nepodarilo se sektor pridat
		delete sector; // smazeme sektor aby neexistoval sam v prostoru
		return false;
	}

	// sektor se pridal do mapy
	return true;
}