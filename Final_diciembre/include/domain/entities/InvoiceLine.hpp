#pragma once

#include "domain/valueObjects/Money.hpp"

#include <string>

class InvoiceLine {
public:
    InvoiceLine(std::string description, std::string quantityOrDurationLabel, Money lineTotal);

    const std::string& getDescription() const;

    const std::string& getQuantityOrDurationLabel() const;

    const Money& getLineTotal() const;

private:
    std::string description_;
    std::string quantityOrDurationLabel_;
    Money lineTotal_;
};
