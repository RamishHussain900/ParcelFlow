#pragma once

#include "Parcel.h"
#include "ServiceRequest.h"
#include "Resource.h"
#include "ActivityRecord.h"
#include "LinkedList.h"

class FileManager
{
private:
    const char* parcelFile;
    const char* requestFile;
    const char* resourceFile;
    const char* activityFile;

public:
    FileManager();

    bool saveParcels(const LinkedList<Parcel>& parcels);
    bool loadParcels(LinkedList<Parcel>& parcels);

    bool saveRequests(const LinkedList<ServiceRequest>& requests);
    bool loadRequests(LinkedList<ServiceRequest>& requests);

    bool saveResources(const LinkedList<Resource>& resources);
    bool loadResources(LinkedList<Resource>& resources);

    bool saveActivities(const LinkedList<ActivityRecord>& activities);
    bool loadActivities(LinkedList<ActivityRecord>& activities);
};