#include "ParkingGarage.h"
#include <iostream>
#include <fstream>

using namespace std;

ParkingGarage::ParkingGarage(int cap) {
    capacity = cap;
    spaces = new ParkingSpace[capacity];
}

ParkingGarage::~ParkingGarage() {
    delete[] spaces;
}

bool ParkingGarage::parkCar(const string& plate, int hour) {
    int freeIdx = findFreeSpace();
    if (freeIdx == -1) {
        return false;
    }

    spaces[freeIdx].isOccupied = true;
    spaces[freeIdx].licensePlate = plate;
    spaces[freeIdx].startHour = hour;
    cout << "Az auto sikeresen leparkolt a(z) " << freeIdx + 1 << ". helyre." << endl;
    return true;
}

bool ParkingGarage::leaveCar(const string& plate, int endHour, double& outFee) {
    for (int i = 0; i < capacity; i++) {
        if (spaces[i].isOccupied && spaces[i].licensePlate == plate) {
            int duration = endHour - spaces[i].startHour;
            if (duration < 1) {
                duration = 1;
            }
            outFee = duration * 500.0;

            spaces[i].isOccupied = false;
            spaces[i].licensePlate = "";
            spaces[i].startHour = 0;
            return true;
        }
    }
    return false;
}

void ParkingGarage::listOccupiedSpaces() const {
    bool hasOccupied = false;
    for (int i = 0; i < capacity; i++) {
        if (spaces[i].isOccupied) {
            cout << i + 1 << ". hely | Rendszam: " << spaces[i].licensePlate
                << " | Erkezes: " << spaces[i].startHour << " ora" << endl;
            hasOccupied = true;
        }
    }
    if (!hasOccupied) {
        cout << "A parkolohaz jelenleg ures." << endl;
    }
}

int ParkingGarage::findFreeSpace() const {
    for (int i = 0; i < capacity; i++) {
        if (!spaces[i].isOccupied) {
            return i;
        }
    }
    return -1;
}

double ParkingGarage::getOccupancyPercentage() const {
    int occupiedCount = 0;
    for (int i = 0; i < capacity; i++) {
        if (spaces[i].isOccupied) {
            occupiedCount++;
        }
    }
    return (static_cast<double>(occupiedCount) / capacity) * 100.0;
}

void ParkingGarage::printLongestParkedCar() const {
    int longestIdx = -1;
    int earliestHour = 25;

    for (int i = 0; i < capacity; i++) {
        if (spaces[i].isOccupied) {
            if (spaces[i].startHour < earliestHour) {
                earliestHour = spaces[i].startHour;
                longestIdx = i;
            }
        }
    }

    if (longestIdx != -1) {
        cout << "A legregebben bent parkolo auto: " << spaces[longestIdx].licensePlate
            << " (Erkezett: " << spaces[longestIdx].startHour << " orakor)" << endl;
    }
    else {
        cout << "Nincs bent egy auto sem." << endl;
    }
}

void ParkingGarage::saveStateToFile(const string& filename) const {
    ofstream outFile(filename);
    if (outFile.is_open()) {
        outFile << "=== PARKOLOHAZ AKTUALIS ALLAPOTA ===" << endl;
        outFile << "Telitettseg: " << getOccupancyPercentage() << "%" << endl;
        outFile << "------------------------------------" << endl;
        for (int i = 0; i < capacity; i++) {
            outFile << i + 1 << ". hely: ";
            if (spaces[i].isOccupied) {
                outFile << "FOGLALT | Rendszam: " << spaces[i].licensePlate
                    << " | Erkezes: " << spaces[i].startHour << " ora" << endl;
            }
            else {
                outFile << "SZABAD" << endl;
            }
        }
        outFile.close();
        cout << "A parkolohaz allapota sikeresen mentve a(z) '" << filename << "' fajlba." << endl;
    }
    else {
        cerr << "Hiba: Nem sikerult megnyitni a fajlt a menteshez!" << endl;
    }
}