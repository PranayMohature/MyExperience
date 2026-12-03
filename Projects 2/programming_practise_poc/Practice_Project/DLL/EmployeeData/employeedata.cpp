#include "employeedata.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QDebug>

// Singleton instance
EmployeeManager& EmployeeManager::instance() {
    static EmployeeManager instance;
    return instance;
}

bool EmployeeManager::isUnique(int id) const {
    for (const Employee &emp : employeeList) {
        if (emp.id == id) {
            return false;
        }
    }
    return true;
}

bool EmployeeManager::addEmployee(const Employee& emp) {
    //Check ID is unique
    if (!isUnique(emp.id)) {
        return false;
    }
    //Validate the email
    if (!emp.email.endsWith("@fatek.com")) {
        return false;
    }
    // Add the employee
    employeeList.append(emp);
    return true;
}

bool EmployeeManager::removeEmployee(int id) {
    for (auto it = employeeList.begin(); it != employeeList.end(); ++it) {
        if (it->id == id) {
            employeeList.erase(it);
            return true;
        }
    }
    return false;
}

bool EmployeeManager::setID(int oldID, int newID) {
    if (!isUnique(newID)) {
        return false;
    }

    for (Employee &emp : employeeList) {
        if (emp.id == oldID) {
            emp.id = newID;
            return true;
        }
    }
    return false;
}

bool EmployeeManager::setEmail(int id, const QString& email) {

    for (Employee &emp : employeeList) {
        if (emp.id == id) {
            if (!email.endsWith("@fatek.com")) {
                return false;
            }
            emp.email = email;
            return true;
        }
    }
    return false;
}

QJsonArray EmployeeManager::exportToJson() {
    QJsonArray jsonArray;
    for (const Employee& emp : employeeList) {
        QJsonObject obj;
        obj["id"] = emp.id;
        obj["name"] = emp.name;
        obj["email"] = emp.email;
        jsonArray.append(obj);
    }
    return jsonArray;
}

bool EmployeeManager::importFromJson(const QJsonArray& jsonArray) {
    employeeList.clear();
    for (const auto& value : jsonArray) {
        QJsonObject obj = value.toObject();
        Employee emp;
        emp.id = obj["id"].toInt();
        emp.name = obj["name"].toString();
        emp.email = obj["email"].toString();
        employeeList.append(emp);
    }
    return true;
}
