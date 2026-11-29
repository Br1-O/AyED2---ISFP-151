#include "application/services/BillingService.hpp"
#include "application/services/CatalogManagementService.hpp"
#include "application/services/ClientManagementService.hpp"
#include "application/services/RentalOrderService.hpp"
#include "domain/catalog/ChemicalToiletModel.hpp"
#include "domain/catalog/CleaningService.hpp"
#include "domain/catalog/TransportService.hpp"
#include "domain/entities/Invoice.hpp"
#include "domain/entities/InvoiceLine.hpp"
#include "domain/entities/RentalOrder.hpp"
#include "domain/events/ConcreteEvents.hpp"
#include "domain/events/EventDispatcher.hpp"
#include "domain/ports/out/IMensaje.hpp"
#include "domain/valueObjects/DateRange.hpp"
#include "domain/valueObjects/Duration.hpp"
#include "domain/valueObjects/Money.hpp"
#include "infrastructure/adapters/out/InMemoryCatalogRepository.hpp"
#include "infrastructure/adapters/out/InMemoryClientRepository.hpp"
#include "infrastructure/adapters/out/InMemoryInvoiceRepository.hpp"
#include "infrastructure/adapters/out/InMemoryOrderRepository.hpp"
#include "infrastructure/adapters/out/notifiers/Notifiers.hpp"
#include "infrastructure/config/AppConfig.hpp"

#include <gtest/gtest.h>

#include <ctime>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

constexpr time_t HOUR = 3600;
constexpr time_t DAY = 24 * HOUR;

time_t now() {
    return std::time(nullptr);
}

class CountingObserver : public DomainEventObserver {
public:
    void onEvent(const DomainEvent& event) override {
        ++count;
        lastName = event.getEventName();
        lastEventId = event.getEventId();
    }

    int count{0};
    std::string lastName;
    std::string lastEventId;
};

class FakeMessageChannel : public IMensaje {
public:
    void mensaje(const std::string& destinatario, const std::string& texto) override {
        ++count;
        lastRecipient = destinatario;
        lastText = texto;
    }

    int count{0};
    std::string lastRecipient;
    std::string lastText;
};

}

TEST(MoneyTest, AddsSubtractsAndMultiplies) {
    const Money a = Money::fromAmount(100.50);
    const Money b = Money::fromAmount(25.25);

    EXPECT_EQ(a.add(b), Money::fromAmount(125.75));
    EXPECT_EQ(a.subtract(b), Money::fromAmount(75.25));
    EXPECT_EQ(a.multiply(2.0), Money::fromAmount(201.00));
    EXPECT_EQ(a.format(), "ARS 100.50");
}

TEST(MoneyTest, RejectsDifferentCurrencies) {
    const Money ars = Money::fromAmount(10.0, "ARS");
    const Money usd = Money::fromAmount(10.0, "USD");

    EXPECT_THROW(ars.add(usd), std::invalid_argument);
    EXPECT_THROW(ars.subtract(usd), std::invalid_argument);
}

TEST(MoneyTest, HandlesZeroAndNegativeAmounts) {
    EXPECT_TRUE(Money::fromAmount(0.0).isZero());
    EXPECT_TRUE(Money::fromAmount(-1.0).isNegative());
    EXPECT_EQ(Money::fromAmount(-1.0).format(), "ARS -1.00");
}

TEST(DurationTest, ConvertsHoursAndDays) {
    EXPECT_EQ(Duration::fromDays(2).getHours(), 48);
    EXPECT_EQ(Duration::fromDays(2).getBillingDays(), 2);
    EXPECT_EQ(Duration::fromHours(25).getBillingDays(), 2);
    EXPECT_EQ(Duration::fromSeconds(24 * HOUR + 60).getBillingDays(), 2);
}

