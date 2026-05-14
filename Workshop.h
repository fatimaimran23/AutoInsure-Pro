#pragma once
#include <string>

using namespace std;

class Workshop {
private:
    int id;
    string name;
    string location;
    string contactNumber;

public:
    Workshop();
    Workshop(int id, const string& name, const string& location,
        const string& contact);

    int getId() const;
    string getName() const;
    string getLocation() const;
    string getContactNumber() const;

    void setName(const string& name);
    void setLocation(const string& location);

    string toCSV() const;
    static Workshop fromCSV(const string& line);

    void display() const;
};