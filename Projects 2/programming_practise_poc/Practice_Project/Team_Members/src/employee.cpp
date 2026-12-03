#include "employee.h"
#include <QJsonObject>
#include <QRegExp>
#include <QSet>



EmployeeManager::EmployeeManager(QStandardItemModel *model)
    : model(model) {}


//validate email
bool EmployeeManager::isEmailValid(const QString &email) const {
    QRegExp regex(R"((\w+)(\.\w+)*@(\w+)(\.\w+)+)");
    return regex.exactMatch(email);
}


//add user
bool EmployeeManager::addEmployee(const QString &name, const QString &email) {
    if (!isEmailValid(email)) return false;

    QList<QStandardItem *> row;
    row << new QStandardItem(name);
    row << new QStandardItem(email);
    model->appendRow(row);
    return true;
}


//remove user
void EmployeeManager::removeEmployee(int index) {
    if (index >= 0 && index < model->rowCount()) {
        model->removeRow(index);
    }
}


//removeDuplicate
bool EmployeeManager::removeDuplicates() {
    QSet<QString> uniqueNames;
    QSet<QString> uniqueEmails;
    bool duplicatesRemoved = false;

    for (int row = model->rowCount() - 1; row >= 0; --row) {
        QString name = model->item(row, 0)->text().toLower();
        QString email = model->item(row, 1)->text().toLower();

        if (uniqueNames.contains(name) || uniqueEmails.contains(email)) {
            model->removeRow(row);
            duplicatesRemoved = true;
        } else {
            uniqueNames.insert(name);
            uniqueEmails.insert(email);
        }
    }
    return duplicatesRemoved;
}

//to Json
QJsonArray EmployeeManager::toJson() const {
    QJsonArray usersArray;
    for (int row = 0; row < model->rowCount(); ++row) {
        QJsonObject userObject;
        userObject["Name"] = model->item(row, 0)->text();
        userObject["Email"] = model->item(row, 1)->text();
        usersArray.append(userObject);
    }
    return usersArray;
}

//from json
bool EmployeeManager::fromJson(const QJsonArray &jsonArray) {
    model->clear();
    model->setColumnCount(2);
    model->setHorizontalHeaderLabels({"Name", "Email"});

    for (const QJsonValue &value : jsonArray) {
        QJsonObject obj = value.toObject();
        addEmployee(obj["Name"].toString(), obj["Email"].toString());
    }
    return true;
}
