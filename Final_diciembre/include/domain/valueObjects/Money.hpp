#pragma once

#include <cstdint>
#include <string>

class Money {
public:
    Money();

    explicit Money(int64_t cents, std::string currency = "ARS");

    static Money fromCents(int64_t cents, const std::string& currency = "ARS");

    static Money fromAmount(double amount, const std::string& currency = "ARS");

    int64_t getAmountInCents() const;

    const std::string& getCurrency() const;

    Money add(const Money& other) const;

    Money subtract(const Money& other) const;

    Money multiply(double factor) const;

    Money multiply(int64_t factor) const;

    bool isZero() const;

    bool isNegative() const;

    std::string format() const;

    bool operator==(const Money& other) const;

    bool operator!=(const Money& other) const;

private:
    void ensureSameCurrency(const Money& other) const;

    int64_t amountInCents_;
    std::string currency_;
};
