
#pragma once

#include <string>
#include "ServiceRequest.h"
#include "LinkedList.h"
#include "PriorityQueue.h"
#include "ParcelManager.h"

class ServiceManager
{
private:
    LinkedList<ServiceRequest> requests;
    PriorityQueue<ServiceRequest> requestQueue;

    int nextRequestNumber;

    std::string generateRequestID();
    bool validateRequest(const ServiceRequest& request) const;

public:
    ServiceManager();

    bool createRequest(
        const ServiceRequest& request,
        const ParcelManager& parcelManager
    );

    bool findRequest(
        const std::string& requestID,
        ServiceRequest& result
    ) const;

    bool getNextRequest(ServiceRequest& result);

    bool updateRequestStatus(
        const std::string& requestID,
        RequestStatus newStatus
    );

    bool cancelRequest(const std::string& requestID);
    bool completeRequest(const std::string& requestID);

    void displayAllRequests() const;
    void displayPendingRequests() const;

    int getRequestCount() const;
    bool isEmpty() const;

    // Persistence support
    void exportRequests(LinkedList<ServiceRequest>& output) const;
    void importRequests(const LinkedList<ServiceRequest>& input);
};
