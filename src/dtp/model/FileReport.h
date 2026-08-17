#ifndef DTP_FILEREPORT_H
#define DTP_FILEREPORT_H

#include "ColumnReport.h"

#include <QString>
#include <QVector>

struct FileReport {
    QString path;
    unsigned rows;
    unsigned columns;

    QVector<ColumnReport> data;
};

#endif  // DTP_FILEREPORT_H
