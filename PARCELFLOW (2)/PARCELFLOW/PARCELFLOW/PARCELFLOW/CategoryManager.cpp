#include <iostream>
#include "CategoryManager.h"

using namespace std;

CategoryManager::CategoryManager()
{
}

BinarySearchTree* CategoryManager::getCategoryTree(ParcelType type)
{
    switch (type)
    {
    case ParcelType::Standard:
        return &standardTree;

    case ParcelType::Fragile:
        return &fragileTree;

    case ParcelType::Express:
        return &expressTree;

    case ParcelType::Perishable:
        return &perishableTree;

    case ParcelType::Oversized:
        return &oversizedTree;

    default:
        return nullptr;
    }
}

const BinarySearchTree* CategoryManager::getCategoryTree(
    ParcelType type
) const
{
    switch (type)
    {
    case ParcelType::Standard:
        return &standardTree;

    case ParcelType::Fragile:
        return &fragileTree;

    case ParcelType::Express:
        return &expressTree;

    case ParcelType::Perishable:
        return &perishableTree;

    case ParcelType::Oversized:
        return &oversizedTree;

    default:
        return nullptr;
    }
}

bool CategoryManager::addParcelToCategory(const Parcel& parcel)
{
    if (parcel.parcelID.empty())
        return false;

    Parcel existing;

    if (findParcel(parcel.parcelID, existing))
        return false;

    BinarySearchTree* tree = getCategoryTree(parcel.parcelType);

    if (tree == nullptr)
        return false;

    return tree->insert(parcel);
}

bool CategoryManager::findParcel(
    const string& parcelID,
    Parcel& result
) const
{
    if (parcelID.empty())
        return false;

    if (standardTree.search(parcelID, result))
        return true;

    if (fragileTree.search(parcelID, result))
        return true;

    if (expressTree.search(parcelID, result))
        return true;

    if (perishableTree.search(parcelID, result))
        return true;

    if (oversizedTree.search(parcelID, result))
        return true;

    return false;
}

bool CategoryManager::updateParcelCategory(
    const string& parcelID,
    ParcelType newType
)
{
    if (parcelID.empty())
        return false;

    BinarySearchTree* newTree = getCategoryTree(newType);

    if (newTree == nullptr)
        return false;

    Parcel parcel;

    if (!findParcel(parcelID, parcel))
        return false;

    if (parcel.parcelType == newType)
        return true;

    BinarySearchTree* oldTree = getCategoryTree(parcel.parcelType);

    if (oldTree == nullptr)
        return false;

    Parcel updatedParcel = parcel;
    updatedParcel.parcelType = newType;

    if (!oldTree->remove(parcelID))
        return false;

    if (!newTree->insert(updatedParcel))
    {
        oldTree->insert(parcel);
        return false;
    }

    return true;
}

bool CategoryManager::removeParcel(const string& parcelID)
{
    if (parcelID.empty())
        return false;

    Parcel parcel;

    if (!findParcel(parcelID, parcel))
        return false;

    BinarySearchTree* tree = getCategoryTree(parcel.parcelType);

    if (tree == nullptr)
        return false;

    return tree->remove(parcelID);
}

void CategoryManager::displayCategory(ParcelType type) const
{
    const BinarySearchTree* tree = getCategoryTree(type);

    if (tree == nullptr)
    {
        cout << "\n  Invalid parcel category.\n";
        return;
    }

    cout << "\n  ============ CATEGORY RECORDS ============\n";

    switch (type)
    {
    case ParcelType::Standard:
        cout << "\n  Category: STANDARD\n";
        break;

    case ParcelType::Fragile:
        cout << "\n  Category: FRAGILE\n";
        break;

    case ParcelType::Express:
        cout << "\n  Category: EXPRESS\n";
        break;

    case ParcelType::Perishable:
        cout << "\n  Category: PERISHABLE\n";
        break;

    case ParcelType::Oversized:
        cout << "\n  Category: OVERSIZED\n";
        break;
    }

    if (tree->isEmpty())
    {
        cout << "\n  No parcels in this category.\n";
        return;
    }

    tree->displayInOrder();
}

void CategoryManager::displayAllCategories() const
{
    cout << "\n";
    cout << "  ================================================\n";
    cout << "             PARCEL CATEGORY DIRECTORY             \n";
    cout << "  ================================================\n";

    displayCategory(ParcelType::Standard);
    displayCategory(ParcelType::Fragile);
    displayCategory(ParcelType::Express);
    displayCategory(ParcelType::Perishable);
    displayCategory(ParcelType::Oversized);

    cout << "\n  ================================================\n";
    cout << "  Total Categorised Parcels: "
        << getTotalParcelCount() << "\n";
}

int CategoryManager::getCategoryCount(ParcelType type) const
{
    const BinarySearchTree* tree = getCategoryTree(type);

    if (tree == nullptr)
        return 0;

    return tree->size();
}

int CategoryManager::getTotalParcelCount() const
{
    return standardTree.size()
        + fragileTree.size()
        + expressTree.size()
        + perishableTree.size()
        + oversizedTree.size();
}

bool CategoryManager::isEmpty() const
{
    return getTotalParcelCount() == 0;
}