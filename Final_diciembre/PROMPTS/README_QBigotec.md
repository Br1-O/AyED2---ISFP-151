# QBigotec — Sistema Integral de Gestión de Alquiler de Baños Químicos

Sistema de gestión comercial, logística, mantenimiento y facturación diseñado bajo **Clean Architecture** y **Arquitectura Hexagonal (Ports & Adapters)** en **C++17/20**, respetando estrictamente la **Regla de Dependencia** (todas las dependencias apuntan hacia adentro, hacia el Dominio).

> **Nota para Agentes / Desarrolladores:** Este documento es la especificación técnica oficial del proyecto y toma como fuente de verdad absoluta el **Diagrama de Clases Mermaid vigente**. Cualquier implementación debe respetar los nombres exactos de clases, puertos, firmas de métodos, invariantes de dominio y patrones aquí descritos.

---

## 1. Stack Tecnológico Minimalista (Cero Bloatware)

El sistema mantiene las dependencias externas reducidas al mínimo indispensable en entornos Linux (Ubuntu/Debian) con C++17/20:

* **`cpp-httplib` (Single-header):** Servidor REST API embebido (`httplib.h`) bajo enfoque *API-First*.
* **`nlohmann/json` (Single-header):** Serialización y deserialización de DTOs (`json.hpp`) en los controladores HTTP.
* **Persistencia Polimórfica (`MariaDB` por defecto vía `libmariadb` / `MYSQL*`):** El núcleo define interfaces puras (`Repositories` + `UnitOfWork`). La implementación principal utiliza `MariaDbConnectionPool` y adaptadores `MariaDb*`, permitiendo intercambiar el motor de base de datos (PostgreSQL, SQLite, In-Memory para tests) mediante polimorfismo sin alterar una sola línea del Dominio ni de la Aplicación.
* **`libcurl` (C API nativa `-lcurl`):** Envío real de correos electrónicos por SMTPS (TLS) a través de `CurlSmtpEmailAdapter` (comprobantes de factura, notificaciones de logística, limpiezas y recordatorios de renovación).
* **Consola / TUI (`CliConsoleAdapter`):** Interfaz de consola estándar (`std::cin`/`std::cout`) o TUI intercambiable (ej. FTXUI) conectada a los mismos Puertos de Entrada (`UseCases`).

---

## 2. Arquitectura y Estructura de Directorios

