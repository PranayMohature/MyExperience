#ifndef EMPLOYEEFILTERPROXYMODEL_H
#define EMPLOYEEFILTERPROXYMODEL_H

#include <QSortFilterProxyModel>
#include <QRegularExpression>

class EmployeeFilterProxyModel : public QSortFilterProxyModel {
    Q_OBJECT
public:
    explicit EmployeeFilterProxyModel(QObject *parent = nullptr);

    void setFilterString(const QString &filterText);

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;
    bool lessThan(const QModelIndex &left, const QModelIndex &right) const override;

private:
    QString filterText;
};

#endif // EMPLOYEEFILTERPROXYMODEL_H
