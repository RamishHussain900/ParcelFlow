#pragma once

#include "ParcelManager.h"
#include "ServiceManager.h"
#include "ResourceManager.h"
#include "ActivityManager.h"
#include "CategoryManager.h"
#include "FileManager.h"

class ConsoleUI
{
private:
    ParcelManager& parcelManager;
    ServiceManager& serviceManager;
    ResourceManager& resourceManager;
    ActivityManager& activityManager;
    CategoryManager& categoryManager;

    FileManager fileManager;
    bool persistenceEnabled;

    void saveAllData();
    void pauseScreen();

    void parcelMenu();
    void serviceMenu();
    void resourceMenu();
    void activityMenu();
    void categoryMenu();
    void reportMenu();

public:
    ConsoleUI(
        ParcelManager& parcels,
        ServiceManager& services,
        ResourceManager& resources,
        ActivityManager& activities,
        CategoryManager& categories,
        bool persistenceReady = true
    );

    void run();
};