TEST(DurationTest, DetectsHourlyEventsByExactSeconds) {
    EXPECT_TRUE(Duration::fromHours(5).isHourlyEvent());
    EXPECT_TRUE(Duration::fromSeconds(23 * HOUR + 59 * 60).isHourlyEvent());
    EXPECT_FALSE(Duration::fromDays(1).isHourlyEvent());
    EXPECT_FALSE(Duration::fromSeconds(24 * HOUR + 60).isHourlyEvent());
    EXPECT_EQ(Duration::fromSeconds(23 * HOUR + 59 * 60).getHours(), 24);
}

TEST(DurationTest, RejectsNegativeValues) {
    EXPECT_THROW(Duration::fromHours(-1), std::invalid_argument);
    EXPECT_THROW(Duration::fromDays(-1), std::invalid_argument);
    EXPECT_THROW(Duration::fromSeconds(-1), std::invalid_argument);
}

TEST(DateRangeTest, RejectsInvalidRanges) {
    const time_t reference = now();

    EXPECT_THROW(DateRange(0, reference + DAY), std::invalid_argument);
    EXPECT_THROW(DateRange(reference, reference), std::invalid_argument);
    EXPECT_THROW(DateRange(reference + DAY, reference), std::invalid_argument);
}

TEST(DateRangeTest, ComputesDurationOverlapAndContainment) {
    const time_t reference = now();
    const DateRange first(reference, reference + 3 * DAY);
    const DateRange second(reference + 2 * DAY, reference + 5 * DAY);
    const DateRange third(reference + 10 * DAY, reference + 12 * DAY);

    EXPECT_TRUE(first.overlapsWith(second));
    EXPECT_TRUE(second.overlapsWith(first));
    EXPECT_FALSE(first.overlapsWith(third));
    EXPECT_EQ(first.getDuration().getBillingDays(), 3);
    EXPECT_TRUE(first.contains(reference + DAY));
    EXPECT_FALSE(first.contains(reference + 4 * DAY));
}

TEST(DateRangeTest, DetectsExpirationWindow) {
    const time_t reference = now();
    const DateRange expiring(reference - 2 * DAY, reference + 12 * HOUR);
    const DateRange notExpiring(reference - 2 * DAY, reference + 5 * DAY);
    const DateRange expired(reference - 3 * DAY, reference - HOUR);

    EXPECT_TRUE(expiring.isWithinHoursBeforeEnd(reference, 24));
    EXPECT_FALSE(expiring.isWithinHoursBeforeEnd(reference - DAY, 24));
    EXPECT_FALSE(notExpiring.isWithinHoursBeforeEnd(reference, 24));
    EXPECT_FALSE(expired.isWithinHoursBeforeEnd(reference, 24));
}

TEST(CatalogTest, ProductCalculatesDailyAndHourlyCost) {
    const ChemicalToiletModel model("MOD-TEST-1",
                                    "Modelo Test",
                                    Money::fromAmount(100.0),
                                    Money::fromAmount(800.0),
                                    250,
                                    true,
                                    false,
                                    10);

    EXPECT_EQ(model.calculateRentalCost(2, Duration::fromDays(2)), Money::fromAmount(3200.0));
    EXPECT_EQ(model.calculateRentalCost(2, Duration::fromHours(5)), Money::fromAmount(1000.0));
    EXPECT_NE(model.getDescription().find("Modelo Test"), std::string::npos);
}

TEST(CatalogTest, ProductControlsStock) {
    ChemicalToiletModel model("MOD-TEST-2",
                              "Modelo Stock",
                              Money::fromAmount(100.0),
                              Money::fromAmount(800.0),
                              250,
                              false,
                              false,
                              10);

    model.reserveStock(3);
    EXPECT_EQ(model.getAvailableStockCount(), 7);
    model.releaseStock(2);
    EXPECT_EQ(model.getAvailableStockCount(), 9);
    EXPECT_THROW(model.reserveStock(100), std::runtime_error);
    EXPECT_THROW(model.reserveStock(0), std::invalid_argument);
}

