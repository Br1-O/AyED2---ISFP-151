#pragma once

#include "domain/catalog/RentableProduct.hpp"

#include <string>

class ChemicalToiletModel : public RentableProduct {
public:
    ChemicalToiletModel(std::string id,
                        std::string name,
                        Money hourlyRate,
                        Money dailyRate,
                        int tankCapacityLiters,
                        bool hasSink,
                        bool disabilityAccessible,
                        int availableStockCount);

    void reserveStock(int quantity);

    void releaseStock(int quantity);

    int getTankCapacityLiters() const;

    bool hasSink() const;

    bool isDisabilityAccessible() const;

    int getAvailableStockCount() const;

    std::string getDescription() const override;

private:
    int tankCapacityLiters_;
    bool hasSink_;
    bool disabilityAccessible_;
    int availableStockCount_;
};
