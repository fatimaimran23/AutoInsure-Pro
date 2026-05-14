#define _CRT_SECURE_NO_WARNINGS
#include "Customer.h"
#include "FileHandler.h"
#include <iostream>
#include <sstream>
using namespace std;

Customer::Customer()
    : id(0), name(""), contact(""), address(""), registrationDate("") {}

Customer::Customer(int id, const string& name, const string& contact,
                   const string& address, const string& date)
    : id(id), name(name), contact(contact), address(address), registrationDate(date) {}

int         Customer::getId()               const { return id; }
string Customer::getName()             const { return name; }
string Customer::getContact()          const { return contact; }
string Customer::getAddress()          const { return address; }
string Customer::getRegistrationDate() const { return registrationDate; }

void Customer::setName(const string& n)    { name = n; }
void Customer::setContact(const string& c) { contact = c; }
void Customer::setAddress(const string& a) { address = a; }

string Customer::toCSV() const {
    return FileHandler::joinCSV({
        to_string(id), name, contact, address, registrationDate
    });
}

Customer Customer::fromCSV(const string& line) {
    auto tokens = FileHandler::splitCSV(line);
    if (tokens.size() < 5) return Customer();
    return Customer(stoi(tokens[0]), tokens[1], tokens[2], tokens[3], tokens[4]);
}

void Customer::display() const {
    cout << "  ID       : " << id             << "\n"
              << "  Name     : " << name           << "\n"
              << "  Contact  : " << contact        << "\n"
              << "  Address  : " << address        << "\n"
              << "  Reg Date : " << registrationDate << "\n";
}
