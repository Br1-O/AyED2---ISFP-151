#pragma once

#include "domain/ports/out/InvoiceRepository.hpp"

#include <map>
#include <string>

class InMemoryInvoiceRepository : public InvoiceRepository {
public:
    void create(const Invoice& invoice) override;

    void updateStatus(const Invoice& invoice) override;

    std::optional<Invoice> findByNumber(const std::string& number) const override;

    std::vector<Invoice> findByOrderId(const std::string& orderId) const override;

    std::vector<Invoice> findAll() const override;

private:
    std::map<std::string, Invoice> storage_;
};
