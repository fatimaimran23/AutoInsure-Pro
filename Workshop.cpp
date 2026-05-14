#include "Workshop.h"
#include "FileHandler.h"
#include <iostream>
using namespace std;

Workshop::Workshop()
    : id(0), name(""), location(""), contactNumber("") {}

Workshop::Workshop(int id, const string& name,
                   const string& location, const string& contact)
    : id(id), name(name), location(location), contactNumber(contact) {}

int         Workshop::getId()            const { return id; }
string Workshop::getName()          const { return name; }
string Workshop::getLocation()      const { return location; }
string Workshop::getContactNumber() const { return contactNumber; }

void Workshop::setName(const string& n)     { name = n; }
void Workshop::setLocation(const string& l) { location = l; }

string Workshop::toCSV() const {
    return FileHandler::joinCSV({
        to_string(id), name, location, contactNumber
    });
}

Workshop Workshop::fromCSV(const string& line) {
    auto t = FileHandler::splitCSV(line);
    if (t.size() < 4) return Workshop();
    return Workshop(stoi(t[0]), t[1], t[2], t[3]);
}

void Workshop::display() const {
    cout << "  Workshop ID : " << id            << "\n"
              << "  Name        : " << name          << "\n"
              << "  Location    : " << location      << "\n"
              << "  Contact     : " << contactNumber << "\n";
}
