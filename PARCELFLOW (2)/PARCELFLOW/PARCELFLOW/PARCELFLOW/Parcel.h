#pragma once

#include <string>

enum class ParcelStatus
{
    Registered,
    PendingCollection,
    PendingDelivery,
    SpecialHandling,
    OnHold,
    Missing,
    Collected,
    Delivered,
    Returned,
    Cancelled
};

enum class ParcelType
{
    Standard,
    Fragile,
    Express,
    Perishable,
    Oversized
};

struct Parcel
{
    std::string parcelID;
    std::string recipientName;
    std::string recipientID;
    std::string contactNumber;
    std::string deliveryLocation;

    ParcelType parcelType;
    ParcelStatus status;

    std::string arrivalDate;
    std::string arrivalTime;
    std::string description;

    bool isRegistered;
};
