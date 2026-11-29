#pragma once

#include "domain/valueObjects/Money.hpp"

#include <string>

class OrderLine {
public:
    OrderLine(std::string conceptId,
              std::string description,
              int quantity,
              Money unitHourlyRateSnapshot,
              Money unitDailyRateSnapshot,
              Money subtotal);

    const std::string& getConceptId() const;

    const std::string& getDescription() const;

    int getQuantity() const;

    const Money& getUnitHourlyRateSnapshot() const;

    const Money& getUnitDailyRateSnapshot() const;

    const Money& getSubtotal() const;

private:
    std::string conceptId_;
    std::string description_;
    int quantity_;
    Money unitHourlyRateSnapshot_;
    Money unitDailyRateSnapshot_;
    Money subtotal_;
};
