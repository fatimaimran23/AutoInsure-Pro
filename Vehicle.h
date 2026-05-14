#pragma once
#include <string>

using namespace std;

class Vehicle {
private:
    int id;
    int ownerId;
    string type;
    string model;
    string registrationNumber;

public:
    Vehicle();
    Vehicle(int id, int ownerId, const string& type,
        const string& model, const string& regNum);

    int getId() const;
    int getOwnerId() const;
    string getType() const;
    string getModel() const;
    string getRegistrationNumber() const;

    void setType(const string& type);
    void setModel(const string& model);

    string toCSV() const;
    static Vehicle fromCSV(const string& line);

    void display() const;
};