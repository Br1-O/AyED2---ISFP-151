#pragma once

#include "application/ports/in/IBillingUseCases.hpp"
#include "domain/events/EventDispatcher.hpp"
#include "domain/ports/out/ClientRepository.hpp"
#include "domain/ports/out/InvoiceRepository.hpp"
#include "domain/ports/out/OrderRepository.hpp"

#include <memory>
#include <string>
#include <vector>

class BillingService : public IBillingUseCases {
public:
    BillingService(std::shared_ptr<OrderRepository> orderRepository,
                   std::shared_ptr<InvoiceRepository> invoiceRepository,
                   std::shared_ptr<ClientRepository> clientRepository,
                   std::shared_ptr<EventDispatcher> dispatcher);

    Invoice issueFullInvoice(const std::string& orderId) override;

    void markInvoicePaid(const std::string& invoiceNumber) override;

    Invoice getInvoice(const std::string& invoiceNumber) const override;

    std::vector<Invoice> listInvoices() const override;

private:
    std::shared_ptr<OrderRepository> orderRepository_;
    std::shared_ptr<InvoiceRepository> invoiceRepository_;
    std::shared_ptr<ClientRepository> clientRepository_;
    std::shared_ptr<EventDispatcher> dispatcher_;
};
