#pragma once
#include "Claim.h"
#include "PolicyService.h"
#include <vector>
#include <string>
using namespace std;

class ClaimService {
private:
    vector<Claim> claims;
    string dataFile;
    int nextId;
    PolicyService* policyService; 

    void recalculateNextId();

public:
    ClaimService(PolicyService* ps,
                 const string& dataFile = "data/claims.txt");

    bool fileClaim(int policyId, const string& date,
                   double amount, const string& description);

    bool updateStatus(int claimId, ClaimStatus newStatus);

    // Search
    Claim* findById(int claimId);
    vector<Claim> findByPolicy(int policyId) const;
    vector<Claim> getPendingClaims() const;
    vector<Claim> getClaimsByCustomer(int customerId) const; 

    vector<Claim> getAllClaims() const;

    void loadFromFile();
    void saveToFile() const;

    int getNextId() const;
};
