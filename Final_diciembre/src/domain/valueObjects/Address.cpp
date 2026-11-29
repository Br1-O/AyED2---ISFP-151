#include "domain/valueObjects/Address.hpp"

#include <utility>

Address::Address() = default;

Address::Address(std::string streetAndNumber, std::string city, std::string siteContactPhone, std::string notes)
    : streetAndNumber_(std::move(streetAndNumber)),
      city_(std::move(city)),
      siteContactPhone_(std::move(siteContactPhone)),
      notes_(std::move(notes)) {}

const std::string& Address::getStreetAndNumber() const {
    return streetAndNumber_;
}

const std::string& Address::getCity() const {
    return city_;
}

const std::string& Address::getSiteContactPhone() const {
    return siteContactPhone_;
}

const std::string& Address::getNotes() const {
    return notes_;
}

std::string Address::toString() const {
    std::string result = streetAndNumber_;
    if (!city_.empty()) {
        result += ", " + city_;
    }
    if (!siteContactPhone_.empty()) {
        result += " (contacto obra: " + siteContactPhone_ + ")";
    }
    if (!notes_.empty()) {
        result += " - " + notes_;
    }
    return result;
}
