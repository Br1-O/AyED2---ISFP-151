#pragma once

#include "domain/enums/DomainEnums.hpp"
#include "domain/events/DomainEvent.hpp"
#include "domain/valueObjects/Money.hpp"

#include <ctime>
#include <string>

class MovementStatusChangedEvent : public DomainEvent {
public:
    MovementStatusChangedEvent(std::string orderId,
                               std::string movementId,
                               std::string clientContact,
                               MovementStatus newStatus);

    std::string getEventName() const override;

    const std::string& getOrderId() const;

    const std::string& getMovementId() const;

    const std::string& getClientContact() const;

    MovementStatus getNewStatus() const;

private:
    std::string orderId_;
    std::string movementId_;
    std::string clientContact_;
    MovementStatus newStatus_;
};

class InvoiceGeneratedEvent : public DomainEvent {
public:
    InvoiceGeneratedEvent(std::string invoiceNumber, std::string clientContact, Money totalAmount);

    std::string getEventName() const override;

    const std::string& getInvoiceNumber() const;

    const std::string& getClientContact() const;

    const Money& getTotalAmount() const;

private:
    std::string invoiceNumber_;
    std::string clientContact_;
    Money totalAmount_;
};
