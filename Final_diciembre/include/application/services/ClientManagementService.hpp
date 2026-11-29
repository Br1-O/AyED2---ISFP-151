#pragma once

#include "application/ports/in/IClientUseCases.hpp"
#include "domain/ports/out/ClientRepository.hpp"

#include <memory>
#include <string>
#include <vector>

class ClientManagementService : public IClientUseCases {
public:
    explicit ClientManagementService(std::shared_ptr<ClientRepository> clientRepository);

    std::string registerClient(const ClientDTO& dto) override;

    void updateClient(const std::string& id, const ClientDTO& dto) override;

    Client getClient(const std::string& id) const override;

    std::vector<Client> listActiveClients() const override;

    std::vector<Client> listAllClients() const override;

    void deactivateClient(const std::string& id) override;

private:
    std::shared_ptr<ClientRepository> clientRepository_;
};
