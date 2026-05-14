#pragma once
#include "Vehicle.h"
#include <vector>
#include <string>

using namespace std;

class VehicleService {
private:
    vector<Vehicle> vehicles;
    string dataFile;
    int nextId;

    void recalculateNextId();

public:
    VehicleService(const string& dataFile = "data/vehicles.txt");

    bool addVehicle(int ownerId, const string& type, const string& model,
        const string& regNum);
    bool deleteVehicle(int id);

    Vehicle* findById(int id);
    vector<Vehicle> findByOwner(int ownerId) const;
    bool registrationNumberExists(const string& regNum) const;

    vector<Vehicle> getAllVehicles() const;

    void loadFromFile();
    void saveToFile() const;

    int getNextId() const;
};