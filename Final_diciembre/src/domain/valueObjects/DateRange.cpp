#include "domain/valueObjects/DateRange.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

DateRange::DateRange(time_t startDateTime, time_t endDateTime)
    : startDateTime_(startDateTime), endDateTime_(endDateTime) {
    if (startDateTime_ <= 0 || endDateTime_ <= 0) {
        throw std::invalid_argument("Las fechas del rango deben ser validas");
    }
    if (startDateTime_ >= endDateTime_) {
        throw std::invalid_argument("La fecha de inicio debe ser anterior a la fecha de fin");
    }
}

time_t DateRange::getStartDateTime() const {
    return startDateTime_;
}

time_t DateRange::getEndDateTime() const {
    return endDateTime_;
}

Duration DateRange::getDuration() const {
    const auto seconds = static_cast<int64_t>(endDateTime_ - startDateTime_);
    return Duration::fromSeconds(seconds);
}

bool DateRange::overlapsWith(const DateRange& other) const {
    return startDateTime_ < other.endDateTime_ && other.startDateTime_ < endDateTime_;
}

bool DateRange::contains(time_t moment) const {
    return moment >= startDateTime_ && moment <= endDateTime_;
}

bool DateRange::isWithinHoursBeforeEnd(time_t now, int hours) const {
    const time_t threshold = endDateTime_ - static_cast<time_t>(hours) * 3600;
    return now >= threshold && now <= endDateTime_;
}

std::string DateRange::toString() const {
    std::tm startTm{};
    std::tm endTm{};
    localtime_r(&startDateTime_, &startTm);
    localtime_r(&endDateTime_, &endTm);
    std::ostringstream output;
    output << std::put_time(&startTm, "%Y-%m-%d %H:%M") << " -> "
           << std::put_time(&endTm, "%Y-%m-%d %H:%M");
    return output.str();
}

std::string DateRange::endToString() const {
    std::tm endTm{};
    localtime_r(&endDateTime_, &endTm);
    std::ostringstream output;
    output << std::put_time(&endTm, "%Y-%m-%d %H:%M");
    return output.str();
}
