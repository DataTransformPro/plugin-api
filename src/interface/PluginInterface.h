
#ifndef DTP_PLUGININTERFACE_H
#define DTP_PLUGININTERFACE_H

#include <QtPlugin>
#include <QString>
#include <QDate>

#include "../model/PluginVersion.h"

enum class LicenseStatus {
    Unlicensed,  // no key ever activated
    Valid,
    Expired,
    Invalid      // key present but fails verification (tampered/wrong plugin/corrupt)
};

class PluginInterface {
public:
    virtual ~PluginInterface() = default;
    virtual PluginVersion version() = 0;

    virtual QString pluginName() = 0;
    virtual QString pluginDescription() = 0;

    virtual bool activateLicense(const QString& pastedLicenseText) = 0;

    virtual LicenseStatus licenseStatus() const = 0;
    virtual QDate licenseExpiryDate() const = 0;
};

// Unique Interface Identifier for Qt's meta-object system.
// Bump the trailing version whenever the interface shape changes: a plugin
// built against 1.0 then fails qobject_cast cleanly against a 1.1 host,
// instead of loading with a vtable mismatch.
Q_DECLARE_INTERFACE(PluginInterface, "org.epistatic.PluginInterface/1.0")

#endif //DTP_PLUGININTERFACE_H
