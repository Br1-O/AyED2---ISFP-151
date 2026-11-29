#pragma once

#include "domain/entities/RentalOrder.hpp"

#include <optional>
#include <string>
#include <vector>

class OrderRepository {
public:
    virtual ~OrderRepository() = default;

    virtual void create(const RentalOrder& order) = 0;

    virtual void update(const RentalOrder& order) = 0;

    virtual std::optional<RentalOrder> findById(const std::string& id) const = 0;

    virtual std::vector<RentalOrder> findByClientId(const std::string& clientId) const = 0;

    virtual std::vector<RentalOrder> findAll() const = 0;
};
