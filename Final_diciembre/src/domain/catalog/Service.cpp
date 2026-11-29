#include "domain/catalog/Service.hpp"

#include <utility>

Service::Service(std::string id, std::string name, Money baseFee)
    : CatalogItem(std::move(id), std::move(name)), baseFee_(std::move(baseFee)) {}

void Service::updateBaseFee(Money newFee) {
    baseFee_ = std::move(newFee);
}

const Money& Service::getBaseFee() const {
    return baseFee_;
}
