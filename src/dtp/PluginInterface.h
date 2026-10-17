#ifndef DTP_PLUGININTERFACE_H
#define DTP_PLUGININTERFACE_H

#include <QDate>
#include <QString>
#include <QtPlugin>

#include "Version.h"
#include "model/PluginVersion.h"

namespace api {

enum class LicenseStatus {
    Unlicensed,  // no key ever activated
    Valid,
    Expired,
    Invalid  // key present but fails verification (tampered/wrong plugin/corrupt)
};

// Derived interfaces must inherit this with `public virtual`: a plugin implementing several
// of them then holds a single PluginInterface subobject, so it can list api::PluginInterface
// in Q_INTERFACES and qobject_cast<api::PluginInterface*> is unambiguous.
class PluginInterface {
   public:
    PluginInterface() = default;
    virtual ~PluginInterface() = default;
    virtual PluginVersion version() const = 0;

    virtual QString pluginName() const = 0;
    virtual QString pluginDescription() const = 0;

    virtual bool activateLicense(const QString& pastedLicenseText) = 0;

    virtual LicenseStatus licenseStatus() const = 0;

    virtual QDate licenseExpiryDate() const = 0;

    // Non-copyable and non-movable: a plugin is a single QObject-owned instance
    // handled through base pointers, so copying or moving would slice it.
    PluginInterface(const PluginInterface&) = delete;

    PluginInterface& operator=(const PluginInterface&) = delete;

    PluginInterface(PluginInterface&&) = delete;

    PluginInterface& operator=(PluginInterface&&) = delete;
};

}  // namespace api

// Unique Interface Identifier for Qt's meta-object system.
// Bump DTP_PLUGIN_VERSION in CMakeLists.txt whenever the interface shape changes: a plugin
// built against 0.9 then fails qobject_cast cleanly against a 0.10 host,
// instead of loading with a vtable mismatch.
Q_DECLARE_INTERFACE(api::PluginInterface, DTP_PLUGIN_INTERFACE("org.epistatic.PluginInterface"))

#endif  // DTP_PLUGININTERFACE_H
