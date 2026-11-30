
#pragma once

#include <string>
#include "Parcel.h"
#include "LinkedList.h"
#include "Queue.h"
#include "BinarySearchTree.h"

class ParcelManager
{
private:
    BinarySearchTree parcelTree;
    LinkedList<std::string> registrationOrder;
    Queue<std::string> collectionQueue;

    bool validateParcel(const Parcel& parcel) const;

public:
    ParcelManager();

    bool registerParcel(const Parcel& parcel);
    bool findParcel(const std::string& parcelID, Parcel& result) const;
    bool updateParcel(const Parcel& parcel);

    bool updateParcelStatus(
        const std::string& parcelID,
        ParcelStatus newStatus
    );

    bool removeParcel(const std::string& parcelID);
    bool parcelExists(const std::string& parcelID) const;

    bool addToCollectionQueue(const std::string& parcelID);
    bool getNextCollectionParcel(std::string& parcelID);

    void displayAllParcels() const;
    void displayRegistrationOrder() const;

    int getParcelCount() const;
    int getCollectionQueueSize() const;
    bool isEmpty() const;

    // Persistence support
    void exportParcels(LinkedList<Parcel>& output) const;
    void importParcels(const LinkedList<Parcel>& input);
};
