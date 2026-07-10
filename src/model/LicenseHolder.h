#ifndef DTP_LICENSEHOLDER_H
#define DTP_LICENSEHOLDER_H
#include <string>

class LicenseHolder {
    std::string _name;
    std::string _email;
    bool _isOrganization;
    std::string _purchaseDate;

public:
    LicenseHolder(std::string name, std::string email, bool isOrganization, std::string purchaseDate);
    LicenseHolder() = default;

    std::string name() const;
    std::string email() const;
    bool isOrganization() const;
    std::string purchaseDate() const;

private:
    LicenseHolder(const LicenseHolder&) = delete;
    LicenseHolder(const LicenseHolder&&) = delete;
    LicenseHolder& operator=(const LicenseHolder&) = delete;
    LicenseHolder& operator=(const LicenseHolder&&) = delete;
};


#endif //DTP_LICENSEHOLDER_H
