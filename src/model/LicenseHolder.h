#ifndef DTP_LICENSEHOLDER_H
#define DTP_LICENSEHOLDER_H
#include <string>

class LicenseHolder {
    std::string _firstName; //or or person name
    std::string _middleName;
    std::string _lastName;
    std::string _email;
    bool _isOrganization = false;
    std::string _purchaseDate;
    std::string _organizationId;
    std::string _organizationName;

public:
    //individual
    LicenseHolder(std::string firstName, std::string middleName, std::string lastName,
                  std::string email, std::string purchaseDate);

    // organisation
    LicenseHolder(std::string firstName, std::string middleName, std::string lastName,
                  std::string email, std::string purchaseDate, std::string organizationId,
                  std::string organizationName);
    LicenseHolder() = default;

    const std::string& firstName() const;
    const std::string& middleName() const;
    const std::string& lastName() const;
    const std::string& email() const;
    bool isOrganization() const;
    const std::string& purchaseDate() const;
    const std::string& organizationId() const;
    const std::string& organizationName() const;

    LicenseHolder(const LicenseHolder&) = delete;
    LicenseHolder& operator=(const LicenseHolder&) = delete;
    LicenseHolder(LicenseHolder&&) noexcept = default;
    LicenseHolder& operator=(LicenseHolder&&) noexcept = default;
};


#endif //DTP_LICENSEHOLDER_H
