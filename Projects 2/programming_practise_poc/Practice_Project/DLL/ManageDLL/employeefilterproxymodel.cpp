#include "EmployeeFilterProxyModel.h"
#include <QStandardItemModel>

EmployeeFilterProxyModel::EmployeeFilterProxyModel(QObject *parent)
    : QSortFilterProxyModel(parent) {}

void EmployeeFilterProxyModel::setFilterString(const QString &text) {
    filterText = text;
    invalidateFilter();
}

bool EmployeeFilterProxyModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const {
    if (filterText.isEmpty()) return true;

    QAbstractItemModel *model = sourceModel();
    if (!model) return false;

    QModelIndex nameIndex = model->index(sourceRow, 1, sourceParent);  // Name
    QModelIndex emailIndex = model->index(sourceRow, 2, sourceParent); // Email

    QString name = model->data(nameIndex).toString();
    QString email = model->data(emailIndex).toString();

    if (name.startsWith(filterText, Qt::CaseInsensitive)) return true;
    if (email.startsWith(filterText, Qt::CaseInsensitive)) return true;
    if (name.contains(filterText, Qt::CaseInsensitive)) return true;
    if (email.contains(filterText, Qt::CaseInsensitive)) return true;

    return false;
}

bool EmployeeFilterProxyModel::lessThan(const QModelIndex &left, const QModelIndex &right) const {
    QString leftName = sourceModel()->data(left.sibling(left.row(), 1)).toString();
    QString leftEmail = sourceModel()->data(left.sibling(left.row(), 2)).toString();
    QString rightName = sourceModel()->data(right.sibling(right.row(), 1)).toString();
    QString rightEmail = sourceModel()->data(right.sibling(right.row(), 2)).toString();

    // Priority Sorting
    bool leftStartsWith = leftName.startsWith(filterText, Qt::CaseInsensitive);
    bool rightStartsWith = rightName.startsWith(filterText, Qt::CaseInsensitive);

    if (leftStartsWith && !rightStartsWith) return true;
    if (!leftStartsWith && rightStartsWith) return false;

    bool leftEmailStartsWith = leftEmail.startsWith(filterText, Qt::CaseInsensitive);
    bool rightEmailStartsWith = rightEmail.startsWith(filterText, Qt::CaseInsensitive);

    if (leftEmailStartsWith && !rightEmailStartsWith) return true;
    if (!leftEmailStartsWith && rightEmailStartsWith) return false;

    return leftName < rightName;
}
