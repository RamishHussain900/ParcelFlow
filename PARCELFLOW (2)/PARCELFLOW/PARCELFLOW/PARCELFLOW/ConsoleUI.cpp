
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>

#include "ConsoleUI.h"
#include "ConsoleStyle.h"

using namespace std;

namespace
{
    int readNumber(const string& message)
    {
        int number;

        while (true)
        {
            cout << message;

            if (cin >> number)
            {
                cin.ignore(
                    (numeric_limits<streamsize>::max)(),
                    '\n'
                );

                return number;
            }

            cin.clear();

            cin.ignore(
                (numeric_limits<streamsize>::max)(),
                '\n'
            );

            ConsoleStyle::showWarning("Invalid input. Enter a number.");
        }
    }

    string readText(const string& message)
    {
        string value;
        cout << message;
        getline(cin, value);
        return value;
    }

    void getCurrentDateTime(string& date, string& time)
    {
        std::time_t now = std::time(nullptr);
        std::tm localTime{};

        localtime_s(&localTime, &now);

        stringstream dateStream;
        dateStream << put_time(&localTime, "%d/%m/%Y");
        date = dateStream.str();

        stringstream timeStream;
        timeStream << put_time(&localTime, "%H:%M:%S");
        time = timeStream.str();
    }

    string parcelStatusName(ParcelStatus status)
    {
        switch (status)
        {
        case ParcelStatus::Registered: return "Registered";
        case ParcelStatus::PendingCollection: return "Pending Collection";
        case ParcelStatus::PendingDelivery: return "Pending Delivery";
        case ParcelStatus::SpecialHandling: return "Special Handling";
        case ParcelStatus::OnHold: return "On Hold";
        case ParcelStatus::Missing: return "Missing";
        case ParcelStatus::Collected: return "Collected";
        case ParcelStatus::Delivered: return "Delivered";
        case ParcelStatus::Returned: return "Returned";
        case ParcelStatus::Cancelled: return "Cancelled";
        default: return "Unknown";
        }
    }

    string serviceTypeName(ServiceType type)
    {
        switch (type)
        {
        case ServiceType::Collection: return "Collection";
        case ServiceType::CampusDelivery: return "Campus Delivery";
        case ServiceType::SpecialHandling: return "Special Handling";
        case ServiceType::Redelivery: return "Redelivery";
        case ServiceType::ReturnToSender: return "Return to Sender";
        default: return "Unknown";
        }
    }

    ParcelStatus pendingStatusFor(ServiceType type)
    {
        switch (type)
        {
        case ServiceType::Collection:
            return ParcelStatus::PendingCollection;

        case ServiceType::SpecialHandling:
            return ParcelStatus::SpecialHandling;

        case ServiceType::CampusDelivery:
        case ServiceType::Redelivery:
        case ServiceType::ReturnToSender:
            return ParcelStatus::PendingDelivery;

        default:
            return ParcelStatus::Registered;
        }
    }

    ParcelStatus completedStatusFor(ServiceType type)
    {
        switch (type)
        {
        case ServiceType::Collection:
            return ParcelStatus::Collected;

        case ServiceType::CampusDelivery:
        case ServiceType::Redelivery:
            return ParcelStatus::Delivered;

        case ServiceType::SpecialHandling:
            return ParcelStatus::SpecialHandling;

        case ServiceType::ReturnToSender:
            return ParcelStatus::Returned;

        default:
            return ParcelStatus::Registered;
        }
    }

    void recordSystemActivity(
        ActivityManager& manager,
        const string& parcelID,
        const string& requestID,
        const string& resourceID,
        const string& activityType,
        const string& description,
        const string& previousStatus,
        const string& newStatus,
        bool reversible = false
    )
    {
        ActivityRecord activity{};

        activity.parcelID = parcelID;
        activity.requestID = requestID;
        activity.resourceID = resourceID;
        activity.activityType = activityType;
        activity.description = description;
        activity.previousStatus = previousStatus;
        activity.newStatus = newStatus;

        getCurrentDateTime(
            activity.activityDate,
            activity.activityTime
        );

        activity.isReversible = reversible;
        activity.isReversed = false;

        manager.logActivity(activity);
    }

