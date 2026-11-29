#pragma once

#include "domain/catalog/Service.hpp"

#include <string>

class TransportService : public Service {
public:
    TransportService(std::string id,
                     std::string name,
                     Money baseFee,
                     Money ratePerKm,
                     Money minimumTripFee);

    void updateTariff(Money ratePerKm, Money minimumTripFee);

    Money calculateTransportCost(double distanceKm, int tripsCount) const;

    const Money& getRatePerKm() const;

    const Money& getMinimumTripFee() const;

    std::string getDescription() const override;

    std::string getServiceCategory() const override;

private:
    Money ratePerKm_;
    Money minimumTripFee_;
};