TEST(CatalogTest, ServicesCalculateTheirCosts) {
    const CleaningService cleaning("SRV-TEST-1",
                                   "Limpieza Test",
                                   Money::fromAmount(50.0),
                                   1,
                                   Money::fromAmount(20.0));
    EXPECT_EQ(cleaning.calculateCleaningCost(2, 2), Money::fromAmount(130.0));
    EXPECT_EQ(cleaning.getServiceCategory(), "LIMPIEZA");

    const TransportService transport("SRV-TEST-2",
                                     "Traslado Test",
                                     Money::fromAmount(10.0),
                                     Money::fromAmount(2.0),
                                     Money::fromAmount(30.0));
    EXPECT_EQ(transport.calculateTransportCost(10.0, 2), Money::fromAmount(70.0));
    EXPECT_EQ(transport.calculateTransportCost(20.0, 2), Money::fromAmount(90.0));
    EXPECT_EQ(transport.getServiceCategory(), "TRASLADO");
}

TEST(ClientTest, UpdatesAndDeactivatesClient) {
    Client client("CLI-TEST-1", "Razon Original", ContactInfo("30-1", "original@test.com", "123"));

    EXPECT_TRUE(client.isActive());
    client.updateInfo("Razon Nueva", ContactInfo("30-2", "nueva@test.com", "456"));
    EXPECT_EQ(client.getBusinessName(), "Razon Nueva");
    EXPECT_EQ(client.getContact().preferredContact(), "nueva@test.com");

    client.deactivate();
    EXPECT_FALSE(client.isActive());
    EXPECT_GT(client.getDeactivatedAt(), 0);
}

TEST(RentalOrderTest, CalculatesTotalAndReservesStock) {
    ChemicalToiletModel model("MOD-ORD-1",
                              "Modelo Orden",
                              Money::fromAmount(100.0),
                              Money::fromAmount(800.0),
                              250,
                              true,
                              false,
                              10);
    const CleaningService cleaning("SRV-ORD-1",
                                   "Limpieza Orden",
                                   Money::fromAmount(50.0),
                                   1,
                                   Money::fromAmount(20.0));
    const TransportService transport("SRV-ORD-2",
                                     "Traslado Orden",
                                     Money::fromAmount(10.0),
                                     Money::fromAmount(2.0),
                                     Money::fromAmount(30.0));
    const time_t reference = now();
    RentalOrder order("ORD-TEST-1",
                      "CLI-TEST-1",
                      Address("Calle 1", "Ciudad", "123"),
                      DateRange(reference, reference + 2 * DAY));

    order.addToiletRental(model, 2);
    order.addCleaningService(cleaning, 2, 2);
    order.addTransportService(transport, 20.0, 2);

    EXPECT_EQ(order.getLines().size(), 3u);
    EXPECT_EQ(model.getAvailableStockCount(), 8);
    EXPECT_EQ(order.calculateTotal(), Money::fromAmount(3420.0));
    EXPECT_EQ(order.getStatus(), OrderStatus::DRAFT);
}

TEST(RentalOrderTest, FullPaymentConfirmsOrder) {
    ChemicalToiletModel model("MOD-ORD-2",
                              "Modelo Pago",
                              Money::fromAmount(100.0),
                              Money::fromAmount(800.0),
                              250,
                              false,
                              false,
                              5);
    const time_t reference = now();
    RentalOrder order("ORD-TEST-2",
                      "CLI-TEST-2",
                      Address("Calle 2", "Ciudad", "456"),
                      DateRange(reference, reference + DAY));
    order.addToiletRental(model, 1);

    EXPECT_THROW(order.registerFullPayment(Money::fromAmount(1.0)), std::invalid_argument);
    order.registerFullPayment(order.calculateTotal());
    EXPECT_EQ(order.getStatus(), OrderStatus::CONFIRMED);
    EXPECT_EQ(order.getPaidAmount(), order.calculateTotal());
}

