classDiagram
    direction TB

    %% ==========================================
    %% ENTRADAS (CONSOLA)
    %% ==========================================
    class CliConsoleAdapter {
        -IClientUseCases clientUC
        -ICatalogAndFleetUseCases fleetUC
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

    class ICatalogAndFleetUseCases {
        <<interface>>
        +createProductModel(ProductDTO dto)* string
        +createCleaningService(CleaningServiceDTO dto)* string
        +createTransportService(TransportServiceDTO dto)* string
        +updateCatalogItem(string id, CatalogDTO dto)* void
        +deactivateCatalogItem(string id)* void
        +registerToiletUnit(string serial, string modelId)* void
        +updateUnitStatus(string serial, ToiletStatus status)* void
        +retireToiletUnit(string serial)* void
    }

    class IRentalOrderUseCases {
        <<interface>>
        +createOrder(CreateOrderDTO dto)* string
        +updateOrder(string orderId, UpdateOrderDTO dto)* void
        +getOrder(string orderId)* RentalOrder
        +assignUnitToOrder(string orderId, string serialCode)* void
        +updateMovementStatus(string orderId, string movId, MovementStatus status)* void
        +updateCleaningVisit(string orderId, string visitId, VisitStatus status, string notes)* void
        +scheduleReworkCleaning(string orderId, time_t date, vector~string~ serials, string notes)* void
        +notifyExpiringOrders(time_t currentTime)* void
        +cancelOrder(string orderId, string reason)* void
    }

    class IBillingUseCases {
        <<interface>>
        +issueInvoice(string orderId, InvoiceType type)* Invoice
        +markInvoicePaid(string invoiceNumber)* void
        +voidInvoice(string invoiceNumber, string reason)* void
        +getInvoice(string invoiceNumber)* Invoice
    }

    %% ==========================================
    %% SERVICIOS DE APLICACIÓN
    %% ==========================================
    class ClientManagementService {
        -ClientRepository clientRepo
    }

    class CatalogAndFleetService {
        -CatalogRepository catalogRepo
        -ToiletUnitRepository unitRepo
    }

    class RentalOrderService {
        -OrderRepository orderRepo
        -ClientRepository clientRepo
        -CatalogRepository catalogRepo
        -ToiletUnitRepository unitRepo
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
        +reactivate() void
        +isActive() bool
    }

    class RentalOrder {
        -string id
        -string clientId
        -Address deliveryAddress
        -DateRange rentalPeriod
        -OrderStatus status
        -bool askForReOrder
        -Money requiredDownPayment
        -Money paidAmount
        -string cancellationReason
        -time_t cancelledAt
        -vector~OrderLine~ lines
        -vector~ToiletModelAllocation~ allocations
        -vector~LogisticsMovement~ movements
        -vector~CleaningVisit~ cleaningVisits
        +addToiletRental(ChemicalToiletModel model, int qty) void
        +addCleaningService(CleaningService service, int unitCount, int visitsCount) void
        +addTransportService(TransportService service, double distanceKm, int tripsCount) void
        +removeOrderLine(string conceptId) void
        +updateSchedule(DateRange newRange, Address newAddr) void
        +calculatePaymentTerms(time_t bookingTime) void
        +registerPayment(Money amount) void
        +assignToiletUnit(ChemicalToiletUnit unit) void
        +scheduleMovement(MovementType type, time_t date, Address addr, vector~string~ serials) void
        +updateMovementStatus(string movementId, MovementStatus newStatus) DomainEvent
        +scheduleCleaningVisit(time_t date, vector~string~ serials, bool isRework) void
        +updateCleaningVisitStatus(string visitId, VisitStatus status, string notes) DomainEvent
        +rescheduleCleaningVisit(string visitId, time_t newDate, string reason) void
        +checkExpirationReminder(time_t currentTime) optional~DomainEvent~
        +cancel(string reason) DomainEvent
        +calculateTotal() Money
        -getContractedQuantityForModel(string modelId) int
        -validateSevenDayBookingLimit(time_t currentTime) void
    }

    class OrderLine {
        -string conceptId
        -string description
        -string billingDetailSummary
        -int quantity
        -Money unitHourlyRateSnapshot
        -Money unitDailyRateSnapshot
        -Money subtotal
        +recalculateForDuration(Duration newDuration) void
        +getQuantity() int
    }

    class ToiletModelAllocation {
        -string modelId
        -string modelNameSnapshot
        -vector~string~ assignedSerialCodes
        +assignUnit(ChemicalToiletUnit unit, int maxAllowedQty) void
        +releaseUnit(string serialCode) void
        +getRemainingToAssign(int contractedQty) int
        +containsSerial(string serialCode) bool
    }

    class LogisticsMovement {
        -string id
        -MovementType type
        -MovementStatus status
        -time_t scheduledAt
        -time_t completedAt
        -Address location
        -vector~string~ affectedUnitSerials
        -string extraNotes
        +assignUnits(vector~string~ serials) void
        +reschedule(time_t newDate, Address newLoc) void
        +changeStatus(MovementStatus newStatus) void
    }

    class CleaningVisit {
        -string id
        -time_t scheduledAt
        -time_t executedAt
        -vector~string~ targetUnitSerials
        -VisitStatus status
        -bool billable
        -string operatorNotes
        +markCompleted(time_t executedAt, string notes) void
        +reschedule(time_t newDate, string reason) void
        +cancel(string reason) void
    }

    class Invoice {
        -string invoiceNumber
        -string orderId
        -InvoiceType type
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
        -string voidReason
        -time_t voidedAt
        +markAsPaid() void
        +voidInvoice(string reason) DomainEvent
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
        +getDescription() string
    }

    class ChemicalToiletUnit {
        -string serialCode
        -string modelId
        -ToiletStatus status
        -bool active
        +reserveForOrder() void
        +markDeployedOnSite() void
        +releaseToDepot() void
        +sendToMaintenance() void
        +retireFromFleet() void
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
+daysBeforeStart(time_t currentTime) int
+isWithinHoursBeforeEnd(time_t currentTime, int maxHours) bool
+overlapsWith(DateRange other) bool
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
class ToiletStatus {
<>
AVAILABLE
RESERVED
RENTED
MAINTENANCE
RETIRED
}
class OrderStatus {
<>
DRAFT
CONFIRMED
IN_PROGRESS
COMPLETED
CANCELLED
}
class MovementType {
<>
DELIVERY
PICKUP
RELOCATION
}
class MovementStatus {
<>
PENDING
IN_PROGRESS
COMPLETED
CANCELLED
}
class VisitStatus {
<>
SCHEDULED
COMPLETED
RESCHEDULED
CANCELLED
REWORK_NO_CHARGE
}
class InvoiceStatus {
<>
ISSUED
PAID
VOIDED
}
class InvoiceType {
<>
DEPOSIT
BALANCE
FULL
}
%% ==========================================
%% EVENTOS & NOTIFICACIONES (OBSERVER)
%% ==========================================
class DomainEvent {
<>
+string eventId
+time_t occurredAt
+getEventName()* string
}
class MovementStatusChangedEvent {
+string orderId
+string movementId
+string clientContact
+MovementStatus newStatus
+vector~string~ affectedUnitSerials
}
class CleaningVisitUpdatedEvent {
+string orderId
+string visitId
+string clientContact
+VisitStatus newStatus
}
class InvoiceGeneratedEvent {
+string invoiceNumber
+string clientContact
+Money totalAmount
}
class InvoiceVoidedEvent {
+string invoiceNumber
+string clientContact
+string reason
}
class OrderCancelledEvent {
+string orderId
+string clientContact
+string reason
}
class OrderExpiringSoonEvent {
+string orderId
+string clientContact
+time_t endsAt
}
class DomainEventObserver {
<>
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
<>
+create(Client client)* void
+update(Client client)* void
+findById(string id)* optional~Client~
+findByTaxId(string taxId)* optional~Client~
+findAllActive()* vector~Client~
+softDelete(string id)* void
}
class CatalogRepository {
<>
+create(CatalogItem item)* void
+update(CatalogItem item)* void
+findById(string id)* optional~CatalogItem~
+findAllActive()* vector~CatalogItem~
+findActiveServices()* vector~Service~
+findActiveProducts()* vector~RentableProduct~
+softDelete(string id)* void
}
class ToiletUnitRepository {
<>
+create(ChemicalToiletUnit unit)* void
+update(ChemicalToiletUnit unit)* void
+findBySerial(string serial)* optional~ChemicalToiletUnit~
+findAvailableByModelAndPeriod(string modelId, DateRange period)* vector~ChemicalToiletUnit~
+findAllActive()* vector~ChemicalToiletUnit~
+softDelete(string serial)* void
}
class OrderRepository {
<>
+create(RentalOrder order)* void
+update(RentalOrder order)* void
+findById(string id)* optional~RentalOrder~
+findByClientId(string clientId)* vector~RentalOrder~
+findByStatus(OrderStatus status)* vector~RentalOrder~
+cancel(string id, string reason)* void
}
class InvoiceRepository {
<>
+create(Invoice invoice)* void
+updateStatus(Invoice invoice)* void
+findByNumber(string number)* optional~Invoice~
+findByOrderId(string orderId)* vector~Invoice~
+findAll()* vector~Invoice~
+voidInvoice(string number, string reason)* void
}
class InMemoryClientRepository {
-map~string, Client~ storage
}
class InMemoryCatalogRepository {
-map~string, CatalogItem~ storage
}
class InMemoryToiletUnitRepository {
-map~string, ChemicalToiletUnit~ storage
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
CliConsoleAdapter --> ICatalogAndFleetUseCases
CliConsoleAdapter --> IRentalOrderUseCases
CliConsoleAdapter --> IBillingUseCases
IClientUseCases <|.. ClientManagementService
ICatalogAndFleetUseCases <|.. CatalogAndFleetService
IRentalOrderUseCases <|.. RentalOrderService
IBillingUseCases <|.. BillingService
ClientManagementService --> ClientRepository
CatalogAndFleetService --> CatalogRepository
CatalogAndFleetService --> ToiletUnitRepository
RentalOrderService --> OrderRepository
RentalOrderService --> ClientRepository
RentalOrderService --> CatalogRepository
RentalOrderService --> ToiletUnitRepository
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
ChemicalToiletModel "1" <-- "" ChemicalToiletUnit : classifies
ChemicalToiletModel "1" <-- "" ToiletModelAllocation : specifies model
ToiletModelAllocation o-- "*" ChemicalToiletUnit : tracks serials
Client -- ContactInfo
Client "1" <-- "" RentalOrder : places
RentalOrder *-- Address
RentalOrder *-- DateRange
RentalOrder -- "1.." OrderLine
RentalOrder -- "1.." ToiletModelAllocation
RentalOrder -- "" LogisticsMovement
RentalOrder -- "" CleaningVisit
RentalOrder ..> CleaningService : prices cleaning
RentalOrder ..> TransportService : prices transport
OrderLine ..> CatalogItem
OrderLine ..> Duration : recalculates with
OrderLine *-- Money
Invoice -- "1.." InvoiceLine
Invoice *-- Money
InvoiceLine *-- Money
Invoice ..> RentalOrder : generated from
DomainEvent <|-- MovementStatusChangedEvent
DomainEvent <|-- CleaningVisitUpdatedEvent
DomainEvent <|-- InvoiceGeneratedEvent
DomainEvent <|-- InvoiceVoidedEvent
DomainEvent <|-- OrderCancelledEvent
DomainEvent <|-- OrderExpiringSoonEvent
EventDispatcher o-- "*" DomainEventObserver
DomainEventObserver <|.. WhatsAppNotifier
DomainEventObserver <|.. InstagramNotifier
DomainEventObserver <|.. FacebookNotifier
ClientRepository <|.. InMemoryClientRepository
CatalogRepository <|.. InMemoryCatalogRepository
ToiletUnitRepository <|.. InMemoryToiletUnitRepository
OrderRepository <|.. InMemoryOrderRepository
InvoiceRepository <|.. InMemoryInvoiceRepository
