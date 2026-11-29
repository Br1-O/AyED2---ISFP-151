classDiagram
    direction TB

    %% ==========================================
    %% ENTRADAS (CONSOLA)
    %% ==========================================
    class CliConsoleAdapter {
        -IClientUseCases clientUC
        -ICatalogUseCases catalogUC
        -IRentalOrderUseCases orderUC
        -IBillingUseCases billingUC
        +runMenu() void
    }

    %% ==========================================
    %% PUERTOS DE ENTRADA (CASOS DE USO)
    %% ==========================================
    class IClientUseCases {
        <<interface>>
        +registerClient(ClientDTO dto)* string
        +updateClient(string id, ClientDTO dto)* void
        +getClient(string id)* Client
        +listActiveClients()* vector~Client~
        +deactivateClient(string id)* void
    }

    class ICatalogUseCases {
        <<interface>>
        +createProductModel(ProductDTO dto)* string
        +createCleaningService(CleaningServiceDTO dto)* string
        +createTransportService(TransportServiceDTO dto)* string
        +updateCatalogItem(string id, CatalogDTO dto)* void
        +deactivateCatalogItem(string id)* void
    }

    class IRentalOrderUseCases {
        <<interface>>
        +createOrder(CreateOrderDTO dto)* string
        +getOrder(string orderId)* RentalOrder
        +updateMovementStatus(string orderId, string movId, MovementStatus status)* void
    }

    class IBillingUseCases {
        <<interface>>
        +issueFullInvoice(string orderId)* Invoice
        +markInvoicePaid(string invoiceNumber)* void
        +getInvoice(string invoiceNumber)* Invoice
    }

    %% ==========================================
    %% SERVICIOS DE APLICACIÓN
    %% ==========================================
    class ClientManagementService {
        -ClientRepository clientRepo
    }

    class CatalogManagementService {
        -CatalogRepository catalogRepo
    }

    class RentalOrderService {
        -OrderRepository orderRepo
        -ClientRepository clientRepo
        -CatalogRepository catalogRepo
        -EventDispatcher dispatcher
    }

    class BillingService {
        -OrderRepository orderRepo
        -InvoiceRepository invoiceRepo
        -ClientRepository clientRepo
        -EventDispatcher dispatcher
    }

    %% ==========================================
    %% DOMINIO - ENTIDADES PRINCIPALES
    %% ==========================================
    class Client {
        -string id
        -string businessName
        -ContactInfo contact
        -bool active
        -time_t deactivatedAt
        +updateInfo(string name, ContactInfo contact) void
        +deactivate() void
        +isActive() bool
    }

    class RentalOrder {
        -string id
        -string clientId
        -Address deliveryAddress
        -DateRange rentalPeriod
        -OrderStatus status
        -Money paidAmount
        -vector~OrderLine~ lines
        -vector~LogisticsMovement~ movements
        +addToiletRental(ChemicalToiletModel model, int qty) void
        +addCleaningService(CleaningService service, int unitCount, int visitsCount) void
        +addTransportService(TransportService service, double distanceKm, int tripsCount) void
        +registerFullPayment(Money amount) void
        +scheduleMovement(MovementType type, time_t date, Address addr) void
        +updateMovementStatus(string movementId, MovementStatus newStatus) DomainEvent
        +calculateTotal() Money
    }

    class OrderLine {
        -string conceptId
        -string description
        -int quantity
        -Money unitHourlyRateSnapshot
        -Money unitDailyRateSnapshot
        -Money subtotal
        +getQuantity() int
    }

    class LogisticsMovement {
        -string id
        -MovementType type
        -MovementStatus status
        -time_t scheduledAt
        -time_t completedAt
        -Address location
        -string extraNotes
        +changeStatus(MovementStatus newStatus) void
    }

    class Invoice {
        -string invoiceNumber
        -string orderId
        -time_t issuedAt
        -string issuerInfo
        -string clientNameSnapshot
        -string clientTaxIdSnapshot
        -string clientEmailSnapshot
        -vector~InvoiceLine~ items
        -Money subtotal
        -Money taxAmount
        -Money totalAmount
        -InvoiceStatus status
        +markAsPaid() void
    }

    class InvoiceLine {
        -string description
        -string quantityOrDurationLabel
        -Money lineTotal
    }

    %% ==========================================
    %% DOMINIO - CATÁLOGO (PRODUCTOS Y SERVICIOS)
    %% ==========================================
    class CatalogItem {
        <<abstract>>
        #string id
        #string name
        #bool active
        +getId() string
        +getName() string
        +getDescription()* string
        +deactivate() void
        +isActive() bool
    }

    class RentableProduct {
        <<abstract>>
        #Money hourlyRate
        #Money dailyRate
        +updateRates(Money hourly, Money daily) void
        +calculateRentalCost(int quantity, Duration duration) Money
    }

    class ChemicalToiletModel {
        -int tankCapacityLiters
        -bool hasSink
        -bool disabilityAccessible
        -int availableStockCount
        +reserveStock(int qty) void
        +releaseStock(int qty) void
        +getDescription() string
    }

    class Service {
        <<abstract>>
        #Money baseFee
        +updateBaseFee(Money newFee) void
        +getServiceCategory()* string
    }

    class CleaningService {
        -int defaultVisitsPerWeek
        -Money pricePerUnitVisit
        +updateTariff(int visitsPerWeek, Money pricePerUnitVisit) void
        +calculateCleaningCost(int unitCount, int scheduledVisits) Money
        +getDescription() string
        +getServiceCategory() string
    }

    class TransportService {
        -Money ratePerKm
        -Money minimumTripFee
        +updateTariff(Money ratePerKm, Money minFee) void
        +calculateTransportCost(double distanceKm, int tripsCount) Money
        +getDescription() string
        +getServiceCategory() string
    }

    %% ==========================================
    %% DOMINIO - VALUE OBJECTS & ENUMS
    %% ==========================================
    class Money {
        -int64_t amountInCents
        -string currency
        +Money(int64_t cents, string currency)
        +add(Money other) Money
        +subtract(Money other) Money
        +multiply(double factor) Money
        +format() string
    }

    class Duration {
        -int64_t totalHours
        +fromHours(int64_t hours)$ Duration
        +fromDays(int days)$ Duration
        +getHours() int64_t
        +getBillingDays() int
        +isHourlyEvent() bool
    }

    class DateRange {
        -time_t startDateTime
        -time_t endDateTime
        +DateRange(time_t start, time_t end)
        +getDuration() Duration
    }

    class Address {
        -string streetAndNumber
        -string city
        -string siteContactPhone
        -string notes
    }

    class ContactInfo {
        -string taxId
        -string email
        -string phone
    }

    class OrderStatus {
        <<enumeration>>
        DRAFT
        CONFIRMED
        IN_PROGRESS
        COMPLETED
    }

    class MovementType {
        <<enumeration>>
        DELIVERY
        PICKUP
    }

    class MovementStatus {
        <<enumeration>>
        PENDING
        IN_PROGRESS
        COMPLETED
    }

    class InvoiceStatus {
        <<enumeration>>
        ISSUED
        PAID
    }

    %% ==========================================
    %% EVENTOS & NOTIFICACIONES (OBSERVER)
    %% ==========================================
    class DomainEvent {
        <<abstract>>
        +string eventId
        +time_t occurredAt
        +getEventName()* string
    }

    class MovementStatusChangedEvent {
        +string orderId
        +string movementId
        +string clientContact
        +MovementStatus newStatus
    }

    class InvoiceGeneratedEvent {
        +string invoiceNumber
        +string clientContact
        +Money totalAmount
    }

    class DomainEventObserver {
        <<interface>>
        +onEvent(DomainEvent event)* void
    }

    class EventDispatcher {
        -vector~DomainEventObserver~ observers
        +subscribe(DomainEventObserver obs) void
        +publish(DomainEvent event) void
    }

    class WhatsAppNotifier {
        +onEvent(DomainEvent event) void
    }

    class InstagramNotifier {
        +onEvent(DomainEvent event) void
    }

    class FacebookNotifier {
        +onEvent(DomainEvent event) void
    }

    %% ==========================================
    %% REPOSITORIOS & PERSISTENCIA (EN MEMORIA)
    %% ==========================================
    class ClientRepository {
        <<interface>>
        +create(Client client)* void
        +update(Client client)* void
        +findById(string id)* optional~Client~
        +findAllActive()* vector~Client~
        +softDelete(string id)* void
    }

    class CatalogRepository {
        <<interface>>
        +create(CatalogItem item)* void
        +update(CatalogItem item)* void
        +findById(string id)* optional~CatalogItem~
        +findAllActive()* vector~CatalogItem~
        +softDelete(string id)* void
    }

    class OrderRepository {
        <<interface>>
        +create(RentalOrder order)* void
        +update(RentalOrder order)* void
        +findById(string id)* optional~RentalOrder~
        +findByClientId(string clientId)* vector~RentalOrder~
    }

    class InvoiceRepository {
        <<interface>>
        +create(Invoice invoice)* void
        +updateStatus(Invoice invoice)* void
        +findByNumber(string number)* optional~Invoice~
        +findByOrderId(string orderId)* vector~Invoice~
    }

    class InMemoryClientRepository {
        -map~string, Client~ storage
    }

    class InMemoryCatalogRepository {
        -map~string, CatalogItem~ storage
    }
    
