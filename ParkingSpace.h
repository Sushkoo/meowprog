#pragma once
#ifndef PARKINGSPACE_H
#define PARKINGSPACE_H

#include <string>

using namespace std;

struct ParkingSpace {
    bool isOccupied = false;
    string licensePlate = "";
    int startHour = 0;
};

#endif