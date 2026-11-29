#include "domain/valueObjects/ContactInfo.hpp"

#include <utility>

ContactInfo::ContactInfo() = default;

ContactInfo::ContactInfo(std::string taxId, std::string email, std::string phone)
    : taxId_(std::move(taxId)), email_(std::move(email)), phone_(std::move(phone)) {}

const std::string& ContactInfo::getTaxId() const {
    return taxId_;
}

const std::string& ContactInfo::getEmail() const {
    return email_;
}

const std::string& ContactInfo::getPhone() const {
    return phone_;
}

std::string ContactInfo::preferredContact() const {
    if (!email_.empty()) {
        return email_;
    }
    return phone_;
}
