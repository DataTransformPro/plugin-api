#ifndef DTP_REPORTPLUGININTERFACE_H
#define DTP_REPORTPLUGININTERFACE_H
#include "PluginInterface.h"
#include "model/FileReport.h"

#include <QString>
#include <QtPlugin>

namespace api {

class ReportPluginInterface : public PluginInterface {
   public:
    ReportPluginInterface() = default;
    ~ReportPluginInterface() override = default;

    virtual QString createReport(const FileReport& report) = 0;
};

}  // namespace api

Q_DECLARE_INTERFACE(api::ReportPluginInterface, "org.epistatic.ReportPluginInterface/0.9")

#endif  // DTP_REPORTPLUGININTERFACE_H