    ParcelType readParcelType()
    {
        cout << "\n  PARCEL TYPES\n";
        cout << "  1. Standard\n";
        cout << "  2. Fragile\n";
        cout << "  3. Express\n";
        cout << "  4. Perishable\n";
        cout << "  5. Oversized\n";

        int choice = readNumber("\n  Select parcel type: ");

        switch (choice)
        {
        case 2: return ParcelType::Fragile;
        case 3: return ParcelType::Express;
        case 4: return ParcelType::Perishable;
        case 5: return ParcelType::Oversized;
        default: return ParcelType::Standard;
        }
    }

    ServiceType readServiceType()
    {
        cout << "\n  SERVICE TYPES\n";
        cout << "  1. Collection\n";
        cout << "  2. Campus Delivery\n";
        cout << "  3. Special Handling\n";
        cout << "  4. Redelivery\n";
        cout << "  5. Return to Sender\n";

        int choice = readNumber("\n  Select service: ");

        switch (choice)
        {
        case 2: return ServiceType::CampusDelivery;
        case 3: return ServiceType::SpecialHandling;
        case 4: return ServiceType::Redelivery;
        case 5: return ServiceType::ReturnToSender;
        default: return ServiceType::Collection;
        }
    }

    ParcelStatus readParcelStatus()
    {
        cout << "\n  PARCEL STATUS\n";
        cout << "  1. Registered\n";
        cout << "  2. Pending Collection\n";
        cout << "  3. Pending Delivery\n";
        cout << "  4. Special Handling\n";
        cout << "  5. On Hold\n";
        cout << "  6. Missing\n";
        cout << "  7. Collected\n";
        cout << "  8. Delivered\n";
        cout << "  9. Returned\n";
        cout << "  10. Cancelled\n";

        int choice = readNumber("\n  Select status: ");

        switch (choice)
        {
        case 2: return ParcelStatus::PendingCollection;
        case 3: return ParcelStatus::PendingDelivery;
        case 4: return ParcelStatus::SpecialHandling;
        case 5: return ParcelStatus::OnHold;
        case 6: return ParcelStatus::Missing;
        case 7: return ParcelStatus::Collected;
        case 8: return ParcelStatus::Delivered;
        case 9: return ParcelStatus::Returned;
        case 10: return ParcelStatus::Cancelled;
        default: return ParcelStatus::Registered;
        }
    }
}

// ================= CONSTRUCTOR =================

ConsoleUI::ConsoleUI(
    ParcelManager& parcels,
    ServiceManager& services,
    ResourceManager& resources,
    ActivityManager& activities,
    CategoryManager& categories,
    bool persistenceReady
)
    : parcelManager(parcels),
    serviceManager(services),
    resourceManager(resources),
    activityManager(activities),
    categoryManager(categories),
    persistenceEnabled(persistenceReady)
{
}

// ================= AUTOMATIC DATA SAVING =================

void ConsoleUI::saveAllData()
{
    if (!persistenceEnabled)
    {
        return;
    }

    LinkedList<Parcel> savedParcels;
    LinkedList<ServiceRequest> savedRequests;
    LinkedList<Resource> savedResources;
    LinkedList<ActivityRecord> savedActivities;

    parcelManager.exportParcels(savedParcels);
    serviceManager.exportRequests(savedRequests);
    resourceManager.exportResources(savedResources);
    activityManager.exportActivities(savedActivities);

    bool parcelsSaved = fileManager.saveParcels(savedParcels);
    bool requestsSaved = fileManager.saveRequests(savedRequests);
    bool resourcesSaved = fileManager.saveResources(savedResources);
    bool activitiesSaved = fileManager.saveActivities(savedActivities);

    if (!(parcelsSaved && requestsSaved && resourcesSaved && activitiesSaved))
    {
        ConsoleStyle::showWarning(
            "Autosave failed. Check that the application folder is writable."
        );
    }
}

// ================= COMMON SCREEN =================

void ConsoleUI::pauseScreen()
{
    saveAllData();

    ConsoleStyle::setColour(ConsoleStyle::GREY);
    cout << "\n\n  Press ENTER to continue...";
    ConsoleStyle::resetColour();
    cin.get();
}

// ================= MAIN MENU =================

