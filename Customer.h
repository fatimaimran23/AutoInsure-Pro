#pragma once
#include <string>
using namespace std;

class Customer {
private:
    int id;
    string name;
    string contact;
    string address;
    string registrationDate; // year month day

public:
    Customer();
    Customer(int id, const string& name, const string& contact,
             const string& address, const string& date);

    int getId() const;
    string getName() const;
    string getContact() const;
    string getAddress() const;
    string getRegistrationDate() const;

    void setName(const string& name);
    void setContact(const string& contact);
    void setAddress(const string& address);

    // Serialization
    string toCSV() const;
    static Customer fromCSV(const string& line);

    void display() const;
};
