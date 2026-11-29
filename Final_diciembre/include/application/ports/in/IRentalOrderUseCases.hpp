#pragma once

#include "application/ports/in/DTOs.hpp"
#include "domain/entities/RentalOrder.hpp"
#include "domain/enums/DomainEnums.hpp"

#include <ctime>
#include <string>
#include <vector>

class IRentalOrderUseCases {
public:
    virtual ~IRentalOrderUseCases() = default;

    virtual std::string createOrder(const CreateOrderDTO& dto) = 0;

    virtual RentalOrder getOrder(const std::string& orderId) const = 0;

    virtual void updateMovementStatus(const std::string& orderId,
                                      const std::string& movementId,
                                      MovementStatus status) = 0;

    virtual std::vector<RentalOrder> listOrders() const = 0;

    virtual std::vector<RentalOrder> listOrdersByClient(const std::string& clientId) const = 0;

    virtual bool sendExpirationMessage(const std::string& orderId,
                                       const std::string& channel,
                                       time_t now) = 0;

    virtual int notifyExpiringOrders(time_t now, const std::string& channel) = 0;
};
