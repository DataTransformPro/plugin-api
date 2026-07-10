#include "LicenseHolder.h"
#include <utility>

LicenseHolder::LicenseHolder(std::string firstName, std::string middleName, std::string lastName,
                             std::string email, std::string purchaseDate) :
    _firstName(std::move(firstName)), _middleName(std::move(middleName)), _lastName(std::move(lastName)),
    _email(std::move(email)), _purchaseDate(std::move(purchaseDate)){
}

LicenseHolder::LicenseHolder(std::string firstName, std::string middleName, std::string lastName,
                             std::string email, std::string purchaseDate, std::string organizationId,
                             std::string organizationName) :
    _firstName(std::move(firstName)), _middleName(std::move(middleName)), _lastName(std::move(lastName)),
    _email(std::move(email)), _isOrganization(true), _purchaseDate(std::move(purchaseDate)),
    _organizationId(std::move(organizationId)), _organizationName(std::move(organizationName)){
}

const std::string& LicenseHolder::firstName() const{
    return _firstName;
}

const std::string& LicenseHolder::middleName() const{
    return _middleName;
}

const std::string& LicenseHolder::lastName() const{
    return _lastName;
}

const std::string& LicenseHolder::email() const{
    return _email;
}

bool LicenseHolder::isOrganization() const{
    return _isOrganization;
}

const std::string& LicenseHolder::purchaseDate() const{
    return _purchaseDate;
}

const std::string& LicenseHolder::organizationId() const{
    return _organizationId;
}

const std::string& LicenseHolder::organizationName() const{
    return _organizationName;
}
