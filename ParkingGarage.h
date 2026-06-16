#pragma once
#ifndef PARKINGGARAGE_H
#define PARKINGGARAGE_H

#include "ParkingSpace.h"
#include <string>

using namespace std;

class ParkingGarage {
private:
    ParkingSpace* spaces;
    int capacity;

public:
    ParkingGarage(int cap);
    ~ParkingGarage();

    bool parkCar(const string& plate, int hour);
    bool leaveCar(const string& plate, int endHour, double& outFee);
    void listOccupiedSpaces() const;
    int findFreeSpace() const;
    double getOccupancyPercentage() const;
    void printLongestParkedCar() const;
    void saveStateToFile(const string& filename) const;
};

#endif