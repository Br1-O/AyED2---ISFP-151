#include "domain/enums/DomainEnums.hpp"

std::string toString(OrderStatus status) {
    switch (status) {
        case OrderStatus::DRAFT: return "BORRADOR";
        case OrderStatus::CONFIRMED: return "CONFIRMADO";
        case OrderStatus::IN_PROGRESS: return "EN CURSO";
        case OrderStatus::COMPLETED: return "COMPLETADO";
    }
    return "DESCONOCIDO";
}

std::string toString(MovementType type) {
    switch (type) {
        case MovementType::DELIVERY: return "ENTREGA";
        case MovementType::PICKUP: return "RETIRO";
    }
    return "DESCONOCIDO";
}

std::string toString(MovementStatus status) {
    switch (status) {
        case MovementStatus::PENDING: return "PENDIENTE";
        case MovementStatus::IN_PROGRESS: return "EN CURSO";
        case MovementStatus::COMPLETED: return "COMPLETADO";
    }
    return "DESCONOCIDO";
}

std::string toString(InvoiceStatus status) {
    switch (status) {
        case InvoiceStatus::ISSUED: return "EMITIDA";
        case InvoiceStatus::PAID: return "PAGADA";
    }
    return "DESCONOCIDO";
}
