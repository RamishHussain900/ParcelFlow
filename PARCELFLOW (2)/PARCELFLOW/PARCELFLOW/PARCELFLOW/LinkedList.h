
#pragma once

template <typename T>
class LinkedList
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

    Node* head;
    Node* tail;
    int count;

public:
    LinkedList()
        : head(nullptr), tail(nullptr), count(0)
    {
    }

    ~LinkedList()
    {
        clear();
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void insert(const T& value)
    {
        Node* newNode = new Node(value);

        if (head == nullptr)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

        count++;
    }

    void insertFront(const T& value)
    {
        Node* newNode = new Node(value);

        if (head == nullptr)
        {
            head = tail = newNode;
        }
        else
        {
            newNode->next = head;
            head = newNode;
        }

        count++;
    }

    // Search using a custom comparison predicate.
    template <typename Predicate>
    bool searchIf(Predicate predicate) const
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (predicate(current->data))
                return true;

            current = current->next;
        }

        return false;
    }

    // Original search retained for types supporting operator ==.
    bool search(const T& value) const
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (current->data == value)
                return true;

            current = current->next;
        }

        return false;
    }

    // Remove using a custom comparison predicate.
    template <typename Predicate>
    bool removeIf(Predicate predicate)
    {
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr)
        {
            if (predicate(current->data))
            {
                if (previous == nullptr)
                    head = current->next;
                else
                    previous->next = current->next;

                if (current == tail)
                    tail = previous;

                delete current;
                count--;

                if (head == nullptr)
                    tail = nullptr;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Original removal retained for types supporting operator ==.
    bool remove(const T& value)
    {
        return removeIf(
            [&](const T& item)
            {
                return item == value;
            }
        );
    }

    template <typename Predicate>
    bool findIf(Predicate predicate, T& result) const
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (predicate(current->data))
            {
                result = current->data;
                return true;
            }

            current = current->next;
        }

        return false;
    }

    template <typename Predicate>
    bool updateIf(Predicate predicate, const T& replacement)
    {
        Node* current = head;

        while (current != nullptr)
        {
            if (predicate(current->data))
            {
                current->data = replacement;
                return true;
            }

            current = current->next;
        }

        return false;
    }

    template <typename Function>
    void forEach(Function function) const
    {
        Node* current = head;

        while (current != nullptr)
        {
            function(current->data);
            current = current->next;
        }
    }

    bool getFront(T& value) const
    {
        if (head == nullptr)
            return false;

        value = head->data;
        return true;
    }

    bool getBack(T& value) const
    {
        if (tail == nullptr)
            return false;

        value = tail->data;
        return true;
    }

    bool isEmpty() const
    {
        return head == nullptr;
    }

    int size() const
    {
        return count;
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
        count = 0;
    }
};
