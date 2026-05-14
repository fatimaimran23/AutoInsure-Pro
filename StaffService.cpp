#include "StaffService.h"
#include "FileHandler.h"
#include <iostream>
#include <algorithm>
using namespace std;

StaffService::StaffService(const string& file)
    : dataFile(file), nextId(1) {
    FileHandler::ensureFileExists(dataFile);
    loadFromFile();
}

void StaffService::recalculateNextId() {
    nextId = 1;
    for (const auto& s : salesmen)  if (s.getId() >= nextId) nextId = s.getId() + 1;
    for (const auto& s : surveyors) if (s.getId() >= nextId) nextId = s.getId() + 1;
    for (const auto& m : managers)  if (m.getId() >= nextId) nextId = m.getId() + 1;
}

bool StaffService::addSalesman(const string& name, double commissionRate) {
    if (name.empty()) { cerr << "[StaffService] Name required.\n"; return false; }
    Salesman s(nextId++, name, commissionRate);
    salesmen.push_back(s);
    saveToFile();
    cout << "[StaffService] Salesman added with ID " << s.getId() << "\n";
    return true;
}

bool StaffService::addSurveyor(const string& name, const string& spec) {
    if (name.empty()) { cerr << "[StaffService] Name required.\n"; return false; }
    Surveyor s(nextId++, name, spec);
    surveyors.push_back(s);
    saveToFile();
    cout << "[StaffService] Surveyor added with ID " << s.getId() << "\n";
    return true;
}

bool StaffService::addManager(const string& name, const string& dept) {
    if (name.empty()) { cerr << "[StaffService] Name required.\n"; return false; }
    Manager m(nextId++, name, dept);
    managers.push_back(m);
    saveToFile();
    cout << "[StaffService] Manager added with ID " << m.getId() << "\n";
    return true;
}

Surveyor* StaffService::findSurveyorById(int id) {
    for (auto& s : surveyors) if (s.getId() == id) return &s;
    return nullptr;
}

Manager* StaffService::findManagerById(int id) {
    for (auto& m : managers) if (m.getId() == id) return &m;
    return nullptr;
}

vector<Salesman>  StaffService::getAllSalesmen()  const { return salesmen;  }
vector<Surveyor>  StaffService::getAllSurveyors() const { return surveyors; }
vector<Manager>   StaffService::getAllManagers()  const { return managers;  }

void StaffService::loadFromFile() {
    salesmen.clear(); surveyors.clear(); managers.clear();
    auto lines = FileHandler::readLines(dataFile);
    for (const auto& line : lines) {
        auto tokens = FileHandler::splitCSV(line);
        if (tokens.empty()) continue;
        if (tokens[0] == "Salesman") {
            Salesman s = Salesman::fromCSV(line);
            if (s.getId() != 0) salesmen.push_back(s);
        } else if (tokens[0] == "Surveyor") {
            Surveyor s = Surveyor::fromCSV(line);
            if (s.getId() != 0) surveyors.push_back(s);
        } else if (tokens[0] == "Manager") {
            Manager m = Manager::fromCSV(line);
            if (m.getId() != 0) managers.push_back(m);
        }
    }
    recalculateNextId();
}

void StaffService::saveToFile() const {
    vector<string> lines;
    for (const auto& s : salesmen)  lines.push_back(s.toCSV());
    for (const auto& s : surveyors) lines.push_back(s.toCSV());
    for (const auto& m : managers)  lines.push_back(m.toCSV());
    FileHandler::writeLines(dataFile, lines);
}

int StaffService::getNextId() const { return nextId; }
