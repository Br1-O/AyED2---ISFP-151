#include "domain/valueObjects/Money.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

Money::Money() : amountInCents_(0), currency_("ARS") {}

Money::Money(int64_t cents, std::string currency)
    : amountInCents_(cents), currency_(std::move(currency)) {
    if (currency_.empty()) {
        throw std::invalid_argument("La moneda no puede estar vacia");
    }
}

Money Money::fromCents(int64_t cents, const std::string& currency) {
    return Money(cents, currency);
}

Money Money::fromAmount(double amount, const std::string& currency) {
    return Money(static_cast<int64_t>(std::llround(amount * 100.0)), currency);
}

int64_t Money::getAmountInCents() const {
    return amountInCents_;
}

const std::string& Money::getCurrency() const {
    return currency_;
}

Money Money::add(const Money& other) const {
    ensureSameCurrency(other);
    return Money(amountInCents_ + other.amountInCents_, currency_);
}

Money Money::subtract(const Money& other) const {
    ensureSameCurrency(other);
    return Money(amountInCents_ - other.amountInCents_, currency_);
}

Money Money::multiply(double factor) const {
    return Money(static_cast<int64_t>(std::llround(static_cast<double>(amountInCents_) * factor)), currency_);
}

Money Money::multiply(int64_t factor) const {
    return Money(amountInCents_ * factor, currency_);
}

bool Money::isZero() const {
    return amountInCents_ == 0;
}

bool Money::isNegative() const {
    return amountInCents_ < 0;
}

std::string Money::format() const {
    std::ostringstream output;
    output << currency_ << ' ' << std::fixed << std::setprecision(2)
           << (static_cast<double>(amountInCents_) / 100.0);
    return output.str();
}

bool Money::operator==(const Money& other) const {
    return amountInCents_ == other.amountInCents_ && currency_ == other.currency_;
}

bool Money::operator!=(const Money& other) const {
    return !(*this == other);
}

void Money::ensureSameCurrency(const Money& other) const {
    if (currency_ != other.currency_) {
        throw std::invalid_argument("No se pueden operar montos de monedas distintas");
    }
}
