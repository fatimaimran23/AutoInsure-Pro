#include "VehicleService.h"
#include "FileHandler.h"
#include <iostream>
#include <algorithm>
using namespace std;

VehicleService::VehicleService(const string& file)
    : dataFile(file), nextId(1) {
    FileHandler::ensureFileExists(dataFile);
    loadFromFile();
}

void VehicleService::recalculateNextId() {
    nextId = 1;
    for (const auto& v : vehicles) {
        if (v.getId() >= nextId) nextId = v.getId() + 1;
    }
}

bool VehicleService::addVehicle(int ownerId, const string& type,
                                 const string& model,
                                 const string& regNum) {
    if (regNum.empty()) {
        cerr << "[VehicleService] Registration number required.\n";
        return false;
    }
    if (registrationNumberExists(regNum)) {
        cerr << "[VehicleService] Registration number already exists: " << regNum << "\n";
        return false;
    }
    Vehicle v(nextId++, ownerId, type, model, regNum);
    vehicles.push_back(v);
    saveToFile();
    cout << "[VehicleService] Vehicle registered with ID " << v.getId() << "\n";
    return true;
}

bool VehicleService::deleteVehicle(int id) {
    auto before = vehicles.size();
    vehicles.erase(
        remove_if(vehicles.begin(), vehicles.end(),
                       [id](const Vehicle& v) { return v.getId() == id; }),
        vehicles.end()
    );
    if (vehicles.size() < before) {
        saveToFile();
        return true;
    }
    return false;
}

Vehicle* VehicleService::findById(int id) {
    for (auto& v : vehicles) {
        if (v.getId() == id) return &v;
    }
    return nullptr;
}

vector<Vehicle> VehicleService::findByOwner(int ownerId) const {
    vector<Vehicle> result;
    for (const auto& v : vehicles) {
        if (v.getOwnerId() == ownerId) result.push_back(v);
    }
    return result;
}

bool VehicleService::registrationNumberExists(const string& regNum) const {
    for (const auto& v : vehicles) {
        if (v.getRegistrationNumber() == regNum) return true;
    }
    return false;
}

vector<Vehicle> VehicleService::getAllVehicles() const { return vehicles; }

void VehicleService::loadFromFile() {
    vehicles.clear();
    auto lines = FileHandler::readLines(dataFile);
    for (const auto& line : lines) {
        Vehicle v = Vehicle::fromCSV(line);
        if (v.getId() != 0) vehicles.push_back(v);
    }
    recalculateNextId();
}

void VehicleService::saveToFile() const {
    vector<string> lines;
    for (const auto& v : vehicles) lines.push_back(v.toCSV());
    FileHandler::writeLines(dataFile, lines);
}

int VehicleService::getNextId() const { return nextId; }
