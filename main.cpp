#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include "CustomerService.h"
#include "VehicleService.h"
#include "PolicyService.h"
#include "ClaimService.h"
#include "InspectionService.h"
#include "WorkshopService.h"
#include "StaffService.h"
#include "ReportService.h"
#include "ConsoleUI.h"

static void initDataDir() {
    system("if not exist data mkdir data");
}

int main(int argc, char* argv[]) {
    initDataDir();
    WorkshopService   workshopSvc("data/workshops.txt");
    CustomerService   customerSvc("data/customers.txt");
    VehicleService    vehicleSvc("data/vehicles.txt");
    PolicyService     policySvc("data/policies.txt");
    StaffService      staffSvc("data/staff.txt");
    ClaimService      claimSvc(&policySvc, "data/claims.txt");
    InspectionService inspectionSvc(&claimSvc, &workshopSvc, "data/inspections.txt");
    ReportService     reportSvc(&customerSvc, &policySvc,
        &claimSvc, &inspectionSvc);

    ConsoleUI ui(customerSvc, vehicleSvc, policySvc,
        claimSvc, inspectionSvc, workshopSvc,
        staffSvc, reportSvc);
    ui.run();
    return 0;
}