#include "application/services/ClientManagementService.hpp"

#include "domain/entities/Client.hpp"
#include "domain/valueObjects/IdGenerator.hpp"

#include <stdexcept>
#include <utility>

ClientManagementService::ClientManagementService(std::shared_ptr<ClientRepository> clientRepository)
    : clientRepository_(std::move(clientRepository)) {
    if (!clientRepository_) {
        throw std::invalid_argument("ClientRepository no puede ser nulo");
    }
}

std::string ClientManagementService::registerClient(const ClientDTO& dto) {
    const std::string id = nextId("CLI");
    Client client(id, dto.businessName, dto.contact);
    clientRepository_->create(client);
    return id;
}

void ClientManagementService::updateClient(const std::string& id, const ClientDTO& dto) {
    auto client = clientRepository_->findById(id);
    if (!client) {
        throw std::runtime_error("No existe el cliente con el id " + id);
    }
    client->updateInfo(dto.businessName, dto.contact);
    clientRepository_->update(*client);
}

Client ClientManagementService::getClient(const std::string& id) const {
    auto client = clientRepository_->findById(id);
    if (!client) {
        throw std::runtime_error("No existe el cliente con el id " + id);
    }
    return *client;
}

std::vector<Client> ClientManagementService::listActiveClients() const {
    return clientRepository_->findAllActive();
}

std::vector<Client> ClientManagementService::listAllClients() const {
    return clientRepository_->findAll();
}

void ClientManagementService::deactivateClient(const std::string& id) {
    clientRepository_->softDelete(id);
}
