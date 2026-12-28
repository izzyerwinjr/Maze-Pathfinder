#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <stdexcept>
#include <utility>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* previous;

        explicit Node(const T& elem)
            : data(elem), next(nullptr), previous(nullptr) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    Node* current = nullptr;
    int count = 0;

    // Allows next() to continue correctly after removing the head.
    bool beforeHead = false;

    void clear() {
        while (head != nullptr) {
            Node* old = head;
            head = head->next;
            delete old;
        }

        tail = nullptr;
        current = nullptr;
        count = 0;
        beforeHead = false;
    }

    void deleteNode(Node* node) {
        if (current == node) {
            current = node->previous;
            beforeHead = (current == nullptr);
        }

        if (node->previous != nullptr)
            node->previous->next = node->next;
        else
            head = node->next;

        if (node->next != nullptr)
            node->next->previous = node->previous;
        else
            tail = node->previous;

        delete node;
        --count;

        if (count == 0) {
            current = nullptr;
            beforeHead = false;
        }
    }

public:
    DoublyLinkedList() = default;

    // Deep-copy constructor.
    DoublyLinkedList(const DoublyLinkedList& original) {
        try {
            for (Node* node = original.head;
                 node != nullptr;
                 node = node->next) {

                insertAtRear(node->data);

                if (node == original.current)
                    current = tail;
            }

            beforeHead = original.beforeHead;
        } catch (...) {
            clear();
            throw;
        }
    }

    // Deep-copy assignment.
    DoublyLinkedList& operator=(const DoublyLinkedList& original) {
        if (this != &original) {
            DoublyLinkedList copy(original);

            std::swap(head, copy.head);
            std::swap(tail, copy.tail);
            std::swap(current, copy.current);
            std::swap(count, copy.count);
            std::swap(beforeHead, copy.beforeHead);
        }

        return *this;
    }

    ~DoublyLinkedList() {
        clear();
    }

    void insertAtFront(const T& elem) {
        Node* node = new Node(elem);
        node->next = head;

        if (head != nullptr)
            head->previous = node;
        else
            tail = node;

        head = node;
        ++count;
    }

    void insertAtRear(const T& elem) {
        Node* node = new Node(elem);
        node->previous = tail;

        if (tail != nullptr)
            tail->next = node;
        else
            head = node;

        tail = node;
        ++count;
    }

    bool removeFromFront(T& elem) {
        if (head == nullptr)
            return false;

        elem = head->data;
        deleteNode(head);
        return true;
    }

    bool removeFromRear(T& elem) {
        if (tail == nullptr)
            return false;

        elem = tail->data;
        deleteNode(tail);
        return true;
    }

    bool remove() {
        if (current == nullptr)
            return false;

        deleteNode(current);
        return true;
    }

    bool remove(const T& elem) {
        // Preserve the value if elem refers to an item in this list.
        T target = elem;
        bool removed = false;

        Node* node = head;

        while (node != nullptr) {
            Node* nextNode = node->next;

            if (node->data == target) {
                deleteNode(node);
                removed = true;
            }

            node = nextNode;
        }

        return removed;
    }

    int size() const {
        return count;
    }

    bool isEmpty() const {
        return count == 0;
    }

    bool first(T& elem) {
        current = head;
        beforeHead = false;

        if (current == nullptr)
            return false;

        elem = current->data;
        return true;
    }

    bool last(T& elem) {
        current = tail;
        beforeHead = false;

        if (current == nullptr)
            return false;

        elem = current->data;
        return true;
    }

    bool next(T& elem) {
        if (beforeHead) {
            current = head;
            beforeHead = false;
        } else if (current != nullptr) {
            current = current->next;
        } else {
            return false;
        }

        if (current == nullptr)
            return false;

        elem = current->data;
        return true;
    }

    bool previous(T& elem) {
        if (current == nullptr)
            return false;

        current = current->previous;
        beforeHead = false;

        if (current == nullptr)
            return false;

        elem = current->data;
        return true;
    }

    bool find(const T& elem) {
        for (Node* node = head; node != nullptr; node = node->next) {
            if (node->data == elem)
                return true;
        }

        return false;
    }

    T& at(int pos) {
        if (pos < 0 || pos >= count)
            throw std::out_of_range("List index out of bounds");

        Node* node = head;

        for (int i = 0; i < pos; ++i)
            node = node->next;

        return node->data;
    }

    T& operator[](int pos) {
        return at(pos);
    }
};

#endif