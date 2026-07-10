
#ifndef DTP_PLUGININTERFACE_H
#define DTP_PLUGININTERFACE_H

#include <QtPlugin>

#include "PluginVersion.h"

class ComponentInterface {
public:
    virtual ~ComponentInterface() = default;
    virtual PluginVersion version() = 0;
};

// Unique Interface Identifier for Qt's meta-object system
Q_DECLARE_INTERFACE(ComponentInterface, "com.epistatic.ComponentInterface/1.0")

#endif //DTP_PLUGININTERFACE_H
