#pragma once

#include <string>

enum class OrderStatus {
    DRAFT,
    CONFIRMED,
    IN_PROGRESS,
    COMPLETED
};

enum class MovementType {
    DELIVERY,
    PICKUP
};

enum class MovementStatus {
    PENDING,
    IN_PROGRESS,
    COMPLETED
};

enum class InvoiceStatus {
    ISSUED,
    PAID
};

std::string toString(OrderStatus status);

std::string toString(MovementType type);

std::string toString(MovementStatus status);

std::string toString(InvoiceStatus status);
