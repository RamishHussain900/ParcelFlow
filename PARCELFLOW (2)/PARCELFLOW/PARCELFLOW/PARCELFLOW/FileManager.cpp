#include <fstream>
#include <iomanip>
#include "FileManager.h"

using namespace std;

FileManager::FileManager()
{
    parcelFile = "parcels.dat";
    requestFile = "requests.dat";
    resourceFile = "resources.dat";
    activityFile = "activities.dat";
}

// ================= PARCEL STORAGE =================

bool FileManager::saveParcels(const LinkedList<Parcel>& parcels)
{
    ofstream file(parcelFile, ios::trunc);

    if (!file.is_open())
        return false;

    parcels.forEach(
        [&file](const Parcel& parcel)
        {
            file << quoted(parcel.parcelID) << ' '
                << quoted(parcel.recipientName) << ' '
                << quoted(parcel.recipientID) << ' '
                << quoted(parcel.contactNumber) << ' '
                << quoted(parcel.deliveryLocation) << ' '
                << static_cast<int>(parcel.parcelType) << ' '
                << static_cast<int>(parcel.status) << ' '
                << quoted(parcel.arrivalDate) << ' '
                << quoted(parcel.arrivalTime) << ' '
                << quoted(parcel.description) << ' '
                << parcel.isRegistered << '\n';
        }
    );

    return file.good();
}

bool FileManager::loadParcels(LinkedList<Parcel>& parcels)
{
    ifstream file(parcelFile);

    if (!file.is_open())
        return true;

    parcels.clear();

    Parcel parcel;
    int parcelType;
    int parcelStatus;

    while (
        file >> quoted(parcel.parcelID)
        >> quoted(parcel.recipientName)
        >> quoted(parcel.recipientID)
        >> quoted(parcel.contactNumber)
        >> quoted(parcel.deliveryLocation)
        >> parcelType
        >> parcelStatus
        >> quoted(parcel.arrivalDate)
        >> quoted(parcel.arrivalTime)
        >> quoted(parcel.description)
        >> parcel.isRegistered
        )
    {
        if (parcelType < 0 || parcelType > 4 ||
            parcelStatus < 0 || parcelStatus > 9)
            return false;

        parcel.parcelType = static_cast<ParcelType>(parcelType);
        parcel.status = static_cast<ParcelStatus>(parcelStatus);

        parcels.insert(parcel);
    }

    return file.eof();
}

// ================= REQUEST STORAGE =================

bool FileManager::saveRequests(
    const LinkedList<ServiceRequest>& requests
)
{
    ofstream file(requestFile, ios::trunc);

    if (!file.is_open())
        return false;

    requests.forEach(
        [&file](const ServiceRequest& request)
        {
            file << quoted(request.requestID) << ' '
                << quoted(request.parcelID) << ' '
                << quoted(request.recipientName) << ' '
                << quoted(request.recipientID) << ' '
                << quoted(request.contactNumber) << ' '
                << static_cast<int>(request.serviceType) << ' '
                << static_cast<int>(request.status) << ' '
                << quoted(request.requestDate) << ' '
                << quoted(request.requestTime) << ' '
                << quoted(request.specialInstructions) << ' '
                << request.urgencyLevel << '\n';
        }
    );

    return file.good();
}

bool FileManager::loadRequests(
    LinkedList<ServiceRequest>& requests
)
{
    ifstream file(requestFile);

    if (!file.is_open())
        return true;

    requests.clear();

    ServiceRequest request;
    int serviceType;
    int requestStatus;

    while (
        file >> quoted(request.requestID)
        >> quoted(request.parcelID)
        >> quoted(request.recipientName)
        >> quoted(request.recipientID)
        >> quoted(request.contactNumber)
        >> serviceType
        >> requestStatus
        >> quoted(request.requestDate)
        >> quoted(request.requestTime)
        >> quoted(request.specialInstructions)
        >> request.urgencyLevel
        )
    {
        if (serviceType < 0 || serviceType > 4 ||
            requestStatus < 0 || requestStatus > 5)
            return false;

        request.serviceType = static_cast<ServiceType>(serviceType);
        request.status = static_cast<RequestStatus>(requestStatus);

        requests.insert(request);
    }

    return file.eof();
}

// ================= RESOURCE STORAGE =================

bool FileManager::saveResources(
    const LinkedList<Resource>& resources
)
{
    ofstream file(resourceFile, ios::trunc);

    if (!file.is_open())
        return false;

    resources.forEach(
        [&file](const Resource& resource)
        {
            file << quoted(resource.resourceID) << ' '
                << quoted(resource.resourceName) << ' '
                << static_cast<int>(resource.resourceType) << ' '
                << static_cast<int>(resource.status) << ' '
                << quoted(resource.assignedParcelID) << ' '
                << quoted(resource.assignedRequestID) << ' '
                << resource.completedTasks << '\n';
        }
    );

    return file.good();
}

bool FileManager::loadResources(
    LinkedList<Resource>& resources
)
{
    ifstream file(resourceFile);

    if (!file.is_open())
        return true;

    resources.clear();

    Resource resource;
    int resourceType;
    int resourceStatus;

    while (
        file >> quoted(resource.resourceID)
        >> quoted(resource.resourceName)
        >> resourceType
        >> resourceStatus
        >> quoted(resource.assignedParcelID)
        >> quoted(resource.assignedRequestID)
        >> resource.completedTasks
        )
    {
        if (resourceType < 0 || resourceType > 1 ||
            resourceStatus < 0 || resourceStatus > 2)
            return false;

        resource.resourceType = static_cast<ResourceType>(resourceType);
        resource.status = static_cast<ResourceStatus>(resourceStatus);

        resources.insert(resource);
    }

    return file.eof();
}

// ================= ACTIVITY STORAGE =================

bool FileManager::saveActivities(
    const LinkedList<ActivityRecord>& activities
)
{
    ofstream file(activityFile, ios::trunc);

    if (!file.is_open())
        return false;

    activities.forEach(
        [&file](const ActivityRecord& activity)
        {
            file << activity.activityID << ' '
                << quoted(activity.parcelID) << ' '
                << quoted(activity.requestID) << ' '
                << quoted(activity.resourceID) << ' '
                << quoted(activity.activityType) << ' '
                << quoted(activity.description) << ' '
                << quoted(activity.previousStatus) << ' '
                << quoted(activity.newStatus) << ' '
                << quoted(activity.activityDate) << ' '
                << quoted(activity.activityTime) << ' '
                << activity.isReversed << ' '
                << activity.isReversible << '\n';
        }
    );

    return file.good();
}

bool FileManager::loadActivities(
    LinkedList<ActivityRecord>& activities
)
{
    ifstream file(activityFile);

    if (!file.is_open())
        return true;

    activities.clear();

    ActivityRecord activity;

    while (
        file >> activity.activityID
        >> quoted(activity.parcelID)
        >> quoted(activity.requestID)
        >> quoted(activity.resourceID)
        >> quoted(activity.activityType)
        >> quoted(activity.description)
        >> quoted(activity.previousStatus)
        >> quoted(activity.newStatus)
        >> quoted(activity.activityDate)
        >> quoted(activity.activityTime)
        >> activity.isReversed
        >> activity.isReversible
        )
    {
        activities.insert(activity);
    }

    return file.eof();
}