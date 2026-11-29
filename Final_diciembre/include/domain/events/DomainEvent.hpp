#pragma once

#include <ctime>
#include <string>

class DomainEvent {
public:
    DomainEvent();

    virtual ~DomainEvent();

    const std::string& getEventId() const;

    time_t getOccurredAt() const;

    virtual std::string getEventName() const = 0;

protected:
    std::string eventId_;
    time_t occurredAt_;
};
