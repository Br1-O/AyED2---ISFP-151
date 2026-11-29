#pragma once

#include "domain/entities/Invoice.hpp"

#include <optional>
#include <string>
#include <vector>

class InvoiceRepository {
public:
    virtual ~InvoiceRepository() = default;

    virtual void create(const Invoice& invoice) = 0;

    virtual void updateStatus(const Invoice& invoice) = 0;

    virtual std::optional<Invoice> findByNumber(const std::string& number) const = 0;

    virtual std::vector<Invoice> findByOrderId(const std::string& orderId) const = 0;

    virtual std::vector<Invoice> findAll() const = 0;
};
