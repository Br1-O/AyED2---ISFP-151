#include "domain/catalog/TransportService.hpp"

#include <sstream>
#include <stdexcept>
#include <utility>

TransportService::TransportService(std::string id,
                                   std::string name,
                                   Money baseFee,
                                   Money ratePerKm,
                                   Money minimumTripFee)
    : Service(std::move(id), std::move(name), std::move(baseFee)),
      ratePerKm_(std::move(ratePerKm)),
      minimumTripFee_(std::move(minimumTripFee)) {
    if (ratePerKm_.getCurrency() != baseFee_.getCurrency() ||
        minimumTripFee_.getCurrency() != baseFee_.getCurrency()) {
        throw std::invalid_argument("Las tarifas del servicio de traslado deben tener la misma moneda");
    }
}

void TransportService::updateTariff(Money ratePerKm, Money minimumTripFee) {
    if (ratePerKm.getCurrency() != baseFee_.getCurrency() ||
        minimumTripFee.getCurrency() != baseFee_.getCurrency()) {
        throw std::invalid_argument("Las tarifas del servicio de traslado deben tener la misma moneda");
    }
    ratePerKm_ = std::move(ratePerKm);
    minimumTripFee_ = std::move(minimumTripFee);
}

Money TransportService::calculateTransportCost(double distanceKm, int tripsCount) const {
    if (distanceKm < 0.0) {
        throw std::invalid_argument("La distancia no puede ser negativa");
    }
    if (tripsCount <= 0) {
        throw std::invalid_argument("La cantidad de viajes debe ser mayor a cero");
    }
    Money costPerTrip = ratePerKm_.multiply(distanceKm);
    if (costPerTrip.getAmountInCents() < minimumTripFee_.getAmountInCents()) {
        costPerTrip = minimumTripFee_;
    }
    return baseFee_.add(costPerTrip.multiply(static_cast<int64_t>(tripsCount)));
}

const Money& TransportService::getRatePerKm() const {
    return ratePerKm_;
}

const Money& TransportService::getMinimumTripFee() const {
    return minimumTripFee_;
}

std::string TransportService::getDescription() const {
    std::ostringstream output;
    output << name_ << " | tarifa/km: " << ratePerKm_.format()
           << " | minimo por viaje: " << minimumTripFee_.format();
    return output.str();
}

std::string TransportService::getServiceCategory() const {
    return "TRASLADO";
}
