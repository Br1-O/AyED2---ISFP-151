#pragma once

#include "domain/catalog/CatalogItem.hpp"
#include "domain/valueObjects/Duration.hpp"
#include "domain/valueObjects/Money.hpp"

#include <string>

class RentableProduct : public CatalogItem {
public:
    RentableProduct(std::string id, std::string name, Money hourlyRate, Money dailyRate);

    void updateRates(Money hourlyRate, Money dailyRate);

    Money calculateRentalCost(int quantity, const Duration& duration) const;

    const Money& getHourlyRate() const;

    const Money& getDailyRate() const;

protected:
    Money hourlyRate_;
    Money dailyRate_;
};
