#include "domain/entities/RentalOrder.hpp"

#include "domain/valueObjects/IdGenerator.hpp"

#include <sstream>
#include <stdexcept>
#include <utility>

RentalOrder::RentalOrder(std::string id, std::string clientId, Address deliveryAddress, DateRange rentalPeriod)
    : id_(std::move(id)),
      clientId_(std::move(clientId)),
      deliveryAddress_(std::move(deliveryAddress)),
      rentalPeriod_(std::move(rentalPeriod)),
      status_(OrderStatus::DRAFT),
      paidAmount_(0, "ARS") {
    if (id_.empty()) {
        throw std::invalid_argument("El id del alquiler no puede estar vacio");
    }
    if (clientId_.empty()) {
        throw std::invalid_argument("El id del cliente no puede estar vacio");
    }
}

const std::string& RentalOrder::getId() const {
    return id_;
}

const std::string& RentalOrder::getClientId() const {
    return clientId_;
}

const Address& RentalOrder::getDeliveryAddress() const {
    return deliveryAddress_;
}

const DateRange& RentalOrder::getRentalPeriod() const {
    return rentalPeriod_;
}

OrderStatus RentalOrder::getStatus() const {
    return status_;
}

const Money& RentalOrder::getPaidAmount() const {
    return paidAmount_;
}

const std::vector<OrderLine>& RentalOrder::getLines() const {
    return lines_;
}

const std::vector<LogisticsMovement>& RentalOrder::getMovements() const {
    return movements_;
}

void RentalOrder::addToiletRental(ChemicalToiletModel& model, int quantity) {
    if (!model.isActive()) {
        throw std::runtime_error("El modelo de baño no esta activo");
    }
    if (quantity <= 0) {
        throw std::invalid_argument("La cantidad de baños debe ser mayor a cero");
    }

    model.reserveStock(quantity);
    try {
        const Duration duration = rentalPeriod_.getDuration();
        const Money subtotal = model.calculateRentalCost(quantity, duration);
        std::ostringstream description;
        description << model.getName() << " (" << model.getTankCapacityLiters() << " L"
                    << ", lavamanos: " << (model.hasSink() ? "si" : "no")
                    << ", accesible: " << (model.isDisabilityAccessible() ? "si" : "no") << ")";
        lines_.emplace_back(model.getId(),
                            description.str(),
                            quantity,
                            model.getHourlyRate(),
                            model.getDailyRate(),
                            subtotal);
    } catch (...) {
        model.releaseStock(quantity);
        throw;
    }
}

void RentalOrder::addCleaningService(const CleaningService& service, int unitCount, int visitsCount) {
    if (!service.isActive()) {
        throw std::runtime_error("El servicio de limpieza no esta activo");
    }
    const Money subtotal = service.calculateCleaningCost(unitCount, visitsCount);
    lines_.emplace_back(service.getId(),
                        service.getDescription(),
                        visitsCount > 0 ? visitsCount : 1,
                        Money(0, subtotal.getCurrency()),
                        Money(0, subtotal.getCurrency()),
                        subtotal);
}

void RentalOrder::addTransportService(const TransportService& service, double distanceKm, int tripsCount) {
    if (!service.isActive()) {
        throw std::runtime_error("El servicio de traslado no esta activo");
    }
    const Money subtotal = service.calculateTransportCost(distanceKm, tripsCount);
    lines_.emplace_back(service.getId(),
                        service.getDescription(),
                        tripsCount,
                        Money(0, subtotal.getCurrency()),
                        Money(0, subtotal.getCurrency()),
                        subtotal);
}

Money RentalOrder::calculateTotal() const {
    Money total(0, "ARS");
    bool first = true;
    for (const auto& line : lines_) {
        if (first) {
            total = Money(0, line.getSubtotal().getCurrency());
            first = false;
        }
        total = total.add(line.getSubtotal());
    }
    return total;
}

void RentalOrder::registerFullPayment(const Money& amount) {
    const Money total = calculateTotal();
    if (total.isZero()) {
        throw std::logic_error("No se puede confirmar un alquiler sin conceptos");
    }
    if (amount.getCurrency() != total.getCurrency()) {
        throw std::invalid_argument("La moneda del pago no coincide con el total del alquiler");
    }
    if (amount.getAmountInCents() < total.getAmountInCents()) {
        throw std::invalid_argument("El pago debe cubrir el total del alquiler");
    }
    paidAmount_ = amount;
    if (status_ == OrderStatus::DRAFT) {
        status_ = OrderStatus::CONFIRMED;
    }
}

void RentalOrder::scheduleMovement(MovementType type, time_t date, Address address, std::string notes) {
    movements_.emplace_back(nextId("MOV"), type, date, std::move(address), std::move(notes));
}

void RentalOrder::updateMovementStatus(const std::string& movementId, MovementStatus newStatus) {
    for (auto& movement : movements_) {
        if (movement.getId() != movementId) {
            continue;
        }

        if (movement.getType() == MovementType::DELIVERY &&
            newStatus == MovementStatus::COMPLETED &&
            status_ == OrderStatus::DRAFT) {
            throw std::logic_error("El alquiler debe estar confirmado y pago antes de la entrega");
        }

        if (movement.getType() == MovementType::PICKUP &&
            newStatus == MovementStatus::COMPLETED &&
            !hasCompletedDelivery()) {
            throw std::logic_error("No se puede completar el retiro sin completar la entrega");
        }

        movement.changeStatus(newStatus);

        if (movement.getType() == MovementType::DELIVERY && newStatus == MovementStatus::COMPLETED) {
            if (status_ == OrderStatus::CONFIRMED) {
                status_ = OrderStatus::IN_PROGRESS;
            }
        }
        if (movement.getType() == MovementType::PICKUP && newStatus == MovementStatus::COMPLETED) {
            status_ = OrderStatus::COMPLETED;
        }
        return;
    }
    throw std::runtime_error("No se encontro el movimiento solicitado");
}

bool RentalOrder::hasCompletedDelivery() const {
    for (const auto& movement : movements_) {
        if (movement.getType() == MovementType::DELIVERY &&
            movement.getStatus() == MovementStatus::COMPLETED) {
            return true;
        }
    }
    return false;
}

bool RentalOrder::isExpiringSoon(time_t now, int hours) const {
    return rentalPeriod_.isWithinHoursBeforeEnd(now, hours);
}

bool RentalOrder::notifyExpiration(IMensaje& channel, const std::string& contact, time_t now) const {
    if (status_ != OrderStatus::CONFIRMED && status_ != OrderStatus::IN_PROGRESS) {
        return false;
    }
    if (!isExpiringSoon(now)) {
        return false;
    }
    std::ostringstream message;
    message << "Hola, le recordamos que el alquiler " << id_
            << " vence el " << rentalPeriod_.endToString()
            << ". Si desea renovarlo, comuniquese con QBigotec.";
    channel.mensaje(contact, message.str());
    return true;
}
