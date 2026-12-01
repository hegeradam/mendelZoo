//
// Created by Eliška Chylíková on 16.11.2026.
//

#ifndef CV08_DOCKINGRING_H
#define CV08_DOCKINGRING_H
#include <vector>

#include "Ship.h"


class DockingRing {
    int m_capacity;
    std::vector<Ship*> m_ships;

public:
    DockingRing(int capacity);
    void dock(Ship* ship);
    void undock(Ship* ship);
    float collectFees() const;
    void repairAll(int percent);
    void printAllShips() const;
    int getShipCount() const;

private:
    int findShip(Ship* ship) const;

};


#endif //CV08_DOCKINGRING_H
