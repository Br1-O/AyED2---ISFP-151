#pragma once

#include <string>

class Address {
public:
    Address();

    Address(std::string streetAndNumber, std::string city, std::string siteContactPhone, std::string notes = "");

    const std::string& getStreetAndNumber() const;

    const std::string& getCity() const;

    const std::string& getSiteContactPhone() const;

    const std::string& getNotes() const;

    std::string toString() const;

private:
    std::string streetAndNumber_;
    std::string city_;
    std::string siteContactPhone_;
    std::string notes_;
};
