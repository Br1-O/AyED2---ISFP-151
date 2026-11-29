#include "infrastructure/config/AppConfig.hpp"

#include "application/services/BillingService.hpp"
#include "application/services/CatalogManagementService.hpp"
#include "application/services/ClientManagementService.hpp"
#include "application/services/RentalOrderService.hpp"
#include "domain/events/EventDispatcher.hpp"
#include "domain/ports/out/IMensaje.hpp"
#include "domain/valueObjects/Address.hpp"
#include "domain/valueObjects/Money.hpp"
#include "infrastructure/adapters/out/InMemoryCatalogRepository.hpp"
#include "infrastructure/adapters/out/InMemoryClientRepository.hpp"
#include "infrastructure/adapters/out/InMemoryInvoiceRepository.hpp"
#include "infrastructure/adapters/out/InMemoryOrderRepository.hpp"
#include "infrastructure/adapters/out/notifiers/Notifiers.hpp"

#include <ctime>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

std::unique_ptr<AppConfig> AppConfig::bootstrap(bool seed) {
    auto config = std::unique_ptr<AppConfig>(new AppConfig());
    config->assemble();
    if (seed) {
        config->seedInitialData();
    }
    config->subscribeNotifiers();
    return config;
}

std::shared_ptr<IClientUseCases> AppConfig::getClientUseCases() const {
    return clientService_;
}

std::shared_ptr<ICatalogUseCases> AppConfig::getCatalogUseCases() const {
    return catalogService_;
}

std::shared_ptr<IRentalOrderUseCases> AppConfig::getRentalOrderUseCases() const {
    return orderService_;
}

std::shared_ptr<IBillingUseCases> AppConfig::getBillingUseCases() const {
    return billingService_;
}

void AppConfig::assemble() {
    clientRepository_ = std::make_shared<InMemoryClientRepository>();
    catalogRepository_ = std::make_shared<InMemoryCatalogRepository>();
    orderRepository_ = std::make_shared<InMemoryOrderRepository>();
    invoiceRepository_ = std::make_shared<InMemoryInvoiceRepository>();
    dispatcher_ = std::make_shared<EventDispatcher>();

    whatsAppNotifier_ = std::make_shared<WhatsAppNotifier>();
    instagramNotifier_ = std::make_shared<InstagramNotifier>();
    facebookNotifier_ = std::make_shared<FacebookNotifier>();

    std::map<std::string, std::shared_ptr<IMensaje>> channels;
    channels.emplace("WhatsApp", whatsAppNotifier_);
    channels.emplace("Instagram", instagramNotifier_);
    channels.emplace("Facebook", facebookNotifier_);

    clientService_ = std::make_shared<ClientManagementService>(clientRepository_);
    catalogService_ = std::make_shared<CatalogManagementService>(catalogRepository_);
    orderService_ = std::make_shared<RentalOrderService>(orderRepository_,
                                                        clientRepository_,
                                                        catalogRepository_,
                                                        dispatcher_,
                                                        channels);
    billingService_ = std::make_shared<BillingService>(orderRepository_,
                                                      invoiceRepository_,
                                                      clientRepository_,
                                                      dispatcher_);
}

void AppConfig::subscribeNotifiers() {
    dispatcher_->subscribe(whatsAppNotifier_);
    dispatcher_->subscribe(instagramNotifier_);
    dispatcher_->subscribe(facebookNotifier_);
}

std::string AppConfig::seedClient(const std::string& name,
                                  const std::string& taxId,
                                  const std::string& email,
                                  const std::string& phone) {
    ClientDTO dto;
    dto.businessName = name;
    dto.contact = ContactInfo(taxId, email, phone);
    return clientService_->registerClient(dto);
}

std::string AppConfig::seedModel(const std::string& name,
                                 double hourlyRate,
                                 double dailyRate,
                                 int tankLiters,
                                 bool hasSink,
                                 bool accessible,
                                 int stock) {
    ProductDTO dto;
    dto.name = name;
    dto.hourlyRate = Money::fromAmount(hourlyRate);
    dto.dailyRate = Money::fromAmount(dailyRate);
    dto.tankCapacityLiters = tankLiters;
    dto.hasSink = hasSink;
    dto.disabilityAccessible = accessible;
    dto.initialStock = stock;
    return catalogService_->createProductModel(dto);
}

std::string AppConfig::seedCleaningService(const std::string& name,
                                           double baseFee,
                                           int visitsPerWeek,
                                           double pricePerUnitVisit) {
    CleaningServiceDTO dto;
    dto.name = name;
    dto.baseFee = Money::fromAmount(baseFee);
    dto.defaultVisitsPerWeek = visitsPerWeek;
    dto.pricePerUnitVisit = Money::fromAmount(pricePerUnitVisit);
    return catalogService_->createCleaningService(dto);
}

std::string AppConfig::seedTransportService(const std::string& name,
                                            double baseFee,
                                            double ratePerKm,
                                            double minimumTripFee) {
    TransportServiceDTO dto;
    dto.name = name;
    dto.baseFee = Money::fromAmount(baseFee);
    dto.ratePerKm = Money::fromAmount(ratePerKm);
    dto.minimumTripFee = Money::fromAmount(minimumTripFee);
    return catalogService_->createTransportService(dto);
}

