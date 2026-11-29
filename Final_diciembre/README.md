# QBigotec - Nivel Básico

Sistema de gestión de alquiler de baños químicos desarrollado en **C++20** con
**Clean Architecture** y **Arquitectura Hexagonal (Puertos y Adaptadores)**.

Esta entrega implementa exclusivamente el **Nivel 1: Básico (MVP para Defensa de
Cátedra)** definido en `PROMPTS/ANEXO_FASES_QBigotec.md` y el diagrama
`PROMPTS/diagrama_baños_basico.md` / `diagrama_baños_basico.png`.

## Alcance implementado

- Clientes con alta, modificación, consulta, listado y baja lógica.
- Catálogo polimórfico: modelos de baños químicos, servicios de limpieza y
  servicios de traslado.
- Control de stock numérico por modelo (`ChemicalToiletModel`).
- Alquileres con líneas comerciales, total en `Money` y movimientos de
  `DELIVERY` y `PICKUP`.
- Facturación simple: una factura por el 100% del alquiler, con snapshots del
  cliente y líneas inmutables.
- Pago total que confirma la orden y ciclo de vida de los movimientos.
- Observer de dominio: `InvoiceGeneratedEvent` y
  `MovementStatusChangedEvent`.
- Notificación de vencimiento mediante la interfaz polimórfica `IMensaje`,
  consumida por `RentalOrder` y simulada por WhatsApp, Instagram y Facebook.
- Persistencia en memoria mediante adaptadores `InMemory*Repository`.
- Interfaz de usuario por consola (`CliConsoleAdapter`).
- Datos de demostración precargados opcionales (5 clientes, 5 modelos,
  servicios, órdenes y facturas) para facilitar la defensa.

Quedan fuera de este nivel, tal como indica el anexo: señas, depósitos en
garantía, retenciones por cancelación, unidades físicas con número de serie,
`ToiletModelAllocation`, `CleaningVisit`, `RELOCATION`, `UnitOfWork`, MariaDB,
HTTP y envío real de correos.

## Estructura del proyecto

```text
include/
  domain/            # Núcleo puro: entidades, value objects, catálogo, eventos y puertos
  application/       # Casos de uso (puertos de entrada) y servicios de aplicación
  infrastructure/    # Adaptadores: repositorios en memoria, notificadores, CLI y AppConfig
src/                 # Implementación de las capas anteriores + main.cpp
tests/               # Suite GoogleTest
public/docs/         # Documentación, diagramas y respuestas de la cátedra
PROMPTS/             # Consignas, README general y anexo de fases
```

La regla de dependencia se respeta: `domain` no conoce `application` ni
`infrastructure`; los servicios dependen de interfaces; `AppConfig` es el
Composition Root.

## Requisitos

- CMake 3.16 o superior.
- Compilador con soporte C++20 (GCC 11+, Clang 14+).
- Git y conexión a Internet la primera vez que se configura el proyecto, salvo
  que GoogleTest ya esté instalado en el sistema. CMake intenta
  `find_package(GTest)` y, si no lo encuentra, lo descarga con `FetchContent`.

## Compilación

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Ejecución

```bash
./build/qbigotec_app
```

El menú principal permite administrar clientes, catálogo, alquileres,
facturación y notificaciones de vencimiento.

## Pruebas

```bash
ctest --test-dir build --output-on-failure
```

La suite incluye pruebas unitarias de `Money`, `Duration`, `DateRange`,
catálogo, stock, clientes, alquileres, facturas y eventos, además de pruebas de
integración de los servicios y del Composition Root con seeding.

## Documentación

- [Alcance del Nivel Básico](public/docs/alcance_basico.md)
- [Respuestas a las consignas](public/docs/consignas.md)
- [Marco teórico](public/docs/marco_teorico.md)
- [Diagrama de clases](public/docs/diagrama_clases_basico.md)
- [Diagramas de secuencia](public/docs/diagrama_secuencia.md)
