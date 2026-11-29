#pragma once

#include "domain/events/DomainEvent.hpp"
#include "domain/events/DomainEventObserver.hpp"

#include <memory>
#include <vector>

class EventDispatcher {
public:
    void subscribe(std::shared_ptr<DomainEventObserver> observer);

    void publish(const DomainEvent& event) const;

private:
    std::vector<std::shared_ptr<DomainEventObserver>> observers_;
};
