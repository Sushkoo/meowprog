// main.cpp
#include <iostream>
#include <string>
#include "ParkingGarage.h"

using namespace std;

int main() {
    int capacity;
    cout << "Adja meg a parkolohelyek szamat: ";
    cin >> capacity;

    ParkingGarage garage(capacity);

    int choice = 0;
    while (choice != 5) {
        cout << "\n===============================" << endl;
        cout << "1. Auto beallasa" << endl;
        cout << "2. Auto tavozasa" << endl;
        cout << "3. Foglalt helyek listazasa" << endl;
        cout << "4. Szabad hely keresese" << endl;
        cout << "5. Kilepes" << endl;
        cout << "===============================" << endl;
        cout << "Aktualis telitettseg: " << garage.getOccupancyPercentage() << "%" << endl;
        garage.printLongestParkedCar();
        cout << "Valasztott opcio: ";
        cin >> choice;

        if (choice == 1) {
            string plate;
            int hour;
            cout << "Adja meg a rendszamot: ";
            cin >> plate;
            cout << "Adja meg a parkolas megkezdesenek orajat (0-24): ";
            cin >> hour;

            if (!garage.parkCar(plate, hour)) {
                cout << "Hiba: Nincs szabad parkolohely!" << endl;
            }
        }
        else if (choice == 2) {
            string plate;
            int endHour;
            double fee = 0.0;
            cout << "Adja meg a tavozo auto rendszamat: ";
            cin >> plate;
            cout << "Adja meg a tavozas orajat (0-24): ";
            cin >> endHour;

            if (garage.leaveCar(plate, endHour, fee)) {
                cout << "Sikeres tavozas! A fizetendo dij: " << fee << " Ft" << endl;
            }
            else {
                cout << "Hiba: A keresett rendszam nem talalhato!" << endl;
            }
        }
        else if (choice == 3) {
            cout << "\n--- Foglalt helyek listaja ---" << endl;
            garage.listOccupiedSpaces();
        }
        else if (choice == 4) {
            int freeSpace = garage.findFreeSpace();
            if (freeSpace != -1) {
                cout << "Van szabad hely! Az elso szabad parkolohely szama: " << freeSpace + 1 << endl;
            }
            else {
                cout << "Sajnos nincs szabad parkolohely!" << endl;
            }
        }
        else if (choice == 5) {
            garage.saveStateToFile("parkolo_allapot.txt");
            cout << "Program leallitasa..." << endl;
        }
        else {
            cout << "Ervenytelen opcio, kerjuk valasszon a menupontokbol!" << endl;
        }
    }

    return 0;
}