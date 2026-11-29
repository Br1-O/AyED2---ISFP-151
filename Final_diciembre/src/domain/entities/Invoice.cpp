#include "domain/entities/Invoice.hpp"

#include <stdexcept>
#include <utility>

Invoice::Invoice(std::string invoiceNumber,
                 std::string orderId,
                 std::string issuerInfo,
                 std::string clientNameSnapshot,
                 std::string clientTaxIdSnapshot,
                 std::string clientEmailSnapshot,
                 std::vector<InvoiceLine> items,
                 Money taxAmount)
    : invoiceNumber_(std::move(invoiceNumber)),
      orderId_(std::move(orderId)),
      issuedAt_(std::time(nullptr)),
      issuerInfo_(std::move(issuerInfo)),
      clientNameSnapshot_(std::move(clientNameSnapshot)),
      clientTaxIdSnapshot_(std::move(clientTaxIdSnapshot)),
      clientEmailSnapshot_(std::move(clientEmailSnapshot)),
      items_(std::move(items)),
      subtotal_(0, taxAmount.getCurrency()),
      taxAmount_(std::move(taxAmount)),
      totalAmount_(0, subtotal_.getCurrency()),
      status_(InvoiceStatus::ISSUED) {
    if (invoiceNumber_.empty() || orderId_.empty()) {
        throw std::invalid_argument("La factura requiere numero y orden");
    }
    Money subtotal(0, taxAmount_.getCurrency());
    for (const auto& item : items_) {
        subtotal = subtotal.add(item.getLineTotal());
    }
    subtotal_ = subtotal;
    totalAmount_ = subtotal_.add(taxAmount_);
}

const std::string& Invoice::getInvoiceNumber() const {
    return invoiceNumber_;
}

const std::string& Invoice::getOrderId() const {
    return orderId_;
}

time_t Invoice::getIssuedAt() const {
    return issuedAt_;
}

const std::string& Invoice::getIssuerInfo() const {
    return issuerInfo_;
}

const std::string& Invoice::getClientNameSnapshot() const {
    return clientNameSnapshot_;
}

const std::string& Invoice::getClientTaxIdSnapshot() const {
    return clientTaxIdSnapshot_;
}

const std::string& Invoice::getClientEmailSnapshot() const {
    return clientEmailSnapshot_;
}

const std::vector<InvoiceLine>& Invoice::getItems() const {
    return items_;
}

const Money& Invoice::getSubtotal() const {
    return subtotal_;
}

const Money& Invoice::getTaxAmount() const {
    return taxAmount_;
}

const Money& Invoice::getTotalAmount() const {
    return totalAmount_;
}

InvoiceStatus Invoice::getStatus() const {
    return status_;
}

void Invoice::markAsPaid() {
    status_ = InvoiceStatus::PAID;
}
