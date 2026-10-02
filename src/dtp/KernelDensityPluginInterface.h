#ifndef DTP_KERNELDENSITYPLUGININTERFACE_H
#define DTP_KERNELDENSITYPLUGININTERFACE_H
#include "PluginInterface.h"

#include <QColor>
#include <QString>
#include <QVector>
#include <QtPlugin>

namespace api {

struct DensityPoint {
    double x{};
    double density{};
};

class KernelDensityPluginInterface : public virtual PluginInterface {
   public:
    KernelDensityPluginInterface() = default;
    ~KernelDensityPluginInterface() override = default;

    virtual void setTitle(const QString& title) = 0;

    virtual void clearPlot() = 0;

    virtual void setPen(const QColor& penColor) = 0;

    virtual void setBrush(const QColor& brushColor) = 0;

    virtual void setAxisPen(const QColor& penColor) = 0;

    // Qt container used across the plugin boundary as the Qt version is locked to a narrow range
    virtual void addData(const QVector<DensityPoint>& data) = 0;
};

}  // namespace api

Q_DECLARE_INTERFACE(api::KernelDensityPluginInterface, DTP_PLUGIN_INTERFACE("org.epistatic.KernelDensityPluginInterface"))

#endif  // DTP_KERNELDENSITYPLUGININTERFACE_H
