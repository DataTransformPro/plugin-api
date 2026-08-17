#ifndef DTP_KERNELDENSITYINTERFACE_H
#define DTP_KERNELDENSITYINTERFACE_H
#include "WidgetPluginInterface.h"

#include <QString>
#include <QVector>
#include <QtPlugin>

struct DensityPoint {
    double x;
    double density;
};

// Kernel density specific capabilities, split out from
// WidgetPlugin/PluginInterface so the host can drive this plugin's
// chart-specific behavior without ever linking against (or including a header
// from) the closed-source concrete class.
class KernelDensityPluginInterface : public WidgetPluginInterface {
   public:
    ~KernelDensityPluginInterface() override = default;

    virtual void setTitle(const QString& title) const = 0;

    virtual void clearPlot() const = 0;

    virtual void setPen(const QColor& penColor) = 0;

    virtual void setBrush(const QColor& penColor) = 0;

    virtual void setAxisPen(const QColor& penColor) = 0;

    // QVector (not std::vector) because Qt's containers are more ABI-stable
    // across builds using the same Qt version, and the host app and this
    // plugin already share Qt across the plugin boundary.
    virtual void addData(const QVector<DensityPoint>& data) const = 0;
};

Q_DECLARE_INTERFACE(KernelDensityPluginInterface, "org.epistatic.KernelDensityPluginInterface/1.0")

#endif  // DTP_KERNELDENSITYINTERFACE_H
