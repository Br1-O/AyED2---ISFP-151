#include "domain/catalog/CatalogItem.hpp"

#include <stdexcept>
#include <utility>

CatalogItem::CatalogItem(std::string id, std::string name)
    : id_(std::move(id)), name_(std::move(name)), active_(true) {
    if (id_.empty()) {
        throw std::invalid_argument("El id del item de catalogo no puede estar vacio");
    }
    if (name_.empty()) {
        throw std::invalid_argument("El nombre del item de catalogo no puede estar vacio");
    }
}

CatalogItem::~CatalogItem() = default;

const std::string& CatalogItem::getId() const {
    return id_;
}

const std::string& CatalogItem::getName() const {
    return name_;
}

void CatalogItem::setName(std::string name) {
    if (name.empty()) {
        throw std::invalid_argument("El nombre del item de catalogo no puede estar vacio");
    }
    name_ = std::move(name);
}

void CatalogItem::deactivate() {
    active_ = false;
}

bool CatalogItem::isActive() const {
    return active_;
}