void ConsoleUI::run()
{
    int choice;

    do
    {
        ConsoleStyle::clearScreen();

        ConsoleStyle::showHeader(
            "PARCELFLOW CONTROL CENTRE",
            "SMART CAMPUS COLLECTION & DELIVERY MANAGEMENT"
        );

        ConsoleStyle::showStatus(
            "SYSTEM STATUS",
            "ONLINE",
            ConsoleStyle::GREEN
        );

        cout << "\n";

        ConsoleStyle::showMenuItem(1, "Parcel Management");
        ConsoleStyle::showMenuItem(2, "Service Request Management");
        ConsoleStyle::showMenuItem(3, "Resource Allocation");
        ConsoleStyle::showMenuItem(4, "Activity History");
        ConsoleStyle::showMenuItem(5, "Parcel Category Management");
        ConsoleStyle::showMenuItem(6, "System Reports");
        ConsoleStyle::showMenuItem(0, "Exit System");

        ConsoleStyle::showFooter();

        ConsoleStyle::setColour(ConsoleStyle::CYAN);
        choice = readNumber("\n  Enter your selection: ");
        ConsoleStyle::resetColour();

        switch (choice)
        {
        case 1: parcelMenu(); break;
        case 2: serviceMenu(); break;
        case 3: resourceMenu(); break;
        case 4: activityMenu(); break;
        case 5: categoryMenu(); break;
        case 6: reportMenu(); break;

        case 0:
            saveAllData();
            cout << "\n  PARCELFLOW shutting down safely...\n";
            break;

        default:
            ConsoleStyle::showWarning("Invalid menu selection.");
            pauseScreen();
        }

    } while (choice != 0);
}

// ================= PARCEL MANAGEMENT =================

void ConsoleUI::parcelMenu()
{
    int choice;

    do
    {
        ConsoleStyle::clearScreen();

        ConsoleStyle::showHeader(
            "PARCEL MANAGEMENT",
            "Register, search and manage campus parcels"
        );

        cout << "\n  1. Register New Parcel";
        cout << "\n  2. Search Parcel";
        cout << "\n  3. Display All Parcels";
        cout << "\n  4. Update Parcel Status";
        cout << "\n  5. Remove Parcel";
        cout << "\n  6. View Registration Order";
        cout << "\n  0. Return to Main Menu";

        choice = readNumber("\n\n  Select option: ");

        if (choice == 1)
        {
            Parcel parcel{};

            parcel.parcelID = readText("\n  Parcel ID: ");
            parcel.recipientName = readText("  Recipient Name: ");
            parcel.recipientID = readText("  Recipient ID: ");
            parcel.contactNumber = readText("  Contact Number: ");
            parcel.deliveryLocation = readText("  Delivery Location: ");
            parcel.parcelType = readParcelType();
            parcel.arrivalDate = readText("  Arrival Date (DD/MM/YYYY): ");
            parcel.arrivalTime = readText("  Arrival Time: ");
            parcel.description = readText("  Parcel Description: ");

            parcel.status = ParcelStatus::Registered;
            parcel.isRegistered = true;

            if (parcelManager.registerParcel(parcel))
            {
                bool categoryAdded =
                    categoryManager.addParcelToCategory(parcel);

                recordSystemActivity(
                    activityManager,
                    parcel.parcelID,
                    "",
                    "",
                    "Parcel Registration",
                    "New parcel registered in PARCELFLOW.",
                    "Not Registered",
                    "Registered"
                );

                if (categoryAdded)
                {
                    ConsoleStyle::showSuccess(
                        "Parcel registered and added to its category."
                    );
                }
                else
                {
                    ConsoleStyle::showWarning(
                        "Parcel registered, but category indexing needs checking."
                    );
                }
            }
            else
            {
                ConsoleStyle::showError(
                    "Registration failed. Check required details and duplicate ID."
                );
            }

            pauseScreen();
        }
        else if (choice == 2)
        {
            string id = readText("\n  Enter Parcel ID: ");
            Parcel parcel{};

            if (parcelManager.findParcel(id, parcel))
            {
                ConsoleStyle::showSuccess("Parcel found.");

                cout << "\n  Parcel ID: " << parcel.parcelID;
                cout << "\n  Recipient: " << parcel.recipientName;
                cout << "\n  Recipient ID: " << parcel.recipientID;
                cout << "\n  Contact: " << parcel.contactNumber;
                cout << "\n  Location: " << parcel.deliveryLocation;
                cout << "\n  Arrival: " << parcel.arrivalDate
                    << " " << parcel.arrivalTime;
                cout << "\n  Description: " << parcel.description;
                cout << "\n  Status: " << parcelStatusName(parcel.status);
            }
            else
            {
                ConsoleStyle::showWarning("Parcel not found.");
            }

            pauseScreen();
        }
        else if (choice == 3)
        {
            parcelManager.displayAllParcels();
            pauseScreen();
        }
        else if (choice == 4)
        {
            string id = readText("\n  Enter Parcel ID: ");
            Parcel parcel{};

            if (!parcelManager.findParcel(id, parcel))
            {
                ConsoleStyle::showWarning("Parcel not found.");
                pauseScreen();
                continue;
            }

            ParcelStatus oldStatus = parcel.status;
            ParcelStatus newStatus = readParcelStatus();

            if (parcelManager.updateParcelStatus(id, newStatus))
            {
                recordSystemActivity(
                    activityManager,
                    id,
                    "",
                    "",
                    "Parcel Status Update",
                    "Parcel status manually updated.",
                    parcelStatusName(oldStatus),
                    parcelStatusName(newStatus),
                    true
                );

                ConsoleStyle::showSuccess("Parcel status updated.");
            }
            else
            {
                ConsoleStyle::showError("Unable to update parcel status.");
            }

            pauseScreen();
        }
        else if (choice == 5)
        {
            string id = readText("\n  Enter Parcel ID to remove: ");
            Parcel parcel{};

            if (parcelManager.findParcel(id, parcel) &&
                parcelManager.removeParcel(id))
            {
                categoryManager.removeParcel(id);

                recordSystemActivity(
                    activityManager,
                    id,
                    "",
                    "",
                    "Parcel Removal",
                    "Parcel removed from the active parcel records.",
                    parcelStatusName(parcel.status),
                    "Removed"
                );

                ConsoleStyle::showSuccess("Parcel removed successfully.");
            }
            else
            {
                ConsoleStyle::showWarning("Parcel could not be removed.");
            }

            pauseScreen();
        }
        else if (choice == 6)
        {
            parcelManager.displayRegistrationOrder();
            pauseScreen();
        }
        else if (choice != 0)
        {
            ConsoleStyle::showWarning("Invalid option.");
            pauseScreen();
        }

    } while (choice != 0);
}

