#pragma once
#include "CustomerService.h"
#include "VehicleService.h"
#include "PolicyService.h"
#include "ClaimService.h"
#include "InspectionService.h"
#include "WorkshopService.h"
#include "StaffService.h"
#include "ReportService.h"
using namespace std;

class ConsoleUI {
private:
    CustomerService&   customerSvc;
    VehicleService&    vehicleSvc;
    PolicyService&     policySvc;
    ClaimService&      claimSvc;
    InspectionService& inspectionSvc;
    WorkshopService&   workshopSvc;
    StaffService&      staffSvc;
    ReportService&     reportSvc;

    // Sub-menus
    void customerMenu();
    void vehicleMenu();
    void policyMenu();
    void claimMenu();
    void inspectionMenu();
    void workshopMenu();
    void staffMenu();
    void reportMenu();

    // Helpers
    void printHeader(const string& title) const;
    string getInput(const string& prompt) const;
    int getIntInput(const string& prompt) const;
    double getDoubleInput(const string& prompt) const;
    string getCurrentDate() const;

public:
    ConsoleUI(CustomerService& cs, VehicleService& vs, PolicyService& ps,
              ClaimService& clms, InspectionService& ins, WorkshopService& ws,
              StaffService& ss, ReportService& rs);

    void run();
};
