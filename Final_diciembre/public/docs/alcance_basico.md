# Alcance del Nivel Básico

Este documento traza el alcance del **Nivel 1: Básico (MVP para Defensa de
Cátedra)** del `ANEXO_FASES_QBigotec.md` contra la implementación concreta del
repositorio. El diagrama de referencia es
`PROMPTS/diagrama_baños_basico.md` y `PROMPTS/diagrama_baños_basico.png`.

## Objetivo del nivel

Demostrar Clean Architecture, Regla de Dependencia, SOLID, GRASP, polimorfismo y
patrón Observer en C++ estándar, sin motores de base de datos ni librerías de
red externas.

## Requisitos incluidos

| Requisito del anexo | Implementación |
| :--- | :--- |
| Value Objects `Money`, `Duration`, `DateRange`, `Address` | `include/domain/valueObjects/` |
| `ContactInfo` para datos fiscales y de contacto | `include/domain/valueObjects/ContactInfo.hpp` |
| Catálogo polimórfico `CatalogItem` -> `RentableProduct` / `Service` | `include/domain/catalog/` |
| Modelo de baño con stock numérico | `ChemicalToiletModel` con `reserveStock` / `releaseStock` |
| Servicios de limpieza y traslado con tarifas propias | `CleaningService` y `TransportService` |
| Entidades `Client`, `RentalOrder`, `OrderLine`, `LogisticsMovement`, `Invoice`, `InvoiceLine` | `include/domain/entities/` |
| Orden con líneas, total y movimientos `DELIVERY` / `PICKUP` | `RentalOrder` |
| Factura simple por el 100% del total | `BillingService::issueFullInvoice` |
| Pago total y confirmación de la orden | `RentalOrder::registerFullPayment` |
| Observer de eventos | `EventDispatcher`, `DomainEventObserver` |
| Eventos de factura y cambio de estado logístico | `InvoiceGeneratedEvent`, `MovementStatusChangedEvent` |
| Notificadores simulados por consola | `WhatsAppNotifier`, `InstagramNotifier`, `FacebookNotifier` |
| Mensaje polimórfico de vencimiento | Interfaz `IMensaje` consumida por `RentalOrder::notifyExpiration` |
| Repositorios en memoria inyectados por interfaz | `InMemoryClientRepository`, `InMemoryCatalogRepository`, `InMemoryOrderRepository`, `InMemoryInvoiceRepository` |
| Interfaz exclusiva por consola | `CliConsoleAdapter` y `src/main.cpp` |
| Composition Root | `AppConfig::bootstrap()` |
| Carga inicial de demostración | `AppConfig::seedInitialData()` (opcional; no forma parte del núcleo del Nivel 1) |

## Requisitos excluidos

| Fuera del Nivel 1 | Estado |
| :--- | :--- |
| Señas parciales, depósito en garantía y retenciones | No implementado |
| `InvoiceType` con `DEPOSIT`, `BALANCE` o `DEPOSIT_REFUND` | No implementado |
| `ChemicalToiletUnit` con `serialCode` y `ToiletModelAllocation` | No implementado |
| `CleaningVisit`, retrabajos y `REWORK_NO_CHARGE` | No implementado |
| Movimientos `RELOCATION` | No implementado |
| `UnitOfWork`, MariaDB y pool de conexiones | No implementado |
| API HTTP con `cpp-httplib` | No implementado |
| Envío real de correos con `libcurl` / SMTPS | No implementado |
| `OrderExpiringSoonEvent` automático y `askForReOrder` | No implementado; el aviso de vencimiento se resuelve con `IMensaje` como pide la consigna |

## Reglas de negocio activas

1. Todo alquiler tiene un rango cerrado con inicio y fin válidos.
2. Si la duración es menor a 24 horas se factura por hora; en caso contrario se
   facturan días completos.
3. El stock se reserva al agregar un modelo a la orden y se libera cuando el
   alquiler se completa con el `PICKUP`.
4. Una orden no puede entregarse si no está confirmada y paga.
5. No se puede completar el retiro sin completar antes la entrega.
6. La factura es inmutable y guarda snapshots del cliente; el pago total
   confirma la orden.
7. El mensaje de vencimiento se envía solo a órdenes confirmadas o en curso,
   dentro de las 24 horas previas al fin del alquiler, a través de `IMensaje`.

## Flujo principal

1. El usuario registra un cliente y crea los ítems de catálogo.
2. Crea una orden indicando cliente, dirección, fechas y conceptos.
3. El sistema reserva stock y calcula el total en `Money`.
4. Se emite la factura por el 100% del total y se publica
   `InvoiceGeneratedEvent`.
5. Al marcarse la factura como pagada, la orden pasa a `CONFIRMED`.
6. El `DELIVERY` pasa por `PENDING` -> `IN_PROGRESS` -> `COMPLETED` y la orden
   pasa a `IN_PROGRESS`; cada cambio publica `MovementStatusChangedEvent`.
7. El `PICKUP` completado cierra la orden como `COMPLETED` y libera el stock.
8. Desde el menú de notificaciones se puede enviar el aviso de vencimiento por
   WhatsApp, Instagram o Facebook.

## Verificación

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/qbigotec_app
```
