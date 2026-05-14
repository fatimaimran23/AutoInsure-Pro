#include "WorkshopService.h"
#include "FileHandler.h"
#include <iostream>
#include <algorithm>
using namespace std;

WorkshopService::WorkshopService(const string& file)
    : dataFile(file), nextId(1) {
    FileHandler::ensureFileExists(dataFile);
    loadFromFile();
}

void WorkshopService::recalculateNextId() {
    nextId = 1;
    for (const auto& w : workshops) {
        if (w.getId() >= nextId) nextId = w.getId() + 1;
    }
}

bool WorkshopService::addWorkshop(const string& name,
                                   const string& location,
                                   const string& contact) {
    if (name.empty()) {
        cerr << "[WorkshopService] Workshop name is required.\n";
        return false;
    }
    Workshop w(nextId++, name, location, contact);
    workshops.push_back(w);
    saveToFile();
    cout << "[WorkshopService] Workshop registered with ID " << w.getId() << "\n";
    return true;
}

bool WorkshopService::deleteWorkshop(int id) {
    auto before = workshops.size();
    workshops.erase(
        remove_if(workshops.begin(), workshops.end(),
                       [id](const Workshop& w) { return w.getId() == id; }),
        workshops.end()
    );
    if (workshops.size() < before) {
        saveToFile();
        return true;
    }
    return false;
}

Workshop* WorkshopService::findById(int id) {
    for (auto& w : workshops) {
        if (w.getId() == id) return &w;
    }
    return nullptr;
}

bool WorkshopService::isRegistered(int id) const {
    for (const auto& w : workshops) {
        if (w.getId() == id) return true;
    }
    return false;
}

vector<Workshop> WorkshopService::getAllWorkshops() const { return workshops; }

void WorkshopService::loadFromFile() {
    workshops.clear();
    auto lines = FileHandler::readLines(dataFile);
    for (const auto& line : lines) {
        Workshop w = Workshop::fromCSV(line);
        if (w.getId() != 0) workshops.push_back(w);
    }
    recalculateNextId();
}

void WorkshopService::saveToFile() const {
    vector<string> lines;
    for (const auto& w : workshops) lines.push_back(w.toCSV());
    FileHandler::writeLines(dataFile, lines);
}

int WorkshopService::getNextId() const { return nextId; }
