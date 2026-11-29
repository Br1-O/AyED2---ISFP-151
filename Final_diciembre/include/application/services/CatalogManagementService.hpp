#pragma once

#include "application/ports/in/ICatalogUseCases.hpp"
#include "domain/ports/out/CatalogRepository.hpp"

#include <memory>
#include <string>
#include <vector>

class CatalogManagementService : public ICatalogUseCases {
public:
    explicit CatalogManagementService(std::shared_ptr<CatalogRepository> catalogRepository);

    std::string createProductModel(const ProductDTO& dto) override;

    std::string createCleaningService(const CleaningServiceDTO& dto) override;

    std::string createTransportService(const TransportServiceDTO& dto) override;

    void updateCatalogItem(const std::string& id, const CatalogDTO& dto) override;

    void deactivateCatalogItem(const std::string& id) override;

    std::shared_ptr<CatalogItem> getCatalogItem(const std::string& id) const override;

    std::vector<std::shared_ptr<CatalogItem>> listActiveCatalogItems() const override;

    std::vector<std::shared_ptr<CatalogItem>> listAllCatalogItems() const override;

private:
    std::shared_ptr<CatalogRepository> catalogRepository_;
};
