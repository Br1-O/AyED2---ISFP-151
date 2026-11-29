#pragma once

#include "application/ports/in/IRentalOrderUseCases.hpp"
#include "domain/events/EventDispatcher.hpp"
#include "domain/ports/out/CatalogRepository.hpp"
#include "domain/ports/out/ClientRepository.hpp"
#include "domain/ports/out/IMensaje.hpp"
#include "domain/ports/out/OrderRepository.hpp"

#include <ctime>
#include <map>
#include <memory>
#include <string>
#include <vector>

class RentalOrderService : public IRentalOrderUseCases {
public:
    RentalOrderService(std::shared_ptr<OrderRepository> orderRepository,
                       std::shared_ptr<ClientRepository> clientRepository,
                       std::shared_ptr<CatalogRepository> catalogRepository,
                       std::shared_ptr<EventDispatcher> dispatcher,
                       std::map<std::string, std::shared_ptr<IMensaje>> channels);

    std::string createOrder(const CreateOrderDTO& dto) override;

    RentalOrder getOrder(const std::string& orderId) const override;

    void updateMovementStatus(const std::string& orderId,
                              const std::string& movementId,
                              MovementStatus status) override;

    std::vector<RentalOrder> listOrders() const override;

    std::vector<RentalOrder> listOrdersByClient(const std::string& clientId) const override;

    bool sendExpirationMessage(const std::string& orderId,
                               const std::string& channel,
                               time_t now) override;

    int notifyExpiringOrders(time_t now, const std::string& channel) override;

private:
    std::shared_ptr<OrderRepository> orderRepository_;
    std::shared_ptr<ClientRepository> clientRepository_;
    std::shared_ptr<CatalogRepository> catalogRepository_;
    std::shared_ptr<EventDispatcher> dispatcher_;
    std::map<std::string, std::shared_ptr<IMensaje>> channels_;
};
