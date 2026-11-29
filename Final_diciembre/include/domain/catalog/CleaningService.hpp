#pragma once

#include "domain/catalog/Service.hpp"

#include <string>

class CleaningService : public Service {
public:
    CleaningService(std::string id,
                    std::string name,
                    Money baseFee,
                    int defaultVisitsPerWeek,
                    Money pricePerUnitVisit);

    void updateTariff(int visitsPerWeek, Money pricePerUnitVisit);

    Money calculateCleaningCost(int unitCount, int scheduledVisits) const;

    int getDefaultVisitsPerWeek() const;

    const Money& getPricePerUnitVisit() const;

    std::string getDescription() const override;

    std::string getServiceCategory() const override;

private:
    int defaultVisitsPerWeek_;
    Money pricePerUnitVisit_;
};
