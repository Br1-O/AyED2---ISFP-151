#pragma once

#include "domain/entities/Invoice.hpp"

#include <string>
#include <vector>

class IBillingUseCases {
public:
    virtual ~IBillingUseCases() = default;

    virtual Invoice issueFullInvoice(const std::string& orderId) = 0;

    virtual void markInvoicePaid(const std::string& invoiceNumber) = 0;

    virtual Invoice getInvoice(const std::string& invoiceNumber) const = 0;

    virtual std::vector<Invoice> listInvoices() const = 0;
};
