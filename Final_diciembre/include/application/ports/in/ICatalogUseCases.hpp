#pragma once

#include "application/ports/in/DTOs.hpp"
#include "domain/catalog/CatalogItem.hpp"

#include <memory>
#include <string>
#include <vector>

class ICatalogUseCases {
public:
    virtual ~ICatalogUseCases() = default;

    virtual std::string createProductModel(const ProductDTO& dto) = 0;

    virtual std::string createCleaningService(const CleaningServiceDTO& dto) = 0;

    virtual std::string createTransportService(const TransportServiceDTO& dto) = 0;

    virtual void updateCatalogItem(const std::string& id, const CatalogDTO& dto) = 0;

    virtual void deactivateCatalogItem(const std::string& id) = 0;

    virtual std::shared_ptr<CatalogItem> getCatalogItem(const std::string& id) const = 0;

    virtual std::vector<std::shared_ptr<CatalogItem>> listActiveCatalogItems() const = 0;

    virtual std::vector<std::shared_ptr<CatalogItem>> listAllCatalogItems() const = 0;
};
