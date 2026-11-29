#include "domain/entities/InvoiceLine.hpp"

#include <utility>

InvoiceLine::InvoiceLine(std::string description, std::string quantityOrDurationLabel, Money lineTotal)
    : description_(std::move(description)),
      quantityOrDurationLabel_(std::move(quantityOrDurationLabel)),
      lineTotal_(std::move(lineTotal)) {}

const std::string& InvoiceLine::getDescription() const {
    return description_;
}

const std::string& InvoiceLine::getQuantityOrDurationLabel() const {
    return quantityOrDurationLabel_;
}

const Money& InvoiceLine::getLineTotal() const {
    return lineTotal_;
}
