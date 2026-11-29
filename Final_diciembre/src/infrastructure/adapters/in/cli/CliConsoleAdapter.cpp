#include "infrastructure/adapters/in/cli/CliConsoleAdapter.hpp"

#include "domain/catalog/ChemicalToiletModel.hpp"
#include "domain/catalog/CleaningService.hpp"
#include "domain/catalog/TransportService.hpp"
#include "domain/entities/Client.hpp"
#include "domain/entities/Invoice.hpp"
#include "domain/entities/RentalOrder.hpp"
#include "domain/valueObjects/Money.hpp"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

CliConsoleAdapter::CliConsoleAdapter(std::shared_ptr<IClientUseCases> clientUseCases,
                                     std::shared_ptr<ICatalogUseCases> catalogUseCases,
                                     std::shared_ptr<IRentalOrderUseCases> orderUseCases,
                                     std::shared_ptr<IBillingUseCases> billingUseCases)
    : clientUseCases_(std::move(clientUseCases)),
      catalogUseCases_(std::move(catalogUseCases)),
      orderUseCases_(std::move(orderUseCases)),
      billingUseCases_(std::move(billingUseCases)) {
    if (!clientUseCases_ || !catalogUseCases_ || !orderUseCases_ || !billingUseCases_) {
        throw std::invalid_argument("Los casos de uso del CLI no pueden ser nulos");
    }
}