TEST(RentalOrderTest, MovementLifecycleControlsOrderStatus) {
    ChemicalToiletModel model("MOD-ORD-3",
                              "Modelo Movimiento",
                              Money::fromAmount(100.0),
                              Money::fromAmount(800.0),
                              250,
                              false,
                              false,
                              5);
    const time_t reference = now();
    RentalOrder order("ORD-TEST-3",
                      "CLI-TEST-3",
                      Address("Calle 3", "Ciudad", "789"),
                      DateRange(reference, reference + DAY));
    order.addToiletRental(model, 1);
    order.scheduleMovement(MovementType::DELIVERY, reference, Address("Calle 3", "Ciudad", "789"));
    order.scheduleMovement(MovementType::PICKUP, reference + DAY, Address("Calle 3", "Ciudad", "789"));

    const std::string deliveryId = order.getMovements().front().getId();
    const std::string pickupId = order.getMovements().back().getId();

    EXPECT_THROW(order.updateMovementStatus(deliveryId, MovementStatus::COMPLETED), std::logic_error);
    EXPECT_THROW(order.updateMovementStatus(pickupId, MovementStatus::COMPLETED), std::logic_error);

    order.registerFullPayment(order.calculateTotal());
    order.updateMovementStatus(deliveryId, MovementStatus::IN_PROGRESS);
    EXPECT_EQ(order.getStatus(), OrderStatus::CONFIRMED);
    order.updateMovementStatus(deliveryId, MovementStatus::COMPLETED);
    EXPECT_EQ(order.getStatus(), OrderStatus::IN_PROGRESS);
    order.updateMovementStatus(pickupId, MovementStatus::COMPLETED);
    EXPECT_EQ(order.getStatus(), OrderStatus::COMPLETED);
}

TEST(RentalOrderTest, NotifiesExpirationThroughPolymorphicMessageInterface) {
    ChemicalToiletModel model("MOD-ORD-4",
                              "Modelo Vencimiento",
                              Money::fromAmount(100.0),
                              Money::fromAmount(800.0),
                              250,
                              false,
                              false,
                              5);
    const time_t reference = now();
    RentalOrder order("ORD-TEST-4",
                      "CLI-TEST-4",
                      Address("Calle 4", "Ciudad", "000"),
                      DateRange(reference - 2 * DAY, reference + 12 * HOUR));
    order.addToiletRental(model, 1);

    FakeMessageChannel channel;
    EXPECT_FALSE(order.notifyExpiration(channel, "cliente@test.com", reference));

    order.registerFullPayment(order.calculateTotal());
    EXPECT_TRUE(order.notifyExpiration(channel, "cliente@test.com", reference));
    EXPECT_EQ(channel.count, 1);
    EXPECT_EQ(channel.lastRecipient, "cliente@test.com");
    EXPECT_NE(channel.lastText.find("vence"), std::string::npos);
}

TEST(InvoiceTest, ComputesSubtotalTaxAndTotal) {
    std::vector<InvoiceLine> lines;
    lines.emplace_back("Producto", "2 unidades", Money::fromAmount(150.0));
    lines.emplace_back("Servicio", "1 visita", Money::fromAmount(50.0));

    Invoice invoice("INV-TEST-1",
                    "ORD-TEST-1",
                    "QBigotec S.A.",
                    "Cliente Test",
                    "30-123",
                    "cliente@test.com",
                    lines,
                    Money::fromAmount(20.0));

    EXPECT_EQ(invoice.getSubtotal(), Money::fromAmount(200.0));
    EXPECT_EQ(invoice.getTaxAmount(), Money::fromAmount(20.0));
    EXPECT_EQ(invoice.getTotalAmount(), Money::fromAmount(220.0));
    EXPECT_EQ(invoice.getStatus(), InvoiceStatus::ISSUED);

    invoice.markAsPaid();
    EXPECT_EQ(invoice.getStatus(), InvoiceStatus::PAID);
}

