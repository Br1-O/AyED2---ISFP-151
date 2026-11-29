#pragma once

#include "domain/enums/DomainEnums.hpp"
#include "domain/valueObjects/Address.hpp"

#include <ctime>
#include <string>

class LogisticsMovement {
public:
    LogisticsMovement(std::string id,
                      MovementType type,
                      time_t scheduledAt,
                      Address location,
                      std::string extraNotes = "");

    const std::string& getId() const;

    MovementType getType() const;

    MovementStatus getStatus() const;

    time_t getScheduledAt() const;

    time_t getCompletedAt() const;

    const Address& getLocation() const;

    const std::string& getExtraNotes() const;

    void changeStatus(MovementStatus newStatus);

private:
    std::string id_;
    MovementType type_;
    MovementStatus status_;
    time_t scheduledAt_;
    time_t completedAt_;
    Address location_;
    std::string extraNotes_;
};
