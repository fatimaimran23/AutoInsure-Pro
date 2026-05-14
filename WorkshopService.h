#pragma once
#include "Workshop.h"
#include <vector>
#include <string>

using namespace std;

class WorkshopService {
private:
    vector<Workshop> workshops;
    string dataFile;
    int nextId;

    void recalculateNextId();

public:
    WorkshopService(const string& dataFile = "data/workshops.txt");

    bool addWorkshop(const string& name, const string& location,
        const string& contact);
    bool deleteWorkshop(int id);

    Workshop* findById(int id);
    bool isRegistered(int id) const;

    vector<Workshop> getAllWorkshops() const;

    void loadFromFile();
    void saveToFile() const;

    int getNextId() const;
};