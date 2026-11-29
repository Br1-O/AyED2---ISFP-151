#pragma once

#include "application/ports/in/IBillingUseCases.hpp"
#include "application/ports/in/ICatalogUseCases.hpp"
#include "application/ports/in/IClientUseCases.hpp"
#include "application/ports/in/IRentalOrderUseCases.hpp"

#include <ctime>
#include <memory>
#include <string>
#include <vector>

class BillingService;
class CatalogManagementService;
class ClientManagementService;
class EventDispatcher;
class FacebookNotifier;
class InMemoryCatalogRepository;
class InMemoryClientRepository;
class InMemoryInvoiceRepository;
class InMemoryOrderRepository;
class InstagramNotifier;
class RentalOrderService;
class WhatsAppNotifier;

class AppConfig {
public:
    static std::unique_ptr<AppConfig> bootstrap(bool seed = true);

    std::shared_ptr<IClientUseCases> getClientUseCases() const;

    std::shared_ptr<ICatalogUseCases> getCatalogUseCases() const;

    std::shared_ptr<IRentalOrderUseCases> getRentalOrderUseCases() const;

    std::shared_ptr<IBillingUseCases> getBillingUseCases() const;

private:
    AppConfig() = default;

    void assemble();

    void subscribeNotifiers();

    std::string seedClient(const std::string& name,
                           const std::string& taxId,
                           const std::string& email,
                           const std::string& phone);

    std::string seedModel(const std::string& name,
                          double hourlyRate,
                          double dailyRate,
                          int tankLiters,
                          bool hasSink,
                          bool accessible,
                          int stock);

    std::string seedCleaningService(const std::string& name,
                                    double baseFee,
                                    int visitsPerWeek,
                                    double pricePerUnitVisit);

    std::string seedTransportService(const std::string& name,
                                     double baseFee,
                                     double ratePerKm,
                                     double minimumTripFee);

    std::string seedOrder(const std::string& clientId,
                          time_t start,
                          time_t end,
                          std::vector<ToiletRentalRequest> toilets,
                          std::vector<CleaningRequest> cleanings,
                          std::vector<TransportRequest> transports);

    void completeMovement(const std::string& orderId, MovementType type);

    void seedInitialData();

    std::shared_ptr<InMemoryClientRepository> clientRepository_;
    std::shared_ptr<InMemoryCatalogRepository> catalogRepository_;
    std::shared_ptr<InMemoryOrderRepository> orderRepository_;
    std::shared_ptr<InMemoryInvoiceRepository> invoiceRepository_;
    std::shared_ptr<EventDispatcher> dispatcher_;
    std::shared_ptr<WhatsAppNotifier> whatsAppNotifier_;
    std::shared_ptr<InstagramNotifier> instagramNotifier_;
    std::shared_ptr<FacebookNotifier> facebookNotifier_;
    std::shared_ptr<ClientManagementService> clientService_;
    std::shared_ptr<CatalogManagementService> catalogService_;
    std::shared_ptr<RentalOrderService> orderService_;
    std::shared_ptr<BillingService> billingService_;
};
