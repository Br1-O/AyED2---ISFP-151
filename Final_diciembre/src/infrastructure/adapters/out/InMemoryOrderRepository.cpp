#include "infrastructure/adapters/out/InMemoryOrderRepository.hpp"

#include <optional>
#include <stdexcept>
#include <vector>

void InMemoryOrderRepository::create(const RentalOrder& order) {
    if (storage_.find(order.getId()) != storage_.end()) {
        throw std::runtime_error("Ya existe un alquiler con el id " + order.getId());
    }
    storage_.emplace(order.getId(), order);
}

void InMemoryOrderRepository::update(const RentalOrder& order) {
    auto iterator = storage_.find(order.getId());
    if (iterator == storage_.end()) {
        throw std::runtime_error("No existe el alquiler con el id " + order.getId());
    }
    iterator->second = order;
}

std::optional<RentalOrder> InMemoryOrderRepository::findById(const std::string& id) const {
    auto iterator = storage_.find(id);
    if (iterator == storage_.end()) {
        return std::nullopt;
    }
    return iterator->second;
}

std::vector<RentalOrder> InMemoryOrderRepository::findByClientId(const std::string& clientId) const {
    std::vector<RentalOrder> result;
    for (const auto& entry : storage_) {
        if (entry.second.getClientId() == clientId) {
            result.push_back(entry.second);
        }
    }
    return result;
}

std::vector<RentalOrder> InMemoryOrderRepository::findAll() const {
    std::vector<RentalOrder> result;
    for (const auto& entry : storage_) {
        result.push_back(entry.second);
    }
    return result;
}