TEST(EventDispatcherTest, NotifiesAllObserversPolymorphically) {
    EventDispatcher dispatcher;
    auto first = std::make_shared<CountingObserver>();
    auto second = std::make_shared<CountingObserver>();
    dispatcher.subscribe(first);
    dispatcher.subscribe(second);

    dispatcher.publish(InvoiceGeneratedEvent("INV-EVT-1", "cliente@test.com", Money::fromAmount(100.0)));

    EXPECT_EQ(first->count, 1);
    EXPECT_EQ(second->count, 1);
    EXPECT_EQ(first->lastName, "InvoiceGeneratedEvent");
    EXPECT_FALSE(first->lastEventId.empty());
}

TEST(NotifierTest, BuildsReadableTextForDomainEvents) {
    const InvoiceGeneratedEvent event("INV-NOT-1", "cliente@test.com", Money::fromAmount(100.0));
    const std::string text = buildEventText(event);

    EXPECT_NE(text.find("INV-NOT-1"), std::string::npos);
    EXPECT_NE(text.find("100.00"), std::string::npos);
}

class ServiceIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        clientRepository_ = std::make_shared<InMemoryClientRepository>();
        catalogRepository_ = std::make_shared<InMemoryCatalogRepository>();
        orderRepository_ = std::make_shared<InMemoryOrderRepository>();
        invoiceRepository_ = std::make_shared<InMemoryInvoiceRepository>();
        dispatcher_ = std::make_shared<EventDispatcher>();
        observer_ = std::make_shared<CountingObserver>();
        channel_ = std::make_shared<FakeMessageChannel>();
        dispatcher_->subscribe(observer_);

        clientService_ = std::make_shared<ClientManagementService>(clientRepository_);
        catalogService_ = std::make_shared<CatalogManagementService>(catalogRepository_);
        std::map<std::string, std::shared_ptr<IMensaje>> channels;
        channels.emplace("WhatsApp", channel_);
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

    std::string createClient(const std::string& name) {
        ClientDTO dto;
        dto.businessName = name;
        dto.contact = ContactInfo("30-00000000-1", "cliente@test.com", "+54 11 5555-0000");
        return clientService_->registerClient(dto);
    }

    std::string createModel(const std::string& name, int stock) {
        ProductDTO dto;
        dto.name = name;
        dto.hourlyRate = Money::fromAmount(100.0);
        dto.dailyRate = Money::fromAmount(800.0);
        dto.tankCapacityLiters = 250;
        dto.hasSink = true;
        dto.disabilityAccessible = false;
        dto.initialStock = stock;
        return catalogService_->createProductModel(dto);
    }

    std::string createCleaning() {
        CleaningServiceDTO dto;
        dto.name = "Limpieza Test";
        dto.baseFee = Money::fromAmount(50.0);
        dto.defaultVisitsPerWeek = 1;
        dto.pricePerUnitVisit = Money::fromAmount(20.0);
        return catalogService_->createCleaningService(dto);
    }

    std::string createTransport() {
        TransportServiceDTO dto;
        dto.name = "Traslado Test";
        dto.baseFee = Money::fromAmount(10.0);
        dto.ratePerKm = Money::fromAmount(2.0);
        dto.minimumTripFee = Money::fromAmount(30.0);
        return catalogService_->createTransportService(dto);
    }

    CreateOrderDTO buildOrder(const std::string& clientId,
                              const std::string& modelId,
                              time_t start,
                              time_t end,
                              int quantity) const {
        CreateOrderDTO dto;
        dto.clientId = clientId;
        dto.deliveryAddress = Address("Calle 1", "Ciudad", "+54 11 5555-1111");
        dto.startDateTime = start;
        dto.endDateTime = end;
        dto.toilets.push_back(ToiletRentalRequest{modelId, quantity});
        return dto;
    }

    std::shared_ptr<InMemoryClientRepository> clientRepository_;
    std::shared_ptr<InMemoryCatalogRepository> catalogRepository_;
    std::shared_ptr<InMemoryOrderRepository> orderRepository_;
    std::shared_ptr<InMemoryInvoiceRepository> invoiceRepository_;
    std::shared_ptr<EventDispatcher> dispatcher_;
    std::shared_ptr<CountingObserver> observer_;
    std::shared_ptr<FakeMessageChannel> channel_;
    std::shared_ptr<ClientManagementService> clientService_;
    std::shared_ptr<CatalogManagementService> catalogService_;
    std::shared_ptr<RentalOrderService> orderService_;
    std::shared_ptr<BillingService> billingService_;
};

