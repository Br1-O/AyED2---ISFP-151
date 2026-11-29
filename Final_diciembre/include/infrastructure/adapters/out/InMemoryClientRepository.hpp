#pragma once

#include "domain/ports/out/ClientRepository.hpp"

#include <map>
#include <string>

class InMemoryClientRepository : public ClientRepository {
public:
    void create(const Client& client) override;

    void update(const Client& client) override;

    std::optional<Client> findById(const std::string& id) const override;

    std::vector<Client> findAllActive() const override;

    std::vector<Client> findAll() const override;

    void softDelete(const std::string& id) override;

private:
    std::map<std::string, Client> storage_;
};