```text
qbigotec-system/
├── CMakeLists.txt
├── include/
│   ├── domain/                                 # NÚCLEO PURO (0 librerías externas)
│   │   ├── value_objects/
│   │   │   ├── Money.hpp                       # Patrón Dinero (int64_t centavos + currency)
│   │   │   ├── Duration.hpp                    # Cálculo de horas y días facturables
│   │   │   ├── DateRange.hpp                   # Rango cerrado [startDateTime, endDateTime]
│   │   │   ├── Address.hpp                     # Dirección de entrega/obra + contacto + notas
│   │   │   └── ContactInfo.hpp                 # CUIT/DNI, email y teléfono del cliente
│   │   ├── enums/
│   │   │   └── DomainEnums.hpp                 # ToiletStatus, OrderStatus, MovementType, MovementStatus, VisitStatus, InvoiceStatus, InvoiceType
│   │   ├── catalog/
│   │   │   ├── CatalogItem.hpp                 # Clase abstracta base del catálogo
│   │   │   ├── RentableProduct.hpp             # Producto alquilable por hora/día
│   │   │   ├── ChemicalToiletModel.hpp         # Modelo de baño químico (capacidad, lavamanos, accesibilidad, unitSecurityDeposit)
│   │   │   ├── ChemicalToiletUnit.hpp          # Unidad física individual identificada por serialCode
│   │   │   ├── Service.hpp                     # Clase abstracta base para servicios
│   │   │   ├── CleaningService.hpp             # Servicio de limpieza (visitas semanales y tarifa por unidad)
│   │   │   └── TransportService.hpp            # Servicio de traslado (tarifa por km y mínimo)
│   │   ├── entities/
│   │   │   ├── Client.hpp                      # Cliente con baja lógica (soft delete)
│   │   │   ├── RentalOrder.hpp                 # Aggregate Root (órdenes, líneas, asignaciones, señas, garantía, movimientos, visitas)
│   │   │   ├── OrderLine.hpp                   # Línea comercial con snapshot de tarifas y recálculo por duración
│   │   │   ├── ToiletModelAllocation.hpp       # Control operativo de seriales asignados por modelo
│   │   │   ├── LogisticsMovement.hpp           # Movimiento físico (DELIVERY, PICKUP, RELOCATION)
│   │   │   ├── CleaningVisit.hpp               # Visita de limpieza programada o retrabajo sin cargo
│   │   │   ├── Invoice.hpp                     # Factura inmutable (DEPOSIT, BALANCE, FULL, DEPOSIT_REFUND) con snapshots y anulación rectificativa
│   │   │   └── InvoiceLine.hpp                 # Renglón inmutable de factura
│   │   ├── events/
│   │   │   ├── DomainEvent.hpp                 # Jerarquía de eventos de dominio
│   │   │   ├── DomainEventObserver.hpp         # Interfaz Observer
│   │   │   └── EventDispatcher.hpp             # Subject / Bus de eventos en memoria
│   │   └── ports/
│   │       ├── inbound/                        # Casos de Uso (Interfaces puras)
│   │       │   ├── IClientUseCases.hpp
│   │       │   ├── ICatalogAndFleetUseCases.hpp
│   │       │   ├── IRentalOrderUseCases.hpp
│   │       │   └── IBillingUseCases.hpp
│   │       └── outbound/                       # Puertos de Salida (Persistencia & Notificaciones)
│   │           ├── UnitOfWork.hpp
│   │           ├── ClientRepository.hpp
│   │           ├── CatalogRepository.hpp
│   │           ├── ToiletUnitRepository.hpp
│   │           ├── OrderRepository.hpp
│   │           ├── InvoiceRepository.hpp
│   │           └── EmailNotifierPort.hpp
│   ├── application/                            # ORQUESTACIÓN DE CASOS DE USO
│   │   ├── services/
│   │   │   ├── ClientManagementService.hpp
│   │   │   ├── CatalogAndFleetService.hpp
│   │   │   ├── RentalOrderService.hpp
│   │   │   └── BillingService.hpp
│   │   └── observers/
│   │       └── EmailNotificationObserver.hpp   # Traduce DomainEvents a emails vía EmailNotifierPort
│   └── infrastructure/                         # ADAPTADORES INTERCAMBIABLES
│       ├── persistence/
│       │   └── mariadb/
│       │       ├── MariaDbConnectionPool.hpp   # Pool thread-safe (mutex + condition_variable + RAII)
│       │       ├── MariaDbUnitOfWork.hpp
│       │       ├── MariaDbClientRepository.hpp
│       │       ├── MariaDbCatalogRepository.hpp
│       │       ├── MariaDbToiletUnitRepository.hpp
│       │       ├── MariaDbOrderRepository.hpp
│       │       └── MariaDbInvoiceRepository.hpp
│       ├── notification/
│       │   └── CurlSmtpEmailAdapter.hpp        # Implementa EmailNotifierPort usando libcurl
│       └── presentation/
│           ├── http/
│           │   └── HttpApiController.hpp       # Adaptador REST con cpp-httplib
│           └── cli/
│               └── CliConsoleAdapter.hpp       # Adaptador de consola interactiva
└── src/
    └── main.cpp                                # Composition Root (Inyección de Dependencias y arranque dual)
```

---

## 3. Reglas de Negocio Críticas e Invariantes del Dominio

Todo código generado debe hacer cumplir estas reglas dentro de las entidades del dominio:

1. **Alquileres exclusivamente de fecha cerrada (`DateRange`):**
   * No existen contratos abiertos (`openEnded`). Todo `DateRange` exige `startDateTime` y `endDateTime` válidos al crearse para garantizar cotización exacta y facturación inmediata.
   * Si el alquiler dura menos de un día completo, `Duration::isHourlyEvent()` aplica tarifa horaria (`hourlyRate`); de lo contrario, calcula días facturables (`getBillingDays()`) con `dailyRate`.

