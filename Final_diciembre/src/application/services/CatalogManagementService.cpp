#include "application/services/CatalogManagementService.hpp"

#include "domain/catalog/ChemicalToiletModel.hpp"
#include "domain/catalog/CleaningService.hpp"
#include "domain/catalog/TransportService.hpp"
#include "domain/valueObjects/IdGenerator.hpp"

#include <memory>
#include <stdexcept>
#include <utility>

CatalogManagementService::CatalogManagementService(std::shared_ptr<CatalogRepository> catalogRepository)
    : catalogRepository_(std::move(catalogRepository)) {
    if (!catalogRepository_) {
        throw std::invalid_argument("CatalogRepository no puede ser nulo");
    }
}

std::string CatalogManagementService::createProductModel(const ProductDTO& dto) {
    const std::string id = nextId("MOD");
    auto model = std::make_shared<ChemicalToiletModel>(id,
                                                      dto.name,
                                                      dto.hourlyRate,
                                                      dto.dailyRate,
                                                      dto.tankCapacityLiters,
                                                      dto.hasSink,
                                                      dto.disabilityAccessible,
                                                      dto.initialStock);
    catalogRepository_->create(model);
    return id;
}

std::string CatalogManagementService::createCleaningService(const CleaningServiceDTO& dto) {
    const std::string id = nextId("SRV");
    auto service = std::make_shared<CleaningService>(id,
                                                     dto.name,
                                                     dto.baseFee,
                                                     dto.defaultVisitsPerWeek,
                                                     dto.pricePerUnitVisit);
    catalogRepository_->create(service);
    return id;
}

std::string CatalogManagementService::createTransportService(const TransportServiceDTO& dto) {
    const std::string id = nextId("SRV");
    auto service = std::make_shared<TransportService>(id,
                                                      dto.name,
                                                      dto.baseFee,
                                                      dto.ratePerKm,
                                                      dto.minimumTripFee);
    catalogRepository_->create(service);
    return id;
}

void CatalogManagementService::updateCatalogItem(const std::string& id, const CatalogDTO& dto) {
    auto item = catalogRepository_->findById(id);
    if (!item) {
        throw std::runtime_error("No existe el item de catalogo con el id " + id);
    }
    (*item)->setName(dto.name);
    catalogRepository_->update(*item);
}

void CatalogManagementService::deactivateCatalogItem(const std::string& id) {
    catalogRepository_->softDelete(id);
}

std::shared_ptr<CatalogItem> CatalogManagementService::getCatalogItem(const std::string& id) const {
    auto item = catalogRepository_->findById(id);
    if (!item) {
        throw std::runtime_error("No existe el item de catalogo con el id " + id);
    }
    return *item;
}

std::vector<std::shared_ptr<CatalogItem>> CatalogManagementService::listActiveCatalogItems() const {
    return catalogRepository_->findAllActive();
}

std::vector<std::shared_ptr<CatalogItem>> CatalogManagementService::listAllCatalogItems() const {
    return catalogRepository_->findAll();
}
