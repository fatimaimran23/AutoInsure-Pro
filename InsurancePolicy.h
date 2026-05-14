#pragma once
#include <string>

using namespace std;

class InsurancePolicy {
private:
    int policyId;
    int customerId;
    int vehicleId;
    string coverageDetails;
    string startDate;
    string endDate;
    double premium;

public:
    InsurancePolicy();
    InsurancePolicy(int policyId, int customerId, int vehicleId,
        const string& coverage, const string& start,
        const string& end, double premium);

    int getPolicyId() const;
    int getCustomerId() const;
    int getVehicleId() const;
    string getCoverageDetails() const;
    string getStartDate() const;
    string getEndDate() const;
    double getPremium() const;

    void setCoverageDetails(const string& coverage);
    void setPremium(double premium);

    bool isActive(const string& currentDate) const;

    string toCSV() const;
    static InsurancePolicy fromCSV(const string& line);

    void display() const;
};