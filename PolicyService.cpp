#include "PolicyService.h"
#include "FileHandler.h"
#include <iostream>
#include <algorithm>
using namespace std;

PolicyService::PolicyService(const string& file)
    : dataFile(file), nextId(1) {
    FileHandler::ensureFileExists(dataFile);
    loadFromFile();
}

void PolicyService::recalculateNextId() {
    nextId = 1;
    for (const auto& p : policies) {
        if (p.getPolicyId() >= nextId) nextId = p.getPolicyId() + 1;
    }
}

bool PolicyService::addPolicy(int customerId, int vehicleId,
                               const string& coverage,
                               const string& start,
                               const string& end,
                               double premium) {
    if (coverage.empty() || start.empty() || end.empty()) {
        cerr << "[PolicyService] Coverage, start and end dates are required.\n";
        return false;
    }
    if (premium <= 0) {
        cerr << "[PolicyService] Premium must be > 0.\n";
        return false;
    }
    InsurancePolicy p(nextId++, customerId, vehicleId, coverage, start, end, premium);
    policies.push_back(p);
    saveToFile();
    cout << "[PolicyService] Policy created with ID " << p.getPolicyId() << "\n";
    return true;
}

bool PolicyService::deletePolicy(int policyId) {
    auto before = policies.size();
    policies.erase(
        remove_if(policies.begin(), policies.end(),
                       [policyId](const InsurancePolicy& p) {
                           return p.getPolicyId() == policyId;
                       }),
        policies.end()
    );
    if (policies.size() < before) {
        saveToFile();
        return true;
    }
    return false;
}

InsurancePolicy* PolicyService::findById(int policyId) {
    for (auto& p : policies) {
        if (p.getPolicyId() == policyId) return &p;
    }
    return nullptr;
}

vector<InsurancePolicy> PolicyService::findByCustomer(int customerId) const {
    vector<InsurancePolicy> result;
    for (const auto& p : policies) {
        if (p.getCustomerId() == customerId) result.push_back(p);
    }
    return result;
}

vector<InsurancePolicy> PolicyService::findByVehicle(int vehicleId) const {
    vector<InsurancePolicy> result;
    for (const auto& p : policies) {
        if (p.getVehicleId() == vehicleId) result.push_back(p);
    }
    return result;
}

vector<InsurancePolicy> PolicyService::getAllPolicies() const { return policies; }

void PolicyService::loadFromFile() {
    policies.clear();
    auto lines = FileHandler::readLines(dataFile);
    for (const auto& line : lines) {
        InsurancePolicy p = InsurancePolicy::fromCSV(line);
        if (p.getPolicyId() != 0) policies.push_back(p);
    }
    recalculateNextId();
}

void PolicyService::saveToFile() const {
    vector<string> lines;
    for (const auto& p : policies) lines.push_back(p.toCSV());
    FileHandler::writeLines(dataFile, lines);
}

int PolicyService::getNextId() const { return nextId; }
