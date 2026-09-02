
#ifndef DTP_COLUMNREPORT_H
#define DTP_COLUMNREPORT_H
#include <QMap>
#include <QString>

struct ColumnReport {
    // Bump this AND ReportPluginInterface's Q_DECLARE_INTERFACE version
    // together whenever a field here is added/removed/reordered/retyped.
    // ColumnReport crosses the plugin ABI boundary by value (embedded in
    // FileReport), so a layout change without both bumps corrupts memory
    // instead of failing cleanly via qobject_cast.
    static constexpr quint16 version = 1;
    QString name;
    unsigned position;
    QString type;

    QMap<QString, QString> data;
};

#endif  // DTP_COLUMNREPORT_H