2. **Política Escalonada de Reservas Anticipadas, Señas y Depósito en Garantía:**
   * **Antelación máxima de reserva:** Se permite reservar con hasta **30 días (1 mes)** de antelación respecto a `startDateTime` (`validateAdvanceBookingLimit`). No se aceptan reservas a más de 30 días.
   * **Tramo 1 — Reserva anticipada (8 a 30 días previos al inicio):** Se exige una **seña inicial del 30%** del total (la cual **incluye el depósito en garantía** calculado por modelo de baño `unitSecurityDeposit * qty`) para congelar la fecha y bloquear disponibilidad. El saldo restante se abona antes de la entrega.
   * **Tramo 2 — Corto plazo (3 a 7 días previos al inicio):** Se exige entre el **50% y el 100%** por adelantado (incluyendo el depósito en garantía) para evitar cancelaciones de último momento.
   * **Tramo 3 — Inmediato (menos de 3 días / <= 72h):** Se exige el **100%** del total (alquiler + servicios + depósito en garantía) por adelantado.
   * **Devolución del depósito en garantía:** Al finalizar el alquiler y retirarse las unidades (`PICKUP` completado), `finalizeAndReleaseDeposit(hasDamages, damageDeduction)` evalúa el estado de los equipos. Si no hay roturas ni faltantes, se reintegra el depósito en garantía emitiendo una factura de tipo `DEPOSIT_REFUND`. Si hay daños, se descuenta el costo de reparación.
   * **Política de cancelación (`cancel`):** Si una orden confirmada se cancela, la seña abonada se retiene íntegramente como pago no reembolsable (`retainedCancellationFee`).

3. **Disponibilidad por Solapamiento de Fechas (`DateRange::overlapsWith`):**
   * Dado que las reservas pueden realizarse con hasta 30 días de anticipación, `ToiletUnitRepository::findAvailableByModelAndPeriod(modelId, period)` verifica que la unidad no esté asignada a otra orden activa cuyo `DateRange` se solape con el período solicitado.

4. **Separación Comercial vs. Operativa sin duplicar estado (`OrderLine` vs. `ToiletModelAllocation`):**
   * `OrderLine` es la **única fuente de verdad comercial**: almacena `quantity`, las tarifas congeladas (`unitHourlyRateSnapshot`, `unitDailyRateSnapshot`) y el `subtotal`. Permite recalcular importes ante cambios de fecha mediante `recalculateForDuration(newDuration)`.
   * `ToiletModelAllocation` gestiona exclusivamente la **trazabilidad operativa** de unidades físicas (`vector<string> assignedSerialCodes`) para un `modelId`, recibiendo la cantidad máxima permitida desde `RentalOrder` (`assignUnit(unit, maxAllowedQty)`).

5. **Ciclo de vida de flota (`ChemicalToiletUnit`):**
   * `AVAILABLE` -> `RESERVED` (al asignarse a una orden próxima) -> `RENTED` (al completarse el `LogisticsMovement` de tipo `DELIVERY`) -> `AVAILABLE` o `MAINTENANCE` (al completarse el `PICKUP`).

6. **Renovación proactiva por evento (`askForReOrder` + `OrderExpiringSoonEvent`):**
   * Si `RentalOrder::askForReOrder == true`, al ejecutarse `IRentalOrderUseCases::notifyExpiringOrders(now)` dentro de las **24 horas previas** al vencimiento (`isWithinHoursBeforeEnd(now, 24)`), la orden emite `OrderExpiringSoonEvent` para contactar al cliente y generar un nuevo pedido y una nueva factura.

7. **Limpiezas programadas y retrabajos sin cargo (`CleaningVisit`):**
   * Las visitas regulares tienen `billable = true`. Si un cliente reporta una limpieza deficiente, `scheduleReworkCleaning` crea una visita con `billable = false` y estado `REWORK_NO_CHARGE`.

