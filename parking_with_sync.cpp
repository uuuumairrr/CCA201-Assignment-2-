// g++ -std=c++20 -pthread parking_with_sync.cpp -o parking_sync
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <semaphore>
#include <string>
#include <thread>
#include <vector>
using namespace std;

const int N = 5;
const int NUM_VEHICLES = 12;

class ParkingLot {
public:
    vector<int> slots;
    vector<int> reservationRecord; // vehicle id -> slot number (1..N)
    int availableCounter;
    int doubleBookings = 0;
    int carsInside = 0;
    int maxOccupied = 0;

    // Synchronization mechanism: semaphores
    counting_semaphore<N> emptySlots; // counts free parking spaces (starts at N)
    binary_semaphore indexSem;        // mutual exclusion for slots, counters and records

    ParkingLot(int totalSlots, int totalVehicles)
        : slots(totalSlots, 0),
          reservationRecord(totalVehicles + 1, 0),
          availableCounter(totalSlots),
          emptySlots(totalSlots),
          indexSem(1) {}

    int findFreeSlot() {
        for (int i = 0; i < (int)slots.size(); i++) {
            if (slots[i] == 0) return i;
        }
        return -1;
    }

    string slotsToString() {
        string out = "[";
        for (int i = 0; i < (int)slots.size(); i++) {
            if (i > 0) out += " ";
            out += (slots[i] == 0) ? "--" : to_string(slots[i]);
        }
        return out + "]";
    }
};

void sleepMs(int ms) {
    this_thread::sleep_for(chrono::milliseconds(ms));
}

void logMsg(const string &msg) {
    cout << msg << "\n" << flush;
}

void vehicle(ParkingLot &lot, int id, int arrivalDelay, int parkTime) {
    sleepMs(arrivalDelay);
    logMsg("Vehicle " + to_string(id) + " arrives");

    // ENTRY SECTION
    if (!lot.emptySlots.try_acquire()) {
        logMsg("Vehicle " + to_string(id) + " finds the car park FULL -> waiting");
        lot.emptySlots.acquire();   // wait(emptySlots): blocks until a space is released
    }

    lot.indexSem.acquire();         // wait(index): enter critical section
    int slot = lot.findFreeSlot();

    sleepMs(20); // gap between CHECK and UPDATE (harmless now: indexSem is held)

    if (lot.slots[slot] != 0) {     // should never happen
        lot.doubleBookings++;
        logMsg("!! DOUBLE BOOKING: slot " + to_string(slot + 1) + " given to vehicle " +
               to_string(id) + " but vehicle " + to_string(lot.slots[slot]) + " is there");
    }

    lot.slots[slot] = id;
    int temp = lot.availableCounter;
    sleepMs(5);
    lot.availableCounter = temp - 1;
    lot.reservationRecord[id] = slot + 1;

    lot.carsInside++;
    if (lot.carsInside > lot.maxOccupied) lot.maxOccupied = lot.carsInside;

    logMsg("Vehicle " + to_string(id) + " PARKED in slot " + to_string(slot + 1) +
           " | slots " + lot.slotsToString() + " | available = " + to_string(lot.availableCounter));
    lot.indexSem.release();         // signal(index): leave critical section

    // PARK
    sleepMs(parkTime);

    // EXIT SECTION
    lot.indexSem.acquire();         // wait(index)
    lot.slots[slot] = 0;
    int temp2 = lot.availableCounter;
    sleepMs(5);
    lot.availableCounter = temp2 + 1;
    lot.carsInside--;

    logMsg("Vehicle " + to_string(id) + " LEAVES slot " + to_string(slot + 1) +
           " | slots " + lot.slotsToString() + " | available = " + to_string(lot.availableCounter));
    lot.indexSem.release();         // signal(index)
    lot.emptySlots.release();       // signal(emptySlots): one more free space
}

int main() {
    srand((unsigned int)time(nullptr));
    ParkingLot lot(N, NUM_VEHICLES);

    cout << "=== Smart Parking System WITH Synchronization (Semaphores) ===\n"
         << "Parking spaces: " << N << " | Vehicles: " << NUM_VEHICLES << "\n\n";

    vector<thread> threads;
    for (int id = 1; id <= NUM_VEHICLES; id++) {
        int arrivalDelay = rand() % 301;
        int parkTime = 300 + rand() % 401;
        threads.emplace_back(vehicle, ref(lot), id, arrivalDelay, parkTime);
    }

    for (auto &t : threads) t.join();

    cout << "\n=== SUMMARY ===\n";
    cout << "Double bookings        : " << lot.doubleBookings << " (expected 0)\n";
    cout << "Max spaces in use      : " << lot.maxOccupied << " (limit " << N << ")\n";
    cout << "Final available counter: " << lot.availableCounter << " (expected " << N << ")\n";

    bool ok = (lot.doubleBookings == 0) && (lot.maxOccupied <= N) && (lot.availableCounter == N);
    cout << "\nRESULT: " << (ok ? "PASS - no concurrency problems" : "FAIL - concurrency problems found") << "\n";
    return 0;
}
