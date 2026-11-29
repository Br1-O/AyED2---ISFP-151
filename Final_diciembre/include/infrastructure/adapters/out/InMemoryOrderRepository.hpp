#pragma once

#include "domain/ports/out/OrderRepository.hpp"

#include <map>
#include <string>

class InMemoryOrderRepository : public OrderRepository {
public:
    void create(const RentalOrder& order) override;

    void update(const RentalOrder& order) override;

    std::optional<RentalOrder> findById(const std::string& id) const override;

    std::vector<RentalOrder> findByClientId(const std::string& clientId) const override;

    std::vector<RentalOrder> findAll() const override;

private:
    std::map<std::string, RentalOrder> storage_;
};
