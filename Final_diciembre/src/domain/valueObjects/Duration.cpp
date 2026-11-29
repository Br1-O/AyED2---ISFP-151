#include "domain/valueObjects/Duration.hpp"

#include <stdexcept>

namespace {

constexpr int64_t SECONDS_PER_HOUR = 3600;
constexpr int64_t SECONDS_PER_DAY = 86400;

int64_t ceilDiv(int64_t value, int64_t divisor) {
    if (value <= 0) {
        return 0;
    }
    return (value + divisor - 1) / divisor;
}

}

Duration::Duration(int64_t totalHours) : totalSeconds_(0) {
    if (totalHours < 0) {
        throw std::invalid_argument("La duracion no puede ser negativa");
    }
    totalSeconds_ = totalHours * SECONDS_PER_HOUR;
}

Duration Duration::fromHours(int64_t hours) {
    return Duration(hours);
}

Duration Duration::fromDays(int days) {
    if (days < 0) {
        throw std::invalid_argument("La cantidad de dias no puede ser negativa");
    }
    return Duration::fromSeconds(static_cast<int64_t>(days) * SECONDS_PER_DAY);
}

Duration Duration::fromSeconds(int64_t seconds) {
    if (seconds < 0) {
        throw std::invalid_argument("La duracion no puede ser negativa");
    }
    Duration duration;
    duration.totalSeconds_ = seconds;
    return duration;
}

int64_t Duration::getSeconds() const {
    return totalSeconds_;
}

int64_t Duration::getHours() const {
    return ceilDiv(totalSeconds_, SECONDS_PER_HOUR);
}

int Duration::getBillingDays() const {
    return static_cast<int>(ceilDiv(totalSeconds_, SECONDS_PER_DAY));
}

bool Duration::isHourlyEvent() const {
    return totalSeconds_ > 0 && totalSeconds_ < SECONDS_PER_DAY;
}
