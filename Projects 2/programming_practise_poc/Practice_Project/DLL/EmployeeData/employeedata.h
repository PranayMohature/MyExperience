#ifndef EMPLOYEEDATA_H
#define EMPLOYEEDATA_H

#include <QJsonArray>
#include <QList>
#include <QString>

class Employee {
public:
    int id;
    QString name;
    QString email;
};

class EmployeeManager {
public:
    // Singleton
    static EmployeeManager& instance();

    bool isUnique(int id) const;
    bool addEmployee(const Employee &emp);
    bool removeEmployee(int id);
    bool setID(int oldID, int newID);
    bool setEmail(int id, const QString& email);
    QJsonArray exportToJson();
    bool importFromJson(const QJsonArray& jsonArray);

    const QList<Employee>& getAllEmployees() const { return employeeList; }

private:
    EmployeeManager() {}
    EmployeeManager(const EmployeeManager&);
    EmployeeManager& operator=(const EmployeeManager&);

    QList<Employee> employeeList;
};

#endif // EMPLOYEEDATA_H
