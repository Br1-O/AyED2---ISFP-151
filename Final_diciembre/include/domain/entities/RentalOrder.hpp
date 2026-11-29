#pragma once

#include "domain/catalog/ChemicalToiletModel.hpp"
#include "domain/catalog/CleaningService.hpp"
#include "domain/catalog/TransportService.hpp"
#include "domain/entities/LogisticsMovement.hpp"
#include "domain/entities/OrderLine.hpp"
#include "domain/enums/DomainEnums.hpp"
#include "domain/ports/out/IMensaje.hpp"
#include "domain/valueObjects/Address.hpp"
#include "domain/valueObjects/DateRange.hpp"
#include "domain/valueObjects/Money.hpp"

#include <ctime>
#include <string>
#include <vector>

class RentalOrder {
public:
    RentalOrder(std::string id, std::string clientId, Address deliveryAddress, DateRange rentalPeriod);

    const std::string& getId() const;

    const std::string& getClientId() const;

    const Address& getDeliveryAddress() const;

    const DateRange& getRentalPeriod() const;

    OrderStatus getStatus() const;

    const Money& getPaidAmount() const;

    const std::vector<OrderLine>& getLines() const;

    const std::vector<LogisticsMovement>& getMovements() const;

    void addToiletRental(ChemicalToiletModel& model, int quantity);

    void addCleaningService(const CleaningService& service, int unitCount, int visitsCount);

    void addTransportService(const TransportService& service, double distanceKm, int tripsCount);

    Money calculateTotal() const;

    void registerFullPayment(const Money& amount);

    void scheduleMovement(MovementType type, time_t date, Address address, std::string notes = "");

    void updateMovementStatus(const std::string& movementId, MovementStatus newStatus);

    bool isExpiringSoon(time_t now, int hours = 24) const;

    bool notifyExpiration(IMensaje& channel, const std::string& contact, time_t now) const;

private:
    bool hasCompletedDelivery() const;

    std::string id_;
    std::string clientId_;
    Address deliveryAddress_;
    DateRange rentalPeriod_;
    OrderStatus status_;
    Money paidAmount_;
    std::vector<OrderLine> lines_;
    std::vector<LogisticsMovement> movements_;
};
