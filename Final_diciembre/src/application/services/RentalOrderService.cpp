#include "application/services/RentalOrderService.hpp"

#include "domain/catalog/ChemicalToiletModel.hpp"
#include "domain/catalog/CleaningService.hpp"
#include "domain/catalog/TransportService.hpp"
#include "domain/entities/RentalOrder.hpp"
#include "domain/events/ConcreteEvents.hpp"
#include "domain/valueObjects/IdGenerator.hpp"

#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

RentalOrderService::RentalOrderService(std::shared_ptr<OrderRepository> orderRepository,
                                       std::shared_ptr<ClientRepository> clientRepository,
                                       std::shared_ptr<CatalogRepository> catalogRepository,
                                       std::shared_ptr<EventDispatcher> dispatcher,
                                       std::map<std::string, std::shared_ptr<IMensaje>> channels)
    : orderRepository_(std::move(orderRepository)),
      clientRepository_(std::move(clientRepository)),
      catalogRepository_(std::move(catalogRepository)),
      dispatcher_(std::move(dispatcher)),
      channels_(std::move(channels)) {
    if (!orderRepository_ || !clientRepository_ || !catalogRepository_ || !dispatcher_) {
        throw std::invalid_argument("Las dependencias del servicio de alquileres no pueden ser nulas");
    }
}

std::string RentalOrderService::createOrder(const CreateOrderDTO& dto) {
    auto client = clientRepository_->findById(dto.clientId);
    if (!client) {
        throw std::runtime_error("No existe el cliente con el id " + dto.clientId);
    }
    if (!client->isActive()) {
        throw std::runtime_error("El cliente se encuentra dado de baja");
    }
    if (dto.toilets.empty() && dto.cleanings.empty() && dto.transports.empty()) {
        throw std::invalid_argument("El alquiler debe incluir al menos un concepto");
    }

    RentalOrder order(nextId("ORD"),
                      dto.clientId,
                      dto.deliveryAddress,
                      DateRange(dto.startDateTime, dto.endDateTime));

    std::vector<std::pair<std::shared_ptr<ChemicalToiletModel>, int>> reservedStock;
    try {
        for (const auto& toilet : dto.toilets) {
            auto item = catalogRepository_->findById(toilet.modelId);
            if (!item) {
                throw std::runtime_error("No existe el modelo de baño con el id " + toilet.modelId);
            }
            auto model = std::dynamic_pointer_cast<ChemicalToiletModel>(*item);
            if (!model) {
                throw std::runtime_error("El item " + toilet.modelId + " no es un modelo de baño");
            }
            order.addToiletRental(*model, toilet.quantity);
            reservedStock.emplace_back(model, toilet.quantity);
        }

        for (const auto& cleaning : dto.cleanings) {
            auto item = catalogRepository_->findById(cleaning.serviceId);
            if (!item) {
                throw std::runtime_error("No existe el servicio de limpieza con el id " + cleaning.serviceId);
            }
            auto service = std::dynamic_pointer_cast<CleaningService>(*item);
            if (!service) {
                throw std::runtime_error("El item " + cleaning.serviceId + " no es un servicio de limpieza");
            }
            order.addCleaningService(*service, cleaning.unitCount, cleaning.visitsCount);
        }

        for (const auto& transport : dto.transports) {
            auto item = catalogRepository_->findById(transport.serviceId);
            if (!item) {
                throw std::runtime_error("No existe el servicio de traslado con el id " + transport.serviceId);
            }
            auto service = std::dynamic_pointer_cast<TransportService>(*item);
            if (!service) {
                throw std::runtime_error("El item " + transport.serviceId + " no es un servicio de traslado");
            }
            order.addTransportService(*service, transport.distanceKm, transport.tripsCount);
        }
    } catch (...) {
        for (const auto& reserved : reservedStock) {
            reserved.first->releaseStock(reserved.second);
        }
        throw;
    }

    order.scheduleMovement(MovementType::DELIVERY,
                           dto.startDateTime,
                           dto.deliveryAddress,
                           "Entrega programada de baños químicos");
    order.scheduleMovement(MovementType::PICKUP,
                           dto.endDateTime,
                           dto.deliveryAddress,
                           "Retiro programado de baños químicos");

    try {
        orderRepository_->create(order);
    } catch (...) {
        for (const auto& reserved : reservedStock) {
            reserved.first->releaseStock(reserved.second);
        }
        throw;
    }
    return order.getId();
}

RentalOrder RentalOrderService::getOrder(const std::string& orderId) const {
    auto order = orderRepository_->findById(orderId);
    if (!order) {
        throw std::runtime_error("No existe el alquiler con el id " + orderId);
    }
    return *order;
}

void RentalOrderService::updateMovementStatus(const std::string& orderId,
                                              const std::string& movementId,
                                              MovementStatus status) {
    auto order = orderRepository_->findById(orderId);
    if (!order) {
        throw std::runtime_error("No existe el alquiler con el id " + orderId);
    }

    const OrderStatus previousStatus = order->getStatus();
    order->updateMovementStatus(movementId, status);
    orderRepository_->update(*order);

    if (previousStatus != OrderStatus::COMPLETED && order->getStatus() == OrderStatus::COMPLETED) {
        for (const auto& line : order->getLines()) {
            auto item = catalogRepository_->findById(line.getConceptId());
            if (!item) {
                continue;
            }
            auto model = std::dynamic_pointer_cast<ChemicalToiletModel>(*item);
            if (model) {
                model->releaseStock(line.getQuantity());
            }
        }
    }

    auto client = clientRepository_->findById(order->getClientId());
    const std::string contact = client ? client->getContact().preferredContact() : std::string("sin contacto");
    dispatcher_->publish(MovementStatusChangedEvent(orderId, movementId, contact, status));
}

std::vector<RentalOrder> RentalOrderService::listOrders() const {
    return orderRepository_->findAll();
}

std::vector<RentalOrder> RentalOrderService::listOrdersByClient(const std::string& clientId) const {
    return orderRepository_->findByClientId(clientId);
}

bool RentalOrderService::sendExpirationMessage(const std::string& orderId,
                                               const std::string& channelName,
                                               time_t now) {
    auto order = orderRepository_->findById(orderId);
    if (!order) {
        throw std::runtime_error("No existe el alquiler con el id " + orderId);
    }
    auto channel = channels_.find(channelName);
    if (channel == channels_.end() || !channel->second) {
        throw std::runtime_error("Canal de mensajeria desconocido: " + channelName);
    }
    auto client = clientRepository_->findById(order->getClientId());
    const std::string contact = client ? client->getContact().preferredContact() : std::string("sin contacto");
    return order->notifyExpiration(*channel->second, contact, now);
}

int RentalOrderService::notifyExpiringOrders(time_t now, const std::string& channelName) {
    auto channel = channels_.find(channelName);
    if (channel == channels_.end() || !channel->second) {
        throw std::runtime_error("Canal de mensajeria desconocido: " + channelName);
    }

    int sent = 0;
    for (const auto& order : orderRepository_->findAll()) {
        if (order.getStatus() != OrderStatus::CONFIRMED && order.getStatus() != OrderStatus::IN_PROGRESS) {
            continue;
        }
        auto client = clientRepository_->findById(order.getClientId());
        const std::string contact = client ? client->getContact().preferredContact() : std::string("sin contacto");
        if (order.notifyExpiration(*channel->second, contact, now)) {
            ++sent;
        }
    }
    return sent;
}
