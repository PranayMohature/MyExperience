#ifndef MANAGEDLL_H
#define MANAGEDLL_H

#include <QLibrary>
#include <QString>

typedef bool (*AddEmployeeFunc)(int, const char*, const char*);
typedef bool (*RemoveEmployeeFunc)(int);
typedef const char* (*ExportToJsonFunc)();
typedef bool (*ImportFromJsonFunc)(const char*);

class ManageDLL {
public:
    ManageDLL();
    ~ManageDLL();

    bool loadLibrary();
    bool isLibraryLoaded() const;

    AddEmployeeFunc AddEmployee;
    RemoveEmployeeFunc RemoveEmployee;
    ExportToJsonFunc ExportToJson;
    ImportFromJsonFunc ImportFromJson;

private:
    QLibrary employeeDataLib;
};

#endif // MANAGEDLL_H
