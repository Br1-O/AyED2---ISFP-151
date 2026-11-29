#pragma once

#include "domain/entities/InvoiceLine.hpp"
#include "domain/enums/DomainEnums.hpp"
#include "domain/valueObjects/Money.hpp"

#include <ctime>
#include <string>
#include <vector>

class Invoice {
public:
    Invoice(std::string invoiceNumber,
            std::string orderId,
            std::string issuerInfo,
            std::string clientNameSnapshot,
            std::string clientTaxIdSnapshot,
            std::string clientEmailSnapshot,
            std::vector<InvoiceLine> items,
            Money taxAmount);

    const std::string& getInvoiceNumber() const;

    const std::string& getOrderId() const;

    time_t getIssuedAt() const;

    const std::string& getIssuerInfo() const;

    const std::string& getClientNameSnapshot() const;

    const std::string& getClientTaxIdSnapshot() const;

    const std::string& getClientEmailSnapshot() const;

    const std::vector<InvoiceLine>& getItems() const;

    const Money& getSubtotal() const;

    const Money& getTaxAmount() const;

    const Money& getTotalAmount() const;

    InvoiceStatus getStatus() const;

    void markAsPaid();

private:
    std::string invoiceNumber_;
    std::string orderId_;
    time_t issuedAt_;
    std::string issuerInfo_;
    std::string clientNameSnapshot_;
    std::string clientTaxIdSnapshot_;
    std::string clientEmailSnapshot_;
    std::vector<InvoiceLine> items_;
    Money subtotal_;
    Money taxAmount_;
    Money totalAmount_;
    InvoiceStatus status_;
};