// ================= SERVICE REQUEST MANAGEMENT =================

void ConsoleUI::serviceMenu()
{
    int choice;

    do
    {
        ConsoleStyle::clearScreen();

        ConsoleStyle::showHeader(
            "SERVICE REQUEST MANAGEMENT",
            "Create and process parcel service requests"
        );

        cout << "\n  1. Create Service Request";
        cout << "\n  2. Process Next Request";
        cout << "\n  3. Display All Requests";
        cout << "\n  4. Display Pending Requests";
        cout << "\n  5. Cancel Request";
        cout << "\n  6. Complete Request";
        cout << "\n  0. Return to Main Menu";

        choice = readNumber("\n\n  Select option: ");

        if (choice == 1)
        {
            ServiceRequest request{};

            request.parcelID = readText("\n  Parcel ID: ");

            Parcel parcel{};

            if (!parcelManager.findParcel(request.parcelID, parcel))
            {
                ConsoleStyle::showWarning("Parcel does not exist.");
                pauseScreen();
                continue;
            }

            if (parcel.status == ParcelStatus::Collected ||
                parcel.status == ParcelStatus::Delivered ||
                parcel.status == ParcelStatus::Returned ||
                parcel.status == ParcelStatus::Cancelled ||
                parcel.status == ParcelStatus::Missing)
            {
                ConsoleStyle::showWarning(
                    "A new service request cannot be created for this parcel status."
                );
                pauseScreen();
                continue;
            }

            request.recipientName = readText("  Recipient Name: ");
            request.recipientID = readText("  Recipient ID: ");
            request.contactNumber = readText("  Contact Number: ");
            request.serviceType = readServiceType();
            request.requestDate = readText("  Request Date: ");
            request.requestTime = readText("  Request Time: ");
            request.specialInstructions = readText("  Special Instructions: ");
            request.urgencyLevel = readNumber("  Urgency (1-5): ");

            if (request.urgencyLevel < 1 || request.urgencyLevel > 5)
            {
                ConsoleStyle::showWarning("Urgency must be between 1 and 5.");
            }
            else if (serviceManager.createRequest(request, parcelManager))
            {
                ParcelStatus newStatus = pendingStatusFor(request.serviceType);

                parcelManager.updateParcelStatus(
                    request.parcelID,
                    newStatus
                );

                recordSystemActivity(
                    activityManager,
                    request.parcelID,
                    "",
                    "",
                    "Service Request Created",
                    "Service requested: " + serviceTypeName(request.serviceType),
                    parcelStatusName(parcel.status),
                    parcelStatusName(newStatus)
                );

                ConsoleStyle::showSuccess(
                    "Service request created and parcel status updated."
                );
            }
            else
            {
                ConsoleStyle::showError(
                    "Request creation failed. Check recipient details or existing requests."
                );
            }

            pauseScreen();
        }
        else if (choice == 2)
        {
            ServiceRequest request{};

            if (serviceManager.getNextRequest(request))
            {
                recordSystemActivity(
                    activityManager,
                    request.parcelID,
                    request.requestID,
                    "",
                    "Request Processing",
                    "Request selected from the priority queue for processing.",
                    "Pending",
                    "Processing"
                );

                ConsoleStyle::showSuccess("Next priority request selected.");

                cout << "\n  Request ID: " << request.requestID;
                cout << "\n  Parcel ID: " << request.parcelID;
                cout << "\n  Recipient: " << request.recipientName;
                cout << "\n  Service: " << serviceTypeName(request.serviceType);
                cout << "\n  Urgency: " << request.urgencyLevel;
            }
            else
            {
                ConsoleStyle::showWarning("No pending requests available.");
            }

            pauseScreen();
        }
        else if (choice == 3)
        {
            serviceManager.displayAllRequests();
            pauseScreen();
        }
        else if (choice == 4)
        {
            serviceManager.displayPendingRequests();
            pauseScreen();
        }
        else if (choice == 5)
        {
            string id = readText("\n  Enter Request ID: ");
            ServiceRequest request{};

            if (!serviceManager.findRequest(id, request))
            {
                ConsoleStyle::showWarning("Request not found.");
                pauseScreen();
                continue;
            }

            if (serviceManager.cancelRequest(id))
            {
                resourceManager.releaseResource(id);

                Parcel parcel{};

                if (parcelManager.findParcel(request.parcelID, parcel))
                {
                    ParcelStatus oldStatus = parcel.status;

                    if (oldStatus == ParcelStatus::PendingCollection ||
                        oldStatus == ParcelStatus::PendingDelivery ||
                        oldStatus == ParcelStatus::SpecialHandling)
                    {
                        parcelManager.updateParcelStatus(
                            request.parcelID,
                            ParcelStatus::Registered
                        );
                    }

                    recordSystemActivity(
                        activityManager,
                        request.parcelID,
                        id,
                        "",
                        "Service Request Cancelled",
                        "Service request cancelled and assigned resource released if applicable.",
                        parcelStatusName(oldStatus),
                        "Request Cancelled"
                    );
                }

                ConsoleStyle::showSuccess(
                    "Request cancelled and resource release checked."
                );
            }
            else
            {
                ConsoleStyle::showWarning("Unable to cancel this request.");
            }

            pauseScreen();
        }
        else if (choice == 6)
        {
            string id = readText("\n  Enter Request ID: ");
            ServiceRequest request{};

            if (!serviceManager.findRequest(id, request))
            {
                ConsoleStyle::showWarning("Request not found.");
                pauseScreen();
                continue;
            }

            Parcel parcel{};

            if (!parcelManager.findParcel(request.parcelID, parcel))
            {
                ConsoleStyle::showError(
                    "The parcel linked to this request could not be found."
                );
                pauseScreen();
                continue;
            }

            if (serviceManager.completeRequest(id))
            {
                ParcelStatus oldStatus = parcel.status;
                ParcelStatus newStatus = completedStatusFor(request.serviceType);

                parcelManager.updateParcelStatus(
                    request.parcelID,
                    newStatus
                );

                resourceManager.releaseResource(id);

                recordSystemActivity(
                    activityManager,
                    request.parcelID,
                    id,
                    "",
                    "Service Request Completed",
                    "Service completed: " + serviceTypeName(request.serviceType),
                    parcelStatusName(oldStatus),
                    parcelStatusName(newStatus)
                );

                ConsoleStyle::showSuccess(
                    "Request completed, parcel status updated and resource released."
                );
            }
            else
            {
                ConsoleStyle::showWarning(
                    "Unable to complete this request. Check its current status."
                );
            }

            pauseScreen();
        }
        else if (choice != 0)
        {
            ConsoleStyle::showWarning("Invalid option.");
            pauseScreen();
        }

    } while (choice != 0);
}

