#ifndef DTP_PLUGINRESULT_H
#define DTP_PLUGINRESULT_H

#include "PluginVersion.h"

#include <QtGlobal>
#include <QString>

namespace api {

/**
 * plugin result data
 */
struct PluginResult {
    bool success{};
    quint32 code{};
    QString message;
    QString plugin;
    PluginVersion version = {0, 0, 0};
};

}  // namespace api

#endif
