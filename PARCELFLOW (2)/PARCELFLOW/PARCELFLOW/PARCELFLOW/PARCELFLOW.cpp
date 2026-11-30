#include <iostream>
#include <string>
#include <windows.h>

#include "ConsoleStyle.h"
#include "ParcelManager.h"
#include "ServiceManager.h"
#include "ResourceManager.h"
#include "ActivityManager.h"
#include "CategoryManager.h"
#include "ConsoleUI.h"
#include "FileManager.h"
#include "LinkedList.h"

using namespace std;

void showStartupScreen()
{
    ConsoleStyle::clearScreen();

    cout << "\n\n\n";

    ConsoleStyle::setColour(ConsoleStyle::CYAN);
    cout << "  ================================================================================\n";

    cout << "\n\n";

    ConsoleStyle::setColour(ConsoleStyle::WHITE);
    cout << "                              P A R C E L F L O W\n";

    ConsoleStyle::setColour(ConsoleStyle::LIGHT_BLUE);
    cout << "\n                         SMART CAMPUS LOGISTICS PLATFORM\n";

    ConsoleStyle::setColour(ConsoleStyle::GREY);
    cout << "\n                    EVERY PARCEL. EVERY JOURNEY. UNDER CONTROL.\n";

    ConsoleStyle::setColour(ConsoleStyle::CYAN);
    cout << "\n\n  ================================================================================\n";

    ConsoleStyle::setColour(ConsoleStyle::GREEN);
    cout << "\n\n       [OK]  Parcel Intake & Sorting\n";
    cout << "       [OK]  Service & Collection Management\n";
    cout << "       [OK]  Counter & Delivery Resources\n";
    cout << "       [OK]  Activity & Record Management\n";
    cout << "       [OK]  Parcel Category Organisation\n";

    ConsoleStyle::setColour(ConsoleStyle::CYAN);
    cout << "\n\n  --------------------------------------------------------------------------------\n";

    ConsoleStyle::setColour(ConsoleStyle::GREY);
    cout << "\n                         PARCELFLOW  |  VERSION 1.0\n";

    ConsoleStyle::setColour(ConsoleStyle::YELLOW);
    cout << "\n                       Press ENTER to launch the system... ";

    ConsoleStyle::resetColour();
    cin.get();
}

void showExitScreen()
{
    ConsoleStyle::clearScreen();

    cout << "\n\n\n";

    ConsoleStyle::setColour(ConsoleStyle::CYAN);
    cout << "  ================================================================================\n\n";

    ConsoleStyle::setColour(ConsoleStyle::WHITE);
    cout << "                              PARCELFLOW\n";

    ConsoleStyle::setColour(ConsoleStyle::CYAN);
    cout << "\n  ================================================================================\n";

    ConsoleStyle::setColour(ConsoleStyle::GREEN);
    cout << "\n                              SESSION COMPLETED\n";

    ConsoleStyle::setColour(ConsoleStyle::GREY);
    cout << "\n                         Thank you for using PARCELFLOW.\n";
    cout << "                       Every parcel. Every journey.\n";

    ConsoleStyle::setColour(ConsoleStyle::YELLOW);
    cout << "\n                         Press ENTER to close... ";

    ConsoleStyle::resetColour();

    string input;
    getline(cin, input);
}

int main()
{
    ConsoleStyle::setTitle(
        "PARCELFLOW | Smart Campus Parcel Management System"
    );

    system("mode con: cols=100 lines=40");

    showStartupScreen();

    // ============================================
    // CREATE SYSTEM MANAGERS
    // ============================================

    ParcelManager parcelManager;
    ServiceManager serviceManager;
    ResourceManager resourceManager;
    ActivityManager activityManager;
    CategoryManager categoryManager;

    FileManager fileManager;

    // Temporary linked lists for file storage.
    LinkedList<Parcel> savedParcels;
    LinkedList<ServiceRequest> savedRequests;
    LinkedList<Resource> savedResources;
    LinkedList<ActivityRecord> savedActivities;

    // ============================================
    // LOAD SAVED DATA
    // ============================================

    bool parcelsLoaded = fileManager.loadParcels(savedParcels);
    bool requestsLoaded = fileManager.loadRequests(savedRequests);
    bool resourcesLoaded = fileManager.loadResources(savedResources);
    bool activitiesLoaded = fileManager.loadActivities(savedActivities);

    if (parcelsLoaded)
        parcelManager.importParcels(savedParcels);

    if (requestsLoaded)
        serviceManager.importRequests(savedRequests);

    if (resourcesLoaded)
        resourceManager.importResources(savedResources);

    if (activitiesLoaded)
        activityManager.importActivities(savedActivities);

    // Rebuild the category trees using the loaded parcels.
    if (parcelsLoaded)
    {
        savedParcels.forEach(
            [&categoryManager](const Parcel& parcel)
            {
                categoryManager.addParcelToCategory(parcel);
            }
        );
    }

    bool storageReady =
        parcelsLoaded &&
        requestsLoaded &&
        resourcesLoaded &&
        activitiesLoaded;

    ConsoleStyle::setColour(ConsoleStyle::GREEN);

    cout << "\n\n  [STORAGE] ";

    if (storageReady)
    {
        cout << "Saved records loaded successfully.\n";
    }
    else
    {
        ConsoleStyle::setColour(ConsoleStyle::YELLOW);
        cout << "A storage file could not be loaded. "
            << "Existing files will be protected from overwriting.\n";
    }

    ConsoleStyle::resetColour();

    // ============================================
    // START APPLICATION
    // ============================================

    ConsoleUI application(
        parcelManager,
        serviceManager,
        resourceManager,
        activityManager,
        categoryManager
    );

    application.run();

    // ============================================
    // SAVE DATA BEFORE EXIT
    // ============================================

    if (storageReady)
    {
        parcelManager.exportParcels(savedParcels);
        serviceManager.exportRequests(savedRequests);
        resourceManager.exportResources(savedResources);
        activityManager.exportActivities(savedActivities);

        bool parcelsSaved = fileManager.saveParcels(savedParcels);
        bool requestsSaved = fileManager.saveRequests(savedRequests);
        bool resourcesSaved = fileManager.saveResources(savedResources);
        bool activitiesSaved = fileManager.saveActivities(savedActivities);

        if (
            parcelsSaved &&
            requestsSaved &&
            resourcesSaved &&
            activitiesSaved
            )
        {
            ConsoleStyle::setColour(ConsoleStyle::GREEN);
            cout << "\n  [STORAGE] All records saved successfully.\n";
        }
        else
        {
            ConsoleStyle::setColour(ConsoleStyle::RED);
            cout << "\n  [STORAGE] Warning: Some records could not be saved.\n";
        }

        ConsoleStyle::resetColour();
    }
    else
    {
        ConsoleStyle::setColour(ConsoleStyle::YELLOW);
        cout << "\n  [STORAGE] Saving skipped to protect existing data files.\n";
        ConsoleStyle::resetColour();
    }

    showExitScreen();

    return 0;
}