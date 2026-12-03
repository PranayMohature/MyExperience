#ifndef VERSIONQUERYAPI_H
#define VERSIONQUERYAPI_H

#include "queryresult.h"
#include <QObject>

namespace UTIL {

class FutureQuerier : public QObject
{
    Q_OBJECT

public:
    explicit FutureQuerier(QObject *parent = nullptr) : QObject(parent) {}

signals:
    void onFinished(const UTIL::QueryResult& result);
};

enum class SupportProduct
{
    PRODUCT_UPERLOGIC = 0,
    PRODUCT_FVDESIGNER = 1,
    PRODUCT_TESTAPP = 2,
    PRODUCT_NEWAPP = 3
};

// Convert enum to product name
QString productEnumToString(SupportProduct product);
// Convert enum to product ID (integer)
int productEnumToId(SupportProduct product);

// Synchronous version check with timeout (by product name)
QueryResult QueringNewVersion(const QString& product, int curMajor, int curMinor, int curPatch, int timeoutms = 30000);

// Synchronous version check with timeout (by product enum) - FOR KNOWN PRODUCTS ONLY
QueryResult QueringNewVersion(SupportProduct prodID, int curMajor, int curMinor, int curPatch, int timeoutms = 30000);

// Synchronous version check with timeout (by product ID) - FOR ANY PRODUCT
QueryResult QueringNewVersion(int productId, int curMajor, int curMinor, int curPatch, int timeoutms = 30000);


// Asynchronous version check (by product name)
void QueringNewVersion_Async(const QString& product, int curMajor, int curMinor, int curPatch, int timeoutms, FutureQuerier* querier);

// Asynchronous version check (by product enum) - FOR KNOWN PRODUCTS ONLY
void QueringNewVersion_Async(SupportProduct prodID, int curMajor, int curMinor, int curPatch, int timeoutms, FutureQuerier* querier);

// Asynchronous version check (by product ID) - FOR ANY PRODUCT
void QueringNewVersion_Async(int productId, int curMajor, int curMinor, int curPatch, int timeoutms, FutureQuerier* querier);

// NEW: Popup version checker functions
void PopUpVersionChecker(const QString& product, int curMajor, int curMinor, int curPatch,const QString& currentVersionStr = QString(),const QString& emoji = "🔍",const QString& releaseNotesUrl = QString(),QWidget* parent = nullptr);

// Popup version checker (by product enum) - FOR KNOWN PRODUCTS ONLY
void PopUpVersionChecker(SupportProduct prodID, int curMajor, int curMinor, int curPatch,const QString& currentVersionStr = QString(),const QString& emoji = "🔍",const QString& releaseNotesUrl = QString(),QWidget* parent = nullptr);

// Popup version checker (by product ID) - FOR ANY PRODUCT
void PopUpVersionChecker(int productId, int curMajor, int curMinor, int curPatch,const QString& currentVersionStr = QString(),const QString& emoji = "🔍",const QString& releaseNotesUrl = QString(),  QWidget* parent = nullptr);
} // namespace UTIL

#endif // VERSIONQUERYAPI_H
