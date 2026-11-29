#pragma once

#include "domain/catalog/CatalogItem.hpp"
#include "domain/valueObjects/Money.hpp"

#include <string>

class Service : public CatalogItem {
public:
    Service(std::string id, std::string name, Money baseFee);

    void updateBaseFee(Money newFee);

    const Money& getBaseFee() const;

    virtual std::string getServiceCategory() const = 0;

protected:
    Money baseFee_;
};
