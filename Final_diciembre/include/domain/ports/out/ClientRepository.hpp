#pragma once

#include "domain/entities/Client.hpp"

#include <optional>
#include <string>
#include <vector>

class ClientRepository {
public:
    virtual ~ClientRepository() = default;

    virtual void create(const Client& client) = 0;

    virtual void update(const Client& client) = 0;

    virtual std::optional<Client> findById(const std::string& id) const = 0;

    virtual std::vector<Client> findAllActive() const = 0;

    virtual std::vector<Client> findAll() const = 0;

    virtual void softDelete(const std::string& id) = 0;
};
