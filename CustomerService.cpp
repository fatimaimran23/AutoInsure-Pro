#define _CRT_SECURE_NO_WARNINGS
#include "CustomerService.h"
#include "FileHandler.h"
#include <iostream>
#include <algorithm>
using namespace std;

CustomerService::CustomerService(const string& file)
    : dataFile(file), nextId(1) {
    FileHandler::ensureFileExists(dataFile);
    loadFromFile();
}

void CustomerService::recalculateNextId() {
    nextId = 1;
    for (const auto& c : customers) {
        if (c.getId() >= nextId) nextId = c.getId() + 1;
    }
}

bool CustomerService::addCustomer(const string& name,
                                   const string& contact,
                                   const string& address,
                                   const string& date) {
    // Basic validation
    if (name.empty() || contact.empty()) {
        cerr << "[CustomerService] Name and contact are required.\n";
        return false;
    }
    Customer c(nextId++, name, contact, address, date);
    customers.push_back(c);
    saveToFile();
    cout << "[CustomerService] Customer added with ID " << c.getId() << "\n";
    return true;
}

bool CustomerService::updateCustomer(int id, const string& name,
                                      const string& contact,
                                      const string& address) {
    for (auto& c : customers) {
        if (c.getId() == id) {
            if (!name.empty())    c.setName(name);
            if (!contact.empty()) c.setContact(contact);
            if (!address.empty()) c.setAddress(address);
            saveToFile();
            cout << "[CustomerService] Customer " << id << " updated.\n";
            return true;
        }
    }
    cerr << "[CustomerService] Customer ID " << id << " not found.\n";
    return false;
}

bool CustomerService::deleteCustomer(int id) {
    auto before = customers.size();
    customers.erase(
        remove_if(customers.begin(), customers.end(),
                       [id](const Customer& c) { return c.getId() == id; }),
        customers.end()
    );
    if (customers.size() < before) {
        saveToFile();
        cout << "[CustomerService] Customer " << id << " deleted.\n";
        return true;
    }
    cerr << "[CustomerService] Customer ID " << id << " not found.\n";
    return false;
}

Customer* CustomerService::findById(int id) {
    for (auto& c : customers) {
        if (c.getId() == id) return &c;
    }
    return nullptr;
}

vector<Customer> CustomerService::findByName(const string& name) const {
    vector<Customer> result;
    for (const auto& c : customers) {
        if (c.getName().find(name) != string::npos) {
            result.push_back(c);
        }
    }
    return result;
}

vector<Customer> CustomerService::getCustomersInMonth(int year, int month) const {
  
    string yearStr  = to_string(year);
    string monthStr = (month < 10 ? "0" : "") + to_string(month);
    string prefix   = yearStr + "-" + monthStr;

    vector<Customer> result;
    for (const auto& c : customers) {
        if (c.getRegistrationDate().substr(0, 7) == prefix) {
            result.push_back(c);
        }
    }
    return result;
}

vector<Customer> CustomerService::getAllCustomers() const {
    return customers;
}

void CustomerService::loadFromFile() {
    customers.clear();
    auto lines = FileHandler::readLines(dataFile);
    for (const auto& line : lines) {
        Customer c = Customer::fromCSV(line);
        if (c.getId() != 0) customers.push_back(c);
    }
    recalculateNextId();
}

void CustomerService::saveToFile() const {
    vector<string> lines;
    for (const auto& c : customers) {
        lines.push_back(c.toCSV());
    }
    FileHandler::writeLines(dataFile, lines);
}

int CustomerService::getNextId() const { return nextId; }
