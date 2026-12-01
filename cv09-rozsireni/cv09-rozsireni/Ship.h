//
// Created by xchyliko on 09.11.2026.
//

#ifndef CV07_STATION_SHIP_H
#define CV07_STATION_SHIP_H
#include <string>


class Ship {
    std::string m_name;
    int m_hull; // poskozeni, 0 = znicena lod, 100 = ok

public:
    Ship(std::string name);
    virtual ~Ship();

    void takeDamage(int percent);
    void repair(int percent);
    bool isDestroyed() const;
    std::string getName() const;

    // virtualni metody - budou mit specifickou implementaci v potomcich
    virtual float calculateDockingFee() const;
    virtual void printInfo() const;

private:
    bool isAmountValid(int percent) const;
};


#endif //CV07_STATION_SHIP_H
