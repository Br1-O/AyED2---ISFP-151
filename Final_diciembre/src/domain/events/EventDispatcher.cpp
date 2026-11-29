#include "domain/events/EventDispatcher.hpp"

#include <utility>

void EventDispatcher::subscribe(std::shared_ptr<DomainEventObserver> observer) {
    if (observer) {
        observers_.push_back(std::move(observer));
    }
}

void EventDispatcher::publish(const DomainEvent& event) const {
    for (const auto& observer : observers_) {
        if (observer) {
            observer->onEvent(event);
        }
    }
}
