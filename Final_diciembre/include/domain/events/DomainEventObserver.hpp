#pragma once

#include "domain/events/DomainEvent.hpp"

class DomainEventObserver {
public:
    virtual ~DomainEventObserver() = default;

    virtual void onEvent(const DomainEvent& event) = 0;
};
