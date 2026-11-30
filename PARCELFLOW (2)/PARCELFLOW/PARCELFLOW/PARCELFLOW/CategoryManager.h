#pragma once

#include <string>
#include "Parcel.h"
#include "BinarySearchTree.h"

class CategoryManager
{
private:
    BinarySearchTree standardTree;
    BinarySearchTree fragileTree;
    BinarySearchTree expressTree;
    BinarySearchTree perishableTree;
    BinarySearchTree oversizedTree;

    BinarySearchTree* getCategoryTree(ParcelType type);
    const BinarySearchTree* getCategoryTree(ParcelType type) const;

public:
    CategoryManager();

    bool addParcelToCategory(const Parcel& parcel);

    bool findParcel(
        const std::string& parcelID,
        Parcel& result
    ) const;

    bool updateParcelCategory(
        const std::string& parcelID,
        ParcelType newType
    );

    bool removeParcel(const std::string& parcelID);

    void displayCategory(ParcelType type) const;
    void displayAllCategories() const;

    int getCategoryCount(ParcelType type) const;
    int getTotalParcelCount() const;

    bool isEmpty() const;
};