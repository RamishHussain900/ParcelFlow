
#pragma once

#include <string>
#include "ActivityRecord.h"
#include "LinkedList.h"
#include "Stack.h"

class ParcelManager;
class ServiceManager;
class ResourceManager;

class ActivityManager
{
private:
    LinkedList<ActivityRecord> activities;
    Stack<int> undoStack;

    int nextActivityID;

public:
    ActivityManager();

    bool logActivity(const ActivityRecord& activity);

    bool findActivity(
        int activityID,
        ActivityRecord& result
    ) const;

    bool reverseLastActivity(
        ActivityRecord& reversedActivity,
        ParcelManager& parcelManager,
        ServiceManager& serviceManager,
        ResourceManager& resourceManager
    );

    void displayAllActivities() const;

    void displayParcelHistory(
        const std::string& parcelID
    ) const;

    int getActivityCount() const;
    bool isEmpty() const;

    void exportActivities(LinkedList<ActivityRecord>& output) const;
    void importActivities(const LinkedList<ActivityRecord>& input);
};
