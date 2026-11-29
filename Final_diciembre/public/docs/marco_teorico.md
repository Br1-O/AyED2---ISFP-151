# QBigotec - Marco Teórico

## 1. Arquitectura Limpia y Regla de Dependencia

La Arquitectura Limpia organiza el sistema en capas concéntricas: Dominio, Aplicación, Adaptadores de Infraestructura y Presentación. La regla fundamental es la **Regla de Dependencia**: el código fuente solo puede depender de capas interiores. El Dominio no conoce frameworks, bases de datos, consola ni red.

En QBigotec:

- `include/domain/` contiene entidades (`Client`, `RentalOrder`, `Invoice`), objetos de valor (`Money`, `Duration`, `DateRange`, `Address`, `ContactInfo`), catálogo polimórfico y puertos abstractos.
- `include/application/` orquesta casos de uso y depende únicamente de interfaces del Dominio.
- `include/infrastructure/` implementa adaptadores concretos: repositorios en memoria, notificadores simulados y la consola.
- `src/main.cpp` es el Composition Root: ensambla las dependencias mediante `AppConfig` y entrega las interfaces a la interfaz de usuario.

La dependencia siempre apunta hacia adentro. Por ejemplo, `RentalOrderService` depende de `OrderRepository` (puerto del Dominio), no de `InMemoryOrderRepository`. Si mañana se incorpora MariaDB, se agrega un adaptador nuevo sin modificar el Dominio ni los casos de uso.

## 2. Cómo evitar dependencias excesivas

Se evitan dependencias excesivas mediante:

1. **Inversión de Dependencias:** las capas externas implementan interfaces definidas por las capas internas.
2. **Puertos y Adaptadores:** cada necesidad externa se expresa como un puerto pequeño y cohesivo (`ClientRepository`, `CatalogRepository`, `OrderRepository`, `InvoiceRepository`, `IMensaje`).
3. **Inyección de Dependencias:** los servicios reciben `std::shared_ptr` a interfaces por constructor; no crean colaboradores concretos.
4. **Bajo acoplamiento:** los casos de uso no conocen detalles de almacenamiento, formato de salida ni canal de mensajería.
5. **Alta cohesión:** cada clase tiene una responsabilidad clara y un motivo principal de cambio.
6. **Punteros inteligentes y `std::optional`:** se evitan punteros crudos, fugas de memoria y valores "nulos" ambiguos.

## 3.1 Relación con SOLID

| Principio | Aplicación en QBigotec |
| :--- | :--- |
| **S - Single Responsibility** | `RentalOrder` gobierna las reglas del alquiler; `BillingService` emite facturas; `CliConsoleAdapter` solo gestiona entrada/salida; cada repositorio administra una colección. |
| **O - Open/Closed** | Se pueden agregar nuevos canales de mensajería implementando `IMensaje` y `DomainEventObserver`, o nuevos repositorios implementando los puertos, sin modificar el Dominio. |
| **L - Liskov Substitution** | `ChemicalToiletModel` sustituye a `RentableProduct` y `CatalogItem`; `CleaningService` y `TransportService` sustituyen a `Service`; todos respetan los contratos de sus bases. |
| **I - Interface Segregation** | Los puertos están separados por responsabilidad: clientes, catálogo, alquileres, facturación y mensajería. Ningún cliente depende de métodos que no utiliza. |
| **D - Dependency Inversion** | Los servicios de aplicación dependen de abstracciones (`OrderRepository`, `EventDispatcher`, `IMensaje`), no de implementaciones concretas. |

## 3.2 Relación con GRASP

| Patrón GRASP | Aplicación en QBigotec |
| :--- | :--- |
| **Creator** | `RentalOrder` crea y administra `OrderLine` y `LogisticsMovement` porque posee la información necesaria para validar sus invariantes. |
| **Information Expert** | `RentalOrder` calcula el total porque conoce sus líneas; `Money` realiza aritmética porque conoce sus centavos y moneda; `ChemicalToiletModel` controla su stock. |
| **Low Coupling** | `EventDispatcher`, `IMensaje` y los repositorios aíslan al Dominio de la infraestructura. |
| **High Cohesion** | Cada clase agrupa responsabilidades relacionadas: `Invoice` modela el comprobante, `DateRange` modela períodos, `CliConsoleAdapter` modela la interacción por consola. |
| **Polymorphism** | `CatalogItem::getDescription()`, `RentableProduct::calculateRentalCost()`, `Service::getServiceCategory()` y `IMensaje::mensaje()` resuelven comportamiento según el tipo real sin condicionales rígidos. |
| **Pure Fabrication** | `EventDispatcher` y los repositorios en memoria son clases artificiales que encapsulan responsabilidades técnicas y reducen el acoplamiento. |
| **Indirection** | Los puertos de salida y el dispatcher de eventos intermedian entre el Dominio y los adaptadores externos. |
| **Protected Variations** | Las interfaces aíslan los puntos de cambio: motor de persistencia, canal de notificación y mecanismo de entrada. |

## 4. Polimorfismo por comportamiento en la notificación de vencimiento

La interfaz `IMensaje` define el contrato:

```cpp
class IMensaje {
public:
    virtual ~IMensaje() = default;
    virtual void mensaje(const std::string& destinatario, const std::string& texto) = 0;
};
```

`WhatsAppNotifier`, `InstagramNotifier` y `FacebookNotifier` implementan `IMensaje` y `DomainEventObserver`. La entidad `RentalOrder` consume la interfaz mediante `notifyExpiration(IMensaje&, contacto, ahora)`, sin conocer el canal concreto. Así se cumple el pedido de la cátedra: clases mock con un método `mensaje` polimórfico, consumido por la clase de alquiler.

## 5. Eventos de dominio y Observer

`EventDispatcher` actúa como Subject y `DomainEventObserver` como Observer. Los eventos `InvoiceGeneratedEvent` y `MovementStatusChangedEvent` desacoplan la lógica de negocio de los efectos secundarios. Los notificadores reaccionan polimórficamente y simulan el envío por consola, sin acoplar el Dominio a WhatsApp, Instagram o Facebook.
