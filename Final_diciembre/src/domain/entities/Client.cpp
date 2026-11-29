#include "domain/entities/Client.hpp"

#include <stdexcept>
#include <utility>

Client::Client(std::string id, std::string businessName, ContactInfo contact)
    : id_(std::move(id)),
      businessName_(std::move(businessName)),
      contact_(std::move(contact)),
      active_(true),
      deactivatedAt_(0) {
    if (id_.empty()) {
        throw std::invalid_argument("El id del cliente no puede estar vacio");
    }
    if (businessName_.empty()) {
        throw std::invalid_argument("La razon social del cliente no puede estar vacia");
    }
}

const std::string& Client::getId() const {
    return id_;
}

const std::string& Client::getBusinessName() const {
    return businessName_;
}

const ContactInfo& Client::getContact() const {
    return contact_;
}

bool Client::isActive() const {
    return active_;
}

time_t Client::getDeactivatedAt() const {
    return deactivatedAt_;
}

void Client::updateInfo(std::string name, ContactInfo contact) {
    if (name.empty()) {
        throw std::invalid_argument("La razon social del cliente no puede estar vacia");
    }
    businessName_ = std::move(name);
    contact_ = std::move(contact);
}

void Client::deactivate() {
    active_ = false;
    deactivatedAt_ = std::time(nullptr);
}
