#ifndef DTP_REPORTPLUGININTERFACE_H
#define DTP_REPORTPLUGININTERFACE_H
#include "PluginInterface.h"
#include "model/FileReport.h"
#include "model/PluginResult.h"

#include <QTextDocument>
#include <QtPlugin>

namespace api {

/**
 * Interface which formats data set data into a text document.
 * The format and layout is defined by the plugin.
 */
class ReportPluginInterface : public virtual PluginInterface {
   public:
    ReportPluginInterface() = default;
    ~ReportPluginInterface() override = default;

    // The application owns `document` and may keep it after the plugin is unloaded, so the
    // plugin must only fill it with content (text, formatting, tables, resources such as
    // QImage). It must not leave behind anything whose code lives in the plugin: no child
    // QObjects, signal connections, custom QTextObjectInterface handlers, or a document layout
    // subclass.
    virtual PluginResult createReport(const FileReport& report, QTextDocument& document) = 0;
};

}  // namespace api

Q_DECLARE_INTERFACE(api::ReportPluginInterface, DTP_PLUGIN_INTERFACE("org.epistatic.ReportPluginInterface"))

#endif  // DTP_REPORTPLUGININTERFACE_H
