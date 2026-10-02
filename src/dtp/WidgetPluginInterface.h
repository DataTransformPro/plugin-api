#ifndef DTP_WIDGETPLUGININTERFACE_H
#define DTP_WIDGETPLUGININTERFACE_H
#include "PluginInterface.h"

#include <QWidget>

namespace api {

class WidgetPluginInterface : public virtual PluginInterface {
   public:
    WidgetPluginInterface() = default;
    ~WidgetPluginInterface() override = default;

    // application owns the widget created
    virtual QWidget* createWidget() = 0;
};

}  // namespace api

Q_DECLARE_INTERFACE(api::WidgetPluginInterface, DTP_PLUGIN_INTERFACE("org.epistatic.WidgetPluginInterface"))

#endif  // DTP_WIDGETPLUGININTERFACE_H
