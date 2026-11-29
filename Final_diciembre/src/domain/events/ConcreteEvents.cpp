#include "domain/events/ConcreteEvents.hpp"

#include <utility>

MovementStatusChangedEvent::MovementStatusChangedEvent(std::string orderId,
                                                       std::string movementId,
                                                       std::string clientContact,
                                                       MovementStatus newStatus)
    : orderId_(std::move(orderId)),
      movementId_(std::move(movementId)),
      clientContact_(std::move(clientContact)),
      newStatus_(newStatus) {}

std::string MovementStatusChangedEvent::getEventName() const {
    return "MovementStatusChangedEvent";
}

const std::string& MovementStatusChangedEvent::getOrderId() const {
    return orderId_;
}

const std::string& MovementStatusChangedEvent::getMovementId() const {
    return movementId_;
}

const std::string& MovementStatusChangedEvent::getClientContact() const {
    return clientContact_;
}

MovementStatus MovementStatusChangedEvent::getNewStatus() const {
    return newStatus_;
}

InvoiceGeneratedEvent::InvoiceGeneratedEvent(std::string invoiceNumber, std::string clientContact, Money totalAmount)
    : invoiceNumber_(std::move(invoiceNumber)),
      clientContact_(std::move(clientContact)),
      totalAmount_(std::move(totalAmount)) {}

std::string InvoiceGeneratedEvent::getEventName() const {
    return "InvoiceGeneratedEvent";
}

const std::string& InvoiceGeneratedEvent::getInvoiceNumber() const {
    return invoiceNumber_;
}

const std::string& InvoiceGeneratedEvent::getClientContact() const {
    return clientContact_;
}

const Money& InvoiceGeneratedEvent::getTotalAmount() const {
    return totalAmount_;
}
