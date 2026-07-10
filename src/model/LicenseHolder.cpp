#include "LicenseHolder.h"

LicenseHolder::LicenseHolder(std::string name, std::string email, bool isOrganization, std::string purchaseDate) :
    _name(name), _email(email), _isOrganization(isOrganization), _purchaseDate(purchaseDate){
}

std::string LicenseHolder::name() const{
    return _name;
}

std::string LicenseHolder::email() const{
    return _email;
}

bool LicenseHolder::isOrganization() const{
    return _isOrganization;
}

std::string LicenseHolder::purchaseDate() const{
    return _purchaseDate;
}