TEST_F(ServiceIntegrationTest, RunsTheCompleteBasicRentalFlow) {
    const std::string clientId = createClient("Constructora Test");
    const std::string modelId = createModel("Modelo Integracion", 5);
    const std::string cleaningId = createCleaning();
    const std::string transportId = createTransport();

    const time_t reference = now();
    CreateOrderDTO dto = buildOrder(clientId, modelId, reference + HOUR, reference + 2 * DAY, 2);
    dto.cleanings.push_back(CleaningRequest{cleaningId, 2, 2});
    dto.transports.push_back(TransportRequest{transportId, 20.0, 2});

    const std::string orderId = orderService_->createOrder(dto);
    RentalOrder order = orderService_->getOrder(orderId);

    EXPECT_EQ(order.getStatus(), OrderStatus::DRAFT);
    EXPECT_EQ(order.getLines().size(), 3u);
    EXPECT_EQ(order.getMovements().size(), 2u);
    EXPECT_EQ(order.calculateTotal(), Money::fromAmount(3420.0));

    auto model = std::dynamic_pointer_cast<ChemicalToiletModel>(catalogService_->getCatalogItem(modelId));
    ASSERT_NE(model, nullptr);
    EXPECT_EQ(model->getAvailableStockCount(), 3);

    const Invoice invoice = billingService_->issueFullInvoice(orderId);
    EXPECT_EQ(invoice.getTotalAmount(), order.calculateTotal());
    EXPECT_EQ(invoice.getStatus(), InvoiceStatus::ISSUED);
    EXPECT_EQ(observer_->count, 1);
    EXPECT_EQ(billingService_->listInvoices().size(), 1u);

    billingService_->markInvoicePaid(invoice.getInvoiceNumber());
    order = orderService_->getOrder(orderId);
    EXPECT_EQ(order.getStatus(), OrderStatus::CONFIRMED);
    EXPECT_EQ(order.getPaidAmount(), order.calculateTotal());
    EXPECT_EQ(billingService_->getInvoice(invoice.getInvoiceNumber()).getStatus(), InvoiceStatus::PAID);

    std::string deliveryId;
    std::string pickupId;
    for (const auto& movement : order.getMovements()) {
        if (movement.getType() == MovementType::DELIVERY) {
            deliveryId = movement.getId();
        } else {
            pickupId = movement.getId();
        }
    }

    orderService_->updateMovementStatus(orderId, deliveryId, MovementStatus::IN_PROGRESS);
    orderService_->updateMovementStatus(orderId, deliveryId, MovementStatus::COMPLETED);
    EXPECT_EQ(orderService_->getOrder(orderId).getStatus(), OrderStatus::IN_PROGRESS);

    orderService_->updateMovementStatus(orderId, pickupId, MovementStatus::COMPLETED);
    EXPECT_EQ(orderService_->getOrder(orderId).getStatus(), OrderStatus::COMPLETED);
    EXPECT_EQ(model->getAvailableStockCount(), 5);
    EXPECT_EQ(observer_->count, 4);
}

