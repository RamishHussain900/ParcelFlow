#pragma once

template <typename T>
class Stack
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

    Node* topNode;
    int count;

public:
    Stack()
        : topNode(nullptr), count(0)
    {
    }

    ~Stack()
    {
        clear();
    }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // Add an element to the top.
    bool push(const T& value)
    {
        Node* newNode = new Node(value);

        if (newNode == nullptr)
            return false;

        newNode->next = topNode;
        topNode = newNode;
        count++;

        return true;
    }

    // Remove the top element.
    bool pop(T& value)
    {
        if (isEmpty())
            return false;

        Node* temp = topNode;
        value = temp->data;

        topNode = topNode->next;

        delete temp;
        count--;

        return true;
    }

    // View the top element without removing it.
    bool peek(T& value) const
    {
        if (isEmpty())
            return false;

        value = topNode->data;
        return true;
    }

    bool isEmpty() const
    {
        return topNode == nullptr;
    }

    int size() const
    {
        return count;
    }

    // Remove all elements.
    void clear()
    {
        while (topNode != nullptr)
        {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }

        count = 0;
    }
};
