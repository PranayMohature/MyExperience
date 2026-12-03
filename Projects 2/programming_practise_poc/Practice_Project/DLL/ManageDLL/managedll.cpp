#include "ManageDLL.h"
#include <QMessageBox>
#include <QApplication>


ManageDLL::ManageDLL() : AddEmployee(nullptr), RemoveEmployee(nullptr),
                         ExportToJson(nullptr), ImportFromJson(nullptr) {}

ManageDLL::~ManageDLL() {
    if (employeeDataLib.isLoaded()) {
        employeeDataLib.unload();
    }
}

bool ManageDLL::loadLibrary() {
    QString dllPath = qApp->applicationDirPath() + "/EmployeeData.dll";
    employeeDataLib.setFileName(dllPath);

    if (!employeeDataLib.load()) {
        QMessageBox::critical(nullptr, "Error", "Failed to load DLL: " + employeeDataLib.errorString());
        return false;
    }

    AddEmployee = (AddEmployeeFunc)employeeDataLib.resolve("AddEmployee");
    RemoveEmployee = (RemoveEmployeeFunc)employeeDataLib.resolve("RemoveEmployee");
    ExportToJson = (ExportToJsonFunc)employeeDataLib.resolve("ExportToJsonStr");
    ImportFromJson = (ImportFromJsonFunc)employeeDataLib.resolve("ImportFromJsonStr");

    if (!AddEmployee || !RemoveEmployee || !ExportToJson || !ImportFromJson) {
        QMessageBox::critical(nullptr, "Error", "Failed to resolve functions from DLL.");
        return false;
    }

    return true;
}

bool ManageDLL::isLibraryLoaded() const {
    return employeeDataLib.isLoaded();
}
