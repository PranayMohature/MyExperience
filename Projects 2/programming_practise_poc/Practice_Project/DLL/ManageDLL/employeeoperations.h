#ifndef EMPLOYEEOPERATIONS_H
#define EMPLOYEEOPERATIONS_H

#include "ManageDLL.h"
#include <QStandardItemModel>
#include <QJsonArray>

class EmployeeOperations {
public:
    EmployeeOperations(ManageDLL &dll, QStandardItemModel *model);

    bool addEmployee(int id, const QString &name, const QString &email);
    bool removeEmployee(int id);
    void updateTable();
    bool exportToJson();
    bool importFromJson();

private:
    ManageDLL &dll;
    QStandardItemModel *model;
};

#endif // EMPLOYEEOPERATIONS_H
