#include "application/services/BillingService.hpp"

#include "domain/entities/Invoice.hpp"
#include "domain/entities/InvoiceLine.hpp"
#include "domain/events/ConcreteEvents.hpp"
#include "domain/valueObjects/IdGenerator.hpp"

#include <stdexcept>
#include <utility>
#include <vector>

BillingService::BillingService(std::shared_ptr<OrderRepository> orderRepository,
                               std::shared_ptr<InvoiceRepository> invoiceRepository,
                               std::shared_ptr<ClientRepository> clientRepository,
                               std::shared_ptr<EventDispatcher> dispatcher)
    : orderRepository_(std::move(orderRepository)),
      invoiceRepository_(std::move(invoiceRepository)),
      clientRepository_(std::move(clientRepository)),
      dispatcher_(std::move(dispatcher)) {
    if (!orderRepository_ || !invoiceRepository_ || !clientRepository_ || !dispatcher_) {
        throw std::invalid_argument("Las dependencias del servicio de facturacion no pueden ser nulas");
    }
}

Invoice BillingService::issueFullInvoice(const std::string& orderId) {
    auto existingInvoices = invoiceRepository_->findByOrderId(orderId);
    if (!existingInvoices.empty()) {
        return existingInvoices.front();
    }

    auto order = orderRepository_->findById(orderId);
    if (!order) {
        throw std::runtime_error("No existe el alquiler con el id " + orderId);
    }
    auto client = clientRepository_->findById(order->getClientId());
    if (!client) {
        throw std::runtime_error("No existe el cliente asociado al alquiler " + orderId);
    }

    const Money total = order->calculateTotal();
    if (total.isZero()) {
        throw std::runtime_error("No se puede facturar un alquiler sin conceptos");
    }

    std::vector<InvoiceLine> items;
    for (const auto& line : order->getLines()) {
        const std::string label = std::to_string(line.getQuantity()) + " unidad(es)";
        items.emplace_back(line.getDescription(), label, line.getSubtotal());
    }

    Invoice invoice(nextId("INV"),
                    orderId,
                    "QBigotec S.A. - CUIT 30-12345678-9",
                    client->getBusinessName(),
                    client->getContact().getTaxId(),
                    client->getContact().getEmail(),
                    std::move(items),
                    Money(0, total.getCurrency()));

    invoiceRepository_->create(invoice);
    dispatcher_->publish(InvoiceGeneratedEvent(invoice.getInvoiceNumber(),
                                               client->getContact().preferredContact(),
                                               invoice.getTotalAmount()));
    return invoice;
}

void BillingService::markInvoicePaid(const std::string& invoiceNumber) {
    auto invoice = invoiceRepository_->findByNumber(invoiceNumber);
    if (!invoice) {
        throw std::runtime_error("No existe la factura con el numero " + invoiceNumber);
    }
    if (invoice->getStatus() == InvoiceStatus::PAID) {
        return;
    }

    invoice->markAsPaid();
    invoiceRepository_->updateStatus(*invoice);

    auto order = orderRepository_->findById(invoice->getOrderId());
    if (!order) {
        throw std::runtime_error("No existe el alquiler asociado a la factura " + invoiceNumber);
    }
    order->registerFullPayment(invoice->getTotalAmount());
    orderRepository_->update(*order);
}

Invoice BillingService::getInvoice(const std::string& invoiceNumber) const {
    auto invoice = invoiceRepository_->findByNumber(invoiceNumber);
    if (!invoice) {
        throw std::runtime_error("No existe la factura con el numero " + invoiceNumber);
    }
    return *invoice;
}

std::vector<Invoice> BillingService::listInvoices() const {
    return invoiceRepository_->findAll();
}
