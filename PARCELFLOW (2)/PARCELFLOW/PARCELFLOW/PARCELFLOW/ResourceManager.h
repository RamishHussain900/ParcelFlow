
#pragma once

#include <string>
#include "Resource.h"
#include "LinkedList.h"
#include "CircularQueue.h"

class ResourceManager
{
private:
    LinkedList<Resource> resources;
    CircularQueue<std::string> resourceRotation;

    bool validateResource(const Resource& resource) const;

public:
    ResourceManager();

    bool registerResource(const Resource& resource);

    bool findResource(
        const std::string& resourceID,
        Resource& result
    ) const;

    bool assignResource(
        const std::string& requestID,
        const std::string& parcelID,
        ResourceType requiredType,
        Resource& result
    );

    bool releaseResource(const std::string& requestID);

    bool undoAssignment(
        const std::string& resourceID,
        const std::string& requestID,
        const std::string& parcelID
    );

    bool setResourceAvailability(
        const std::string& resourceID,
        ResourceStatus newStatus
    );

    void displayResources() const;
    void displayAvailableResources() const;

    int getResourceCount() const;
    int getAvailableCount(ResourceType type) const;
    bool isEmpty() const;

    void exportResources(LinkedList<Resource>& output) const;
    void importResources(const LinkedList<Resource>& input);
};
