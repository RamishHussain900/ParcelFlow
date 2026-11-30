#pragma once

#include <string>

enum class ResourceType
{
    CollectionCounter,
    DeliveryPersonnel
};

enum class ResourceStatus
{
    Available,
    Occupied,
    Unavailable
};

struct Resource
{
    std::string resourceID;
    std::string resourceName;

    ResourceType resourceType;
    ResourceStatus status;

    std::string assignedParcelID;
    std::string assignedRequestID;

    int completedTasks;
};