#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <QString>
#include <QList>
#include <QJsonArray>
#include <QStandardItemModel>


struct Employee {

    QString name;
    QString email;

    Employee(const QString &name = "", const QString &email = "")
        : name(name), email(email) {}
};

class EmployeeManager {

public:
    EmployeeManager(QStandardItemModel *model);

    bool addEmployee(const QString &name, const QString &email);
    void removeEmployee(int index);
    bool removeDuplicates();
    bool isEmailValid(const QString &email) const;
    QJsonArray toJson() const;
    bool fromJson(const QJsonArray &jsonArray);

private:
    QStandardItemModel *model;
};

#endif // EMPLOYEE_H
