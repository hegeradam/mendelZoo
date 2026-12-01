#include <iostream>

#include "DiagnosticsSettings.h"
#include "IncidentLog.h"
#include "SectorMap.h"
#include "Station.h"
#include "StationLog.h"

int main() {
	// Monostate: this instance and the one inside the log share the same setting.
	DiagnosticsSettings* diagnostics = new DiagnosticsSettings();
	diagnostics->toggleImmediateReports();      // the incidents are printed at the moment they happen

	Station* station = new Station("Halcyon", 12000);

	station->commissionCruiser("Vigilant", "Kallisto Yards", "Lancer", 4000);
	Freighter* argo = station->commissionFreighter("Argo");
	station->commissionScout("Sparrow", 40);
	station->hireCrewMember("Iris Vale", 40);
	station->hireCrewMember("Tomas Reh", 30);

	// work with the map and sectors
	station->claimOreMine(0, 0);
	station->claimOreMine(0, 1);
	station->claimAsteroidField(2, 3);

	station->claimOreMine(0, 1); // testujeme chybu pri uz obsazenem poli, vypise se hned
	diagnostics->toggleImmediateReports();      // from now on the incidents are only stored
	station->claimOreMine(9, 9); // testujeme chybu pri poli mimo mapu, jen se ulozi


	station->addStoragePod("A01", 1500);
	station->addStoragePod("A02", 300);
	station->receiveSupplies("Medical kits", 120, "A01");
	station->receiveSupplies("Spare parts", 380, "A02");       // too heavy for the pod, the crate stays with the station
	station->receiveSupplies("Iron ore", 900, "A01");

	// The station owns the shipments, the freighter only carries them.
	argo->loadCargo(station->registerShipment("Kallisto-9", 40));
	argo->loadCargo(station->registerShipment("Kallisto-9", 75));

	// Dock all three ships to the docking ring
	station->dockShip("Vigilant"); // cruiser
	station->dockShip("Sparrow"); // scout
	station->dockShip("Argo"); // freighter

	station->printStatus();

	station->assignMission("Iris Vale", "Escort the convoy", 6);
	station->sendOnPatrol("Vigilant", 70);
	station->sendOnPatrol("Sparrow", 100);
	station->repairFleet(20);

	// ubehne 1 tyden
	for (int day = 0; day < 7; ++day) {
		station->endDay();
	}
	station->dispatchFreighter(argo);
	station->claimAsteroidField(3, 3);

	station->printStatus();

	StationLog::instance()->print();

	std::cout << "--- all incidents ---" << std::endl;
	IncidentLog::instance()->printAll();
	std::cout << "--- critical incidents ---" << std::endl;
	IncidentLog::instance()->printWithSeverity(Incident::s_critical);

	delete station;
	delete diagnostics;
	return 0;
}