8. **Facturación tipificada, inmutable y rectificativa (`Invoice` + `InvoiceType`):**
   * `Invoice` distingue mediante `InvoiceType` si el comprobante corresponde a `DEPOSIT` (seña + garantía), `BALANCE` (saldo restante), `FULL` (pago total) o `DEPOSIT_REFUND` (devolución de depósito en garantía).
   * Una `Invoice` emitida nunca se edita: almacena snapshots de datos fiscales del cliente y líneas congeladas. Ante errores, `IBillingUseCases::voidAndReissueInvoice` la marca como `VOIDED` (con motivo y timestamp) y emite una nueva vinculada mediante `rectifiesInvoiceNumber`.

---

## 4. Decisiones de Diseño y Patrones Aplicados

### A. Patrón Dinero (`Money` Value Object)
* Evita errores de precisión de punto flotante (`double`/`float`) almacenando `int64_t amountInCents` y `string currency`.
* Es inmutable: `add()`, `subtract()` y `multiply()` devuelven nuevas instancias de `Money` y validan coincidencia de moneda.

### B. Patrón Observer (`DomainEvent` + `EventDispatcher`) en lugar de Saga
* **Por qué NO Saga:** El sistema es un monolito modular con transacciones ACID locales gestionadas por `UnitOfWork`. Una Saga distribuida añadiría complejidad innecesaria.
* **Por qué SÍ Observer:** Cambios de estado relevantes (`MovementStatusChangedEvent`, `CleaningVisitUpdatedEvent`, `InvoiceGeneratedEvent`, `InvoiceVoidedEvent`, `OrderCancelledEvent`, `OrderExpiringSoonEvent`) desacoplan el núcleo de los efectos secundarios. `EmailNotificationObserver` escucha estos eventos y delega el envío a `EmailNotifierPort` (`CurlSmtpEmailAdapter`).

### C. Unit of Work + Repository Pattern (Persistencia Polimórfica)
* Operaciones que modifican múltiples agregados en una misma transacción (ej. asignar una unidad a un `RentalOrder` y actualizar la unidad, o emitir una `Invoice` actualizando `paidAmount` en la orden) se envuelven en `UnitOfWork::begin()`, `commit()` y `rollback()`.
* Al depender únicamente de las interfaces en `domain/ports/outbound/`, es posible alternar entre `MariaDb*Repository` y cualquier otro motor de base de datos sin tocar la lógica de negocio.

### D. Object Pool + RAII (`MariaDbConnectionPool`)
* Administra conexiones `MYSQL*` de forma segura entre hilos (`std::mutex` + `std::condition_variable`) exigidos por el servidor HTTP concurrente.
* `acquire()` retorna un `UniqueConnPtr` (`std::unique_ptr` con *custom deleter*) que devuelve automáticamente la conexión al pool al salir de alcance, garantizando seguridad ante excepciones.


E. Composition Root Centralizado (AppConfig) e Inyección con Smart Pointers

• include/infrastructure/config/AppConfig.hpp: Centraliza el ensamblaje e inicialización de toda la aplicación (Composition Root), dejando a src/main.cpp limpio y responsable únicamente de invocar AppConfig::bootstrap() y lanzar la ejecución.
• Gestión segura de memoria con punteros inteligentes: Se utilizan std::shared_ptr para componentes compartidos entre múltiples casos de uso y controladores (repositorios, EventDispatcher, servicios de aplicación) y std::unique_ptr (con custom deleters RAII) para recursos exclusivos o conexiones de pool, eliminando fugas de memoria y punteros crudos (raw pointers).
• Carga inicial de datos semilla (Seeding): AppConfig incluye un módulo de inicialización (seedInitialData()) que puebla el sistema con al menos 5 registros de cada entidad principal (5 clientes, 5 modelos de baños químicos, unidades físicas/stock inicial, servicios de limpieza y traslado, órdenes en distintos estados y comprobantes asociados) para facilitar la demostración inmediata.
• Arranque Dual Concurrente: AppConfig inyecta las mismas interfaces de Casos de Uso (IClientUseCases, ICatalogAndFleetUseCases, IRentalOrderUseCases, IBillingUseCases) tanto en HttpApiController (ejecutándose en un std::thread secundario) como en CliConsoleAdapter (en el hilo principal).

