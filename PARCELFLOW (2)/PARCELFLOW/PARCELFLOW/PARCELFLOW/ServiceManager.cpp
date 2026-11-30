
#include "ServiceManager.h"

#include <iostream>
#include <sstream>
#include <algorithm>

ServiceManager::ServiceManager()
    : nextRequestNumber(1001)
{
}

std::string ServiceManager::generateRequestID()
{
    std::ostringstream stream;
    stream << "REQ-" << nextRequestNumber++;

    return stream.str();
}

bool ServiceManager::validateRequest(
    const ServiceRequest& request
) const
{
    return !request.parcelID.empty()
        && !request.recipientName.empty()
        && !request.recipientID.empty()
        && !request.contactNumber.empty()
        && !request.requestDate.empty()
        && !request.requestTime.empty()
        && request.urgencyLevel >= 1
        && request.urgencyLevel <= 5;
}

bool ServiceManager::createRequest(
    const ServiceRequest& request,
    const ParcelManager& parcelManager
)
{
    if (!validateRequest(request))
    {
        std::cout << "\nRequest creation failed: Invalid information.\n";
        return false;
    }

    Parcel parcel;

    if (!parcelManager.findParcel(request.parcelID, parcel))
    {
        std::cout << "\nRequest creation failed: Parcel not found.\n";
        return false;
    }

    if (parcel.recipientID != request.recipientID)
    {
        std::cout << "\nRequest creation failed: Recipient ID does not match the parcel.\n";
        return false;
    }

    if (parcel.status == ParcelStatus::Collected ||
        parcel.status == ParcelStatus::Delivered ||
        parcel.status == ParcelStatus::Returned ||
        parcel.status == ParcelStatus::Cancelled ||
        parcel.status == ParcelStatus::Missing)
    {
        std::cout << "\nThis parcel cannot receive a new service request.\n";
        return false;
    }

    bool activeRequestExists = false;

    requests.forEach([&](const ServiceRequest& existing)
        {
            if (existing.parcelID == request.parcelID &&
                (existing.status == RequestStatus::Pending ||
                    existing.status == RequestStatus::Processing ||
                    existing.status == RequestStatus::Assigned))
            {
                activeRequestExists = true;
            }
        });

    if (activeRequestExists)
    {
        std::cout << "\nAn active request already exists for this parcel.\n";
        return false;
    }

    ServiceRequest newRequest = request;
    newRequest.requestID = generateRequestID();
    newRequest.status = RequestStatus::Pending;

    if (!requestQueue.enqueue(
        newRequest,
        newRequest.urgencyLevel))
    {
        std::cout << "\nUnable to add request to priority queue.\n";
        return false;
    }

    requests.insert(newRequest);

    std::cout << "\nService request created successfully!\n";
    std::cout << "Request ID: " << newRequest.requestID << '\n';
    std::cout << "Parcel ID: " << newRequest.parcelID << '\n';
    std::cout << "Urgency: " << newRequest.urgencyLevel << "/5\n";

    return true;
}

bool ServiceManager::findRequest(
    const std::string& requestID,
    ServiceRequest& result
) const
{
    if (requestID.empty())
        return false;

    return requests.findIf(
        [&](const ServiceRequest& request)
        {
            return request.requestID == requestID;
        },
        result
    );
}

bool ServiceManager::getNextRequest(ServiceRequest& result)
{
    ServiceRequest queuedRequest;

    while (requestQueue.dequeue(queuedRequest))
    {
        ServiceRequest currentRequest;

        if (!findRequest(queuedRequest.requestID, currentRequest))
            continue;

        if (currentRequest.status != RequestStatus::Pending)
            continue;

        currentRequest.status = RequestStatus::Processing;

        bool updated = requests.updateIf(
            [&](const ServiceRequest& request)
            {
                return request.requestID == currentRequest.requestID;
            },
            currentRequest
        );

        if (!updated)
        {
            requestQueue.enqueue(
                queuedRequest,
                queuedRequest.urgencyLevel
            );

            std::cout << "\nUnable to update request status.\n";
            return false;
        }

        result = currentRequest;

        std::cout << "\nNext request selected: "
            << result.requestID << '\n';

        return true;
    }

    std::cout << "\nNo pending service requests available.\n";
    return false;
}

