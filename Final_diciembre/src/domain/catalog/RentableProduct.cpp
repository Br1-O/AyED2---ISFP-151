#include "domain/catalog/RentableProduct.hpp"

#include <stdexcept>
#include <utility>

RentableProduct::RentableProduct(std::string id, std::string name, Money hourlyRate, Money dailyRate)
    : CatalogItem(std::move(id), std::move(name)),
      hourlyRate_(std::move(hourlyRate)),
      dailyRate_(std::move(dailyRate)) {
    if (hourlyRate_.getCurrency() != dailyRate_.getCurrency()) {
        throw std::invalid_argument("Las tarifas deben tener la misma moneda");
    }
}

void RentableProduct::updateRates(Money hourlyRate, Money dailyRate) {
    if (hourlyRate.getCurrency() != dailyRate.getCurrency()) {
        throw std::invalid_argument("Las tarifas deben tener la misma moneda");
    }
    hourlyRate_ = std::move(hourlyRate);
    dailyRate_ = std::move(dailyRate);
}

Money RentableProduct::calculateRentalCost(int quantity, const Duration& duration) const {
    if (quantity <= 0) {
        throw std::invalid_argument("La cantidad debe ser mayor a cero");
    }
    if (duration.getHours() <= 0) {
        throw std::invalid_argument("La duracion debe ser mayor a cero");
    }
    if (duration.isHourlyEvent()) {
        return hourlyRate_.multiply(static_cast<int64_t>(quantity))
            .multiply(static_cast<double>(duration.getHours()));
    }
    return dailyRate_.multiply(static_cast<int64_t>(quantity))
        .multiply(static_cast<double>(duration.getBillingDays()));
}

const Money& RentableProduct::getHourlyRate() const {
    return hourlyRate_;
}

const Money& RentableProduct::getDailyRate() const {
    return dailyRate_;
}
