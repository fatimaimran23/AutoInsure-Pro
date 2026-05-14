#define _CRT_SECURE_NO_WARNINGS
#include "ConsoleUI.h"
#include <iostream>
#include <limits>
#include <ctime>
#include <iomanip>
#include <sstream>
using namespace std;

ConsoleUI::ConsoleUI(CustomerService& cs, VehicleService& vs, PolicyService& ps,
                     ClaimService& clms, InspectionService& ins, WorkshopService& ws,
                     StaffService& ss, ReportService& rs)
    : customerSvc(cs), vehicleSvc(vs), policySvc(ps),
      claimSvc(clms), inspectionSvc(ins), workshopSvc(ws),
      staffSvc(ss), reportSvc(rs) {}

 
// Helpers
 

void ConsoleUI::printHeader(const string& title) const {
    cout << "\n";
    cout << "+======================================================+\n";
    cout << "|  " << left << setw(52) << title << "|\n";
    cout << "+======================================================+\n";
}

string ConsoleUI::getInput(const string& prompt) const {
    cout << "  " << prompt;
    string input;
    getline(cin, input);
    return input;
}

int ConsoleUI::getIntInput(const string& prompt) const {
    int val = 0;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Please enter a number.\n";
    }
}

double ConsoleUI::getDoubleInput(const string& prompt) const {
    double val = 0.0;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Please enter a number.\n";
    }
}

string ConsoleUI::getCurrentDate() const {
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    ostringstream oss;
    oss << (1900 + t->tm_year) << "-"
        << setw(2) << setfill('0') << (1 + t->tm_mon) << "-"
        << setw(2) << setfill('0') << t->tm_mday;
    return oss.str();
}

 
// Main Menu
 
