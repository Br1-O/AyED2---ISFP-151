# QBigotec - Diagramas de Secuencia

## 1. Crear alquiler y emitir factura total

```mermaid
sequenceDiagram
    autonumber
    actor Usuario
    participant CLI as CliConsoleAdapter
    participant ORD as IRentalOrderUseCases
    participant ORDS as RentalOrderService
    participant CR as ClientRepository
    participant CAT as CatalogRepository
    participant OR as OrderRepository
    participant BILL as IBillingUseCases
    participant BS as BillingService
    participant IR as InvoiceRepository
    participant ED as EventDispatcher
    participant NOT as WhatsApp/Instagram/FacebookNotifier

    Usuario->>CLI: Selecciona "Crear alquiler"
    CLI->>CLI: Solicita cliente, dirección, fechas y conceptos
    CLI->>ORD: createOrder(CreateOrderDTO)
    ORD->>ORDS: createOrder(dto)
    ORDS->>CR: findById(clientId)
    CR-->>ORDS: Client
    ORDS->>CAT: findById(modelId / serviceId)
    CAT-->>ORDS: CatalogItem
    ORDS->>ORDS: addToiletRental / addCleaningService / addTransportService
    ORDS->>ORDS: scheduleMovement(DELIVERY, PICKUP)
    ORDS->>OR: create(RentalOrder)
    ORDS-->>ORD: orderId
    ORD-->>CLI: orderId

    CLI->>BILL: issueFullInvoice(orderId)
    BILL->>BS: issueFullInvoice(orderId)
    BS->>OR: findById(orderId)
    OR-->>BS: RentalOrder
    BS->>CR: findById(clientId)
    CR-->>BS: Client
    BS->>BS: Construye InvoiceLine y total en Money
    BS->>IR: create(Invoice)
    BS->>ED: publish(InvoiceGeneratedEvent)
    ED->>NOT: onEvent(InvoiceGeneratedEvent)
    NOT-->>Usuario: Mensaje simulado por el canal elegido
    BS-->>BILL: Invoice
    BILL-->>CLI: Invoice
    CLI-->>Usuario: Muestra número, total y estado

    CLI->>BILL: markInvoicePaid(invoiceNumber)
    BILL->>BS: markInvoicePaid(invoiceNumber)
    BS->>IR: findByNumber(invoiceNumber)
    IR-->>BS: Invoice
    BS->>IR: updateStatus(Invoice PAID)
    BS->>OR: findById(orderId)
    OR-->>BS: RentalOrder
    BS->>OR: update(RentalOrder con pago registrado)
    BS-->>BILL: void
    BILL-->>CLI: void
    CLI-->>Usuario: Confirma el pago y el alquiler
```

## 2. Notificación de vencimiento por interfaz `IMensaje`

```mermaid
sequenceDiagram
    autonumber
    actor Usuario
    participant CLI as CliConsoleAdapter
    participant ORD as IRentalOrderUseCases
    participant ORDS as RentalOrderService
    participant OR as OrderRepository
    participant CR as ClientRepository
    participant A as RentalOrder (Alquiler)
    participant CH as IMensaje
    participant WA as WhatsAppNotifier

    Usuario->>CLI: Selecciona "Notificar alquileres por vencer"
    CLI->>CLI: Elige canal WhatsApp / Instagram / Facebook
    CLI->>ORD: notifyExpiringOrders(now, canal)
    ORD->>ORDS: notifyExpiringOrders(now, canal)
    ORDS->>OR: findAll()
    OR-->>ORDS: vector<RentalOrder>
    loop Cada alquiler confirmado o en curso
        ORDS->>CR: findById(clientId)
        CR-->>ORDS: Client
        ORDS->>A: notifyExpiration(IMensaje&, contacto, now)
        A->>A: isExpiringSoon(now, 24h)
        alt Vence dentro de las próximas 24 horas
            A->>CH: mensaje(contacto, texto)
            CH->>WA: mensaje(contacto, texto)
            WA-->>Usuario: Mensaje simulado por WhatsApp
        else Aún no vence
            A-->>ORDS: false
        end
    end
    ORDS-->>ORD: cantidad notificada
    ORD-->>CLI: cantidad notificada
    CLI-->>Usuario: Muestra el total de notificaciones enviadas
```

## Diagrama de clases

El diagrama de clases del Nivel Básico se encuentra en:

- `PROMPTS/diagrama_baños_basico.md`
- `PROMPTS/diagrama_baños_basico.png`
