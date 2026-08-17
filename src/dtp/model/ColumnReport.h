
#ifndef DTP_COLUMNREPORT_H
#define DTP_COLUMNREPORT_H
#include <QMap>
#include <QString>

struct ColumnReport {
    QString name;
    unsigned position;
    QString type;

    QMap<QString, QString> data;
};

#endif  // DTP_COLUMNREPORT_H
