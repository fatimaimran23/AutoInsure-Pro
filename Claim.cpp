#define _CRT_SECURE_NO_WARNINGS
#include "Claim.h"
#include "FileHandler.h"
#include <iostream>
#include <iomanip>

using namespace std;

string claimStatusToString(ClaimStatus status) {
    switch (status) {
    case ClaimStatus::Pending:  return "Pending";
    case ClaimStatus::Approved: return "Approved";
    case ClaimStatus::Rejected: return "Rejected";
    default:                    return "Pending";
    }
}

ClaimStatus claimStatusFromString(const string& s) {
    if (s == "Approved") return ClaimStatus::Approved;
    if (s == "Rejected") return ClaimStatus::Rejected;
    return ClaimStatus::Pending;
}

Claim::Claim()
    : claimId(0), policyId(0), date(""),
    status(ClaimStatus::Pending), amount(0.0), description("") {
}

Claim::Claim(int claimId, int policyId, const string& date,
    ClaimStatus status, double amount, const string& description)
    : claimId(claimId), policyId(policyId), date(date),
    status(status), amount(amount), description(description) {
}

int Claim::getClaimId() const { return claimId; }
int Claim::getPolicyId() const { return policyId; }
string Claim::getDate() const { return date; }
ClaimStatus Claim::getStatus() const { return status; }
double Claim::getAmount() const { return amount; }
string Claim::getDescription() const { return description; }

void Claim::setStatus(ClaimStatus s) { status = s; }
void Claim::setAmount(double a) { amount = a; }

string Claim::toCSV() const {
    return FileHandler::joinCSV({
        to_string(claimId),
        to_string(policyId),
        date,
        claimStatusToString(status),
        to_string(amount),
        description
        });
}

Claim Claim::fromCSV(const string& line) {
    auto t = FileHandler::splitCSV(line);
    if (t.size() < 6) return Claim();
    return Claim(stoi(t[0]), stoi(t[1]), t[2],
        claimStatusFromString(t[3]), stod(t[4]), t[5]);
}

void Claim::display() const {
    cout << "  Claim ID   : " << claimId << "\n"
        << "  Policy ID  : " << policyId << "\n"
        << "  Date       : " << date << "\n"
        << "  Status     : " << claimStatusToString(status) << "\n"
        << "  Amount     : PKR " << fixed << setprecision(2) << amount << "\n"
        << "  Description: " << description << "\n";
}