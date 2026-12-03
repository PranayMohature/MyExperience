#include "EmployeeOperations.h"
#include <QMessageBox>
#include <QJsonDocument>
#include <QFile>
#include <QJsonObject>
#include <QJsonArray>
#include <QApplication>


EmployeeOperations::EmployeeOperations(ManageDLL &dll, QStandardItemModel *model)
    : dll(dll), model(model) {}

//add employee
bool EmployeeOperations::addEmployee(int id, const QString &name, const QString &email) {

    QRegExp emailRegex("^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\\.[a-zA-Z0-9-.]+$");

    if (!emailRegex.exactMatch(email)) {
        QMessageBox::warning(nullptr, "Error", "Invalid email format.");
        return false;
    }

    // Check for duplicate ID
    for (int i = 0; i < model->rowCount(); ++i) {
        if (model->item(i, 0)->text().toInt() == id) {
            QMessageBox::warning(nullptr, "Error", "ID must be unique.");
            return false;
        }
    }

    if (dll.AddEmployee && dll.AddEmployee(id, name.toUtf8().constData(), email.toUtf8().constData())) {
        QMessageBox::information(nullptr, "Success", "Employee added!");
        updateTable();
        return true;
    } else {
        QMessageBox::warning(nullptr, "Error", "Failed to add employee. Check ID or email.");
        return false;
    }

}

//remove employee
bool EmployeeOperations::removeEmployee(int id) {
    if (dll.RemoveEmployee && dll.RemoveEmployee(id)) {
        QMessageBox::information(nullptr, "Success", "Employee removed!");
        updateTable();
        return true;
    } else {
        QMessageBox::warning(nullptr, "Error", "Employee not found.");
        return false;
    }
}

//update table employee
void EmployeeOperations::updateTable() {
    if (!dll.ExportToJson) return;

    const char* jsonStr = dll.ExportToJson();
    if (!jsonStr || strlen(jsonStr) == 0) {
        QMessageBox::warning(nullptr, "Error", "No data found in JSON export.");
        return;
    }

    QString jsonString = QString::fromUtf8(jsonStr);
    QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8());

    if (!doc.isArray()) {
        QMessageBox::warning(nullptr, "Error", "Invalid JSON format.");
        return;
    }

    QJsonArray employees = doc.array();
    model->clear();
    model->setHorizontalHeaderLabels(QStringList() << "ID" << "Name" << "Email");

    for (const QJsonValue &value : employees) {
        QJsonObject obj = value.toObject();
        QList<QStandardItem *> row;
        row << new QStandardItem(QString::number(obj["id"].toInt()));
        row << new QStandardItem(obj["name"].toString());
        row << new QStandardItem(obj["email"].toString());
        model->appendRow(row);
    }
}

//export employee data
bool EmployeeOperations::exportToJson()
{
    if (!dll.ExportToJson) return false;

    const char* jsonStr = dll.ExportToJson();
    if (!jsonStr) {
        QMessageBox::warning(nullptr, "Error", "Failed to get JSON data.");
        return false;
    }

    QString jsonString = QString::fromUtf8(jsonStr);
    QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8());
    QFile file("employees.json");
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        QMessageBox::information(nullptr, "Success", "Exported to employees.json");
        return true;
    } else {
        QMessageBox::warning(nullptr, "Error", "Failed to save JSON file.");
        return false;
    }
}

//import employee data
bool EmployeeOperations::importFromJson()
{
    QString filePath = qApp->applicationDirPath() + "/employees.json";
    QFile file(filePath);

    if (!file.exists()) {
        QMessageBox::warning(nullptr, "Error", "employees.json not found.");
        return false;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(nullptr, "Error", "Failed to open employees.json.");
        return false;
    }
    QString jsonString = file.readAll();
    file.close();

    if (jsonString.trimmed().isEmpty()) {
        QMessageBox::warning(nullptr, "Error", "No data to show in the file.");
        return false;
    }

    QJsonParseError jsonError;
    QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8(), &jsonError);

    if (jsonError.error != QJsonParseError::NoError || !doc.isArray()) {
        QMessageBox::warning(nullptr, "Error", "Invalid JSON format or empty data.");
        return false;
    }
    if (doc.array().isEmpty()) {
        QMessageBox::warning(nullptr, "Error", "No data to show in the file.");
        return false;
    }
    if (dll.ImportFromJson && dll.ImportFromJson(jsonString.toUtf8().constData())) {
        QMessageBox::information(nullptr, "Success", "Imported from employees.json");
        updateTable();
        return true;
    } else {
        QMessageBox::warning(nullptr, "Error", "Failed to import JSON.");
        return false;
    }
}
