# Anexo Técnico: Plan de Desarrollo Incremental por Niveles (QBigotec)

Este documento delimita el alcance funcional y técnico del sistema **QBigotec** en **tres niveles incrementales**. Gracias al diseño basado en **Clean Architecture** y **Puertos y Adaptadores**, cada nivel amplía las capacidades operativas y de infraestructura agregando nuevos adaptadores y reglas de negocio sin reescribir el núcleo.

---

## Tabla Comparativa de Alcance

| Dimensión | Nivel 1: Básico (MVP Final Cátedra) | Nivel 2: Moderado (Operación Intermedia) | Nivel 3: Avanzado (Producción / Full) |
| :--- | :--- | :--- | :--- |
| **Entrada / UI** | Solo `CliConsoleAdapter` (`std::cin`/`std::cout`). | `CliConsoleAdapter` con flujos operativos completos. | **API-First (`HttpApiController` con `cpp-httplib`)** + CLI concurrente en hilos separados. |
| **Persistencia** | **En memoria** (`InMemory*Repository` con `std::map`/`std::vector`). | En memoria (con carga inicial de datos/seed). | **MariaDB real (`MariaDb*Repository`)** + `MariaDbConnectionPool` (RAII) + **`UnitOfWork` (Transacciones ACID)**. |
| **Política de Reservas, Señas y Garantía** | **Sin seña ni depósito en garantía.** Se factura y abona el 100% directamente al confirmar la orden. | **Seña simple con ventana máxima de 1 semana (7 días):** No se permite reservar a más de 7 días. Entre 4 y 7 días previos se exige seña; a 3 días o menos se paga el 100%. (Sin depósito en garantía). | **Política completa (hasta 30 días + depósito en garantía):** Hasta 30 días de antelación (30% seña de 8 a 30 días; 50%–100% de 3 a 7 días; 100% <= 72h). Incluye **depósito en garantía reembolsable** (`DEPOSIT_REFUND`) y **retención no reembolsable** ante cancelación. |
| **Flota y Stock** | Validación numérica agregada por modelo (sin números de serie individuales). | **Trazabilidad física por unidad (`ChemicalToiletUnit` + `serialCode`)**, `ToiletModelAllocation` y solapamiento por rango de fechas. | Igual que Moderado, protegido por bloqueos transaccionales en base de datos ante concurrencia. |
| **Operación en Campo** | Movimientos básicos de `DELIVERY` y `PICKUP`. | **Logística completa (`RELOCATION`)** + **Visitas de limpieza (`CleaningVisit`)** + retrabajos sin cargo (`REWORK_NO_CHARGE`). | Igual que Moderado + evaluación automática de vencimientos (`notifyExpiringOrders`). |
| **Eventos y Canales** | `EventDispatcher` con notificadores polimórficos simulados (`WhatsAppNotifier`, `InstagramNotifier`, `FacebookNotifier`) solo para orden/factura confirmada y cambios de estado del `DELIVERY`. | Se suman `CleaningVisitUpdatedEvent`, `OrderCancelledEvent` y **`OrderExpiringSoonEvent` (`askForReOrder` 24h antes)**. | **Envío real por SMTPS (`CurlSmtpEmailAdapter` con `libcurl`)** con comprobante HTML + canales simulados. |
| **Facturación** | Emisión simple de `Invoice` (`FULL`) con snapshots y cálculo en `Money`. | Facturación de seña (`DEPOSIT`), saldo (`BALANCE`) y total (`FULL`) + anulación (`VOIDED`). | Agrega **devolución de garantía (`DEPOSIT_REFUND`)** y **reemisión rectificativa (`voidAndReissueInvoice` + `rectifiesInvoiceNumber`)**. |

---

## Nivel 1: Básico (MVP para Defensa de Cátedra)

### Objetivo
Cumplir al 100% con los requisitos académicos del examen final demostrando **Clean Architecture, Regla de Dependencia, SOLID, GRASP, Polimorfismo y Patrón Observer** en C++ estándar puro, sin depender de motores de base de datos ni librerías de red externas.

### Alcance de Implementación
1. **Núcleo de Dominio Esencial:**
   * Value Objects: `Money` (aritmética exacta en centavos), `Duration`, `DateRange` (fechas cerradas) y `Address`.
   * Catálogo polimórfico: `CatalogItem` -> `RentableProduct` (`ChemicalToiletModel`) y `Service` (`CleaningService`, `TransportService`).
   * Entidades: `Client`, `RentalOrder`, `OrderLine`, `LogisticsMovement` (`DELIVERY` y `PICKUP`), `Invoice` y `InvoiceLine`.
2. **Regla Financiera Simplificada:**
   * **No incluye señas ni depósito en garantía.** Toda orden confirmada genera una única `Invoice` por el **100% del total** calculado en `Money`.
3. **Gestión de Stock Simplificada:**
   * Control cuantitativo simple por `ChemicalToiletModel` (se verifica disponibilidad numérica al crear la orden, sin gestionar unidades físicas individuales).
4. **Eventos y Notificaciones Polimórficas:**
   * `EventDispatcher` (Subject) y `DomainEventObserver` (Observer).
   * Clases concretas simuladas por consola que implementan la interfaz de notificación: `WhatsAppNotifier`, `InstagramNotifier` y `FacebookNotifier`.
   * Eventos activos en este nivel:
     * `InvoiceGeneratedEvent`: Notifica al cliente al confirmar la orden y emitirse la factura.
     * `MovementStatusChangedEvent`: Notifica en cada cambio de estado del `DELIVERY` (`PENDING` -> `IN_PROGRESS` -> `COMPLETED`).
