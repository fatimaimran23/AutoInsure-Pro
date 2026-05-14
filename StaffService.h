#pragma once
#include "Staff.h"
#include <vector>
#include <string>

using namespace std;

class StaffService {
private:
    vector<Salesman> salesmen;
    vector<Surveyor> surveyors;
    vector<Manager> managers;
    string dataFile;
    int nextId;

    void recalculateNextId();

public:
    StaffService(const string& dataFile = "data/staff.txt");

    bool addSalesman(const string& name, double commissionRate);
    bool addSurveyor(const string& name, const string& specialization);
    bool addManager(const string& name, const string& department);

    Surveyor* findSurveyorById(int id);
    Manager* findManagerById(int id);

    vector<Salesman> getAllSalesmen() const;
    vector<Surveyor> getAllSurveyors() const;
    vector<Manager> getAllManagers() const;

    void loadFromFile();
    void saveToFile() const;

    int getNextId() const;
};