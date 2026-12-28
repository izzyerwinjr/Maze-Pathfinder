#ifndef STACK_H
#define STACK_H

#include <exception>
#include <string>
#include "DoublyLinkedList.h"

template <typename T>
class Stack {
private:
    DoublyLinkedList<T> list;

public:
    void push(const T& elem) {
        try {
            list.insertAtFront(elem);
        } catch (const std::exception& error) {
            throw std::string("Stack push failed: ") + error.what();
        }
    }

    T pop() {
        if (isEmpty())
            throw std::string("Cannot pop an empty Stack");

        T elem = list.at(0);
        list.removeFromFront(elem);
        return elem;
    }

    T top() {
        if (isEmpty())
            throw std::string("Cannot read the top of an empty Stack");

        return list.at(0);
    }

    bool isEmpty() const {
        return list.isEmpty();
    }

    int size() const {
        return list.size();
    }
};

#endif