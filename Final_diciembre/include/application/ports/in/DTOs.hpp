#pragma once

#include "domain/valueObjects/Address.hpp"
#include "domain/valueObjects/ContactInfo.hpp"
#include "domain/valueObjects/Money.hpp"

#include <ctime>
#include <string>
#include <vector>

struct ClientDTO {
    std::string businessName;
    ContactInfo contact;
};

struct ProductDTO {
    std::string name;
    Money hourlyRate;
    Money dailyRate;
    int tankCapacityLiters{0};
    bool hasSink{false};
    bool disabilityAccessible{false};
    int initialStock{0};
};

struct CleaningServiceDTO {
    std::string name;
    Money baseFee;
    int defaultVisitsPerWeek{0};
    Money pricePerUnitVisit;
};

struct TransportServiceDTO {
    std::string name;
    Money baseFee;
    Money ratePerKm;
    Money minimumTripFee;
};

struct CatalogDTO {
    std::string name;
};

struct ToiletRentalRequest {
    std::string modelId;
    int quantity{0};
};

struct CleaningRequest {
    std::string serviceId;
    int unitCount{0};
    int visitsCount{0};
};

struct TransportRequest {
    std::string serviceId;
    double distanceKm{0.0};
    int tripsCount{0};
};

struct CreateOrderDTO {
    std::string clientId;
    Address deliveryAddress;
    time_t startDateTime{0};
    time_t endDateTime{0};
    std::vector<ToiletRentalRequest> toilets;
    std::vector<CleaningRequest> cleanings;
    std::vector<TransportRequest> transports;
};