// ================= RESOURCE ALLOCATION =================

void ConsoleUI::resourceMenu()
{
    int choice;

    do
    {
        ConsoleStyle::clearScreen();

        ConsoleStyle::showHeader(
            "RESOURCE ALLOCATION",
            "Manage counters and delivery personnel"
        );

        cout << "\n  1. Register Resource";
        cout << "\n  2. Assign Resource";
        cout << "\n  3. Release Resource";
        cout << "\n  4. Change Resource Availability";
        cout << "\n  5. Display All Resources";
        cout << "\n  6. Display Available Resources";
        cout << "\n  0. Return to Main Menu";

        choice = readNumber("\n\n  Select option: ");

        if (choice == 1)
        {
            Resource resource{};

            resource.resourceID = readText("\n  Resource ID: ");
            resource.resourceName = readText("  Resource Name: ");

            cout << "\n  RESOURCE TYPE";
            cout << "\n  1. Collection Counter";
            cout << "\n  2. Delivery Personnel";

            int type = readNumber("\n  Select type: ");

            if (type != 1 && type != 2)
            {
                ConsoleStyle::showWarning("Invalid resource type.");
                pauseScreen();
                continue;
            }

            resource.resourceType =
                (type == 2)
                ? ResourceType::DeliveryPersonnel
                : ResourceType::CollectionCounter;

            if (resourceManager.registerResource(resource))
            {
                recordSystemActivity(
                    activityManager,
                    "",
                    "",
                    resource.resourceID,
                    "Resource Registration",
                    "New resource registered: " + resource.resourceName,
                    "Not Registered",
                    "Available"
                );

                ConsoleStyle::showSuccess("Resource registered successfully.");
            }
            else
            {
                ConsoleStyle::showWarning(
                    "Resource registration failed. Check its details or duplicate ID."
                );
            }

            pauseScreen();
        }
        else if (choice == 2)
        {
            string requestID = readText("\n  Request ID: ");
            ServiceRequest request{};

            if (!serviceManager.findRequest(requestID, request))
            {
                ConsoleStyle::showWarning("Request not found.");
                pauseScreen();
                continue;
            }

            if (request.status != RequestStatus::Processing &&
                request.status != RequestStatus::Assigned)
            {
                ConsoleStyle::showWarning(
                    "Process the request before assigning a resource."
                );
                pauseScreen();
                continue;
            }

            cout << "\n  RESOURCE TYPE";
            cout << "\n  1. Collection Counter";
            cout << "\n  2. Delivery Personnel";

            int type = readNumber("\n  Select resource type: ");

            if (type != 1 && type != 2)
            {
                ConsoleStyle::showWarning("Invalid resource type.");
                pauseScreen();
                continue;
            }

            ResourceType requiredType =
                (type == 2)
                ? ResourceType::DeliveryPersonnel
                : ResourceType::CollectionCounter;

            Resource assigned{};

            if (resourceManager.assignResource(
                request.requestID,
                request.parcelID,
                requiredType,
                assigned))
            {
                if (serviceManager.updateRequestStatus(
                    requestID,
                    RequestStatus::Assigned))
                {
                    recordSystemActivity(
                        activityManager,
                        request.parcelID,
                        requestID,
                        assigned.resourceID,
                        "Resource Assignment",
                        "Resource assigned: " + assigned.resourceName,
                        "Available",
                        "Occupied",
                        true
                    );

                    ConsoleStyle::showSuccess("Resource assigned successfully.");

                    cout << "\n  Resource ID: " << assigned.resourceID;
                    cout << "\n  Resource Name: " << assigned.resourceName;
                }
                else
                {
                    resourceManager.releaseResource(requestID);

                    ConsoleStyle::showError(
                        "Request status could not be updated. Resource assignment rolled back."
                    );
                }
            }
            else
            {
                ConsoleStyle::showWarning(
                    "No suitable resource is available."
                );
            }

            pauseScreen();
        }
        else if (choice == 3)
        {
            string requestID = readText("\n  Request ID: ");
            ServiceRequest request{};

            if (!serviceManager.findRequest(requestID, request))
            {
                ConsoleStyle::showWarning("Request not found.");
                pauseScreen();
                continue;
            }

            if (resourceManager.releaseResource(requestID))
            {
                if (request.status == RequestStatus::Assigned)
                {
                    serviceManager.updateRequestStatus(
                        requestID,
                        RequestStatus::Processing
                    );
                }

                recordSystemActivity(
                    activityManager,
                    request.parcelID,
                    requestID,
                    "",
                    "Resource Release",
                    "Resource released and returned to the allocation pool.",
                    "Occupied",
                    "Available"
                );

                ConsoleStyle::showSuccess("Resource released successfully.");
            }
            else
            {
                ConsoleStyle::showWarning(
                    "No assigned resource could be released for this request."
                );
            }

            pauseScreen();
        }
        else if (choice == 4)
        {
            string id = readText("\n  Resource ID: ");

            cout << "\n  1. Set Available";
            cout << "\n  2. Set Unavailable";

            int status = readNumber("\n  Select status: ");

            if (status != 1 && status != 2)
            {
                ConsoleStyle::showWarning("Invalid availability option.");
                pauseScreen();
                continue;
            }

            ResourceStatus newStatus =
                (status == 1)
                ? ResourceStatus::Available
                : ResourceStatus::Unavailable;

            Resource resource{};

            if (!resourceManager.findResource(id, resource))
            {
                ConsoleStyle::showWarning("Resource not found.");
                pauseScreen();
                continue;
            }

            if (resourceManager.setResourceAvailability(id, newStatus))
            {
                recordSystemActivity(
                    activityManager,
                    resource.assignedParcelID,
                    resource.assignedRequestID,
                    id,
                    "Resource Availability Update",
                    "Resource availability changed.",
                    "Previous Availability",
                    (status == 1) ? "Available" : "Unavailable"
                );

                ConsoleStyle::showSuccess("Resource availability updated.");
            }
            else
            {
                ConsoleStyle::showWarning(
                    "Unable to update resource. It may currently be occupied."
                );
            }

            pauseScreen();
        }
        else if (choice == 5)
        {
            resourceManager.displayResources();
            pauseScreen();
        }
        else if (choice == 6)
        {
            resourceManager.displayAvailableResources();
            pauseScreen();
        }
        else if (choice != 0)
        {
            ConsoleStyle::showWarning("Invalid option.");
            pauseScreen();
        }

    } while (choice != 0);
}

