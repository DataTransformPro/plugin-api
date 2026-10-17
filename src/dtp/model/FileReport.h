#ifndef DTP_FILEREPORT_H
#define DTP_FILEREPORT_H

#include "ColumnReport.h"

#include <QVector>
#include <QString>

namespace api {

struct FileReport {
    static constexpr quint16 version = 1;
    QString path;
    unsigned rows{};
    unsigned columns{};

    QVector<ColumnReport> data;
};

}  // namespace api

#endif  // DTP_FILEREPORT_H