bool ServiceManager::updateRequestStatus(
    const std::string& requestID,
    RequestStatus newStatus
)
{
    ServiceRequest request;

    if (!findRequest(requestID, request))
    {
        std::cout << "\nRequest not found.\n";
        return false;
    }

    if (request.status == RequestStatus::Completed ||
        request.status == RequestStatus::Cancelled ||
        request.status == RequestStatus::Returned)
    {
        std::cout << "\nThis request has already been finalised.\n";
        return false;
    }

    request.status = newStatus;

    return requests.updateIf(
        [&](const ServiceRequest& existing)
        {
            return existing.requestID == requestID;
        },
        request
    );
}

bool ServiceManager::cancelRequest(const std::string& requestID)
{
    return updateRequestStatus(
        requestID,
        RequestStatus::Cancelled
    );
}

bool ServiceManager::completeRequest(const std::string& requestID)
{
    return updateRequestStatus(
        requestID,
        RequestStatus::Completed
    );
}

void ServiceManager::displayAllRequests() const
{
    if (requests.isEmpty())
    {
        std::cout << "\nNo service requests available.\n";
        return;
    }

    std::cout << "\n========== ALL SERVICE REQUESTS ==========\n";

    requests.forEach([](const ServiceRequest& request)
        {
            std::string statusText;

            switch (request.status)
            {
            case RequestStatus::Pending:
                statusText = "Pending";
                break;

            case RequestStatus::Processing:
                statusText = "Processing";
                break;

            case RequestStatus::Assigned:
                statusText = "Assigned";
                break;

            case RequestStatus::Completed:
                statusText = "Completed";
                break;

            case RequestStatus::Cancelled:
                statusText = "Cancelled";
                break;

            case RequestStatus::Returned:
                statusText = "Returned";
                break;

            default:
                statusText = "Unknown";
                break;
            }

            std::cout << "\nRequest ID: " << request.requestID
                << "\nParcel ID: " << request.parcelID
                << "\nRecipient: " << request.recipientName
                << "\nUrgency: " << request.urgencyLevel
                << "\nRequest Date: " << request.requestDate
                << "\nRequest Time: " << request.requestTime
                << "\nInstructions: " << request.specialInstructions
                << "\nStatus: " << statusText
                << "\n-----------------------------------\n";
        });
}

void ServiceManager::displayPendingRequests() const
{
    bool found = false;

    std::cout << "\n========== PENDING REQUESTS ==========\n";

    requests.forEach([&](const ServiceRequest& request)
        {
            if (request.status == RequestStatus::Pending)
            {
                found = true;

                std::cout << "\nRequest ID: " << request.requestID
                    << "\nParcel ID: " << request.parcelID
                    << "\nUrgency: " << request.urgencyLevel
                    << "\n-----------------------------------\n";
            }
        });

    if (!found)
        std::cout << "No pending requests.\n";
}

int ServiceManager::getRequestCount() const
{
    return requests.size();
}

bool ServiceManager::isEmpty() const
{
    return requests.isEmpty();
}

// EXPORT REQUESTS FOR FILE STORAGE

void ServiceManager::exportRequests(
    LinkedList<ServiceRequest>& output
) const
{
    output.clear();

    requests.forEach(
        [&output](const ServiceRequest& request)
        {
            output.insert(request);
        }
    );
}

// IMPORT REQUESTS FROM FILE STORAGE

void ServiceManager::importRequests(
    const LinkedList<ServiceRequest>& input
)
{
    requests.clear();
    requestQueue.clear();

    nextRequestNumber = 1001;

    input.forEach(
        [this](const ServiceRequest& request)
        {
            if (!validateRequest(request))
                return;

            if (request.requestID.empty())
                return;

            ServiceRequest existing;

            if (findRequest(request.requestID, existing))
                return;

            requests.insert(request);

            // Restore pending requests to the priority queue.
            if (request.status == RequestStatus::Pending)
            {
                requestQueue.enqueue(
                    request,
                    request.urgencyLevel
                );
            }

            // Restore the next request number.
            const std::string prefix = "REQ-";

            if (request.requestID.compare(
                0, prefix.length(), prefix) == 0)
            {
                try
                {
                    int number = std::stoi(
                        request.requestID.substr(prefix.length())
                    );

                    if (number >= nextRequestNumber)
                        nextRequestNumber = number + 1;
                }
                catch (...)
                {
                    // Ignore malformed request numbers.
                }
            }
        }
    );
}
