#include "domain/catalog/CleaningService.hpp"

#include <sstream>
#include <stdexcept>
#include <utility>

CleaningService::CleaningService(std::string id,
                                 std::string name,
                                 Money baseFee,
                                 int defaultVisitsPerWeek,
                                 Money pricePerUnitVisit)
    : Service(std::move(id), std::move(name), std::move(baseFee)),
      defaultVisitsPerWeek_(defaultVisitsPerWeek),
      pricePerUnitVisit_(std::move(pricePerUnitVisit)) {
    if (defaultVisitsPerWeek_ < 0) {
        throw std::invalid_argument("La cantidad de visitas por semana no puede ser negativa");
    }
    if (pricePerUnitVisit_.getCurrency() != baseFee_.getCurrency()) {
        throw std::invalid_argument("Las tarifas del servicio de limpieza deben tener la misma moneda");
    }
}

void CleaningService::updateTariff(int visitsPerWeek, Money pricePerUnitVisit) {
    if (visitsPerWeek < 0) {
        throw std::invalid_argument("La cantidad de visitas por semana no puede ser negativa");
    }
    if (pricePerUnitVisit.getCurrency() != baseFee_.getCurrency()) {
        throw std::invalid_argument("Las tarifas del servicio de limpieza deben tener la misma moneda");
    }
    defaultVisitsPerWeek_ = visitsPerWeek;
    pricePerUnitVisit_ = std::move(pricePerUnitVisit);
}

Money CleaningService::calculateCleaningCost(int unitCount, int scheduledVisits) const {
    if (unitCount <= 0) {
        throw std::invalid_argument("La cantidad de unidades debe ser mayor a cero");
    }
    if (scheduledVisits < 0) {
        throw std::invalid_argument("La cantidad de visitas no puede ser negativa");
    }
    const Money variableCost = pricePerUnitVisit_
        .multiply(static_cast<int64_t>(unitCount))
        .multiply(static_cast<int64_t>(scheduledVisits));
    return baseFee_.add(variableCost);
}

int CleaningService::getDefaultVisitsPerWeek() const {
    return defaultVisitsPerWeek_;
}

const Money& CleaningService::getPricePerUnitVisit() const {
    return pricePerUnitVisit_;
}

std::string CleaningService::getDescription() const {
    std::ostringstream output;
    output << name_ << " | visitas/semana: " << defaultVisitsPerWeek_
           << " | valor por unidad/visita: " << pricePerUnitVisit_.format();
    return output.str();
}

std::string CleaningService::getServiceCategory() const {
    return "LIMPIEZA";
}
