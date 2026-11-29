#include "domain/catalog/ChemicalToiletModel.hpp"

#include <sstream>
#include <stdexcept>
#include <utility>

ChemicalToiletModel::ChemicalToiletModel(std::string id,
                                         std::string name,
                                         Money hourlyRate,
                                         Money dailyRate,
                                         int tankCapacityLiters,
                                         bool hasSink,
                                         bool disabilityAccessible,
                                         int availableStockCount)
    : RentableProduct(std::move(id), std::move(name), std::move(hourlyRate), std::move(dailyRate)),
      tankCapacityLiters_(tankCapacityLiters),
      hasSink_(hasSink),
      disabilityAccessible_(disabilityAccessible),
      availableStockCount_(availableStockCount) {
    if (tankCapacityLiters_ <= 0) {
        throw std::invalid_argument("La capacidad del tanque debe ser mayor a cero");
    }
    if (availableStockCount_ < 0) {
        throw std::invalid_argument("El stock no puede ser negativo");
    }
}

void ChemicalToiletModel::reserveStock(int quantity) {
    if (quantity <= 0) {
        throw std::invalid_argument("La cantidad a reservar debe ser mayor a cero");
    }
    if (quantity > availableStockCount_) {
        throw std::runtime_error("Stock insuficiente para el modelo " + name_);
    }
    availableStockCount_ -= quantity;
}

void ChemicalToiletModel::releaseStock(int quantity) {
    if (quantity < 0) {
        throw std::invalid_argument("La cantidad a liberar no puede ser negativa");
    }
    availableStockCount_ += quantity;
}

int ChemicalToiletModel::getTankCapacityLiters() const {
    return tankCapacityLiters_;
}

bool ChemicalToiletModel::hasSink() const {
    return hasSink_;
}

bool ChemicalToiletModel::isDisabilityAccessible() const {
    return disabilityAccessible_;
}

int ChemicalToiletModel::getAvailableStockCount() const {
    return availableStockCount_;
}

std::string ChemicalToiletModel::getDescription() const {
    std::ostringstream output;
    output << name_ << " | " << tankCapacityLiters_ << " L"
           << " | lavamanos: " << (hasSink_ ? "si" : "no")
           << " | accesible: " << (disabilityAccessible_ ? "si" : "no")
           << " | stock: " << availableStockCount_;
    return output.str();
}
