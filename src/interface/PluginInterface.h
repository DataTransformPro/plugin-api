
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

class ComponentInterface {
public:
    virtual ~ComponentInterface() = default;
    virtual PluginVersion version() = 0;

    // --- Licensing: status/lifecycle only. Verification and key derivation
    // stay entirely inside the plugin

    // Host passes through whatever text the user pasted into an "Activate
    // License" dialog. Plugin owns license verification
    // Return value is for inline UX feedback only -
    // it is NOT the actual enforcement boundary.
    virtual bool activateLicense(const QString& pastedLicenseText) = 0;

    // For the host to render a status badge, enable/disable a menu item, or
    // show an "expires in N days" banner.
    virtual LicenseStatus licenseStatus() const = 0;
    virtual QDate licenseExpiryDate() const = 0; // invalid QDate if Unlicensed
};

// Unique Interface Identifier for Qt's meta-object system.
// Bump the trailing version whenever the interface shape changes: a plugin
// built against 1.0 then fails qobject_cast cleanly against a 1.1 host,
// instead of loading with a vtable mismatch.
Q_DECLARE_INTERFACE(ComponentInterface, "com.epistatic.ComponentInterface/1.0")

#endif //DTP_PLUGININTERFACE_H
