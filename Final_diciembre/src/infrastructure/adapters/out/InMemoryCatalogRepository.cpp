#include "infrastructure/adapters/out/InMemoryCatalogRepository.hpp"

#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

void InMemoryCatalogRepository::create(std::shared_ptr<CatalogItem> item) {
    if (!item) {
        throw std::invalid_argument("El item de catalogo no puede ser nulo");
    }
    if (storage_.find(item->getId()) != storage_.end()) {
        throw std::runtime_error("Ya existe un item de catalogo con el id " + item->getId());
    }
    storage_.emplace(item->getId(), std::move(item));
}

void InMemoryCatalogRepository::update(const std::shared_ptr<CatalogItem>& item) {
    if (!item) {
        throw std::invalid_argument("El item de catalogo no puede ser nulo");
    }
    auto iterator = storage_.find(item->getId());
    if (iterator == storage_.end()) {
        throw std::runtime_error("No existe el item de catalogo con el id " + item->getId());
    }
    iterator->second = item;
}

std::optional<std::shared_ptr<CatalogItem>> InMemoryCatalogRepository::findById(const std::string& id) const {
    auto iterator = storage_.find(id);
    if (iterator == storage_.end()) {
        return std::nullopt;
    }
    return iterator->second;
}

std::vector<std::shared_ptr<CatalogItem>> InMemoryCatalogRepository::findAllActive() const {
    std::vector<std::shared_ptr<CatalogItem>> result;
    for (const auto& entry : storage_) {
        if (entry.second && entry.second->isActive()) {
            result.push_back(entry.second);
        }
    }
    return result;
}

std::vector<std::shared_ptr<CatalogItem>> InMemoryCatalogRepository::findAll() const {
    std::vector<std::shared_ptr<CatalogItem>> result;
    for (const auto& entry : storage_) {
        result.push_back(entry.second);
    }
    return result;
}

void InMemoryCatalogRepository::softDelete(const std::string& id) {
    auto iterator = storage_.find(id);
    if (iterator == storage_.end()) {
        throw std::runtime_error("No existe el item de catalogo con el id " + id);
    }
    iterator->second->deactivate();
}
