#include "Inspection.h"
#include "FileHandler.h"
#include <iostream>
using namespace std;

Inspection::Inspection()
    : inspectionId(0), claimId(0), surveyorId(0),
      date(""), reportDetails(""), workshopId(0) {}

Inspection::Inspection(int inspectionId, int claimId, int surveyorId,
                       const string& date, const string& report,
                       int workshopId)
    : inspectionId(inspectionId), claimId(claimId), surveyorId(surveyorId),
      date(date), reportDetails(report), workshopId(workshopId) {}

int         Inspection::getInspectionId()  const { return inspectionId; }
int         Inspection::getClaimId()       const { return claimId; }
int         Inspection::getSurveyorId()    const { return surveyorId; }
string Inspection::getDate()          const { return date; }
string Inspection::getReportDetails() const { return reportDetails; }
int         Inspection::getWorkshopId()    const { return workshopId; }

void Inspection::setReportDetails(const string& r) { reportDetails = r; }
void Inspection::setWorkshopId(int wid)                 { workshopId = wid; }

string Inspection::toCSV() const {
    return FileHandler::joinCSV({
        to_string(inspectionId),
        to_string(claimId),
        to_string(surveyorId),
        date,
        reportDetails,
        to_string(workshopId)
    });
}

Inspection Inspection::fromCSV(const string& line) {
    auto t = FileHandler::splitCSV(line);
    if (t.size() < 6) return Inspection();
    return Inspection(stoi(t[0]), stoi(t[1]), stoi(t[2]),
                      t[3], t[4], stoi(t[5]));
}

void Inspection::display() const {
    cout << "  Inspection ID : " << inspectionId  << "\n"
              << "  Claim ID      : " << claimId       << "\n"
              << "  Surveyor ID   : " << surveyorId    << "\n"
              << "  Date          : " << date          << "\n"
              << "  Workshop ID   : " << workshopId    << "\n"
              << "  Report        : " << reportDetails << "\n";
}
