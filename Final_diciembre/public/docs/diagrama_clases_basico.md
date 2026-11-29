# QBigotec - Diagrama de Clases del Nivel Básico

Este diagrama refleja la implementación del MVP. La versión ampliada provista por la cátedra se encuentra en `PROMPTS/diagrama_baños_basico.md` y `PROMPTS/diagrama_baños_basico.png`.

```mermaid
classDiagram
    direction TB

    class CliConsoleAdapter {
        -IClientUseCases clientUC
        -ICatalogUseCases catalogUC
        -IRentalOrderUseCases orderUC
        -IBillingUseCases billingUC
        +runMenu() void
    }

    class IClientUseCases {
        <<interface>>
        +registerClient(ClientDTO)* string
        +updateClient(string id, ClientDTO)* void
        +getClient(string id)* Client
        +listActiveClients()* vector~Client~
        +listAllClients()* vector~Client~
        +deactivateClient(string id)* void
    }

    class ICatalogUseCases {
        <<interface>>
        +createProductModel(ProductDTO)* string
        +createCleaningService(CleaningServiceDTO)* string
        +createTransportService(TransportServiceDTO)* string
        +updateCatalogItem(string id, CatalogDTO)* void
        +deactivateCatalogItem(string id)* void
        +getCatalogItem(string id)* CatalogItem
        +listActiveCatalogItems()* vector~CatalogItem~
        +listAllCatalogItems()* vector~CatalogItem~
    }

    class IRentalOrderUseCases {
        <<interface>>
        +createOrder(CreateOrderDTO)* string
        +getOrder(string orderId)* RentalOrder
        +updateMovementStatus(string orderId, string movementId, MovementStatus)* void
        +listOrders()* vector~RentalOrder~
        +listOrdersByClient(string clientId)* vector~RentalOrder~
        +sendExpirationMessage(string orderId, string channel, time_t now)* bool
        +notifyExpiringOrders(time_t now, string channel)* int
    }

    class IBillingUseCases {
        <<interface>>
        +issueFullInvoice(string orderId)* Invoice
        +markInvoicePaid(string invoiceNumber)* void
        +getInvoice(string invoiceNumber)* Invoice
        +listInvoices()* vector~Invoice~
    }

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
        -map~string, IMensaje~ channels
    }

    class BillingService {
        -OrderRepository orderRepo
        -InvoiceRepository invoiceRepo
        -ClientRepository clientRepo
        -EventDispatcher dispatcher
    }

    class Client {
        -string id
        -string businessName
        -ContactInfo contact
        -bool active
        -time_t deactivatedAt
        +updateInfo(string, ContactInfo) void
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
        +addToiletRental(ChemicalToiletModel, int) void
        +addCleaningService(CleaningService, int, int) void
        +addTransportService(TransportService, double, int) void
        +registerFullPayment(Money) void
        +scheduleMovement(MovementType, time_t, Address) void
        +updateMovementStatus(string, MovementStatus) void
        +calculateTotal() Money
        +isExpiringSoon(time_t, int) bool
        +notifyExpiration(IMensaje, string, time_t) bool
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
        +changeStatus(MovementStatus) void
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
        +updateRates(Money, Money) void
        +calculateRentalCost(int, Duration) Money
    }

    class ChemicalToiletModel {
        -int tankCapacityLiters
        -bool hasSink
        -bool disabilityAccessible
        -int availableStockCount
        +reserveStock(int) void
        +releaseStock(int) void
        +getDescription() string
    }

    class Service {
        <<abstract>>
        #Money baseFee
        +updateBaseFee(Money) void
        +getServiceCategory()* string
    }

    class CleaningService {
        -int defaultVisitsPerWeek
        -Money pricePerUnitVisit
        +updateTariff(int, Money) void
        +calculateCleaningCost(int, int) Money
        +getDescription() string
        +getServiceCategory() string
    }

    class TransportService {
        -Money ratePerKm
        -Money minimumTripFee
        +updateTariff(Money, Money) void
        +calculateTransportCost(double, int) Money
        +getDescription() string
        +getServiceCategory() string
    }

    class Money {
        -int64_t amountInCents
        -string currency
        +add(Money) Money
        +subtract(Money) Money
        +multiply(double) Money
        +format() string
    }

    class Duration {
        -int64_t totalHours
        +fromHours(int64_t) Duration
        +fromDays(int) Duration
        +getBillingDays() int
        +isHourlyEvent() bool
    }

    class DateRange {
        -time_t startDateTime
        -time_t endDateTime
        +getDuration() Duration
        +overlapsWith(DateRange) bool
        +isWithinHoursBeforeEnd(time_t, int) bool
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
        +preferredContact() string
    }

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
        +onEvent(DomainEvent)* void
    }

    class EventDispatcher {
        -vector~DomainEventObserver~ observers
        +subscribe(DomainEventObserver) void
        +publish(DomainEvent) void
    }

    class IMensaje {
        <<interface>>
        +mensaje(string destinatario, string texto)* void
    }

    class WhatsAppNotifier {
        +onEvent(DomainEvent) void
        +mensaje(string, string) void
    }

    class InstagramNotifier {
        +onEvent(DomainEvent) void
        +mensaje(string, string) void
    }

    class FacebookNotifier {
        +onEvent(DomainEvent) void
        +mensaje(string, string) void
    }

    class ClientRepository {
        <<interface>>
        +create(Client)* void
        +update(Client)* void
        +findById(string)* optional~Client~
        +findAllActive()* vector~Client~
        +findAll()* vector~Client~
        +softDelete(string)* void
    }

    class CatalogRepository {
        <<interface>>
        +create(CatalogItem)* void
        +update(CatalogItem)* void
        +findById(string)* optional~CatalogItem~
        +findAllActive()* vector~CatalogItem~
        +findAll()* vector~CatalogItem~
        +softDelete(string)* void
    }

    class OrderRepository {
        <<interface>>
        +create(RentalOrder)* void
        +update(RentalOrder)* void
        +findById(string)* optional~RentalOrder~
        +findByClientId(string)* vector~RentalOrder~
        +findAll()* vector~RentalOrder~
    }

    class InvoiceRepository {
        <<interface>>
        +create(Invoice)* void
        +updateStatus(Invoice)* void
        +findByNumber(string)* optional~Invoice~
        +findByOrderId(string)* vector~Invoice~
        +findAll()* vector~Invoice~
    }

    class InMemoryClientRepository
    class InMemoryCatalogRepository
    class InMemoryOrderRepository
    class InMemoryInvoiceRepository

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
    RentalOrderService --> IMensaje
    BillingService --> OrderRepository
    BillingService --> InvoiceRepository
    BillingService --> ClientRepository
    BillingService --> EventDispatcher

    CatalogItem <|-- RentableProduct
    CatalogItem <|-- Service
    RentableProduct <|-- ChemicalToiletModel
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
    RentalOrder ..> IMensaje : consumes
    OrderLine *-- Money
    Invoice -- "1.." InvoiceLine
    Invoice *-- Money
    InvoiceLine *-- Money

    DomainEvent <|-- MovementStatusChangedEvent
    DomainEvent <|-- InvoiceGeneratedEvent
    EventDispatcher o-- "*" DomainEventObserver
    DomainEventObserver <|.. WhatsAppNotifier
    DomainEventObserver <|.. InstagramNotifier
    DomainEventObserver <|.. FacebookNotifier
    IMensaje <|.. WhatsAppNotifier
    IMensaje <|.. InstagramNotifier
    IMensaje <|.. FacebookNotifier

    ClientRepository <|.. InMemoryClientRepository
    CatalogRepository <|.. InMemoryCatalogRepository
    OrderRepository <|.. InMemoryOrderRepository
    InvoiceRepository <|.. InMemoryInvoiceRepository
```
