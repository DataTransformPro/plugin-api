#ifndef DTP_SCRIPTPLUGININTERFACE_H
#define DTP_SCRIPTPLUGININTERFACE_H
#include "PluginInterface.h"
#include "model/FileReport.h"
#include "model/PluginResult.h"
#include "model/ScriptSpec.h"

#include <QTextDocument>
#include <QtPlugin>

namespace api {

/**
 * Interface for plugins
 * The format and layout is defined by the plugin.
 */
class ScriptPluginInterface : public virtual PluginInterface {
   public:
    ScriptPluginInterface() = default;
    ~ScriptPluginInterface() override = default;

    // The application owns `document` and may keep it after the plugin is unloaded, so the
    // plugin must only fill it with content (text, formatting, tables, resources such as
    // QImage). It must not leave behind anything whose code lives in the plugin: no child
    // QObjects, signal connections, custom QTextObjectInterface handlers, or a document layout
    // subclass.
    virtual PluginResult createScript(const ScriptSpec& spec, const FileReport& report, QTextDocument& document) = 0;
};

}  // namespace api

Q_DECLARE_INTERFACE(api::ScriptPluginInterface, DTP_PLUGIN_INTERFACE("org.epistatic.ScriptPluginInterface"))

#endif  // DTP_SCRIPTPLUGININTERFACE_H
