#include "infrastructure/adapters/in/cli/CliConsoleAdapter.hpp"
#include "infrastructure/config/AppConfig.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        auto app = AppConfig::bootstrap();
        CliConsoleAdapter cli(app->getClientUseCases(),
                              app->getCatalogUseCases(),
                              app->getRentalOrderUseCases(),
                              app->getBillingUseCases());
        cli.runMenu();
    } catch (const std::exception& error) {
        std::cerr << "Error fatal: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
