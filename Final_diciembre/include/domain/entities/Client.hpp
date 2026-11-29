#pragma once

#include "domain/valueObjects/ContactInfo.hpp"

#include <ctime>
#include <string>

class Client {
public:
    Client(std::string id, std::string businessName, ContactInfo contact);

    const std::string& getId() const;

    const std::string& getBusinessName() const;

    const ContactInfo& getContact() const;

    bool isActive() const;

    time_t getDeactivatedAt() const;

    void updateInfo(std::string name, ContactInfo contact);

    void deactivate();

private:
    std::string id_;
    std::string businessName_;
    ContactInfo contact_;
    bool active_;
    time_t deactivatedAt_;
};
