
#ifndef DTP_PLUGININTERFACE_H
#define DTP_PLUGININTERFACE_H

#include <QDate>
#include <QString>

#include "PluginVersion.h"

enum class LicenseStatus {
    Unlicensed,  // no key ever activated
    Valid,
    Expired,
    Invalid  // key present but fails verification (tampered/wrong plugin/corrupt)
};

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

    PluginInterface(const PluginInterface&) = delete;
    PluginInterface& operator=(const PluginInterface&) = delete;
    PluginInterface(PluginInterface&&) noexcept = delete;
    PluginInterface& operator=(PluginInterface&&) noexcept = delete;
};

// Unique Interface Identifier for Qt's meta-object system.
// Bump the trailing version whenever the interface shape changes: a plugin
// built against 1.0 then fails qobject_cast cleanly against a 1.1 host,
// instead of loading with a vtable mismatch.
Q_DECLARE_INTERFACE(PluginInterface, "org.epistatic.PluginInterface/1.0")

#endif  // DTP_PLUGININTERFACE_H
