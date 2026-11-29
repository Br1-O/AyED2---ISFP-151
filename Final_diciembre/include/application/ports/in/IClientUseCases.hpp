#pragma once

#include "application/ports/in/DTOs.hpp"
#include "domain/entities/Client.hpp"

#include <string>
#include <vector>

class IClientUseCases {
public:
    virtual ~IClientUseCases() = default;

    virtual std::string registerClient(const ClientDTO& dto) = 0;

    virtual void updateClient(const std::string& id, const ClientDTO& dto) = 0;

    virtual Client getClient(const std::string& id) const = 0;

    virtual std::vector<Client> listActiveClients() const = 0;

    virtual std::vector<Client> listAllClients() const = 0;

    virtual void deactivateClient(const std::string& id) = 0;
};
