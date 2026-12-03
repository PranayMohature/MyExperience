#ifndef QUERYRESULT_H
#define QUERYRESULT_H

#include <QString>

namespace UTIL {

struct QueryResult
{
    enum RESPONSE
    {
        RES_ERROR = 0,
        RES_NO_NEW_VERSION = 1,
        RES_NEW_VERSION_FOUND = 2
    };

    RESPONSE res_{RES_ERROR};
    QString download_link_;
    int major_{0};
    int minor_{0};
    int patch_{0};
    QString error_message_;
};

} // namespace UTIL

#endif // QUERYRESULT_H
