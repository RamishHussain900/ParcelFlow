
#include "ParcelManager.h"
#include <iostream>

ParcelManager::ParcelManager() {}

bool ParcelManager::validateParcel(const Parcel& parcel) const
{
    return !parcel.parcelID.empty()
        && !parcel.recipientName.empty()
        && !parcel.recipientID.empty()
        && !parcel.contactNumber.empty()
        && !parcel.deliveryLocation.empty()
        && !parcel.arrivalDate.empty()
        && !parcel.arrivalTime.empty();
}

bool ParcelManager::registerParcel(const Parcel& parcel)
{
    if (!validateParcel(parcel))
    {
        std::cout << "\nRegistration failed: Missing information.\n";
        return false;
    }

    if (parcelExists(parcel.parcelID))
    {
        std::cout << "\nRegistration failed: Duplicate parcel ID.\n";
        return false;
    }

    Parcel newParcel = parcel;
    newParcel.isRegistered = true;

    if (!parcelTree.insert(newParcel))
        return false;

    registrationOrder.insert(newParcel.parcelID);

    std::cout << "\nParcel registered successfully. ID: "
        << newParcel.parcelID << '\n';

    return true;
}

bool ParcelManager::findParcel(
    const std::string& parcelID,
    Parcel& result
) const
{
    if (parcelID.empty())
        return false;

    return parcelTree.search(parcelID, result);
}

bool ParcelManager::updateParcel(const Parcel& parcel)
{
    if (!validateParcel(parcel))
    {
        std::cout << "\nUpdate failed: Missing information.\n";
        return false;
    }

    if (!parcelTree.update(parcel.parcelID, parcel))
    {
        std::cout << "\nUpdate failed: Parcel not found.\n";
        return false;
    }

    std::cout << "\nParcel updated successfully.\n";
    return true;
}

bool ParcelManager::updateParcelStatus(
    const std::string& parcelID,
    ParcelStatus newStatus
)
{
    Parcel parcel;

    if (!findParcel(parcelID, parcel))
    {
        std::cout << "\nParcel not found.\n";
        return false;
    }

    parcel.status = newStatus;

    return parcelTree.update(parcelID, parcel);
}

bool ParcelManager::removeParcel(const std::string& parcelID)
{
    if (!parcelTree.remove(parcelID))
    {
        std::cout << "\nParcel not found. Removal unsuccessful.\n";
        return false;
    }

    registrationOrder.remove(parcelID);

    std::cout << "\nParcel record removed successfully.\n";
    return true;
}

bool ParcelManager::parcelExists(const std::string& parcelID) const
{
    Parcel result;
    return findParcel(parcelID, result);
}

bool ParcelManager::addToCollectionQueue(const std::string& parcelID)
{
    Parcel parcel;

    if (!findParcel(parcelID, parcel))
    {
        std::cout << "\nParcel not found.\n";
        return false;
    }

    if (parcel.status == ParcelStatus::Collected ||
        parcel.status == ParcelStatus::Delivered ||
        parcel.status == ParcelStatus::Returned ||
        parcel.status == ParcelStatus::Cancelled ||
        parcel.status == ParcelStatus::Missing ||
        parcel.status == ParcelStatus::PendingCollection)
    {
        std::cout << "\nParcel cannot be added to the collection queue.\n";
        return false;
    }

    if (!collectionQueue.enqueue(parcelID))
    {
        std::cout << "\nUnable to add parcel to queue.\n";
        return false;
    }

    parcel.status = ParcelStatus::PendingCollection;
    parcelTree.update(parcelID, parcel);

    std::cout << "\nParcel added to collection queue.\n";
    return true;
}

bool ParcelManager::getNextCollectionParcel(std::string& parcelID)
{
    while (collectionQueue.dequeue(parcelID))
    {
        Parcel parcel;

        if (findParcel(parcelID, parcel) &&
            parcel.status == ParcelStatus::PendingCollection)
        {
            return true;
        }
    }

    std::cout << "\nCollection queue is empty.\n";
    return false;
}

void ParcelManager::displayAllParcels() const
{
    if (parcelTree.isEmpty())
    {
        std::cout << "\nNo parcel records available.\n";
        return;
    }

    std::cout << "\n========== PARCEL RECORDS ==========\n";

    parcelTree.forEachInOrder([](const Parcel& parcel)
        {
            std::cout << "\nParcel ID: " << parcel.parcelID
                << "\nRecipient: " << parcel.recipientName
                << "\nRecipient ID: " << parcel.recipientID
                << "\nContact: " << parcel.contactNumber
                << "\nLocation: " << parcel.deliveryLocation
                << "\nArrival Date: " << parcel.arrivalDate
                << "\nArrival Time: " << parcel.arrivalTime
                << "\nDescription: " << parcel.description
                << "\nRegistered: "
                << (parcel.isRegistered ? "Yes" : "No")
                << "\n-----------------------------------\n";
        });

    std::cout << "\nTotal parcels: " << parcelTree.size() << '\n';
}

void ParcelManager::displayRegistrationOrder() const
{
    std::cout << "\n========== REGISTRATION ORDER ==========\n";

    registrationOrder.forEach([](const std::string& id)
        {
            std::cout << id << '\n';
        });
}

int ParcelManager::getParcelCount() const
{
    return parcelTree.size();
}

int ParcelManager::getCollectionQueueSize() const
{
    return collectionQueue.size();
}

bool ParcelManager::isEmpty() const
{
    return parcelTree.isEmpty();
}

// EXPORT PARCELS FOR FILE STORAGE

void ParcelManager::exportParcels(LinkedList<Parcel>& output) const
{
    output.clear();

    registrationOrder.forEach(
        [this, &output](const std::string& parcelID)
        {
            Parcel parcel;

            if (findParcel(parcelID, parcel))
                output.insert(parcel);
        }
    );
}

// IMPORT PARCELS FROM FILE STORAGE

void ParcelManager::importParcels(const LinkedList<Parcel>& input)
{
    input.forEach(
        [this](const Parcel& parcel)
        {
            if (!validateParcel(parcel))
                return;

            if (parcelExists(parcel.parcelID))
                return;

            if (parcelTree.insert(parcel))
            {
                registrationOrder.insert(parcel.parcelID);

                if (parcel.status == ParcelStatus::PendingCollection)
                    collectionQueue.enqueue(parcel.parcelID);
            }
        }
    );
}
