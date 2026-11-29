#pragma once

#include "domain/ports/out/CatalogRepository.hpp"

#include <map>
#include <memory>
#include <string>

class InMemoryCatalogRepository : public CatalogRepository {
public:
    void create(std::shared_ptr<CatalogItem> item) override;

    void update(const std::shared_ptr<CatalogItem>& item) override;

    std::optional<std::shared_ptr<CatalogItem>> findById(const std::string& id) const override;

    std::vector<std::shared_ptr<CatalogItem>> findAllActive() const override;

    std::vector<std::shared_ptr<CatalogItem>> findAll() const override;

    void softDelete(const std::string& id) override;

private:
    std::map<std::string, std::shared_ptr<CatalogItem>> storage_;
};
