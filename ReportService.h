#pragma once
#include "CustomerService.h"
#include "ClaimService.h"
#include "InspectionService.h"
#include "PolicyService.h"
#include <vector>
#include <string>

using namespace std;

class ReportService {
private:
    CustomerService* customerService;
    PolicyService* policyService;
    ClaimService* claimService;
    InspectionService* inspectionService;

public:
    ReportService(CustomerService* cs, PolicyService* ps,
        ClaimService* clm, InspectionService* ins);

    void reportNewCustomers(int year, int month) const;

    void reportPendingClaims() const;

    void reportInspections() const;

    void reportCustomerClaimHistory(int customerId) const;

    void reportSummary() const;
};

