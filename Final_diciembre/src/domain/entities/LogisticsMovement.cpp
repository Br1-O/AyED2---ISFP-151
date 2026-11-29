#include "domain/entities/LogisticsMovement.hpp"

#include <stdexcept>
#include <utility>

LogisticsMovement::LogisticsMovement(std::string id,
                                     MovementType type,
                                     time_t scheduledAt,
                                     Address location,
                                     std::string extraNotes)
    : id_(std::move(id)),
      type_(type),
      status_(MovementStatus::PENDING),
      scheduledAt_(scheduledAt),
      completedAt_(0),
      location_(std::move(location)),
      extraNotes_(std::move(extraNotes)) {}

const std::string& LogisticsMovement::getId() const {
    return id_;
}

MovementType LogisticsMovement::getType() const {
    return type_;
}

MovementStatus LogisticsMovement::getStatus() const {
    return status_;
}

time_t LogisticsMovement::getScheduledAt() const {
    return scheduledAt_;
}

time_t LogisticsMovement::getCompletedAt() const {
    return completedAt_;
}

const Address& LogisticsMovement::getLocation() const {
    return location_;
}

const std::string& LogisticsMovement::getExtraNotes() const {
    return extraNotes_;
}

void LogisticsMovement::changeStatus(MovementStatus newStatus) {
    if (status_ == MovementStatus::COMPLETED) {
        throw std::logic_error("El movimiento ya esta completado");
    }
    if (status_ == MovementStatus::IN_PROGRESS && newStatus == MovementStatus::PENDING) {
        throw std::logic_error("No se puede volver a pendiente un movimiento en curso");
    }
    status_ = newStatus;
    if (newStatus == MovementStatus::COMPLETED) {
        completedAt_ = std::time(nullptr);
    }
}