// ================= ACTIVITY HISTORY =================

void ConsoleUI::activityMenu()
{
    int choice;

    do
    {
        ConsoleStyle::clearScreen();

        ConsoleStyle::showHeader(
            "ACTIVITY HISTORY",
            "Review parcel operations and activity records"
        );

        cout << "\n  1. Record Manual Activity";
        cout << "\n  2. Display All Activities";
        cout << "\n  3. View Parcel History";
        cout << "\n  4. Reverse Last Eligible Activity";
        cout << "\n  0. Return to Main Menu";

        choice = readNumber("\n\n  Select option: ");

        if (choice == 1)
        {
            ActivityRecord activity{};

            activity.parcelID = readText("\n  Parcel ID: ");

            Parcel parcel{};

            if (!parcelManager.findParcel(activity.parcelID, parcel))
            {
                ConsoleStyle::showWarning("Parcel not found.");
                pauseScreen();
                continue;
            }

            activity.requestID = readText("  Request ID (or leave blank): ");
            activity.resourceID = readText("  Resource ID (or leave blank): ");
            activity.activityType = readText("  Activity Type: ");
            activity.description = readText("  Description: ");
            activity.previousStatus = readText("  Previous Status: ");
            activity.newStatus = readText("  New Status: ");

            getCurrentDateTime(
                activity.activityDate,
                activity.activityTime
            );

            int reversible = readNumber(
                "  Can this activity be reversed? (1 = Yes, 0 = No): "
            );

            activity.isReversible = (reversible == 1);
            activity.isReversed = false;

            if (activityManager.logActivity(activity))
            {
                ConsoleStyle::showSuccess("Activity recorded successfully.");
            }
            else
            {
                ConsoleStyle::showWarning("Activity could not be recorded.");
            }

            pauseScreen();
        }
        else if (choice == 2)
        {
            activityManager.displayAllActivities();
            pauseScreen();
        }
        else if (choice == 3)
        {
            string id = readText("\n  Enter Parcel ID: ");

            if (!parcelManager.parcelExists(id))
            {
                ConsoleStyle::showWarning(
                    "Parcel is not currently in the active parcel records. Showing stored history if available."
                );
            }

            activityManager.displayParcelHistory(id);
            pauseScreen();
        }
        else if (choice == 4)
        {
            ActivityRecord activity{};

            if (activityManager.reverseLastActivity(
                activity,
                parcelManager,
                serviceManager,
                resourceManager))
            {
                ConsoleStyle::showSuccess(
                    "Activity reversed successfully. Previous system data has been restored."
                );

                cout << "\n  Activity ID: " << activity.activityID;
                cout << "\n  Activity Type: " << activity.activityType;
                cout << "\n  Parcel ID: " << activity.parcelID;

                if (!activity.requestID.empty())
                {
                    cout << "\n  Request ID: " << activity.requestID;
                }

                if (!activity.resourceID.empty())
                {
                    cout << "\n  Resource ID: " << activity.resourceID;
                }

                cout << "\n  Restored Previous Status: "
                    << activity.previousStatus;

                cout << "\n  Audit Record: Marked as Reversed";
            }
            else
            {
                ConsoleStyle::showWarning(
                    "No eligible activity could be reversed. The original records were not changed."
                );
            }

            pauseScreen();
        }
        else if (choice != 0)
        {
            ConsoleStyle::showWarning("Invalid option.");
            pauseScreen();
        }

    } while (choice != 0);
}

