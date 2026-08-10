#ifndef DTP_WIDGETPLUGIN_H
#define DTP_WIDGETPLUGIN_H
#include "PluginInterface.h"

#include <QWidget>

class WidgetPluginInterface : public PluginInterface {
public:
  WidgetPluginInterface() = default;
  ~WidgetPluginInterface() override = default;

  // application owns the widget created
  virtual QWidget *createWidget() = 0;
};

Q_DECLARE_INTERFACE(WidgetPluginInterface,
                    "org.epistatic.WidgetPluginInterface/1.0")

#endif // DTP_WIDGETPLUGIN_H
