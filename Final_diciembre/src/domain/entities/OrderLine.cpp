#include "domain/entities/OrderLine.hpp"

#include <stdexcept>
#include <utility>

OrderLine::OrderLine(std::string conceptId,
                     std::string description,
                     int quantity,
                     Money unitHourlyRateSnapshot,
                     Money unitDailyRateSnapshot,
                     Money subtotal)
    : conceptId_(std::move(conceptId)),
      description_(std::move(description)),
      quantity_(quantity),
      unitHourlyRateSnapshot_(std::move(unitHourlyRateSnapshot)),
      unitDailyRateSnapshot_(std::move(unitDailyRateSnapshot)),
      subtotal_(std::move(subtotal)) {
    if (quantity_ <= 0) {
        throw std::invalid_argument("La cantidad de la linea debe ser mayor a cero");
    }
}

const std::string& OrderLine::getConceptId() const {
    return conceptId_;
}

const std::string& OrderLine::getDescription() const {
    return description_;
}

int OrderLine::getQuantity() const {
    return quantity_;
}

const Money& OrderLine::getUnitHourlyRateSnapshot() const {
    return unitHourlyRateSnapshot_;
}

const Money& OrderLine::getUnitDailyRateSnapshot() const {
    return unitDailyRateSnapshot_;
}

const Money& OrderLine::getSubtotal() const {
    return subtotal_;
}
