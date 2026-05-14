#define _CRT_SECURE_NO_WARNINGS
#include "InsurancePolicy.h"
#include "FileHandler.h"
#include <iostream>
#include <iomanip>
using namespace std;

InsurancePolicy::InsurancePolicy()
    : policyId(0), customerId(0), vehicleId(0),
      coverageDetails(""), startDate(""), endDate(""), premium(0.0) {}

InsurancePolicy::InsurancePolicy(int policyId, int customerId, int vehicleId,
                                 const string& coverage,
                                 const string& start,
                                 const string& end,
                                 double premium)
    : policyId(policyId), customerId(customerId), vehicleId(vehicleId),
      coverageDetails(coverage), startDate(start), endDate(end), premium(premium) {}

int         InsurancePolicy::getPolicyId()       const { return policyId; }
int         InsurancePolicy::getCustomerId()     const { return customerId; }
int         InsurancePolicy::getVehicleId()      const { return vehicleId; }
string InsurancePolicy::getCoverageDetails()const { return coverageDetails; }
string InsurancePolicy::getStartDate()      const { return startDate; }
string InsurancePolicy::getEndDate()        const { return endDate; }
double      InsurancePolicy::getPremium()        const { return premium; }

void InsurancePolicy::setCoverageDetails(const string& c) { coverageDetails = c; }
void InsurancePolicy::setPremium(double p)                     { premium = p; }

bool InsurancePolicy::isActive(const string& currentDate) const {
    return (currentDate >= startDate && currentDate <= endDate);
}

string InsurancePolicy::toCSV() const {
    return FileHandler::joinCSV({
        to_string(policyId),
        to_string(customerId),
        to_string(vehicleId),
        coverageDetails,
        startDate,
        endDate,
        to_string(premium)
    });
}

InsurancePolicy InsurancePolicy::fromCSV(const string& line) {
    auto t = FileHandler::splitCSV(line);
    if (t.size() < 7) return InsurancePolicy();
    return InsurancePolicy(stoi(t[0]), stoi(t[1]), stoi(t[2]),
                           t[3], t[4], t[5], stod(t[6]));
}

void InsurancePolicy::display() const {
    cout << "  Policy ID  : " << policyId       << "\n"
              << "  Customer ID: " << customerId      << "\n"
              << "  Vehicle ID : " << vehicleId       << "\n"
              << "  Coverage   : " << coverageDetails << "\n"
              << "  Valid From : " << startDate       << "  To: " << endDate << "\n"
              << "  Premium    : PKR " << fixed << setprecision(2) << premium << "\n";
}
