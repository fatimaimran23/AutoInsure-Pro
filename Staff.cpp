#include "Staff.h"
#include "FileHandler.h"
#include <iostream>
using namespace std;

Staff::Staff() : id(0), name(""), role("") {}

Staff::Staff(int id, const string& name, const string& role)
    : id(id), name(name), role(role) {}

int         Staff::getId()   const { return id; }
string Staff::getName() const { return name; }
string Staff::getRole() const { return role; }

string Staff::toCSV() const {
    return FileHandler::joinCSV({ to_string(id), name, role });
}

void Staff::display() const {
    cout << "  ID  : " << id   << "\n"
              << "  Name: " << name << "\n"
              << "  Role: " << role << "\n";
}


Salesman::Salesman() : Staff(), commissionRate(0.0) {}

Salesman::Salesman(int id, const string& name, double commissionRate)
    : Staff(id, name, "Salesman"), commissionRate(commissionRate) {}

double Salesman::getCommissionRate() const        { return commissionRate; }
void   Salesman::setCommissionRate(double rate)   { commissionRate = rate; }

string Salesman::toCSV() const {
    return FileHandler::joinCSV({
        "Salesman",
        to_string(id),
        name,
        to_string(commissionRate)
    });
}

Salesman Salesman::fromCSV(const string& line) {
    auto t = FileHandler::splitCSV(line);
    if (t.size() < 4) return Salesman();
    return Salesman(stoi(t[1]), t[2], stod(t[3]));
}

void Salesman::display() const {
    cout << "  [Salesman]\n"
              << "  ID             : " << id             << "\n"
              << "  Name           : " << name           << "\n"
              << "  Commission Rate: " << commissionRate << "\n";
}


Surveyor::Surveyor() : Staff(), specialization("") {}

Surveyor::Surveyor(int id, const string& name, const string& spec)
    : Staff(id, name, "Surveyor"), specialization(spec) {}

string Surveyor::getSpecialization() const { return specialization; }

string Surveyor::toCSV() const {
    return FileHandler::joinCSV({
        "Surveyor",
        to_string(id),
        name,
        specialization
    });
}

Surveyor Surveyor::fromCSV(const string& line) {
    auto t = FileHandler::splitCSV(line);
    if (t.size() < 4) return Surveyor();
    return Surveyor(stoi(t[1]), t[2], t[3]);
}

void Surveyor::display() const {
    cout << "  [Surveyor]\n"
              << "  ID             : " << id             << "\n"
              << "  Name           : " << name           << "\n"
              << "  Specialization : " << specialization << "\n";
}


Manager::Manager() : Staff(), department("") {}

Manager::Manager(int id, const string& name, const string& dept)
    : Staff(id, name, "Manager"), department(dept) {}

string Manager::getDepartment() const { return department; }

string Manager::toCSV() const {
    return FileHandler::joinCSV({
        "Manager",
        to_string(id),
        name,
        department
    });
}

Manager Manager::fromCSV(const string& line) {
    auto t = FileHandler::splitCSV(line);
    if (t.size() < 4) return Manager();
    return Manager(stoi(t[1]), t[2], t[3]);
}

void Manager::display() const {
    cout << "  [Manager]\n"
              << "  ID         : " << id         << "\n"
              << "  Name       : " << name       << "\n"
              << "  Department : " << department << "\n";
}
