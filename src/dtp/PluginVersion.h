#ifndef DTP_PLUGINVERSION_H
#define DTP_PLUGINVERSION_H

#include <QString>

struct PluginVersion {
    int major;
    int minor;
    int patch;

    PluginVersion(int major, int minor, int patch) : major(major), minor(minor), patch(patch) {
    }

    QString toString() const {
        return QString("%1.%2.%3").arg(major).arg(minor).arg(patch);
    }

    bool operator==(const PluginVersion& rhs) const {
        return major == rhs.major && minor == rhs.minor && patch == rhs.patch;
    }
};

#endif  // DTP_PLUGINVERSION_H
