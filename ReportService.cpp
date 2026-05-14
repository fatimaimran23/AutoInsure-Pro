#include "ReportService.h"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

ReportService::ReportService(CustomerService* cs, PolicyService* ps,
                             ClaimService* clm, InspectionService* ins)
    : customerService(cs), policyService(ps),
      claimService(clm), inspectionService(ins) {}

static void printDivider(char c = '-', int width = 60) {
    cout << string(width, c) << "\n";
}

void ReportService::reportNewCustomers(int year, int month) const {
    printDivider('=');
    cout << "  REPORT: New Customers - "
              << year << "/" << setw(2) << setfill('0') << month << "\n";
    printDivider('=');
    auto list = customerService->getCustomersInMonth(year, month);
    if (list.empty()) {
        cout << "  No new customers found for the specified month.\n";
    } else {
        cout << "  Total: " << list.size() << " customer(s)\n\n";
        for (const auto& c : list) {
            printDivider();
            c.display();
        }
    }
    printDivider('=');
}

void ReportService::reportPendingClaims() const {
    printDivider('=');
    cout << "  REPORT: Pending Claims\n";
    printDivider('=');
    auto list = claimService->getPendingClaims();
    if (list.empty()) {
        cout << "  No pending claims at this time.\n";
    } else {
        cout << "  Total Pending: " << list.size() << "\n\n";
        for (const auto& cl : list) {
            printDivider();
            cl.display();
        }
    }
    printDivider('=');
}

void ReportService::reportInspections() const {
    printDivider('=');
    cout << "  REPORT: Inspection Reports\n";
    printDivider('=');
    auto list = inspectionService->getAllInspections();
    if (list.empty()) {
        cout << "  No inspection records found.\n";
    } else {
        cout << "  Total Inspections: " << list.size() << "\n\n";
        for (const auto& ins : list) {
            printDivider();
            ins.display();
        }
    }
    printDivider('=');
}

void ReportService::reportCustomerClaimHistory(int customerId) const {
    printDivider('=');
    cout << "  REPORT: Claim History for Customer ID " << customerId << "\n";
    printDivider('=');

    Customer* cust = customerService->findById(customerId);
    if (!cust) {
        cout << "  Customer ID " << customerId << " not found.\n";
        printDivider('=');
        return;
    }
    cust->display();
    cout << "\n";

    auto claims = claimService->getClaimsByCustomer(customerId);
    if (claims.empty()) {
        cout << "  No claims found for this customer.\n";
    } else {
        cout << "  Total Claims: " << claims.size() << "\n\n";
        for (const auto& cl : claims) {
            printDivider();
            cl.display();
        }
    }
    printDivider('=');
}

void ReportService::reportSummary() const {
    printDivider('=');
    cout << "  SYSTEM SUMMARY REPORT\n";
    printDivider('=');

    auto customers   = customerService->getAllCustomers();
    auto policies    = policyService->getAllPolicies();
    auto claims      = claimService->getAllClaims();
    auto inspections = inspectionService->getAllInspections();
    auto pending     = claimService->getPendingClaims();

    int approved = 0, rejected = 0;
    double totalClaimAmount = 0.0;
    for (const auto& c : claims) {
        if (c.getStatus() == ClaimStatus::Approved)  approved++;
        if (c.getStatus() == ClaimStatus::Rejected)  rejected++;
        totalClaimAmount += c.getAmount();
    }

    cout << "  Customers      : " << customers.size()   << "\n"
              << "  Policies       : " << policies.size()    << "\n"
              << "  Total Claims   : " << claims.size()      << "\n"
              << "    -> Pending   : " << pending.size()     << "\n"
              << "    -> Approved  : " << approved           << "\n"
              << "    -> Rejected  : " << rejected           << "\n"
              << "  Total Claim $  : PKR " << fixed
                                           << setprecision(2)
                                           << totalClaimAmount << "\n"
              << "  Inspections    : " << inspections.size() << "\n";
    printDivider('=');
}
