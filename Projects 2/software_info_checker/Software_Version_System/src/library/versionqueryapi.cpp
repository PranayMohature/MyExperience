#include "versionqueryapi.h"
#include "versionchecker.h"
#include "versionpopupdialog.h"
#include <QTimer>
#include <QEventLoop>
#include <QApplication>

namespace UTIL {

QString productEnumToString(SupportProduct product)
{
    switch (product) {
    case SupportProduct::PRODUCT_UPERLOGIC:
        return "Uperlogic";
    case SupportProduct::PRODUCT_FVDESIGNER:
        return "FvDesigner";
    case SupportProduct::PRODUCT_TESTAPP:
        return "TestApp";
    case SupportProduct::PRODUCT_NEWAPP:
        return "NewApp";
    default:
        return QString("Unknown_Product_%1").arg(static_cast<int>(product));
    }
}

int productEnumToId(SupportProduct product)
{
    return static_cast<int>(product);
}

QueryResult QueringNewVersion(const QString& product, int curMajor, int curMinor, int curPatch, int timeoutms)
{
    VersionChecker checker;
    QEventLoop loop;
    QueryResult result;
    bool timeout = false;

    QTimer timer;
    timer.setSingleShot(true);
    QObject::connect(&timer, &QTimer::timeout, [&loop, &timeout, &result]() {
        timeout = true;
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Request timeout";
        loop.quit();
    });

    FutureQuerier querier;
    QObject::connect(&querier, &FutureQuerier::onFinished,
                     [&loop, &result](const QueryResult& res) {
                         result = res;
                         loop.quit();
                     });

    timer.start(timeoutms);
    QueringNewVersion_Async(product, curMajor, curMinor, curPatch, timeoutms, &querier);
    loop.exec();

    if (!timeout) {
        timer.stop();
    }

    return result;
}

QueryResult QueringNewVersion(SupportProduct prodID, int curMajor, int curMinor, int curPatch, int timeoutms)
{
    // Use product ID for the query (for known products)
    return QueringNewVersion(QString::number(productEnumToId(prodID)), curMajor, curMinor, curPatch, timeoutms);
}

QueryResult QueringNewVersion(int productId, int curMajor, int curMinor, int curPatch, int timeoutms)
{
    // Use product ID directly for any product
    return QueringNewVersion(QString::number(productId), curMajor, curMinor, curPatch, timeoutms);
}


void QueringNewVersion_Async(const QString& product, int curMajor, int curMinor, int curPatch, int timeoutms, FutureQuerier* querier)
{
    VersionChecker* checker = new VersionChecker(querier);
    QTimer* timer = new QTimer(querier);
    timer->setSingleShot(true);

    QObject::connect(checker, &VersionChecker::versionCheckCompleted,
                     querier, [querier, checker, timer](const QueryResult& result) {
                         emit querier->onFinished(result);
                         checker->deleteLater();
                         timer->deleteLater();
                     });

    QObject::connect(timer, &QTimer::timeout,
                     querier, [querier, checker, timer]() {
                         QueryResult timeoutResult;
                         timeoutResult.res_ = QueryResult::RES_ERROR;
                         timeoutResult.error_message_ = "Request timeout";
                         emit querier->onFinished(timeoutResult);
                         checker->deleteLater();
                         timer->deleteLater();
                     });

    timer->start(timeoutms);
    checker->NewVersionCheckAsync(product, curMajor, curMinor, curPatch);
}

void QueringNewVersion_Async(SupportProduct prodID, int curMajor, int curMinor, int curPatch, int timeoutms, FutureQuerier* querier)
{
    // Use product ID for the async query (for known products)
    QueringNewVersion_Async(QString::number(productEnumToId(prodID)), curMajor, curMinor, curPatch, timeoutms, querier);
}

void QueringNewVersion_Async(int productId, int curMajor, int curMinor, int curPatch, int timeoutms, FutureQuerier* querier)
{
    // Use product ID directly for any product
    QueringNewVersion_Async(QString::number(productId), curMajor, curMinor, curPatch, timeoutms, querier);
}

void PopUpVersionChecker(const QString& product,
                         int curMajor, int curMinor, int curPatch,
                         const QString& currentVersionStr,
                         const QString& emoji,
                         const QString& releaseNotesUrl,
                         QWidget* parent)
{
    QString versionStr = currentVersionStr.isEmpty()
        ? QString("%1.%2.%3").arg(curMajor).arg(curMinor).arg(curPatch)
        : currentVersionStr;

    // Pass releaseNotesUrl to the dialog constructor
    VersionPopupDialog* dialog = new VersionPopupDialog(versionStr, releaseNotesUrl, parent);
    dialog->setEmoji(emoji);
    dialog->setCheckingState();
    dialog->show();

    FutureQuerier* querier = new FutureQuerier(dialog);
    QObject::connect(querier, &FutureQuerier::onFinished,
                     dialog, [dialog, querier](const QueryResult& result) {
                         dialog->setResultState(result);
                         querier->deleteLater();
                     });

    QueringNewVersion_Async(product, curMajor, curMinor, curPatch, 30000, querier);
}

void PopUpVersionChecker(SupportProduct prodID, int curMajor, int curMinor, int curPatch,
                         const QString& currentVersionStr, const QString& emoji,
                         const QString& releaseNotesUrl, QWidget* parent)
{
    PopUpVersionChecker(QString::number(productEnumToId(prodID)),curMajor, curMinor, curPatch, currentVersionStr, emoji, releaseNotesUrl, parent);
}

void PopUpVersionChecker(int productId, int curMajor, int curMinor, int curPatch,
                         const QString& currentVersionStr, const QString& emoji,
                         const QString& releaseNotesUrl, QWidget* parent)
{
    PopUpVersionChecker(QString::number(productId),curMajor, curMinor, curPatch, currentVersionStr, emoji, releaseNotesUrl, parent);
}

} // namespace UTIL
