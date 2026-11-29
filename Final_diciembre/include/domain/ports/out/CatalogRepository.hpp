#pragma once

#include "domain/catalog/CatalogItem.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

class CatalogRepository {
public:
    virtual ~CatalogRepository() = default;

    virtual void create(std::shared_ptr<CatalogItem> item) = 0;

    virtual void update(const std::shared_ptr<CatalogItem>& item) = 0;

    virtual std::optional<std::shared_ptr<CatalogItem>> findById(const std::string& id) const = 0;

    virtual std::vector<std::shared_ptr<CatalogItem>> findAllActive() const = 0;

    virtual std::vector<std::shared_ptr<CatalogItem>> findAll() const = 0;

    virtual void softDelete(const std::string& id) = 0;
};
