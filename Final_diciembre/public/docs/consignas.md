# Respuestas a las Consignas del Final

## 1. ¿Cómo se desarrolla conceptualmente una Arquitectura Limpia?

La Arquitectura Limpia divide el sistema en capas concéntricas:

```text
Infraestructura / Presentación
        ↓
Aplicación (casos de uso)
        ↓
Dominio (entidades, value objects, reglas)
```

La **Regla de Dependencia** establece que el código fuente solo puede depender
de capas interiores. El Dominio no conoce la consola, los repositorios concretos,
la base de datos ni la red. Las capas externas implementan interfaces definidas
por el Dominio.

En QBigotec:

- `domain/` contiene `Client`, `RentalOrder`, `Invoice`, `Money`, `Duration`,
  `DateRange`, el catálogo polimórfico y los puertos `*Repository` e `IMensaje`.
- `application/` contiene los casos de uso y servicios que orquestan al Dominio.
- `infrastructure/` contiene los adaptadores: repositorios en memoria,
  notificadores y consola.
- `AppConfig` es el Composition Root: arma las dependencias y las inyecta.

Ejemplo: `RentalOrderService` depende de `OrderRepository`, no de
`InMemoryOrderRepository`. Si se agregara MariaDB, se crea un adaptador nuevo sin
modificar el Dominio ni los casos de uso.

## 2. ¿Cómo se evitan las dependencias excesivas?

1. **Inversión de Dependencias:** las capas externas dependen de abstracciones
   definidas por las capas internas.
2. **Puertos y Adaptadores:** cada necesidad externa se expresa como una
   interfaz pequeña y cohesiva (`ClientRepository`, `CatalogRepository`,
   `OrderRepository`, `InvoiceRepository`, `IMensaje`).
3. **Inyección de Dependencias:** los servicios reciben `std::shared_ptr` a las
   interfaces por constructor; no crean colaboradores concretos.
4. **Bajo acoplamiento:** los casos de uso no conocen detalles de almacenamiento,
   formato de salida ni canal de mensajería.
5. **Alta cohesión:** cada clase tiene una responsabilidad principal y un motivo
   claro de cambio.
6. **Punteros inteligentes y `std::optional`:** se evitan punteros crudos, fugas
   de memoria y valores nulos ambiguos.

## 3.1 Relación con SOLID

| Principio | Evidencia en QBigotec |
| :--- | :--- |
| **S - Single Responsibility** | `RentalOrder` gobierna las reglas del alquiler; `BillingService` emite facturas; `CliConsoleAdapter` solo gestiona entrada/salida; cada repositorio administra una colección. |
| **O - Open/Closed** | Se pueden agregar canales implementando `IMensaje` y `DomainEventObserver`, o repositorios implementando los puertos, sin modificar el Dominio. |
| **L - Liskov Substitution** | `ChemicalToiletModel` sustituye a `RentableProduct` y `CatalogItem`; `CleaningService` y `TransportService` sustituyen a `Service`; todos respetan el contrato de la base. |
| **I - Interface Segregation** | Los puertos están separados por responsabilidad: clientes, catálogo, alquileres, facturación y mensajería. Ningún cliente depende de métodos que no usa. |
| **D - Dependency Inversion** | Los servicios dependen de `OrderRepository`, `InvoiceRepository`, `EventDispatcher` e `IMensaje`, no de implementaciones concretas. |

## 3.2 Relación con GRASP

| Patrón | Evidencia en QBigotec |
| :--- | :--- |
| **Creator** | `RentalOrder` crea y administra `OrderLine` y `LogisticsMovement` porque posee la información necesaria para validar sus invariantes. |
| **Information Expert** | `RentalOrder` calcula el total porque conoce sus líneas; `Money` realiza la aritmética porque conoce sus centavos y moneda; `ChemicalToiletModel` controla su stock. |
| **Low Coupling** | `EventDispatcher`, `IMensaje` y los repositorios aíslan al Dominio de la infraestructura. |
| **High Cohesion** | Cada clase agrupa responsabilidades relacionadas: `Invoice` modela el comprobante, `DateRange` modela períodos, `CliConsoleAdapter` modela la interacción por consola. |
| **Polymorphism** | `CatalogItem::getDescription()`, `RentableProduct::calculateRentalCost()`, `Service::getServiceCategory()` e `IMensaje::mensaje()` resuelven comportamiento según el tipo real sin condicionales rígidos. |
| **Pure Fabrication** | `EventDispatcher` y los repositorios en memoria encapsulan responsabilidades técnicas y reducen el acoplamiento. |
| **Indirection** | Los puertos de salida y el dispatcher de eventos intermedian entre el Dominio y los adaptadores externos. |
| **Protected Variations** | Las interfaces aíslan los puntos de cambio: motor de persistencia, canal de notificación y mecanismo de entrada. |

## Marco práctico

### Diagrama de clases

Ver [diagrama_clases_basico.md](diagrama_clases_basico.md). El diagrama de la
cátedra se encuentra en `PROMPTS/diagrama_baños_basico.md` y
`PROMPTS/diagrama_baños_basico.png`.

### Diagrama de secuencia

Ver [diagrama_secuencia.md](diagrama_secuencia.md). Incluye:

1. Creación de alquiler, emisión de factura total y pago.
2. Notificación de vencimiento mediante la interfaz `IMensaje`.

### Implementación

El código respeta la estructura de carpetas provista:

- `include/domain`, `include/application`, `include/infrastructure`.
- `src/domain`, `src/application`, `src/infrastructure`.
- `tests/test_core.cpp` con GoogleTest.
- `CMakeLists.txt` con librería estática `qbigotec_core`, ejecutable
  `qbigotec_app` y suite `qbigotec_tests`.

### Notificación polimórfica de vencimiento

La interfaz `IMensaje` define:

```cpp
class IMensaje {
public:
    virtual ~IMensaje() = default;
    virtual void mensaje(const std::string& destinatario, const std::string& texto) = 0;
};
```

`WhatsAppNotifier`, `InstagramNotifier` y `FacebookNotifier` implementan
`IMensaje` y `DomainEventObserver`. `RentalOrder` consume la interfaz mediante
`notifyExpiration(IMensaje&, contacto, ahora)` sin conocer el canal concreto. Así
se cumple el pedido de la cátedra: clases mock con un método `mensaje`
polimórfico consumido por la clase de alquiler.

### Ejecución y pruebas

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/qbigotec_app
```
