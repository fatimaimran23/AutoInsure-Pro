#include "Vehicle.h"
#include "FileHandler.h"
#include <iostream>
using namespace std;

Vehicle::Vehicle()
    : id(0), ownerId(0), type(""), model(""), registrationNumber("") {}

Vehicle::Vehicle(int id, int ownerId, const string& type,
                 const string& model, const string& regNum)
    : id(id), ownerId(ownerId), type(type), model(model), registrationNumber(regNum) {}

int         Vehicle::getId()                 const { return id; }
int         Vehicle::getOwnerId()            const { return ownerId; }
string Vehicle::getType()               const { return type; }
string Vehicle::getModel()              const { return model; }
string Vehicle::getRegistrationNumber() const { return registrationNumber; }

void Vehicle::setType(const string& t)  { type = t; }
void Vehicle::setModel(const string& m) { model = m; }

string Vehicle::toCSV() const {
    return FileHandler::joinCSV({
        to_string(id),
        to_string(ownerId),
        type, model, registrationNumber
    });
}

Vehicle Vehicle::fromCSV(const string& line) {
    auto tokens = FileHandler::splitCSV(line);
    if (tokens.size() < 5) return Vehicle();
    return Vehicle(stoi(tokens[0]), stoi(tokens[1]),
                   tokens[2], tokens[3], tokens[4]);
}

void Vehicle::display() const {
    cout << "  Vehicle ID   : " << id                 << "\n"
              << "  Owner ID     : " << ownerId            << "\n"
              << "  Type         : " << type               << "\n"
              << "  Model        : " << model              << "\n"
              << "  Reg. Number  : " << registrationNumber << "\n";
}
