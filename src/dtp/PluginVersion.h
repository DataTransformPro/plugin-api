#ifndef DTP_PLUGINVERSION_H
#define DTP_PLUGINVERSION_H

#include <QString>

namespace api {

struct PluginVersion {
    int major;
    int minor;
    int patch;

    constexpr PluginVersion(int major, int minor, int patch) noexcept : major(major), minor(minor), patch(patch) {
    }

    QString toString() const {
        return QStringLiteral("%1.%2.%3").arg(major).arg(minor).arg(patch);
    }

    bool operator==(const PluginVersion& rhs) const = default;
};

}  // namespace api

#endif  // DTP_PLUGINVERSION_H
