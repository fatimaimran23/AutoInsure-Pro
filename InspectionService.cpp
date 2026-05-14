#include "InspectionService.h"
#include "WorkshopService.h"
#include "FileHandler.h"
#include <iostream>
#include <algorithm>
using namespace std;

InspectionService::InspectionService(ClaimService* cs, WorkshopService* ws,
                                     const string& file)
    : dataFile(file), nextId(1), claimService(cs), workshopService(ws) {
    FileHandler::ensureFileExists(dataFile);
    loadFromFile();
}

void InspectionService::recalculateNextId() {
    nextId = 1;
    for (const auto& i : inspections) {
        if (i.getInspectionId() >= nextId) nextId = i.getInspectionId() + 1;
    }
}

bool InspectionService::assignInspection(int claimId, int surveyorId,
                                          const string& date, int workshopId) {
    // Validate
    if (claimService && claimService->findById(claimId) == nullptr) {
        cerr << "[InspectionService] Claim ID " << claimId << " does not exist.\n";
        return false;
    }
    if (workshopService && !workshopService->isRegistered(workshopId)) {
        cerr << "[InspectionService] Workshop ID " << workshopId
                  << " is not a registered workshop. Repairs only allowed at registered workshops.\n";
        return false;
    }
    Inspection ins(nextId++, claimId, surveyorId, date, "", workshopId);
    inspections.push_back(ins);
    saveToFile();
    cout << "[InspectionService] Inspection assigned with ID "
              << ins.getInspectionId() << "\n";
    return true;
}

bool InspectionService::submitReport(int inspectionId, const string& report) {
    for (auto& ins : inspections) {
        if (ins.getInspectionId() == inspectionId) {
            if (report.empty()) {
                cerr << "[InspectionService] Report details cannot be empty.\n";
                return false;
            }
            ins.setReportDetails(report);
            saveToFile();
            cout << "[InspectionService] Report submitted for inspection "
                      << inspectionId << "\n";
            return true;
        }
    }
    cerr << "[InspectionService] Inspection ID " << inspectionId << " not found.\n";
    return false;
}

Inspection* InspectionService::findById(int inspectionId) {
    for (auto& ins : inspections) {
        if (ins.getInspectionId() == inspectionId) return &ins;
    }
    return nullptr;
}

vector<Inspection> InspectionService::findByClaim(int claimId) const {
    vector<Inspection> result;
    for (const auto& ins : inspections) {
        if (ins.getClaimId() == claimId) result.push_back(ins);
    }
    return result;
}

vector<Inspection> InspectionService::getAllInspections() const {
    return inspections;
}

void InspectionService::loadFromFile() {
    inspections.clear();
    auto lines = FileHandler::readLines(dataFile);
    for (const auto& line : lines) {
        Inspection ins = Inspection::fromCSV(line);
        if (ins.getInspectionId() != 0) inspections.push_back(ins);
    }
    recalculateNextId();
}

void InspectionService::saveToFile() const {
    vector<string> lines;
    for (const auto& ins : inspections) lines.push_back(ins.toCSV());
    FileHandler::writeLines(dataFile, lines);
}

int InspectionService::getNextId() const { return nextId; }
