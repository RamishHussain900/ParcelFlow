#pragma once

#include <string>

enum class ServiceType
{
    Collection,
    CampusDelivery,
    SpecialHandling,
    Redelivery,
    ReturnToSender
};

enum class RequestStatus
{
    Pending,
    Processing,
    Assigned,
    Completed,
    Cancelled,
    Returned
};

struct ServiceRequest
{
    std::string requestID;
    std::string parcelID;

    std::string recipientName;
    std::string recipientID;
    std::string contactNumber;

    ServiceType serviceType;
    RequestStatus status;

    std::string requestDate;
    std::string requestTime;
    std::string specialInstructions;

    int urgencyLevel;
};
