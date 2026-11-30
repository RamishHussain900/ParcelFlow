#pragma once

template <typename T>
class Queue
{
private:
    struct Node
    {
        T data;
        Node* next;

        Node(const T& value)
            : data(value), next(nullptr)
        {
        }
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    Queue()
        : frontNode(nullptr), rearNode(nullptr), count(0)
    {
    }

    ~Queue()
    {
        clear();
    }

    // Prevent unsafe copying of dynamically allocated nodes.
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Insert an element at the rear.
    bool enqueue(const T& value)
    {
        Node* newNode = new Node(value);

        if (newNode == nullptr)
            return false;

        if (rearNode == nullptr)
        {
            frontNode = rearNode = newNode;
        }
        else
        {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;
        return true;
    }

    // Remove and return the front element.
    bool dequeue(T& value)
    {
        if (isEmpty())
            return false;

        Node* temp = frontNode;
        value = temp->data;

        frontNode = frontNode->next;

        if (frontNode == nullptr)
            rearNode = nullptr;

        delete temp;
        count--;

        return true;
    }

    // View the front element without removing it.
    bool peek(T& value) const
    {
        if (isEmpty())
            return false;

        value = frontNode->data;
        return true;
    }

    // Check whether the queue is empty.
    bool isEmpty() const
    {
        return frontNode == nullptr;
    }

    // Return the number of elements.
    int size() const
    {
        return count;
    }

    // Remove all elements.
    void clear()
    {
        while (frontNode != nullptr)
        {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }

        rearNode = nullptr;
        count = 0;
    }
};
