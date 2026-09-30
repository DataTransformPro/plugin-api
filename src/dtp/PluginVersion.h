#ifndef DTP_PLUGINVERSION_H
#define DTP_PLUGINVERSION_H

#include <QString>

namespace api {

struct PluginVersion {
    int major;
    int minor;
    int patch;

    PluginVersion(int major, int minor, int patch) : major(major), minor(minor), patch(patch) {
    }

    QString toString() const {
        return QString("%1.%2.%3").arg(major).arg(minor).arg(patch);
    }

    bool operator==(const PluginVersion& rhs) const = default;
};

}  // namespace api

#endif
