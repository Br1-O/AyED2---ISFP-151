#include "infrastructure/adapters/out/InMemoryClientRepository.hpp"

#include <optional>
#include <stdexcept>
#include <vector>

void InMemoryClientRepository::create(const Client& client) {
    if (storage_.find(client.getId()) != storage_.end()) {
        throw std::runtime_error("Ya existe un cliente con el id " + client.getId());
    }
    storage_.emplace(client.getId(), client);
}

void InMemoryClientRepository::update(const Client& client) {
    auto iterator = storage_.find(client.getId());
    if (iterator == storage_.end()) {
        throw std::runtime_error("No existe el cliente con el id " + client.getId());
    }
    iterator->second = client;
}

std::optional<Client> InMemoryClientRepository::findById(const std::string& id) const {
    auto iterator = storage_.find(id);
    if (iterator == storage_.end()) {
        return std::nullopt;
    }
    return iterator->second;
}

std::vector<Client> InMemoryClientRepository::findAllActive() const {
    std::vector<Client> result;
    for (const auto& entry : storage_) {
        if (entry.second.isActive()) {
            result.push_back(entry.second);
        }
    }
    return result;
}

std::vector<Client> InMemoryClientRepository::findAll() const {
    std::vector<Client> result;
    for (const auto& entry : storage_) {
        result.push_back(entry.second);
    }
    return result;
}

void InMemoryClientRepository::softDelete(const std::string& id) {
    auto iterator = storage_.find(id);
    if (iterator == storage_.end()) {
        throw std::runtime_error("No existe el cliente con el id " + id);
    }
    iterator->second.deactivate();
}
