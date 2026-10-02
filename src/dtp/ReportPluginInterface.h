#ifndef DTP_REPORTPLUGININTERFACE_H
#define DTP_REPORTPLUGININTERFACE_H
#include "PluginInterface.h"
#include "model/FileReport.h"

#include <QString>
#include <QtPlugin>

namespace api {

class ReportPluginInterface : public virtual PluginInterface {
   public:
    ReportPluginInterface() = default;
    ~ReportPluginInterface() override = default;

    virtual QString createReport(const FileReport& report) = 0;
};

}  // namespace api

Q_DECLARE_INTERFACE(api::ReportPluginInterface, DTP_PLUGIN_INTERFACE("org.epistatic.ReportPluginInterface"))

#endif  // DTP_REPORTPLUGININTERFACE_H
