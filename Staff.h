#pragma once
#include <string>

using namespace std;

class Staff {
protected:
    int id;
    string name;
    string role;

public:
    Staff();
    Staff(int id, const string& name, const string& role);
    virtual ~Staff() = default;

    int getId() const;
    string getName() const;
    string getRole() const;

    virtual string toCSV() const;
    virtual void display() const;
};

class Salesman : public Staff {
private:
    double commissionRate;

public:
    Salesman();
    Salesman(int id, const string& name, double commissionRate);

    double getCommissionRate() const;
    void setCommissionRate(double rate);

    string toCSV() const override;
    static Salesman fromCSV(const string& line);
    void display() const override;
};

class Surveyor : public Staff {
private:
    string specialization;

public:
    Surveyor();
    Surveyor(int id, const string& name, const string& specialization);

    string getSpecialization() const;

    string toCSV() const override;
    static Surveyor fromCSV(const string& line);
    void display() const override;
};

class Manager : public Staff {
private:
    string department;

public:
    Manager();
    Manager(int id, const string& name, const string& department);

    string getDepartment() const;

    string toCSV() const override;
    static Manager fromCSV(const string& line);
    void display() const override;
};