#include <iostream>
#include <cassert>
#include <cstring>
#include "../EmployeeData/dll_export.h"


void printTestResult(const char* testName, bool result) {
    std::cout << testName << ": " << (result ? "PASSED" : "FAILED") << std::endl;
}

bool Test_AddEmployee() {
    bool result = true;

    // Test adding valid employees
    result &= AddEmployee(1, "Alice", "alice@fatek.com");
    result &= AddEmployee(2, "Bob", "bob@fatek.com");

    // Test invalid email
    result &= !AddEmployee(3, "Charlie", "charlie@gmail.com");

    // Test duplicate ID
    result &= !AddEmployee(1, "David", "david@fatek.com");

    printTestResult("Test_AddEmployee", result);
    return result;
}

bool Test_RemoveEmployee() {
    bool result = true;

    // Removeemployee
    result &= RemoveEmployee(1);

    //removing non-existent employee
    result &= !RemoveEmployee(100);

    printTestResult("Test_RemoveEmployee", result);
    return result;
}

bool Test_SetID() {
    bool result = true;

    // Add employees for testing
    AddEmployee(10, "John", "john@fatek.com");
    AddEmployee(1, "Doe", "doe@fatek.com");

    result &= !SetID(10, 1);
    result &= SetID(10, 20);

    printTestResult("Test_SetID", result);
    return result;
}

bool Test_SetEmail() {
    bool result = true;

    result &= SetEmail(20, "updated@fatek.com");
    result &= !SetEmail(20, "wrong@gmail.com");

    printTestResult("Test_SetEmail", result);
    return result;
}

bool Test_ExportImportJson() {
    bool result = true;

    // Export to JSON
    const char* jsonStr = ExportToJsonStr();
    result &= (jsonStr != NULL);
    result &= (strlen(jsonStr) > 0);

    // Import from JSON
    result &= ImportFromJsonStr(jsonStr);

    printTestResult("Test_ExportImportJson", result);
    return result;
}

int main() {
    std::cout << "Running tests..." << std::endl;

    bool allTestsPassed = true;
    allTestsPassed &= Test_AddEmployee();
    allTestsPassed &= Test_RemoveEmployee();
    allTestsPassed &= Test_SetID();
    allTestsPassed &= Test_SetEmail();
    allTestsPassed &= Test_ExportImportJson();

    std::cout << "All tests " << (allTestsPassed ? "PASSED" : "FAILED") << std::endl;
    return allTestsPassed ? 0 : 1;
}
