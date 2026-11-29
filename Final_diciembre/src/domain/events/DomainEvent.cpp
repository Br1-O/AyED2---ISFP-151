#include "domain/events/DomainEvent.hpp"

#include "domain/valueObjects/IdGenerator.hpp"

DomainEvent::DomainEvent() : eventId_(nextId("EVT")), occurredAt_(std::time(nullptr)) {}

DomainEvent::~DomainEvent() = default;

const std::string& DomainEvent::getEventId() const {
    return eventId_;
}

time_t DomainEvent::getOccurredAt() const {
    return occurredAt_;
}