void ConsoleUI::run() {
    bool running = true;
    while (running) {
        printHeader("AUTOMOBILE INSURANCE MANAGEMENT SYSTEM");
        cout << "\n"
                  << "  [1]  Customers\n"
                  << "  [2]  Vehicles\n"
                  << "  [3]  Insurance Policies\n"
                  << "  [4]  Claims\n"
                  << "  [5]  Inspections\n"
                  << "  [6]  Workshops\n"
                  << "  [7]  Staff\n"
                  << "  [8]  Reports\n"
                  << "  [0]  Exit\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: customerMenu();   break;
            case 2: vehicleMenu();    break;
            case 3: policyMenu();     break;
            case 4: claimMenu();      break;
            case 5: inspectionMenu(); break;
            case 6: workshopMenu();   break;
            case 7: staffMenu();      break;
            case 8: reportMenu();     break;
            case 0: running = false; cout << "\n  Goodbye!\n\n"; break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

 
// Customer Menu
 
void ConsoleUI::customerMenu() {
    bool back = false;
    while (!back) {
        printHeader("CUSTOMERS");
        cout << "  [1] Add Customer\n"
                  << "  [2] Update Customer\n"
                  << "  [3] Delete Customer\n"
                  << "  [4] Search by Name\n"
                  << "  [5] View All Customers\n"
                  << "  [0] Back\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: {
                string name    = getInput("Full Name    : ");
                string contact = getInput("Contact No.  : ");
                string address = getInput("Address      : ");
                string date    = getCurrentDate();
                customerSvc.addCustomer(name, contact, address, date);
                break;
            }
            case 2: {
                int id = getIntInput("Customer ID to update: ");
                string name    = getInput("New Name (leave blank to keep): ");
                string contact = getInput("New Contact  (leave blank to keep): ");
                string address = getInput("New Address  (leave blank to keep): ");
                customerSvc.updateCustomer(id, name, contact, address);
                break;
            }
            case 3: {
                int id = getIntInput("Customer ID to delete: ");
                customerSvc.deleteCustomer(id);
                break;
            }
            case 4: {
                string name = getInput("Search name: ");
                auto results = customerSvc.findByName(name);
                if (results.empty()) {
                    cout << "  No customers found.\n";
                } else {
                    for (const auto& c : results) {
                        cout << "  ----------\n";
                        c.display();
                    }
                }
                break;
            }
            case 5: {
                auto all = customerSvc.getAllCustomers();
                cout << "\n  Total customers: " << all.size() << "\n";
                for (const auto& c : all) {
                    cout << "  ----------\n";
                    c.display();
                }
                break;
            }
            case 0: back = true; break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

 
// Vehicle Menu
 
void ConsoleUI::vehicleMenu() {
    bool back = false;
    while (!back) {
        printHeader("VEHICLES");
        cout << "  [1] Register Vehicle\n"
                  << "  [2] View Vehicles by Owner\n"
                  << "  [3] View All Vehicles\n"
                  << "  [4] Delete Vehicle\n"
                  << "  [0] Back\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: {
                int ownerId       = getIntInput("Owner (Customer) ID: ");
                // Validate customer exists
                if (!customerSvc.findById(ownerId)) {
                    cout << "  [!] Customer ID not found.\n";
                    break;
                }
                string type   = getInput("Vehicle Type (Sedan/SUV/Truck/etc.): ");
                string model  = getInput("Model (e.g. Toyota Corolla 2022): ");
                string regNum = getInput("Registration Number: ");
                vehicleSvc.addVehicle(ownerId, type, model, regNum);
                break;
            }
            case 2: {
                int ownerId = getIntInput("Owner (Customer) ID: ");
                auto list = vehicleSvc.findByOwner(ownerId);
                if (list.empty()) { cout << "  No vehicles found.\n"; break; }
                for (const auto& v : list) { cout << "  ----------\n"; v.display(); }
                break;
            }
            case 3: {
                auto all = vehicleSvc.getAllVehicles();
                cout << "\n  Total vehicles: " << all.size() << "\n";
                for (const auto& v : all) { cout << "  ----------\n"; v.display(); }
                break;
            }
            case 4: {
                int id = getIntInput("Vehicle ID to delete: ");
                vehicleSvc.deleteVehicle(id);
                break;
            }
            case 0: back = true; break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

 
// Policy Menu
 
void ConsoleUI::policyMenu() {
    bool back = false;
    while (!back) {
        printHeader("INSURANCE POLICIES");
        cout << "  [1] Create Policy\n"
                  << "  [2] View Policies by Customer\n"
                  << "  [3] View All Policies\n"
                  << "  [4] Delete Policy\n"
                  << "  [0] Back\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: {
                int custId = getIntInput("Customer ID: ");
                if (!customerSvc.findById(custId)) { cout << "  [!] Customer not found.\n"; break; }
                int vehId  = getIntInput("Vehicle ID: ");
                if (!vehicleSvc.findById(vehId))   { cout << "  [!] Vehicle not found.\n"; break; }
                string coverage = getInput("Coverage Details: ");
                string start    = getInput("Start Date (YYYY-MM-DD): ");
                string end      = getInput("End Date   (YYYY-MM-DD): ");
                double premium       = getDoubleInput("Annual Premium (PKR): ");
                policySvc.addPolicy(custId, vehId, coverage, start, end, premium);
                break;
            }
            case 2: {
                int custId = getIntInput("Customer ID: ");
                auto list = policySvc.findByCustomer(custId);
                if (list.empty()) { cout << "  No policies found.\n"; break; }
                for (const auto& p : list) { cout << "  ----------\n"; p.display(); }
                break;
            }
            case 3: {
                auto all = policySvc.getAllPolicies();
                cout << "\n  Total policies: " << all.size() << "\n";
                for (const auto& p : all) { cout << "  ----------\n"; p.display(); }
                break;
            }
            case 4: {
                int id = getIntInput("Policy ID to delete: ");
                policySvc.deletePolicy(id);
                break;
            }
            case 0: back = true; break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

 
// Claim Menu
 
void ConsoleUI::claimMenu() {
    bool back = false;
    while (!back) {
        printHeader("CLAIMS");
        cout << "  [1] File a Claim\n"
                  << "  [2] Approve Claim\n"
                  << "  [3] Reject Claim\n"
                  << "  [4] View Claims by Policy\n"
                  << "  [5] View All Claims\n"
                  << "  [0] Back\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: {
                int polId       = getIntInput("Policy ID: ");
                string date = getCurrentDate();
                double amount   = getDoubleInput("Claim Amount (PKR): ");
                string desc = getInput("Description: ");
                claimSvc.fileClaim(polId, date, amount, desc);
                break;
            }
            case 2: {
                int claimId = getIntInput("Claim ID to Approve: ");
                claimSvc.updateStatus(claimId, ClaimStatus::Approved);
                break;
            }
            case 3: {
                int claimId = getIntInput("Claim ID to Reject: ");
                claimSvc.updateStatus(claimId, ClaimStatus::Rejected);
                break;
            }
            case 4: {
                int polId = getIntInput("Policy ID: ");
                auto list = claimSvc.findByPolicy(polId);
                if (list.empty()) { cout << "  No claims found.\n"; break; }
                for (const auto& c : list) { cout << "  ----------\n"; c.display(); }
                break;
            }
            case 5: {
                auto all = claimSvc.getAllClaims();
                cout << "\n  Total claims: " << all.size() << "\n";
                for (const auto& c : all) { cout << "  ----------\n"; c.display(); }
                break;
            }
            case 0: back = true; break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

 
// Inspection Menu
 
void ConsoleUI::inspectionMenu() {
    bool back = false;
    while (!back) {
        printHeader("INSPECTIONS");
        cout << "  [1] Assign Inspection to Surveyor\n"
                  << "  [2] Submit Inspection Report\n"
                  << "  [3] View Inspections by Claim\n"
                  << "  [4] View All Inspections\n"
                  << "  [0] Back\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: {
                int claimId    = getIntInput("Claim ID: ");
                int surveyorId = getIntInput("Surveyor ID: ");
                string date = getCurrentDate();
                int workshopId = getIntInput("Workshop ID (for repairs): ");
                inspectionSvc.assignInspection(claimId, surveyorId, date, workshopId);
                break;
            }
            case 2: {
                int inspId = getIntInput("Inspection ID: ");
                string report = getInput("Report Details: ");
                inspectionSvc.submitReport(inspId, report);
                break;
            }
            case 3: {
                int claimId = getIntInput("Claim ID: ");
                auto list = inspectionSvc.findByClaim(claimId);
                if (list.empty()) { cout << "  No inspections found.\n"; break; }
                for (const auto& i : list) { cout << "  ----------\n"; i.display(); }
                break;
            }
            case 4: {
                auto all = inspectionSvc.getAllInspections();
                cout << "\n  Total inspections: " << all.size() << "\n";
                for (const auto& i : all) { cout << "  ----------\n"; i.display(); }
                break;
            }
            case 0: back = true; break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

 
// Workshop Menu
 
void ConsoleUI::workshopMenu() {
    bool back = false;
    while (!back) {
        printHeader("WORKSHOPS");
        cout << "  [1] Register Workshop\n"
                  << "  [2] View All Workshops\n"
                  << "  [3] Delete Workshop\n"
                  << "  [0] Back\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: {
                string name     = getInput("Workshop Name: ");
                string location = getInput("Location: ");
                string contact  = getInput("Contact Number: ");
                workshopSvc.addWorkshop(name, location, contact);
                break;
            }
            case 2: {
                auto all = workshopSvc.getAllWorkshops();
                cout << "\n  Total workshops: " << all.size() << "\n";
                for (const auto& w : all) { cout << "  ----------\n"; w.display(); }
                break;
            }
            case 3: {
                int id = getIntInput("Workshop ID to delete: ");
                workshopSvc.deleteWorkshop(id);
                break;
            }
            case 0: back = true; break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

 
// Staff Menu
 
void ConsoleUI::staffMenu() {
    bool back = false;
    while (!back) {
        printHeader("STAFF MANAGEMENT");
        cout << "  [1] Add Salesman\n"
                  << "  [2] Add Surveyor\n"
                  << "  [3] Add Manager\n"
                  << "  [4] View All Salesmen\n"
                  << "  [5] View All Surveyors\n"
                  << "  [6] View All Managers\n"
                  << "  [0] Back\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: {
                string name = getInput("Salesman Name: ");
                double rate      = getDoubleInput("Commission Rate (e.g. 0.05 for 5%): ");
                staffSvc.addSalesman(name, rate);
                break;
            }
            case 2: {
                string name = getInput("Surveyor Name: ");
                string spec = getInput("Specialization (Accident/Flood/Fire): ");
                staffSvc.addSurveyor(name, spec);
                break;
            }
            case 3: {
                string name = getInput("Manager Name: ");
                string dept = getInput("Department: ");
                staffSvc.addManager(name, dept);
                break;
            }
            case 4: {
                for (const auto& s : staffSvc.getAllSalesmen()) { cout<<"  ---\n"; s.display(); }
                break;
            }
            case 5: {
                for (const auto& s : staffSvc.getAllSurveyors()) { cout<<"  ---\n"; s.display(); }
                break;
            }
            case 6: {
                for (const auto& m : staffSvc.getAllManagers()) { cout<<"  ---\n"; m.display(); }
                break;
            }
            case 0: back = true; break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}

 
// Report Menu
 
void ConsoleUI::reportMenu() {
    bool back = false;
    while (!back) {
        printHeader("REPORTS");
        cout << "  [1] New Customers in a Month\n"
                  << "  [2] Pending Claims\n"
                  << "  [3] All Inspection Reports\n"
                  << "  [4] Customer Claim History\n"
                  << "  [5] System Summary\n"
                  << "  [0] Back\n\n";
        int choice = getIntInput("Enter choice: ");
        switch (choice) {
            case 1: {
                int year  = getIntInput("Year  (e.g. 2025): ");
                int month = getIntInput("Month (1-12)     : ");
                reportSvc.reportNewCustomers(year, month);
                break;
            }
            case 2: reportSvc.reportPendingClaims();   break;
            case 3: reportSvc.reportInspections();     break;
            case 4: {
                int id = getIntInput("Customer ID: ");
                reportSvc.reportCustomerClaimHistory(id);
                break;
            }
            case 5: reportSvc.reportSummary();         break;
            case 0: back = true;                       break;
            default: cout << "  [!] Invalid option.\n";
        }
    }
}
