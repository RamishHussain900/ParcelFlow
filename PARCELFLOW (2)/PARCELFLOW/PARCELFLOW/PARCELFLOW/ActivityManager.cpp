
#include <iostream>

#include "ActivityManager.h"
#include "ParcelManager.h"
#include "ServiceManager.h"
#include "ResourceManager.h"

using namespace std;

namespace
{
    bool getParcelStatus(
        const string& name,
        ParcelStatus& status
    )
    {
        if (name == "Registered")
            status = ParcelStatus::Registered;
        else if (name == "Pending Collection")
            status = ParcelStatus::PendingCollection;
        else if (name == "Pending Delivery")
            status = ParcelStatus::PendingDelivery;
        else if (name == "Special Handling")
            status = ParcelStatus::SpecialHandling;
        else if (name == "On Hold")
            status = ParcelStatus::OnHold;
        else if (name == "Missing")
            status = ParcelStatus::Missing;
        else if (name == "Collected")
            status = ParcelStatus::Collected;
        else if (name == "Delivered")
            status = ParcelStatus::Delivered;
        else if (name == "Returned")
            status = ParcelStatus::Returned;
        else if (name == "Cancelled")
            status = ParcelStatus::Cancelled;
        else
            return false;

        return true;
    }
}

ActivityManager::ActivityManager()
    : nextActivityID(1)
{
}

bool ActivityManager::logActivity(const ActivityRecord& activity)
{
    if (activity.activityType.empty())
        return false;

    ActivityRecord newActivity = activity;

    newActivity.activityID = nextActivityID++;
    newActivity.isReversed = false;

    activities.insert(newActivity);
    undoStack.push(newActivity.activityID);

    return true;
}

bool ActivityManager::findActivity(
    int activityID,
    ActivityRecord& result
) const
{
    return activities.findIf(
        [activityID](const ActivityRecord& activity)
        {
            return activity.activityID == activityID;
        },
        result
    );
}

bool ActivityManager::reverseLastActivity(
    ActivityRecord& reversedActivity,
    ParcelManager& parcelManager,
    ServiceManager& serviceManager,
    ResourceManager& resourceManager
)
{
    while (!undoStack.isEmpty())
    {
        int activityID;

        if (!undoStack.pop(activityID))
            return false;

        ActivityRecord activity;

        if (!findActivity(activityID, activity))
            continue;

        if (activity.isReversed || !activity.isReversible)
            continue;

        bool restorationSuccessful = false;

        // --------------------------------------------
        // CASE 1: RESTORE A PARCEL STATUS
        // --------------------------------------------

        if (activity.activityType == "Parcel Status Update")
        {
            Parcel parcel{};
            ParcelStatus previousStatus;
            ParcelStatus expectedCurrentStatus;

            if (!getParcelStatus(activity.previousStatus, previousStatus) ||
                !getParcelStatus(activity.newStatus, expectedCurrentStatus))
            {
                continue;
            }

            if (!parcelManager.findParcel(activity.parcelID, parcel))
            {
                undoStack.push(activityID);
                return false;
            }

            // Do not overwrite a status changed by a later operation.
            if (parcel.status != expectedCurrentStatus)
            {
                undoStack.push(activityID);
                return false;
            }

            restorationSuccessful =
                parcelManager.updateParcelStatus(
                    activity.parcelID,
                    previousStatus
                );
        }

        // --------------------------------------------
        // CASE 2: REVERSE A RESOURCE ASSIGNMENT
        // --------------------------------------------

        else if (activity.activityType == "Resource Assignment")
        {
            Resource resource{};
            ServiceRequest request{};

            if (activity.resourceID.empty() ||
                activity.requestID.empty())
            {
                continue;
            }

            if (!resourceManager.findResource(
                activity.resourceID,
                resource))
            {
                undoStack.push(activityID);
                return false;
            }

            if (!serviceManager.findRequest(
                activity.requestID,
                request))
            {
                undoStack.push(activityID);
                return false;
            }

            // Confirm that this is still the same assignment.
            if (resource.status != ResourceStatus::Occupied ||
                resource.assignedRequestID != activity.requestID ||
                resource.assignedParcelID != activity.parcelID ||
                request.status != RequestStatus::Assigned)
            {
                undoStack.push(activityID);
                return false;
            }

            // Restore the request first.
            if (!serviceManager.updateRequestStatus(
                activity.requestID,
                RequestStatus::Processing))
            {
                undoStack.push(activityID);
                return false;
            }

            // Restore the exact resource assignment.
            if (resourceManager.undoAssignment(
                activity.resourceID,
                activity.requestID,
                activity.parcelID))
            {
                restorationSuccessful = true;
            }
            else
            {
                // Roll back the request if resource restoration fails.
                serviceManager.updateRequestStatus(
                    activity.requestID,
                    RequestStatus::Assigned
                );

                undoStack.push(activityID);
                return false;
            }
        }
        else
        {
            // Unknown activity types are not safely reversible.
            continue;
        }

        if (!restorationSuccessful)
        {
            undoStack.push(activityID);
            return false;
        }

        // Only mark the audit record as reversed after
        // the actual data restoration succeeds.
        activity.isReversed = true;

        bool historyUpdated = activities.updateIf(
            [activityID](const ActivityRecord& current)
            {
                return current.activityID == activityID;
            },
            activity
        );

        if (!historyUpdated)
        {
            return false;
        }

        reversedActivity = activity;
        return true;
    }

    return false;
}