class InMemoryOrderRepository {
-map~string, RentalOrder~ storage
}
class InMemoryInvoiceRepository {
-map~string, Invoice~ storage
}
%% ==========================================
%% RELACIONES ENTRE CLASES
%% ==========================================
CliConsoleAdapter --> IClientUseCases
CliConsoleAdapter --> ICatalogUseCases
CliConsoleAdapter --> IRentalOrderUseCases
CliConsoleAdapter --> IBillingUseCases
IClientUseCases <|.. ClientManagementService
ICatalogUseCases <|.. CatalogManagementService
IRentalOrderUseCases <|.. RentalOrderService
IBillingUseCases <|.. BillingService
ClientManagementService --> ClientRepository
CatalogManagementService --> CatalogRepository
RentalOrderService --> OrderRepository
RentalOrderService --> ClientRepository
RentalOrderService --> CatalogRepository
RentalOrderService --> EventDispatcher
BillingService --> OrderRepository
BillingService --> InvoiceRepository
BillingService --> ClientRepository
BillingService --> EventDispatcher
CatalogItem <|-- RentableProduct
CatalogItem <|-- Service
RentableProduct <|-- ChemicalToiletModel
RentableProduct ..> Duration : calculates with
DateRange ..> Duration : produces
Service <|-- CleaningService
Service <|-- TransportService
Client -- ContactInfo
Client "1" <-- "" RentalOrder : places
RentalOrder *-- Address
RentalOrder *-- DateRange
RentalOrder -- "1.." OrderLine
RentalOrder -- "" LogisticsMovement
RentalOrder ..> ChemicalToiletModel : checks stock
RentalOrder ..> CleaningService : prices cleaning
RentalOrder ..> TransportService : prices transport
OrderLine ..> CatalogItem
OrderLine *-- Money
Invoice -- "1.." InvoiceLine
Invoice *-- Money
InvoiceLine *-- Money
Invoice ..> RentalOrder : generated from
DomainEvent <|-- MovementStatusChangedEvent
DomainEvent <|-- InvoiceGeneratedEvent
EventDispatcher o-- "*" DomainEventObserver
DomainEventObserver <|.. WhatsAppNotifier
DomainEventObserver <|.. InstagramNotifier
DomainEventObserver <|.. FacebookNotifier
ClientRepository <|.. InMemoryClientRepository
CatalogRepository <|.. InMemoryCatalogRepository
OrderRepository <|.. InMemoryOrderRepository
InvoiceRepository <|.. InMemoryInvoiceRepository
