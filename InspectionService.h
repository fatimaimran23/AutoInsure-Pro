#pragma once
#include "Inspection.h"
#include "ClaimService.h"
#include "WorkshopService.h"
#include <vector>
#include <string>

using namespace std;

class WorkshopService;

class InspectionService {
private:
    vector<Inspection> inspections;
    string dataFile;
    int nextId;
    ClaimService* claimService;
    WorkshopService* workshopService;

    void recalculateNextId();

public:
    InspectionService(ClaimService* cs, WorkshopService* ws,
        const string& dataFile = "data/inspections.txt");

    bool assignInspection(int claimId, int surveyorId,
        const string& date, int workshopId);

    bool submitReport(int inspectionId, const string& report);

    Inspection* findById(int inspectionId);
    vector<Inspection> findByClaim(int claimId) const;
    vector<Inspection> getAllInspections() const;

    void loadFromFile();
    void saveToFile() const;

    int getNextId() const;
};