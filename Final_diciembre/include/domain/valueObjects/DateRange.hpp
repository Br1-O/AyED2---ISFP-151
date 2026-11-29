#pragma once

#include "domain/valueObjects/Duration.hpp"

#include <ctime>
#include <string>

class DateRange {
public:
    DateRange(time_t startDateTime, time_t endDateTime);

    time_t getStartDateTime() const;

    time_t getEndDateTime() const;

    Duration getDuration() const;

    bool overlapsWith(const DateRange& other) const;

    bool contains(time_t moment) const;

    bool isWithinHoursBeforeEnd(time_t now, int hours) const;

    std::string toString() const;

    std::string endToString() const;

private:
    time_t startDateTime_;
    time_t endDateTime_;
};
