#pragma once

#include "application/ports/in/IBillingUseCases.hpp"
#include "application/ports/in/ICatalogUseCases.hpp"
#include "application/ports/in/IClientUseCases.hpp"
#include "application/ports/in/IRentalOrderUseCases.hpp"

#include <ctime>
#include <memory>
#include <string>

class RentalOrder;

class CliConsoleAdapter {
public:
    CliConsoleAdapter(std::shared_ptr<IClientUseCases> clientUseCases,
                      std::shared_ptr<ICatalogUseCases> catalogUseCases,
                      std::shared_ptr<IRentalOrderUseCases> orderUseCases,
                      std::shared_ptr<IBillingUseCases> billingUseCases);

    void runMenu();

private:
    void clientMenu();

    void catalogMenu();

    void orderMenu();

    void billingMenu();

    void notificationMenu();

    void createClient();

    void updateClient();

    void deactivateClient();

    void createProductModel();

    void createCleaningService();

    void createTransportService();

    void deactivateCatalogItem();

    void createOrder();

    void updateMovementStatus();

    void issueInvoice();

    void markInvoicePaid();

    void notifyOneOrder();

    void notifyAllExpiringOrders();

    void showClients(bool onlyActive) const;

    void showCatalog() const;

    void showToiletModels() const;

    void showCleaningServices() const;

    void showTransportServices() const;

    void showOrders() const;

    void printOrder(const RentalOrder& order) const;

    void showInvoices() const;

    std::string clientName(const std::string& clientId) const;

    static std::string trim(const std::string& text);

    static std::string readLine(const std::string& prompt);

    static int readInt(const std::string& prompt, int minimum, int maximum);

    static double readDouble(const std::string& prompt, double minimum);

    static bool readYesNo(const std::string& prompt);

    static time_t parseDateTime(const std::string& text);

    static time_t readDateTime(const std::string& prompt, time_t defaultValue);

    static std::string formatTime(time_t moment);

    static std::string chooseChannel();

    std::shared_ptr<IClientUseCases> clientUseCases_;
    std::shared_ptr<ICatalogUseCases> catalogUseCases_;
    std::shared_ptr<IRentalOrderUseCases> orderUseCases_;
    std::shared_ptr<IBillingUseCases> billingUseCases_;
};
