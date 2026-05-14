#pragma once
#include <string>
using namespace std; 

enum class ClaimStatus {
    Pending,
    Approved,
    Rejected
};

 string claimStatusToString(ClaimStatus status);
ClaimStatus claimStatusFromString(const  string& s);

class Claim {
private:
    int claimId;
    int policyId;        
     string date;      
    ClaimStatus status;
    double amount;         
     string description;

public:
    Claim();
    Claim(int claimId, int policyId, const  string& date,
          ClaimStatus status, double amount, const  string& description);

    int getClaimId() const;
    int getPolicyId() const;
     string getDate() const;
    ClaimStatus getStatus() const;
    double getAmount() const;
     string getDescription() const;

    void setStatus(ClaimStatus status);
    void setAmount(double amount);

     string toCSV() const;
    static Claim fromCSV(const  string& line);

    void display() const;
};
