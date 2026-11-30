#pragma once

template <typename T>
class PriorityQueue
{
private:
    struct Node
    {
        T data;
        int priority;
        unsigned long long sequence;

        Node()
            : data(), priority(0), sequence(0)
        {
        }

        Node(const T& value, int priorityValue,
            unsigned long long order)
            : data(value),
            priority(priorityValue),
            sequence(order)
        {
        }
    };

    Node* heap;
    int count;
    int capacity;
    unsigned long long nextSequence;

    bool hasHigherPriority(const Node& first,
        const Node& second) const
    {
        if (first.priority != second.priority)
            return first.priority > second.priority;

        return first.sequence < second.sequence;
    }

    void swapNodes(int first, int second)
    {
        Node temp = heap[first];
        heap[first] = heap[second];
        heap[second] = temp;
    }

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;

            if (!hasHigherPriority(heap[index], heap[parent]))
                break;

            swapNodes(index, parent);
            index = parent;
        }
    }

    void heapifyDown(int index)
    {
        while (true)
        {
            int left = (2 * index) + 1;
            int right = (2 * index) + 2;
            int highest = index;

            if (left < count &&
                hasHigherPriority(heap[left], heap[highest]))
            {
                highest = left;
            }

            if (right < count &&
                hasHigherPriority(heap[right], heap[highest]))
            {
                highest = right;
            }

            if (highest == index)
                break;

            swapNodes(index, highest);
            index = highest;
        }
    }

    bool resize()
    {
        int newCapacity = capacity * 2;
        Node* newHeap = new Node[newCapacity];

        if (newHeap == nullptr)
            return false;

        for (int i = 0; i < count; i++)
            newHeap[i] = heap[i];

        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;

        return true;
    }

public:
    explicit PriorityQueue(int initialCapacity = 10)
        : heap(nullptr),
        count(0),
        capacity(initialCapacity > 0 ? initialCapacity : 10),
        nextSequence(0)
    {
        heap = new Node[capacity];
    }

    ~PriorityQueue()
    {
        delete[] heap;
    }

    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    // Insert an element with its priority.
    bool enqueue(const T& value, int priority)
    {
        if (count == capacity && !resize())
            return false;

        heap[count] = Node(value, priority, nextSequence++);
        heapifyUp(count);
        count++;

        return true;
    }

    // Remove the highest-priority element.
    bool dequeue(T& value)
    {
        if (isEmpty())
            return false;

        value = heap[0].data;
        count--;

        if (count > 0)
        {
            heap[0] = heap[count];
            heapifyDown(0);
        }

        return true;
    }

    // View the highest-priority element.
    bool peek(T& value) const
    {
        if (isEmpty())
            return false;

        value = heap[0].data;
        return true;
    }

    bool isEmpty() const
    {
        return count == 0;
    }

    int size() const
    {
        return count;
    }

    void clear()
    {
        count = 0;
        nextSequence = 0;
    }
};
