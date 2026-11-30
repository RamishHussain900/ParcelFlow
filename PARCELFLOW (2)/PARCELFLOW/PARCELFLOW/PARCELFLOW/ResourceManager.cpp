
#include "ResourceManager.h"

#include <iostream>

using namespace std;

ResourceManager::ResourceManager()
    : resourceRotation(100)
{
}

bool ResourceManager::validateResource(
    const Resource& resource
) const
{
    return
        !resource.resourceID.empty() &&
        !resource.resourceName.empty();
}

bool ResourceManager::registerResource(
    const Resource& resource
)
{
    if (!validateResource(resource))
        return false;

    Resource existing{};

    if (findResource(resource.resourceID, existing))
        return false;

    if (resourceRotation.isFull())
        return false;

    Resource newResource = resource;

    newResource.status = ResourceStatus::Available;
    newResource.assignedParcelID.clear();
    newResource.assignedRequestID.clear();
    newResource.completedTasks = 0;

    if (!resourceRotation.enqueue(newResource.resourceID))
        return false;

    resources.insert(newResource);

    return true;
}

bool ResourceManager::findResource(
    const string& resourceID,
    Resource& result
) const
{
    return resources.findIf(
        [&resourceID](const Resource& resource)
        {
            return resource.resourceID == resourceID;
        },
        result
    );
}

bool ResourceManager::assignResource(
    const string& requestID,
    const string& parcelID,
    ResourceType requiredType,
    Resource& result
)
{
    if (requestID.empty() || parcelID.empty())
        return false;

    int resourcesToCheck = resourceRotation.size();

    for (int i = 0; i < resourcesToCheck; i++)
    {
        string currentID;

        if (!resourceRotation.dequeue(currentID))
            break;

        resourceRotation.enqueue(currentID);

        Resource currentResource{};

        if (!findResource(currentID, currentResource))
            continue;

        if (currentResource.resourceType != requiredType)
            continue;

        if (currentResource.status != ResourceStatus::Available)
            continue;

        currentResource.status = ResourceStatus::Occupied;
        currentResource.assignedParcelID = parcelID;
        currentResource.assignedRequestID = requestID;

        bool updated = resources.updateIf(
            [&currentID](const Resource& resource)
            {
                return resource.resourceID == currentID;
            },
            currentResource
        );

        if (!updated)
            return false;

        result = currentResource;

        return true;
    }

    return false;
}

bool ResourceManager::releaseResource(
    const string& requestID
)
{
    if (requestID.empty())
        return false;

    Resource currentResource{};

    bool found = resources.findIf(
        [&requestID](const Resource& resource)
        {
            return
                resource.assignedRequestID == requestID &&
                resource.status == ResourceStatus::Occupied;
        },
        currentResource
    );

    if (!found)
        return false;

    currentResource.status = ResourceStatus::Available;
    currentResource.assignedParcelID.clear();
    currentResource.assignedRequestID.clear();
    currentResource.completedTasks++;

    return resources.updateIf(
        [&requestID](const Resource& resource)
        {
            return resource.assignedRequestID == requestID;
        },
        currentResource
    );
}

bool ResourceManager::undoAssignment(
    const string& resourceID,
    const string& requestID,
    const string& parcelID
)
{
    if (resourceID.empty() ||
        requestID.empty() ||
        parcelID.empty())
    {
        return false;
    }

    Resource resource{};

    if (!findResource(resourceID, resource))
        return false;

    if (resource.status != ResourceStatus::Occupied ||
        resource.assignedRequestID != requestID ||
        resource.assignedParcelID != parcelID)
    {
        return false;
    }

    resource.status = ResourceStatus::Available;
    resource.assignedRequestID.clear();
    resource.assignedParcelID.clear();

    return resources.updateIf(
        [&resourceID](const Resource& current)
        {
            return current.resourceID == resourceID;
        },
        resource
    );
}

bool ResourceManager::setResourceAvailability(
    const string& resourceID,
    ResourceStatus newStatus
)
{
    if (newStatus == ResourceStatus::Occupied)
        return false;

    Resource currentResource{};

    if (!findResource(resourceID, currentResource))
        return false;

    if (currentResource.status == ResourceStatus::Occupied)
        return false;

    currentResource.status = newStatus;

    return resources.updateIf(
        [&resourceID](const Resource& resource)
        {
            return resource.resourceID == resourceID;
        },
        currentResource
    );
}

void ResourceManager::displayResources() const
{
    if (resources.isEmpty())
    {
        cout << "\nNo resources have been registered.\n";
        return;
    }

    cout << "\n========== RESOURCE REGISTER ==========\n";

    resources.forEach(
        [](const Resource& resource)
        {
            cout << "\nResource ID: " << resource.resourceID;
            cout << "\nName: " << resource.resourceName;

            cout << "\nType: ";

            if (resource.resourceType == ResourceType::CollectionCounter)
                cout << "Collection Counter";
            else
                cout << "Delivery Personnel";

            cout << "\nStatus: ";

            switch (resource.status)
            {
            case ResourceStatus::Available:
                cout << "Available";
                break;

            case ResourceStatus::Occupied:
                cout << "Occupied";
                break;

            case ResourceStatus::Unavailable:
                cout << "Unavailable";
                break;
            }

            cout << "\nAssigned Parcel: ";

            if (resource.assignedParcelID.empty())
                cout << "None";
            else
                cout << resource.assignedParcelID;

            cout << "\nCompleted Tasks: "
                << resource.completedTasks;

            cout << "\n---------------------------------------\n";
        }
    );
}

void ResourceManager::displayAvailableResources() const
{
    int availableCount = 0;

    cout << "\n========== AVAILABLE RESOURCES ==========\n";

    resources.forEach(
        [&availableCount](const Resource& resource)
        {
            if (resource.status == ResourceStatus::Available)
            {
                cout << "\nID: " << resource.resourceID;
                cout << "\nName: " << resource.resourceName;

                cout << "\nType: ";

                if (resource.resourceType == ResourceType::CollectionCounter)
                    cout << "Collection Counter";
                else
                    cout << "Delivery Personnel";

                cout << "\n---------------------------------------\n";

                availableCount++;
            }
        }
    );

    if (availableCount == 0)
        cout << "\nNo resources are currently available.\n";
}

int ResourceManager::getResourceCount() const
{
    return resources.size();
}

int ResourceManager::getAvailableCount(ResourceType type) const
{
    int availableCount = 0;

    resources.forEach(
        [&availableCount, type](const Resource& resource)
        {
            if (resource.resourceType == type &&
                resource.status == ResourceStatus::Available)
            {
                availableCount++;
            }
        }
    );

    return availableCount;
}

bool ResourceManager::isEmpty() const
{
    return resources.isEmpty();
}

void ResourceManager::exportResources(
    LinkedList<Resource>& output
) const
{
    output.clear();

    resources.forEach(
        [&output](const Resource& resource)
        {
            output.insert(resource);
        }
    );
}

void ResourceManager::importResources(
    const LinkedList<Resource>& input
)
{
    resources.clear();
    resourceRotation.clear();

    input.forEach(
        [this](const Resource& resource)
        {
            if (!validateResource(resource))
                return;

            if (resourceRotation.isFull())
                return;

            Resource existing{};

            if (findResource(resource.resourceID, existing))
                return;

            resources.insert(resource);
            resourceRotation.enqueue(resource.resourceID);
        }
    );
}