5. **Persistencia e Interfaz:**
   * Repositorios en memoria (`InMemoryClientRepository`, `InMemoryCatalogRepository`, `InMemoryOrderRepository`, `InMemoryInvoiceRepository`) inyectados por interfaz.
   * Interfaz de usuario exclusivamente por consola (`CliConsoleAdapter`).

### Qué queda explícitamente fuera del Nivel 1
* Señas parciales, depósitos en garantía y retenciones por cancelación.
* `ChemicalToiletUnit` (números de serie físicos) y `ToiletModelAllocation`.
* `CleaningVisit` y movimientos de `RELOCATION`.
* `UnitOfWork`, `MariaDB`, `cpp-httplib` y `libcurl`.

---

## Nivel 2: Moderado (Realismo Operativo y Señas a Corto Plazo)

### Objetivo
Incorporar las reglas operativas reales de la empresa: seguimiento individual de baños químicos en obra, mantenimiento periódico, recordatorios de renovación y reservas con seña a corto plazo.

### Qué se agrega sobre el Nivel 1
1. **Regla de Reservas y Seña (Ventana de hasta 1 Semana):**
   * Se permite reservar con un máximo de **7 días (1 semana)** de antelación respecto a `startDateTime` (se rechazan reservas a más de 7 días).
   * **De 4 a 7 días antes del inicio:** Se exige una **seña** para confirmar la reserva (emitiendo `Invoice` de tipo `DEPOSIT`) y el saldo se factura/abona antes de la entrega (`BALANCE`).
   * **A 3 días o menos del inicio:** Se exige el **pago de la totalidad (100%)** al confirmar (`FULL`).
   * *Nota:* Todavía no se gestiona depósito en garantía reembolsable.
2. **Trazabilidad Física de Flota (`ChemicalToiletUnit` + `ToiletModelAllocation`):**
   * Cada baño físico tiene un `serialCode` único y ciclo de vida (`AVAILABLE`, `RESERVED`, `RENTED`, `MAINTENANCE`, `RETIRED`).
   * `ToiletModelAllocation` vincula los seriales físicos asignados a cada `RentalOrder` verificando solapamientos de fechas (`DateRange::overlapsWith`).
3. **Mantenimiento y Logística Avanzada:**
   * `CleaningVisit`: Programación de visitas periódicas de limpieza (`billable = true`) y retrabajos sin cargo ante reclamos (`REWORK_NO_CHARGE`, `billable = false`).
   * Soporte para movimientos de `RELOCATION` (traslado de unidades dentro de una misma obra o entre predios).
4. **Automatización Comercial y Anulaciones:**
   * Flag `askForReOrder` en `RentalOrder` + `OrderExpiringSoonEvent` disparado 24 horas antes del vencimiento para ofrecer renovación.
   * Flujos de cancelación de orden (`OrderCancelledEvent`) y anulación de factura (`InvoiceVoidedEvent`).

---

## Nivel 3: Avanzado (Arquitectura de Producción, Concurrencia y Política Financiera Completa)

### Objetivo
Llevar el sistema a un entorno multiusuario, transaccional y conectado a servicios externos reales, aplicando la totalidad del diagrama de clases y la política financiera completa sin modificar el dominio.

### Qué se agrega sobre el Nivel 2
1. **Política Completa de Reservas (hasta 30 días), Señas Escalonadas y Depósito en Garantía:**
   * Amplía el horizonte de reserva hasta **30 días (1 mes)** (`validateAdvanceBookingLimit`).
   * Aplica los tramos completos: **30% de seña** (de 8 a 30 días antes), **50% a 100%** (de 3 a 7 días antes) y **100%** (menos de 3 días).
   * Incorpora el **depósito en garantía** por unidad (`ChemicalToiletModel::unitSecurityDeposit`), su devolución al finalizar sin daños (`finalizeAndReleaseDeposit` -> `InvoiceType::DEPOSIT_REFUND`) y la **retención no reembolsable** de la seña ante cancelaciones (`retainedCancellationFee`).
2. **Persistencia Real en MariaDB y Transacciones ACID (`UnitOfWork`):**
   * Implementación de `MariaDbClientRepository`, `MariaDbCatalogRepository`, `MariaDbToiletUnitRepository`, `MariaDbOrderRepository` y `MariaDbInvoiceRepository`.
   * `MariaDbConnectionPool` thread-safe (`std::mutex` + `std::condition_variable` + `UniqueConnPtr` con RAII).
   * `MariaDbUnitOfWork` (`begin`, `commit`, `rollback`) para garantizar atomicidad entre agregados (ej. emisión de factura + actualización de pagos en la orden + cambio de estado de unidades).
3. **Enfoque API-First y Ejecución Concurrente:**
   * `HttpApiController` implementado con `cpp-httplib` y `nlohmann/json` ejecutándose en un `std::thread` dedicado, compartiendo exactamente los mismos Casos de Uso (`I*UseCases`) que `CliConsoleAdapter` en el hilo principal.
4. **Integración Externa Real y Rectificación Contable:**
   * `CurlSmtpEmailAdapter` (`libcurl`) enviando correos reales por SMTPS (TLS) con detalle de comprobantes y notificaciones operativas.
   * Implementación completa de `IBillingUseCases::voidAndReissueInvoice` vinculando comprobantes anulados mediante `rectifiesInvoiceNumber`.
