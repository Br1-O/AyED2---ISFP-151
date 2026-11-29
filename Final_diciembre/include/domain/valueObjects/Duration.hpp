#pragma once

#include <cstdint>

class Duration {
public:
    explicit Duration(int64_t totalHours = 0);

    static Duration fromHours(int64_t hours);

    static Duration fromDays(int days);

    static Duration fromSeconds(int64_t seconds);

    int64_t getSeconds() const;

    int64_t getHours() const;

    int getBillingDays() const;

    bool isHourlyEvent() const;

private:
    int64_t totalSeconds_;
};
