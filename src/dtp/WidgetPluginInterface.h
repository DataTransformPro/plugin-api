#ifndef DTP_WIDGETPLUGININTERFACE_H
#define DTP_WIDGETPLUGININTERFACE_H
#include "PluginInterface.h"

#include <QWidget>

namespace api {

class WidgetPluginInterface : public virtual PluginInterface {
   public:
    WidgetPluginInterface() = default;
    ~WidgetPluginInterface() override = default;

    // The application owns the returned widget, which must have no parent. Its code lives in the
    // plugin, so it must not outlive the plugin: the application calls destroyWidgets() before
    // unloading. The application should hold the widget through a QPointer, since
    // destroyWidgets() deletes it out from under any raw pointer.
    virtual QWidget* createWidget() = 0;

    // Synchronously deletes every widget returned by createWidget() that still exists (the
    // plugin tracks them with QPointer, so widgets the application already deleted are skipped).
    // Must use `delete`, not `deleteLater()`, which would run after the plugin is unloaded.
    // Deleting a widget also removes it from its parent and layout.
    virtual void destroyWidgets() = 0;
};

}  // namespace api

Q_DECLARE_INTERFACE(api::WidgetPluginInterface, DTP_PLUGIN_INTERFACE("org.epistatic.WidgetPluginInterface"))

#endif  // DTP_WIDGETPLUGININTERFACE_H
