#pragma once

#include <string>

class ContactInfo {
public:
    ContactInfo();

    ContactInfo(std::string taxId, std::string email, std::string phone);

    const std::string& getTaxId() const;

    const std::string& getEmail() const;

    const std::string& getPhone() const;

    std::string preferredContact() const;

private:
    std::string taxId_;
    std::string email_;
    std::string phone_;
};
