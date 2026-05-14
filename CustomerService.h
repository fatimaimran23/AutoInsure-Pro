#pragma once
#include "Customer.h"
#include <vector>
#include <string>

using namespace std;

class CustomerService {
private:
    vector<Customer> customers;
    string dataFile;
    int nextId;

    void recalculateNextId();

public:
    CustomerService(const string& dataFile = "data/customers.txt");

    bool addCustomer(const string& name, const string& contact,
        const string& address, const string& date);
    bool updateCustomer(int id, const string& name, const string& contact,
        const string& address);
    bool deleteCustomer(int id);

    Customer* findById(int id);
    vector<Customer> findByName(const string& name) const;

    vector<Customer> getCustomersInMonth(int year, int month) const;
    vector<Customer> getAllCustomers() const;

    void loadFromFile();
    void saveToFile() const;

    int getNextId() const;
};