#pragma once

#include <string>

struct ActivityRecord
{
    int activityID;

    std::string parcelID;
    std::string requestID;
    std::string resourceID;

    std::string activityType;
    std::string description;

    std::string previousStatus;
    std::string newStatus;

    std::string activityDate;
    std::string activityTime;

    bool isReversed;
    bool isReversible;
};