TEST_F(ServiceIntegrationTest, SendsExpirationMessageThroughIMensaje) {
    const std::string clientId = createClient("Cliente Vencimiento");
    const std::string modelId = createModel("Modelo Vencimiento", 2);
    const time_t reference = now();
    const std::string orderId = orderService_->createOrder(
        buildOrder(clientId, modelId, reference - DAY, reference + 12 * HOUR, 1));

    const Invoice invoice = billingService_->issueFullInvoice(orderId);
    billingService_->markInvoicePaid(invoice.getInvoiceNumber());

    EXPECT_TRUE(orderService_->sendExpirationMessage(orderId, "WhatsApp", reference));
    EXPECT_EQ(channel_->count, 1);
    EXPECT_EQ(channel_->lastRecipient, "cliente@test.com");
    EXPECT_NE(channel_->lastText.find("vence"), std::string::npos);

    EXPECT_EQ(orderService_->notifyExpiringOrders(reference, "WhatsApp"), 1);
    EXPECT_EQ(channel_->count, 2);
    EXPECT_THROW(orderService_->sendExpirationMessage(orderId, "CanalInexistente", reference),
                 std::runtime_error);
}

TEST_F(ServiceIntegrationTest, RollsBackReservedStockWhenOrderCreationFails) {
    const std::string clientId = createClient("Cliente Rollback");
    const std::string modelId = createModel("Modelo Rollback", 1);
    const time_t reference = now();

    CreateOrderDTO dto = buildOrder(clientId, modelId, reference + HOUR, reference + DAY, 1);
    dto.toilets.push_back(ToiletRentalRequest{modelId, 1});

    EXPECT_THROW(orderService_->createOrder(dto), std::runtime_error);
    EXPECT_TRUE(orderService_->listOrders().empty());

    auto model = std::dynamic_pointer_cast<ChemicalToiletModel>(catalogService_->getCatalogItem(modelId));
    ASSERT_NE(model, nullptr);
    EXPECT_EQ(model->getAvailableStockCount(), 1);
}

TEST_F(ServiceIntegrationTest, DeactivatesClientsAndCatalogItemsLogically) {
    const std::string clientId = createClient("Cliente Baja");
    const std::string modelId = createModel("Modelo Baja", 1);

    clientService_->deactivateClient(clientId);
    catalogService_->deactivateCatalogItem(modelId);

    EXPECT_TRUE(clientService_->listActiveClients().empty());
    EXPECT_EQ(clientService_->listAllClients().size(), 1u);
    EXPECT_FALSE(clientService_->getClient(clientId).isActive());

    EXPECT_TRUE(catalogService_->listActiveCatalogItems().empty());
    EXPECT_EQ(catalogService_->listAllCatalogItems().size(), 1u);
    EXPECT_FALSE(catalogService_->getCatalogItem(modelId)->isActive());
}

TEST(AppConfigTest, BootstrapsWithoutSeedData) {
    const auto app = AppConfig::bootstrap(false);

    ASSERT_NE(app, nullptr);
    EXPECT_TRUE(app->getClientUseCases()->listAllClients().empty());
    EXPECT_TRUE(app->getCatalogUseCases()->listAllCatalogItems().empty());
    EXPECT_TRUE(app->getRentalOrderUseCases()->listOrders().empty());
    EXPECT_TRUE(app->getBillingUseCases()->listInvoices().empty());
}

TEST(AppConfigTest, SeedsAtLeastFiveRecordsPerMainCollection) {
    const auto app = AppConfig::bootstrap(true);

    ASSERT_NE(app, nullptr);
    EXPECT_GE(app->getClientUseCases()->listAllClients().size(), 5u);
    EXPECT_GE(app->getCatalogUseCases()->listAllCatalogItems().size(), 10u);
    EXPECT_GE(app->getRentalOrderUseCases()->listOrders().size(), 5u);
    EXPECT_GE(app->getBillingUseCases()->listInvoices().size(), 5u);
}
