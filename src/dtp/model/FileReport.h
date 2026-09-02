#ifndef DTP_FILEREPORT_H
#define DTP_FILEREPORT_H

#include "ColumnReport.h"

#include <QString>
#include <QVector>

struct FileReport {
    // See ColumnReport::kAbiVersion — same rule applies here: bump this AND
    // ReportPluginInterface's Q_DECLARE_INTERFACE version together whenever
    // a field here is added/removed/reordered/retyped.
    static constexpr quint16 version = 1;
    QString path;
    unsigned rows;
    unsigned columns;

    QVector<ColumnReport> data;
};

#endif  // DTP_FILEREPORT_H
