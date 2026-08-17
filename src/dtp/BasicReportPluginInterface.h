#ifndef DTP_BASICREPORTPLUGININTERFACE_H
#define DTP_BASICREPORTPLUGININTERFACE_H
#include "PluginInterface.h"
#include "ReportPluginInterface.h"

class BasicReportPluginInterface : public ReportPluginInterface {
public:
  ~BasicReportPluginInterface() override = default;
  // application owns the widget created
};

Q_DECLARE_INTERFACE(BasicReportPluginInterface,
                    "org.epistatic.BasicReportPluginInterface/1.0")

#endif