// ================= CATEGORY MANAGEMENT =================

void ConsoleUI::categoryMenu()
{
    int choice;

    do
    {
        ConsoleStyle::clearScreen();

        ConsoleStyle::showHeader(
            "PARCEL CATEGORY MANAGEMENT",
            "Browse the parcel classification trees"
        );

        cout << "\n  1. Display Standard Parcels";
        cout << "\n  2. Display Fragile Parcels";
        cout << "\n  3. Display Express Parcels";
        cout << "\n  4. Display Perishable Parcels";
        cout << "\n  5. Display Oversized Parcels";
        cout << "\n  6. Display All Categories";
        cout << "\n  0. Return to Main Menu";

        choice = readNumber("\n\n  Select option: ");

        switch (choice)
        {
        case 1:
            categoryManager.displayCategory(ParcelType::Standard);
            break;

        case 2:
            categoryManager.displayCategory(ParcelType::Fragile);
            break;

        case 3:
            categoryManager.displayCategory(ParcelType::Express);
            break;

        case 4:
            categoryManager.displayCategory(ParcelType::Perishable);
            break;

        case 5:
            categoryManager.displayCategory(ParcelType::Oversized);
            break;

        case 6:
            categoryManager.displayAllCategories();
            break;

        case 0:
            break;

        default:
            ConsoleStyle::showWarning("Invalid option.");
            break;
        }

        if (choice != 0)
            pauseScreen();

    } while (choice != 0);
}

