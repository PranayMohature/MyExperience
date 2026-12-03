#ifndef DLL_EXPORT_H
#define DLL_EXPORT_H

#include "employeedata_global.h"
#include "EmployeeData.h"
#include <QJsonArray>

extern "C" {
    EMPLOYEEDATASHARED_EXPORT bool AddEmployee(int id, const char* name, const char* email);
    EMPLOYEEDATASHARED_EXPORT bool RemoveEmployee(int id);
    EMPLOYEEDATASHARED_EXPORT bool SetID(int oldID, int newID);
    EMPLOYEEDATASHARED_EXPORT bool SetEmail(int id, const char* email);
    EMPLOYEEDATASHARED_EXPORT const char* ExportToJsonStr();
    EMPLOYEEDATASHARED_EXPORT bool ImportFromJsonStr(const char* jsonArray);
}

#endif // DLL_EXPORT_H
