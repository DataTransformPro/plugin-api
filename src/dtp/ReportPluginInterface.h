#ifndef DTP_REPORTPLUGININTERFACE_H
#define DTP_REPORTPLUGININTERFACE_H
#include "PluginInterface.h"

class ReportPluginInterface : public PluginInterface {
public:
  ReportPluginInterface() = default;
  ~ReportPluginInterface() override = default;

  // application owns the widget created
  virtual QString createReport() = 0;
};

Q_DECLARE_INTERFACE(ReportPluginInterface,
                    "org.epistatic.ReportPluginInterface/1.0")

#endif // DTP_REPORTPLUGININTERFACE_H
