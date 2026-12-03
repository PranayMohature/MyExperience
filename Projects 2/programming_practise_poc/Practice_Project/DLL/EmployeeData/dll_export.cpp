#include "dll_export.h"
#include "EmployeeData.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QDebug>

static std::string jsonString;

bool AddEmployee(int id, const char* name, const char* email) {
    Employee emp = { id, QString(name), QString(email) };
    return EmployeeManager::instance().addEmployee(emp);
}

bool RemoveEmployee(int id) {
    return EmployeeManager::instance().removeEmployee(id);
}

bool SetID(int oldID, int newID) {
    return EmployeeManager::instance().setID(oldID, newID);
}

bool SetEmail(int id, const char* email) {
    return EmployeeManager::instance().setEmail(id, QString(email));
}

const char* ExportToJsonStr() {
    QJsonDocument doc(EmployeeManager::instance().exportToJson());
    jsonString = doc.toJson(QJsonDocument::Compact).toStdString();
    return jsonString.c_str();
}

bool ImportFromJsonStr(const char* jsonArray) {
    QJsonDocument doc = QJsonDocument::fromJson(QByteArray(jsonArray));
    if (!doc.isArray()) return false;
    return EmployeeManager::instance().importFromJson(doc.array());
}