void ActivityManager::displayAllActivities() const
{
    if (activities.isEmpty())
    {
        cout << "\n  No activity records available.\n";
        return;
    }

    cout << "\n  ================ ACTIVITY HISTORY ================\n";

    activities.forEach(
        [](const ActivityRecord& activity)
        {
            cout << "\n  Activity ID: " << activity.activityID;
            cout << "\n  Parcel ID: " << activity.parcelID;

            cout << "\n  Request ID: "
                << (activity.requestID.empty()
                    ? "None"
                    : activity.requestID);

            cout << "\n  Resource ID: "
                << (activity.resourceID.empty()
                    ? "None"
                    : activity.resourceID);

            cout << "\n  Activity: " << activity.activityType;
            cout << "\n  Description: " << activity.description;

            cout << "\n  Previous Status: "
                << (activity.previousStatus.empty()
                    ? "N/A"
                    : activity.previousStatus);

            cout << "\n  New Status: "
                << (activity.newStatus.empty()
                    ? "N/A"
                    : activity.newStatus);

            cout << "\n  Date: " << activity.activityDate;
            cout << "\n  Time: " << activity.activityTime;

            cout << "\n  Reversible: "
                << (activity.isReversible ? "Yes" : "No");

            cout << "\n  Reversed: "
                << (activity.isReversed ? "Yes" : "No");

            cout << "\n  --------------------------------------------------\n";
        }
    );
}

void ActivityManager::displayParcelHistory(
    const string& parcelID
) const
{
    if (parcelID.empty())
    {
        cout << "\n  Invalid parcel ID.\n";
        return;
    }

    int found = 0;

    cout << "\n  ============== PARCEL ACTIVITY HISTORY ==============\n";
    cout << "\n  Parcel ID: " << parcelID << "\n";

    activities.forEach(
        [&parcelID, &found](const ActivityRecord& activity)
        {
            if (activity.parcelID == parcelID)
            {
                found++;

                cout << "\n  Activity ID: " << activity.activityID;
                cout << "\n  Activity: " << activity.activityType;
                cout << "\n  Description: " << activity.description;
                cout << "\n  Date: " << activity.activityDate;
                cout << "\n  Time: " << activity.activityTime;

                cout << "\n  Status: "
                    << (activity.isReversed ? "Reversed" : "Recorded");

                cout << "\n  --------------------------------------------------\n";
            }
        }
    );

    if (found == 0)
        cout << "\n  No history found for this parcel.\n";
}

int ActivityManager::getActivityCount() const
{
    return activities.size();
}

bool ActivityManager::isEmpty() const
{
    return activities.isEmpty();
}

void ActivityManager::exportActivities(
    LinkedList<ActivityRecord>& output
) const
{
    output.clear();

    activities.forEach(
        [&output](const ActivityRecord& activity)
        {
            output.insert(activity);
        }
    );
}

void ActivityManager::importActivities(
    const LinkedList<ActivityRecord>& input
)
{
    activities.clear();
    undoStack.clear();
    nextActivityID = 1;

    input.forEach(
        [this](const ActivityRecord& activity)
        {
            if (activity.activityID <= 0 ||
                activity.activityType.empty())
            {
                return;
            }

            ActivityRecord existing;

            if (findActivity(activity.activityID, existing))
                return;

            activities.insert(activity);
            undoStack.push(activity.activityID);

            if (activity.activityID >= nextActivityID)
                nextActivityID = activity.activityID + 1;
        }
    );
}
