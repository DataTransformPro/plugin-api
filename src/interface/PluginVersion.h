#ifndef DTP_PLUGINVERSION_H
#define DTP_PLUGINVERSION_H


struct PluginVersion {
    int major;
    int minor;
    int patch;

    PluginVersion(int major, int minor, int patch) : major(major), minor(minor), patch(patch) {}
};


#endif //DTP_PLUGINVERSION_H
