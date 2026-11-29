#include "infrastructure/adapters/out/notifiers/Notifiers.hpp"

#include "domain/events/ConcreteEvents.hpp"

#include <iostream>
#include <string>

namespace {

std::string eventRecipient(const DomainEvent& event) {
    if (const auto* movement = dynamic_cast<const MovementStatusChangedEvent*>(&event)) {
        return movement->getClientContact();
    }
    if (const auto* invoice = dynamic_cast<const InvoiceGeneratedEvent*>(&event)) {
        return invoice->getClientContact();
    }
    return "cliente";
}

}

std::string buildEventText(const DomainEvent& event) {
    if (const auto* movement = dynamic_cast<const MovementStatusChangedEvent*>(&event)) {
        return "El movimiento " + movement->getMovementId() + " de la orden " + movement->getOrderId()
            + " cambio a estado " + toString(movement->getNewStatus()) + ".";
    }
    if (const auto* invoice = dynamic_cast<const InvoiceGeneratedEvent*>(&event)) {
        return "Se genero la factura " + invoice->getInvoiceNumber()
            + " por un total de " + invoice->getTotalAmount().format() + ".";
    }
    return "Evento de dominio: " + event.getEventName();
}

void WhatsAppNotifier::onEvent(const DomainEvent& event) {
    mensaje(eventRecipient(event), buildEventText(event));
}

void WhatsAppNotifier::mensaje(const std::string& destinatario, const std::string& texto) {
    std::cout << "[WhatsApp -> " << destinatario << "] " << texto << '\n';
}

void InstagramNotifier::onEvent(const DomainEvent& event) {
    mensaje(eventRecipient(event), buildEventText(event));
}

void InstagramNotifier::mensaje(const std::string& destinatario, const std::string& texto) {
    std::cout << "[Instagram -> " << destinatario << "] " << texto << '\n';
}

void FacebookNotifier::onEvent(const DomainEvent& event) {
    mensaje(eventRecipient(event), buildEventText(event));
}

void FacebookNotifier::mensaje(const std::string& destinatario, const std::string& texto) {
    std::cout << "[Facebook -> " << destinatario << "] " << texto << '\n';
}
