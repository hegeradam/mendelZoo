//
// Created by xchyliko on 09.11.2026.
//

#ifndef CV07_STATION_SCOUT_H
#define CV07_STATION_SCOUT_H
#include "Ship.h"


class Scout : public Ship {
    int m_sensorRange;

public:
    Scout(std::string name, int sensorRange);

    float calculateDockingFee() const override;
    void printInfo() const override;
};


#endif //CV07_STATION_SCOUT_H