---

## 5. Mapa de Defensa Teórica (SOLID y GRASP)

| Principio / Concepto | Evidencia concreta en la arquitectura |
| :--- | :--- |
| **Clean Architecture (Dependency Rule)** | `include/domain/` no incluye headers de infraestructura (`<mysql.h>`, `<httplib.h>`, `<curl/curl.h>`). Todas las dependencias apuntan hacia el interior mediante puertos abstractos. |
| **SRP (Single Responsibility)** | `RentalOrder` gobierna invariantes del alquiler y señas; `Invoice` modela el comprobante fiscal inmutable; `CurlSmtpEmailAdapter` solo gestiona transporte SMTP. |
| **OCP (Open/Closed)** | Se pueden agregar nuevos canales de notificación (nuevos `DomainEventObserver`), nuevos motores de BD (nuevos `*Repository`) o nuevos servicios sin modificar el dominio. |
| **LSP (Liskov Substitution)** | `ChemicalToiletModel` hereda de `RentableProduct`, mientras que `CleaningService` y `TransportService` heredan de `Service`; ambos subtipos cumplen el contrato polimórfico de `CatalogItem` sin forzar stock físico en servicios. |
| **ISP (Interface Segregation)** | Puertos segregados por cohesión (`IClientUseCases`, `ICatalogAndFleetUseCases`, `IRentalOrderUseCases`, `IBillingUseCases` y 5 repositorios específicos) en lugar de interfaces monolíticas. |
| **DIP (Dependency Inversion)** | Los servicios de aplicación reciben interfaces abstractas (`OrderRepository`, `UnitOfWork`, `EmailNotifierPort`) por inyección de dependencias desde `main.cpp`. |
| **GRASP — Creator & Expert** | `RentalOrder` instancia y administra `OrderLine`, `ToiletModelAllocation`, `LogisticsMovement` y `CleaningVisit` porque posee toda la información necesaria para validar sus invariantes. |
| **GRASP — Polymorphism** | `CatalogItem::getDescription()`, `RentableProduct::calculateRentalCost()`, `CleaningService::calculateCleaningCost()` y `TransportService::calculateTransportCost()` resuelven reglas sin condicionales por tipo. |
| **GRASP — Pure Fabrication & Low Coupling** | `EventDispatcher`, `UnitOfWork` y `MariaDbConnectionPool` encapsulan responsabilidades técnicas puras manteniendo bajo acoplamiento y alta cohesión en el dominio. |



6. Estrategia de Compilación y Testing (CMake + GoogleTest)

• Build System con CMake (CMakeLists.txt):
	• Separa el núcleo de negocio en una librería estática (qbigotec_core) enlazada tanto por el ejecutable principal (qbigotec_app) como por el binario de pruebas (qbigotec_tests), evitando recompilar el dominio dos veces.
	• Exige estándar C++17/20 (CMAKE_CXX_STANDARD 20, CMAKE_CXX_STANDARD_REQUIRED ON) y habilita advertencias estrictas (-Wall -Wextra -Wpedantic).
• Suite de Pruebas con GoogleTest (GTest):
	• Tests Unitarios de Dominio: Validan Money (operaciones y prevención de mezcla de monedas), Duration / DateRange (facturación horaria vs. diaria y detección de solapamientos) y RentalOrder (cálculo de totales, reglas de seña por tramo y retenciones).
	• Tests de Comportamiento Polimórfico: Verifican que EventDispatcher::publish() invoque polimórficamente el método virtual puro onEvent(const DomainEvent&) en cada canal suscrito sin conocer su tipo concreto.
	• Tests de Integración y Seeding: Comprueban que AppConfig instancie todas las dependencias correctamente y cargue al menos 5 registros válidos por cada colección.
	
	

DEBE USAR PUNTEROS INTELIGENTES Y OPTIONALS DONDE SEA APROPIADO (usar los diagramas de base, pero usar punteros donde sea profesional y pertinente).
