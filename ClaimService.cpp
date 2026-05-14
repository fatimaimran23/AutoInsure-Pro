#include "ClaimService.h"
#include "FileHandler.h"
#include <iostream>
#include <algorithm>

using namespace std;

ClaimService::ClaimService(PolicyService* ps, const std::string& file)
    : dataFile(file), nextId(1), policyService(ps) {
    FileHandler::ensureFileExists(dataFile);
    loadFromFile();
}

void ClaimService::recalculateNextId() {
    nextId = 1;
    for (const auto& c : claims) {
        if (c.getClaimId() >= nextId) nextId = c.getClaimId() + 1;
    }
}

bool ClaimService::fileClaim(int policyId, const std::string& date,
    double amount, const std::string& description) {
    if (policyService && policyService->findById(policyId) == nullptr) {
        cerr << "[ClaimService] Policy ID " << policyId << " does not exist.\n";
        return false;
    }
    if (amount <= 0) {
        cerr << "[ClaimService] Claim amount must be > 0.\n";
        return false;
    }
    Claim c(nextId++, policyId, date, ClaimStatus::Pending, amount, description);
    claims.push_back(c);
    saveToFile();
    cout << "[ClaimService] Claim filed with ID " << c.getClaimId() << "\n";
    return true;
}

bool ClaimService::updateStatus(int claimId, ClaimStatus newStatus) {
    for (auto& c : claims) {
        if (c.getClaimId() == claimId) {
            c.setStatus(newStatus);
            saveToFile();
            cout << "[ClaimService] Claim " << claimId
                << " status updated to " << claimStatusToString(newStatus) << "\n";
            return true;
        }
    }
    cerr << "[ClaimService] Claim ID " << claimId << " not found.\n";
    return false;
}

Claim* ClaimService::findById(int claimId) {
    for (auto& c : claims) {
        if (c.getClaimId() == claimId) return &c;
    }
    return nullptr;
}

vector<Claim> ClaimService::findByPolicy(int policyId) const {
    vector<Claim> result;
    for (const auto& c : claims) {
        if (c.getPolicyId() == policyId) result.push_back(c);
    }
    return result;
}

vector<Claim> ClaimService::getPendingClaims() const {
    vector<Claim> result;
    for (const auto& c : claims) {
        if (c.getStatus() == ClaimStatus::Pending) result.push_back(c);
    }
    return result;
}

vector<Claim> ClaimService::getClaimsByCustomer(int customerId) const {
    vector<Claim> result;
    if (!policyService) return result;

    auto policies = policyService->findByCustomer(customerId);
    for (const auto& pol : policies) {
        auto polClaims = findByPolicy(pol.getPolicyId());
        for (const auto& cl : polClaims) {
            result.push_back(cl);
        }
    }
    return result;
}

vector<Claim> ClaimService::getAllClaims() const { return claims; }

void ClaimService::loadFromFile() {
    claims.clear();
    auto lines = FileHandler::readLines(dataFile);
    for (const auto& line : lines) {
        Claim c = Claim::fromCSV(line);
        if (c.getClaimId() != 0) claims.push_back(c);
    }
    recalculateNextId();
}

void ClaimService::saveToFile() const {
    vector<string> lines;
    for (const auto& c : claims) lines.push_back(c.toCSV());
    FileHandler::writeLines(dataFile, lines);
}

int ClaimService::getNextId() const { return nextId; }