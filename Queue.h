#ifndef QUEUE_H
#define QUEUE_H

#include <exception>
#include <string>
#include "DoublyLinkedList.h"

template <typename T>
class Queue {
private:
    DoublyLinkedList<T> list;

public:
    void enqueue(const T& elem) {
        try {
            list.insertAtRear(elem);
        } catch (const std::exception& error) {
            throw std::string("Queue enqueue failed: ") + error.what();
        }
    }

    T dequeue() {
        if (isEmpty())
            throw std::string("Cannot dequeue an empty Queue");

        T elem = list.at(0);
        list.removeFromFront(elem);
        return elem;
    }

    T front() {
        if (isEmpty())
            throw std::string("Cannot read the front of an empty Queue");

        return list.at(0);
    }

    int size() {
        return list.size();
    }

    bool isEmpty() {
        return list.isEmpty();
    }
};

#endif