std::string AppConfig::seedOrder(const std::string& clientId,
                                 time_t start,
                                 time_t end,
                                 std::vector<ToiletRentalRequest> toilets,
                                 std::vector<CleaningRequest> cleanings,
                                 std::vector<TransportRequest> transports) {
    CreateOrderDTO dto;
    dto.clientId = clientId;
    dto.deliveryAddress = Address("Av. Siempre Viva 742", "Buenos Aires", "+54 9 11 5555-0000", "Obra de demostracion");
    dto.startDateTime = start;
    dto.endDateTime = end;
    dto.toilets = std::move(toilets);
    dto.cleanings = std::move(cleanings);
    dto.transports = std::move(transports);
    return orderService_->createOrder(dto);
}

void AppConfig::completeMovement(const std::string& orderId, MovementType type) {
    const RentalOrder order = orderService_->getOrder(orderId);
    for (const auto& movement : order.getMovements()) {
        if (movement.getType() == type && movement.getStatus() != MovementStatus::COMPLETED) {
            orderService_->updateMovementStatus(orderId, movement.getId(), MovementStatus::COMPLETED);
            return;
        }
    }
}

void AppConfig::seedInitialData() {
    const std::string client1 = seedClient("Constructora del Sur S.A.", "30-71234567-8", "obra@constructorasur.com", "+54 9 11 5555-1001");
    const std::string client2 = seedClient("Eventos Patagonia SRL", "30-70987654-3", "eventos@patagonia.com", "+54 9 11 5555-1002");
    const std::string client3 = seedClient("Municipalidad de San Justo", "30-65432109-1", "obras@sanjusto.gob.ar", "+54 9 11 5555-1003");
    const std::string client4 = seedClient("Desarrollos Delta SA", "30-61112223-4", "proyectos@deltasa.com", "+54 9 11 5555-1004");
    const std::string client5 = seedClient("Club Atletico Rivadavia", "30-69998877-2", "mantenimiento@rivadavia.com", "+54 9 11 5555-1005");

    const std::string model1 = seedModel("QB Standard", 2500.0, 45000.0, 250, false, false, 20);
    const std::string model2 = seedModel("QB Premium con lavamanos", 3500.0, 60000.0, 300, true, false, 15);
    const std::string model3 = seedModel("QB Accesible", 4000.0, 70000.0, 320, true, true, 10);
    const std::string model4 = seedModel("QB Evento Compacto", 2200.0, 38000.0, 200, false, false, 25);
    const std::string model5 = seedModel("QB Obra Plus", 3000.0, 52000.0, 280, false, false, 30);

    const std::string cleaning1 = seedCleaningService("Limpieza semanal estandar", 10000.0, 1, 8000.0);
    const std::string cleaning2 = seedCleaningService("Limpieza intensiva de evento", 20000.0, 2, 12000.0);
    const std::string cleaning3 = seedCleaningService("Desinfeccion adicional", 15000.0, 1, 9000.0);

    const std::string transport1 = seedTransportService("Traslado urbano", 5000.0, 1200.0, 15000.0);
    const std::string transport2 = seedTransportService("Traslado regional", 10000.0, 1800.0, 30000.0);

    const time_t now = std::time(nullptr);

    const std::string order1 = seedOrder(
        client1,
        now - 36 * 3600,
        now + 12 * 3600,
        {{model1, 2}},
        {{cleaning1, 2, 2}},
        {{transport1, 25.0, 2}});
    billingService_->markInvoicePaid(billingService_->issueFullInvoice(order1).getInvoiceNumber());
    completeMovement(order1, MovementType::DELIVERY);

    const std::string order2 = seedOrder(
        client2,
        now + 2 * 86400,
        now + 5 * 86400,
        {{model2, 1}, {model4, 3}},
        {{cleaning2, 3, 2}},
        {{transport2, 80.0, 2}});
    billingService_->markInvoicePaid(billingService_->issueFullInvoice(order2).getInvoiceNumber());

    seedOrder(
        client3,
        now + 10 * 86400,
        now + 13 * 86400,
        {{model3, 2}},
        {},
        {{transport1, 15.0, 2}});

    const std::string order4 = seedOrder(
        client4,
        now - 5 * 86400,
        now - 2 * 86400,
        {{model5, 2}},
        {{cleaning1, 2, 2}},
        {});
    billingService_->markInvoicePaid(billingService_->issueFullInvoice(order4).getInvoiceNumber());
    completeMovement(order4, MovementType::DELIVERY);
    completeMovement(order4, MovementType::PICKUP);

    const std::string order5 = seedOrder(
        client5,
        now - 86400,
        now + 3 * 86400,
        {{model1, 1}, {model4, 2}},
        {},
        {{transport1, 30.0, 2}});
    billingService_->markInvoicePaid(billingService_->issueFullInvoice(order5).getInvoiceNumber());
    completeMovement(order5, MovementType::DELIVERY);

    const std::string order6 = seedOrder(
        client5,
        now + 20 * 86400,
        now + 25 * 86400,
        {{model2, 2}},
        {{cleaning3, 2, 1}},
        {});
    billingService_->issueFullInvoice(order6);
}