void CliConsoleAdapter::runMenu() {
    bool exit = false;
    while (!exit) {
        std::cout << "\n=============================================\n";
        std::cout << "        QBIGOTEC - GESTION DE ALQUILERES\n";
        std::cout << "=============================================\n";
        std::cout << "1) Clientes\n";
        std::cout << "2) Catalogo de banos y servicios\n";
        std::cout << "3) Alquileres\n";
        std::cout << "4) Facturacion\n";
        std::cout << "5) Notificaciones de vencimiento\n";
        std::cout << "0) Salir\n";
        const int option = readInt("Opcion: ", 0, 5);
        try {
            switch (option) {
                case 1: clientMenu(); break;
                case 2: catalogMenu(); break;
                case 3: orderMenu(); break;
                case 4: billingMenu(); break;
                case 5: notificationMenu(); break;
                case 0: exit = true; break;
                default: break;
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
    std::cout << "Gracias por utilizar QBigotec.\n";
}

void CliConsoleAdapter::clientMenu() {
    bool back = false;
    while (!back) {
        std::cout << "\n--- CLIENTES ---\n";
        std::cout << "1) Listar clientes activos\n";
        std::cout << "2) Listar todos los clientes\n";
        std::cout << "3) Registrar cliente\n";
        std::cout << "4) Actualizar cliente\n";
        std::cout << "5) Dar de baja cliente\n";
        std::cout << "0) Volver\n";
        const int option = readInt("Opcion: ", 0, 5);
        try {
            switch (option) {
                case 1: showClients(true); break;
                case 2: showClients(false); break;
                case 3: createClient(); break;
                case 4: updateClient(); break;
                case 5: deactivateClient(); break;
                case 0: back = true; break;
                default: break;
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

void CliConsoleAdapter::catalogMenu() {
    bool back = false;
    while (!back) {
        std::cout << "\n--- CATALOGO ---\n";
        std::cout << "1) Listar catalogo\n";
        std::cout << "2) Crear modelo de bano quimico\n";
        std::cout << "3) Crear servicio de limpieza\n";
        std::cout << "4) Crear servicio de traslado\n";
        std::cout << "5) Dar de baja item del catalogo\n";
        std::cout << "0) Volver\n";
        const int option = readInt("Opcion: ", 0, 5);
        try {
            switch (option) {
                case 1: showCatalog(); break;
                case 2: createProductModel(); break;
                case 3: createCleaningService(); break;
                case 4: createTransportService(); break;
                case 5: deactivateCatalogItem(); break;
                case 0: back = true; break;
                default: break;
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

void CliConsoleAdapter::orderMenu() {
    bool back = false;
    while (!back) {
        std::cout << "\n--- ALQUILERES ---\n";
        std::cout << "1) Crear alquiler\n";
        std::cout << "2) Listar alquileres\n";
        std::cout << "3) Cambiar estado de un movimiento\n";
        std::cout << "0) Volver\n";
        const int option = readInt("Opcion: ", 0, 3);
        try {
            switch (option) {
                case 1: createOrder(); break;
                case 2: showOrders(); break;
                case 3: updateMovementStatus(); break;
                case 0: back = true; break;
                default: break;
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

void CliConsoleAdapter::billingMenu() {
    bool back = false;
    while (!back) {
        std::cout << "\n--- FACTURACION ---\n";
        std::cout << "1) Emitir factura total de un alquiler\n";
        std::cout << "2) Marcar factura como pagada\n";
        std::cout << "3) Listar facturas\n";
        std::cout << "0) Volver\n";
        const int option = readInt("Opcion: ", 0, 3);
        try {
            switch (option) {
                case 1: issueInvoice(); break;
                case 2: markInvoicePaid(); break;
                case 3: showInvoices(); break;
                case 0: back = true; break;
                default: break;
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

void CliConsoleAdapter::notificationMenu() {
    bool back = false;
    while (!back) {
        std::cout << "\n--- NOTIFICACIONES ---\n";
        std::cout << "1) Notificar un alquiler por vencimiento\n";
        std::cout << "2) Notificar todos los alquileres por vencer\n";
        std::cout << "0) Volver\n";
        const int option = readInt("Opcion: ", 0, 2);
        try {
            switch (option) {
                case 1: notifyOneOrder(); break;
                case 2: notifyAllExpiringOrders(); break;
                case 0: back = true; break;
                default: break;
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

void CliConsoleAdapter::createClient() {
    ClientDTO dto;
    dto.businessName = readLine("Razon social: ");
    std::string taxId = readLine("CUIT/DNI: ");
    std::string email = readLine("Email: ");
    std::string phone = readLine("Telefono: ");
    dto.contact = ContactInfo(taxId, email, phone);
    const std::string id = clientUseCases_->registerClient(dto);
    std::cout << "Cliente registrado con id " << id << '\n';
}

void CliConsoleAdapter::updateClient() {
    showClients(false);
    const std::string id = readLine("Id del cliente a actualizar: ");
    const Client current = clientUseCases_->getClient(id);
    std::cout << "Actual: " << current.getBusinessName() << '\n';
    ClientDTO dto;
    dto.businessName = readLine("Nueva razon social (Enter conserva): ");
    if (dto.businessName.empty()) {
        dto.businessName = current.getBusinessName();
    }
    std::string taxId = readLine("Nuevo CUIT/DNI (Enter conserva): ");
    if (taxId.empty()) {
        taxId = current.getContact().getTaxId();
    }
    std::string email = readLine("Nuevo email (Enter conserva): ");
    if (email.empty()) {
        email = current.getContact().getEmail();
    }
    std::string phone = readLine("Nuevo telefono (Enter conserva): ");
    if (phone.empty()) {
        phone = current.getContact().getPhone();
    }
    dto.contact = ContactInfo(taxId, email, phone);
    clientUseCases_->updateClient(id, dto);
    std::cout << "Cliente actualizado.\n";
}

void CliConsoleAdapter::deactivateClient() {
    showClients(true);
    const std::string id = readLine("Id del cliente a dar de baja: ");
    clientUseCases_->deactivateClient(id);
    std::cout << "Cliente dado de baja.\n";
}

void CliConsoleAdapter::createProductModel() {
    ProductDTO dto;
    dto.name = readLine("Nombre del modelo: ");
    dto.hourlyRate = Money::fromAmount(readDouble("Tarifa por hora: ", 0.0));
    dto.dailyRate = Money::fromAmount(readDouble("Tarifa por dia: ", 0.0));
    dto.tankCapacityLiters = readInt("Capacidad del tanque (litros): ", 1, 100000);
    dto.hasSink = readYesNo("Tiene lavamanos? (s/n): ");
    dto.disabilityAccessible = readYesNo("Es accesible para discapacidad? (s/n): ");
    dto.initialStock = readInt("Stock inicial: ", 0, 100000);
    const std::string id = catalogUseCases_->createProductModel(dto);
    std::cout << "Modelo creado con id " << id << '\n';
}

void CliConsoleAdapter::createCleaningService() {
    CleaningServiceDTO dto;
    dto.name = readLine("Nombre del servicio de limpieza: ");
    dto.baseFee = Money::fromAmount(readDouble("Tarifa base: ", 0.0));
    dto.defaultVisitsPerWeek = readInt("Visitas por semana: ", 0, 100);
    dto.pricePerUnitVisit = Money::fromAmount(readDouble("Precio por unidad y visita: ", 0.0));
    const std::string id = catalogUseCases_->createCleaningService(dto);
    std::cout << "Servicio de limpieza creado con id " << id << '\n';
}

void CliConsoleAdapter::createTransportService() {
    TransportServiceDTO dto;
    dto.name = readLine("Nombre del servicio de traslado: ");
    dto.baseFee = Money::fromAmount(readDouble("Tarifa base: ", 0.0));
    dto.ratePerKm = Money::fromAmount(readDouble("Tarifa por km: ", 0.0));
    dto.minimumTripFee = Money::fromAmount(readDouble("Minimo por viaje: ", 0.0));
    const std::string id = catalogUseCases_->createTransportService(dto);
    std::cout << "Servicio de traslado creado con id " << id << '\n';
}

void CliConsoleAdapter::deactivateCatalogItem() {
    showCatalog();
    const std::string id = readLine("Id del item a dar de baja: ");
    catalogUseCases_->deactivateCatalogItem(id);
    std::cout << "Item dado de baja.\n";
}

void CliConsoleAdapter::createOrder() {
    showClients(true);
    CreateOrderDTO dto;
    dto.clientId = readLine("Id del cliente: ");
    const std::string street = readLine("Calle y numero de la obra: ");
    const std::string city = readLine("Ciudad: ");
    const std::string sitePhone = readLine("Telefono de contacto en obra: ");
    const std::string notes = readLine("Notas (opcional): ");
    dto.deliveryAddress = Address(street, city, sitePhone, notes);

    const time_t defaultStart = std::time(nullptr) + 86400;
    dto.startDateTime = readDateTime("Inicio del alquiler", defaultStart);
    const time_t defaultEnd = dto.startDateTime + 2 * 86400;
    dto.endDateTime = readDateTime("Fin del alquiler", defaultEnd);

    showToiletModels();
    while (readYesNo("Agregar un modelo de bano? (s/n): ")) {
        ToiletRentalRequest request;
        request.modelId = readLine("Id del modelo: ");
        request.quantity = readInt("Cantidad: ", 1, 1000);
        dto.toilets.push_back(request);
    }

    showCleaningServices();
    while (readYesNo("Agregar un servicio de limpieza? (s/n): ")) {
        CleaningRequest request;
        request.serviceId = readLine("Id del servicio: ");
        request.unitCount = readInt("Cantidad de unidades a limpiar: ", 1, 1000);
        request.visitsCount = readInt("Cantidad de visitas: ", 1, 1000);
        dto.cleanings.push_back(request);
    }

    showTransportServices();
    while (readYesNo("Agregar un servicio de traslado? (s/n): ")) {
        TransportRequest request;
        request.serviceId = readLine("Id del servicio: ");
        request.distanceKm = readDouble("Distancia en km: ", 0.0);
        request.tripsCount = readInt("Cantidad de viajes: ", 1, 1000);
        dto.transports.push_back(request);
    }

    const std::string orderId = orderUseCases_->createOrder(dto);
    const RentalOrder order = orderUseCases_->getOrder(orderId);
    std::cout << "Alquiler creado con id " << orderId
              << " por un total de " << order.calculateTotal().format() << '\n';

    if (readYesNo("Emitir factura total ahora? (s/n): ")) {
        const Invoice invoice = billingUseCases_->issueFullInvoice(orderId);
        std::cout << "Factura " << invoice.getInvoiceNumber()
                  << " por " << invoice.getTotalAmount().format() << '\n';
        if (readYesNo("Marcar factura como pagada? (s/n): ")) {
            billingUseCases_->markInvoicePaid(invoice.getInvoiceNumber());
            std::cout << "Pago registrado. Alquiler confirmado.\n";
        }
    }
}

void CliConsoleAdapter::updateMovementStatus() {
    showOrders();
    const std::string orderId = readLine("Id del alquiler: ");
    const RentalOrder order = orderUseCases_->getOrder(orderId);
    std::cout << "Movimientos del alquiler:\n";
    for (const auto& movement : order.getMovements()) {
        std::cout << "  " << movement.getId() << " | " << toString(movement.getType())
                  << " | " << toString(movement.getStatus())
                  << " | programado: " << formatTime(movement.getScheduledAt()) << '\n';
    }
    const std::string movementId = readLine("Id del movimiento: ");
    std::cout << "Nuevo estado:\n";
    std::cout << "  1) PENDIENTE\n";
    std::cout << "  2) EN CURSO\n";
    std::cout << "  3) COMPLETADO\n";
    const int statusOption = readInt("Opcion: ", 1, 3);
    MovementStatus status = MovementStatus::PENDING;
    if (statusOption == 2) {
        status = MovementStatus::IN_PROGRESS;
    } else if (statusOption == 3) {
        status = MovementStatus::COMPLETED;
    }
    orderUseCases_->updateMovementStatus(orderId, movementId, status);
    std::cout << "Estado del movimiento actualizado.\n";
}

void CliConsoleAdapter::issueInvoice() {
    showOrders();
    const std::string orderId = readLine("Id del alquiler a facturar: ");
    const Invoice invoice = billingUseCases_->issueFullInvoice(orderId);
    std::cout << "Factura " << invoice.getInvoiceNumber()
              << " | cliente: " << invoice.getClientNameSnapshot()
              << " | total: " << invoice.getTotalAmount().format()
              << " | estado: " << toString(invoice.getStatus()) << '\n';
}

void CliConsoleAdapter::markInvoicePaid() {
    showInvoices();
    const std::string number = readLine("Numero de factura a marcar pagada: ");
    billingUseCases_->markInvoicePaid(number);
    std::cout << "Factura marcada como pagada.\n";
}

void CliConsoleAdapter::notifyOneOrder() {
    showOrders();
    const std::string orderId = readLine("Id del alquiler a notificar: ");
    const std::string channel = chooseChannel();
    const bool sent = orderUseCases_->sendExpirationMessage(orderId, channel, std::time(nullptr));
    if (!sent) {
        std::cout << "No corresponde notificar: el alquiler no esta confirmado/en curso "
                     "o no vence dentro de las proximas 24 horas.\n";
    }
}

void CliConsoleAdapter::notifyAllExpiringOrders() {
    const std::string channel = chooseChannel();
    const int sent = orderUseCases_->notifyExpiringOrders(std::time(nullptr), channel);
    std::cout << "Notificaciones enviadas: " << sent << '\n';
}

void CliConsoleAdapter::showClients(bool onlyActive) const {
    const std::vector<Client> clients = onlyActive
        ? clientUseCases_->listActiveClients()
        : clientUseCases_->listAllClients();
    if (clients.empty()) {
        std::cout << "No hay clientes para mostrar.\n";
        return;
    }
    for (const auto& client : clients) {
        std::cout << client.getId() << " | " << client.getBusinessName()
                  << " | CUIT/DNI: " << client.getContact().getTaxId()
                  << " | email: " << client.getContact().getEmail()
                  << " | tel: " << client.getContact().getPhone()
                  << " | " << (client.isActive() ? "ACTIVO" : "BAJA") << '\n';
    }
}

void CliConsoleAdapter::showCatalog() const {
    const auto items = catalogUseCases_->listAllCatalogItems();
    if (items.empty()) {
        std::cout << "El catalogo esta vacio.\n";
        return;
    }
    for (const auto& item : items) {
        std::cout << item->getId() << " | ";
        if (auto model = std::dynamic_pointer_cast<ChemicalToiletModel>(item)) {
            std::cout << "BANO | " << model->getDescription();
        } else if (auto cleaning = std::dynamic_pointer_cast<CleaningService>(item)) {
            std::cout << "LIMPIEZA | " << cleaning->getDescription();
        } else if (auto transport = std::dynamic_pointer_cast<TransportService>(item)) {
            std::cout << "TRASLADO | " << transport->getDescription();
        } else {
            std::cout << "ITEM | " << item->getDescription();
        }
        std::cout << " | " << (item->isActive() ? "ACTIVO" : "BAJA") << '\n';
    }
}

void CliConsoleAdapter::showToiletModels() const {
    std::cout << "Modelos de banos disponibles:\n";
    for (const auto& item : catalogUseCases_->listActiveCatalogItems()) {
        if (auto model = std::dynamic_pointer_cast<ChemicalToiletModel>(item)) {
            std::cout << "  " << model->getId() << " | " << model->getDescription()
                      << " | hora: " << model->getHourlyRate().format()
                      << " | dia: " << model->getDailyRate().format() << '\n';
        }
    }
}

void CliConsoleAdapter::showCleaningServices() const {
    std::cout << "Servicios de limpieza disponibles:\n";
    for (const auto& item : catalogUseCases_->listActiveCatalogItems()) {
        if (auto service = std::dynamic_pointer_cast<CleaningService>(item)) {
            std::cout << "  " << service->getId() << " | " << service->getDescription() << '\n';
        }
    }
}

void CliConsoleAdapter::showTransportServices() const {
    std::cout << "Servicios de traslado disponibles:\n";
    for (const auto& item : catalogUseCases_->listActiveCatalogItems()) {
        if (auto service = std::dynamic_pointer_cast<TransportService>(item)) {
            std::cout << "  " << service->getId() << " | " << service->getDescription() << '\n';
        }
    }
}

void CliConsoleAdapter::showOrders() const {
    const auto orders = orderUseCases_->listOrders();
    if (orders.empty()) {
        std::cout << "No hay alquileres registrados.\n";
        return;
    }
    for (const auto& order : orders) {
        printOrder(order);
    }
}

void CliConsoleAdapter::printOrder(const RentalOrder& order) const {
    std::cout << "\n" << order.getId()
              << " | Cliente: " << clientName(order.getClientId())
              << " | " << order.getRentalPeriod().toString()
              << " | Estado: " << toString(order.getStatus())
              << " | Total: " << order.calculateTotal().format()
              << " | Pagado: " << order.getPaidAmount().format() << '\n';
    std::cout << "  Direccion: " << order.getDeliveryAddress().toString() << '\n';
    try {
        const Client client = clientUseCases_->getClient(order.getClientId());
        std::cout << "  Contacto: " << client.getContact().getEmail()
                  << " | " << client.getContact().getPhone() << '\n';
    } catch (const std::exception&) {
    }
    for (const auto& line : order.getLines()) {
        std::cout << "  - " << line.getDescription()
                  << " | cantidad: " << line.getQuantity()
                  << " | subtotal: " << line.getSubtotal().format() << '\n';
    }
    for (const auto& movement : order.getMovements()) {
        std::cout << "  * " << movement.getId() << " | " << toString(movement.getType())
                  << " | " << toString(movement.getStatus())
                  << " | programado: " << formatTime(movement.getScheduledAt()) << '\n';
    }
}

void CliConsoleAdapter::showInvoices() const {
    const auto invoices = billingUseCases_->listInvoices();
    if (invoices.empty()) {
        std::cout << "No hay facturas emitidas.\n";
        return;
    }
    for (const auto& invoice : invoices) {
        std::cout << invoice.getInvoiceNumber()
                  << " | orden: " << invoice.getOrderId()
                  << " | cliente: " << invoice.getClientNameSnapshot()
                  << " | emitida: " << formatTime(invoice.getIssuedAt())
                  << " | total: " << invoice.getTotalAmount().format()
                  << " | estado: " << toString(invoice.getStatus()) << '\n';
    }
}

std::string CliConsoleAdapter::clientName(const std::string& clientId) const {
    try {
        return clientUseCases_->getClient(clientId).getBusinessName();
    } catch (const std::exception&) {
        return "cliente no encontrado";
    }
}

std::string CliConsoleAdapter::trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::string CliConsoleAdapter::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string text;
    std::getline(std::cin, text);
    return trim(text);
}

int CliConsoleAdapter::readInt(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        const std::string text = readLine(prompt);
        try {
            std::size_t consumed = 0;
            const int value = std::stoi(text, &consumed);
            if (consumed != text.size()) {
                throw std::invalid_argument("texto invalido");
            }
            if (value < minimum || value > maximum) {
                throw std::out_of_range("fuera de rango");
            }
            return value;
        } catch (const std::exception&) {
            std::cout << "Ingrese un numero entre " << minimum << " y " << maximum << ".\n";
        }
    }
}

double CliConsoleAdapter::readDouble(const std::string& prompt, double minimum) {
    while (true) {
        const std::string text = readLine(prompt);
        try {
            std::size_t consumed = 0;
            const double value = std::stod(text, &consumed);
            if (consumed != text.size()) {
                throw std::invalid_argument("texto invalido");
            }
            if (value < minimum) {
                throw std::out_of_range("fuera de rango");
            }
            return value;
        } catch (const std::exception&) {
            std::cout << "Ingrese un numero mayor o igual a " << minimum << ".\n";
        }
    }
}

bool CliConsoleAdapter::readYesNo(const std::string& prompt) {
    while (true) {
        const std::string text = readLine(prompt);
        if (text == "s" || text == "S" || text == "si" || text == "SI" || text == "Si") {
            return true;
        }
        if (text == "n" || text == "N" || text == "no" || text == "NO" || text == "No") {
            return false;
        }
        std::cout << "Responda s o n.\n";
    }
}

time_t CliConsoleAdapter::parseDateTime(const std::string& text) {
    std::tm timeInfo{};
    std::istringstream input(text);
    input >> std::get_time(&timeInfo, "%Y-%m-%d %H:%M");
    if (input.fail()) {
        timeInfo = {};
        std::istringstream dateOnly(text);
        dateOnly >> std::get_time(&timeInfo, "%Y-%m-%d");
        if (dateOnly.fail()) {
            throw std::runtime_error("Formato de fecha invalido. Use YYYY-MM-DD o YYYY-MM-DD HH:MM");
        }
        timeInfo.tm_hour = 12;
        timeInfo.tm_min = 0;
    }
    timeInfo.tm_isdst = -1;
    const time_t result = std::mktime(&timeInfo);
    if (result == static_cast<time_t>(-1)) {
        throw std::runtime_error("Fecha invalida");
    }
    return result;
}

time_t CliConsoleAdapter::readDateTime(const std::string& prompt, time_t defaultValue) {
    while (true) {
        const std::string text = readLine(prompt + " (YYYY-MM-DD HH:MM, Enter = "
                                          + formatTime(defaultValue) + "): ");
        if (text.empty()) {
            return defaultValue;
        }
        try {
            return parseDateTime(text);
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

std::string CliConsoleAdapter::formatTime(time_t moment) {
    std::tm timeInfo{};
    localtime_r(&moment, &timeInfo);
    std::ostringstream output;
    output << std::put_time(&timeInfo, "%Y-%m-%d %H:%M");
    return output.str();
}

std::string CliConsoleAdapter::chooseChannel() {
    std::cout << "Canal de mensajeria:\n";
    std::cout << "  1) WhatsApp\n";
    std::cout << "  2) Instagram\n";
    std::cout << "  3) Facebook\n";
    const int option = readInt("Opcion: ", 1, 3);
    if (option == 1) {
        return "WhatsApp";
    }
    if (option == 2) {
        return "Instagram";
    }
    return "Facebook";
}
