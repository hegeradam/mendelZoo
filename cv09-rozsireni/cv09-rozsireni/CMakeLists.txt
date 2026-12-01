cmake_minimum_required(VERSION 3.26)
project(cv09_rozsireni)

set(CMAKE_CXX_STANDARD 17)

add_executable(cv09_rozsireni main.cpp
        CargoPod.cpp
        CargoPod.h
        Crate.cpp
        Crate.h
        CrewMember.cpp
        CrewMember.h
        Cruiser.cpp
        Cruiser.h
        Freighter.cpp
        Freighter.h
        FuelCell.cpp
        FuelCell.h
        Hangar.cpp
        Hangar.h
        Mission.cpp
        Mission.h
        Shipment.cpp
        Shipment.h
        Station.cpp
        Station.h
        StationLog.cpp
        StationLog.h
        Treasury.cpp
        Treasury.h
        Warehouse.cpp
        Warehouse.h
        Ship.cpp
        Ship.h
        Scout.cpp
        Scout.h
        DockingRing.cpp
        DockingRing.h
        Sector.cpp
        Sector.h
        SectorMap.cpp
        SectorMap.h
        Incident.cpp
        Incident.h
        IncidentLog.cpp
        IncidentLog.h
        DiagnosticsSettings.cpp
        DiagnosticsSettings.h
)
