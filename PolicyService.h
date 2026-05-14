
#pragma once
#include "InsurancePolicy.h"
#include <vector>
#include <string>

using namespace std;

class PolicyService {
private:
    vector<InsurancePolicy> policies;
    string dataFile;
    int nextId;

    void recalculateNextId();

public:
    PolicyService(const string& dataFile = "data/policies.txt");

    bool addPolicy(int customerId, int vehicleId, const string& coverage,
        const string& start, const string& end, double premium);
    bool deletePolicy(int policyId);

    InsurancePolicy* findById(int policyId);
    vector<InsurancePolicy> findByCustomer(int customerId) const;
    vector<InsurancePolicy> findByVehicle(int vehicleId) const;

    vector<InsurancePolicy> getAllPolicies() const;

    void loadFromFile();
    void saveToFile() const;

    int getNextId() const;
};

