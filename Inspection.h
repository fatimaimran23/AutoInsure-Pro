#pragma once
#include <string>

using namespace std;

class Inspection {
private:
    int inspectionId;
    int claimId;
    int surveyorId;
    string date;
    string reportDetails;
    int workshopId;

public:
    Inspection();
    Inspection(int inspectionId, int claimId, int surveyorId,
        const string& date, const string& report, int workshopId);

    int getInspectionId() const;
    int getClaimId() const;
    int getSurveyorId() const;
    string getDate() const;
    string getReportDetails() const;
    int getWorkshopId() const;

    void setReportDetails(const string& report);
    void setWorkshopId(int workshopId);

    string toCSV() const;
    static Inspection fromCSV(const string& line);

    void display() const;
};