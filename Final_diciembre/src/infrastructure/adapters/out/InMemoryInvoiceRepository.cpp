#include "infrastructure/adapters/out/InMemoryInvoiceRepository.hpp"

#include <optional>
#include <stdexcept>
#include <vector>

void InMemoryInvoiceRepository::create(const Invoice& invoice) {
    if (storage_.find(invoice.getInvoiceNumber()) != storage_.end()) {
        throw std::runtime_error("Ya existe una factura con el numero " + invoice.getInvoiceNumber());
    }
    storage_.emplace(invoice.getInvoiceNumber(), invoice);
}

void InMemoryInvoiceRepository::updateStatus(const Invoice& invoice) {
    auto iterator = storage_.find(invoice.getInvoiceNumber());
    if (iterator == storage_.end()) {
        throw std::runtime_error("No existe la factura con el numero " + invoice.getInvoiceNumber());
    }
    iterator->second = invoice;
}

std::optional<Invoice> InMemoryInvoiceRepository::findByNumber(const std::string& number) const {
    auto iterator = storage_.find(number);
    if (iterator == storage_.end()) {
        return std::nullopt;
    }
    return iterator->second;
}

std::vector<Invoice> InMemoryInvoiceRepository::findByOrderId(const std::string& orderId) const {
    std::vector<Invoice> result;
    for (const auto& entry : storage_) {
        if (entry.second.getOrderId() == orderId) {
            result.push_back(entry.second);
        }
    }
    return result;
}

std::vector<Invoice> InMemoryInvoiceRepository::findAll() const {
    std::vector<Invoice> result;
    for (const auto& entry : storage_) {
        result.push_back(entry.second);
    }
    return result;
}
