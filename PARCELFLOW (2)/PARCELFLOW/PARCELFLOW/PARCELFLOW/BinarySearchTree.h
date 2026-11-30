#pragma once

#include <iostream>
#include <string>
#include "Parcel.h"

class BinarySearchTree
{
private:
    struct TreeNode
    {
        Parcel data;
        TreeNode* left;
        TreeNode* right;

        TreeNode(const Parcel& parcel)
            : data(parcel), left(nullptr), right(nullptr) {
        }
    };

    TreeNode* root;
    int count;

    TreeNode* insertNode(
        TreeNode* node,
        const Parcel& parcel,
        bool& inserted)
    {
        if (node == nullptr)
        {
            inserted = true;
            return new TreeNode(parcel);
        }

        if (parcel.parcelID < node->data.parcelID)
            node->left = insertNode(node->left, parcel, inserted);
        else if (parcel.parcelID > node->data.parcelID)
            node->right = insertNode(node->right, parcel, inserted);

        return node;
    }

    TreeNode* searchNode(
        TreeNode* node,
        const std::string& id) const
    {
        if (node == nullptr || node->data.parcelID == id)
            return node;

        if (id < node->data.parcelID)
            return searchNode(node->left, id);

        return searchNode(node->right, id);
    }

    TreeNode* findMinimum(TreeNode* node) const
    {
        while (node != nullptr && node->left != nullptr)
            node = node->left;

        return node;
    }

    TreeNode* removeNode(
        TreeNode* node,
        const std::string& id,
        bool& removed)
    {
        if (node == nullptr)
            return nullptr;

        if (id < node->data.parcelID)
            node->left = removeNode(node->left, id, removed);
        else if (id > node->data.parcelID)
            node->right = removeNode(node->right, id, removed);
        else
        {
            removed = true;

            if (node->left == nullptr)
            {
                TreeNode* replacement = node->right;
                delete node;
                return replacement;
            }

            if (node->right == nullptr)
            {
                TreeNode* replacement = node->left;
                delete node;
                return replacement;
            }

            TreeNode* successor = findMinimum(node->right);
            node->data = successor->data;

            bool successorRemoved = false;
            node->right = removeNode(
                node->right,
                successor->data.parcelID,
                successorRemoved
            );
        }

        return node;
    }

    void displayNode(TreeNode* node) const
    {
        if (node == nullptr)
            return;

        displayNode(node->left);

        std::cout << node->data.parcelID
            << " | " << node->data.recipientName
            << " | " << node->data.deliveryLocation << '\n';

        displayNode(node->right);
    }

    template <typename Function>
    void traverseNode(TreeNode* node, Function& function) const
    {
        if (node == nullptr)
            return;

        traverseNode(node->left, function);
        function(node->data);
        traverseNode(node->right, function);
    }

    void destroyTree(TreeNode* node)
    {
        if (node == nullptr)
            return;

        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(nullptr), count(0) {}

    ~BinarySearchTree()
    {
        clear();
    }

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    bool insert(const Parcel& parcel)
    {
        if (parcel.parcelID.empty())
            return false;

        bool inserted = false;
        root = insertNode(root, parcel, inserted);

        if (inserted)
            count++;

        return inserted;
    }

    bool search(const std::string& id, Parcel& result) const
    {
        TreeNode* found = searchNode(root, id);

        if (found == nullptr)
            return false;

        result = found->data;
        return true;
    }

    bool update(const std::string& id, const Parcel& updatedParcel)
    {
        if (id.empty() || updatedParcel.parcelID != id)
            return false;

        TreeNode* found = searchNode(root, id);

        if (found == nullptr)
            return false;

        found->data = updatedParcel;
        return true;
    }

    bool remove(const std::string& id)
    {
        if (id.empty())
            return false;

        bool removed = false;
        root = removeNode(root, id, removed);

        if (removed)
            count--;

        return removed;
    }

    void displayInOrder() const
    {
        if (isEmpty())
        {
            std::cout << "No parcels stored in the tree.\n";
            return;
        }

        std::cout << "\nPARCEL ID | RECIPIENT | LOCATION\n";
        std::cout << "--------------------------------------\n";

        displayNode(root);
    }

    template <typename Function>
    void forEachInOrder(Function function) const
    {
        traverseNode(root, function);
    }

    bool isEmpty() const
    {
        return root == nullptr;
    }

    int size() const
    {
        return count;
    }

    void clear()
    {
        destroyTree(root);
        root = nullptr;
        count = 0;
    }
};