// ================= SYSTEM REPORTS =================

void ConsoleUI::reportMenu()
{
    ConsoleStyle::clearScreen();

    ConsoleStyle::showHeader(
        "SYSTEM REPORT",
        "Live overview of PARCELFLOW operations"
    );

    cout << "\n  PARCEL SUMMARY";
    cout << "\n  -----------------------------------------------";

    cout << "\n  Total Registered Parcels: "
        << parcelManager.getParcelCount();

    cout << "\n  Categorised Parcels: "
        << categoryManager.getTotalParcelCount();

    cout << "\n\n  SERVICE SUMMARY";
    cout << "\n  -----------------------------------------------";

    cout << "\n  Total Service Requests: "
        << serviceManager.getRequestCount();

    cout << "\n\n  RESOURCE SUMMARY";
    cout << "\n  -----------------------------------------------";

    cout << "\n  Total Registered Resources: "
        << resourceManager.getResourceCount();

    int availableCounters =
        resourceManager.getAvailableCount(
            ResourceType::CollectionCounter
        );

    int availablePersonnel =
        resourceManager.getAvailableCount(
            ResourceType::DeliveryPersonnel
        );

    cout << "\n  Available Collection Counters: "
        << availableCounters;

    cout << "\n  Available Delivery Personnel: "
        << availablePersonnel;

    cout << "\n  Total Available Resources: "
        << availableCounters + availablePersonnel;

    cout << "\n\n  ACTIVITY SUMMARY";
    cout << "\n  -----------------------------------------------";

    cout << "\n  Total Activity Records: "
        << activityManager.getActivityCount();

    cout << "\n\n  ===============================================";

    pauseScreen();
}
