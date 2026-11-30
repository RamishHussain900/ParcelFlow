#pragma once

template <typename T>
class CircularQueue
{
private:
    T* elements;
    int frontIndex;
    int rearIndex;
    int count;
    int capacity;

public:
    explicit CircularQueue(int maxSize = 10)
        : elements(nullptr),
        frontIndex(0),
        rearIndex(-1),
        count(0),
        capacity(maxSize > 0 ? maxSize : 10)
    {
        elements = new T[capacity];
    }

    ~CircularQueue()
    {
        delete[] elements;
    }

    // Prevent unsafe copying of the dynamic array.
    CircularQueue(const CircularQueue&) = delete;
    CircularQueue& operator=(const CircularQueue&) = delete;

    // Insert an element at the rear.
    bool enqueue(const T& value)
    {
        if (isFull())
            return false;

        rearIndex = (rearIndex + 1) % capacity;
        elements[rearIndex] = value;
        count++;

        return true;
    }

    // Remove the front element.
    bool dequeue(T& value)
    {
        if (isEmpty())
            return false;

        value = elements[frontIndex];

        frontIndex = (frontIndex + 1) % capacity;
        count--;

        if (count == 0)
        {
            frontIndex = 0;
            rearIndex = -1;
        }

        return true;
    }

    // View the front element without removing it.
    bool peek(T& value) const
    {
        if (isEmpty())
            return false;

        value = elements[frontIndex];
        return true;
    }

    bool isEmpty() const
    {
        return count == 0;
    }

    bool isFull() const
    {
        return count == capacity;
    }

    int size() const
    {
        return count;
    }

    int getCapacity() const
    {
        return capacity;
    }

    // Remove all elements.
    void clear()
    {
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }
};