#ifndef MY_LINKED_LIST_H
#define MY_LINKED_LIST_H

#include "../exceptions/VcsException.h"
#include "MyArrayList.h"

template <typename T>
class MyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;

        Node(const T& value) {
            data = value;
            next = nullptr;
            prev = nullptr;
        }
    };

    Node* head;
    Node* tail;
    int currentSize;

public:
    MyLinkedList() {
        head = nullptr;
        tail = nullptr;
        currentSize = 0;
    }

    MyLinkedList(const MyLinkedList& other) {
        head = nullptr;
        tail = nullptr;
        currentSize = 0;

        try {
            Node* current = other.head;

            while (current != nullptr) {
                addLast(current->data);
                current = current->next;
            }
        }
        catch (...) {
            clear();
            throw;
        }
    }

    MyLinkedList& operator=(const MyLinkedList& other) {
        if (this != &other) {
            MyLinkedList temp(other);
            swap(temp);
        }

        return *this;
    }

    MyLinkedList(MyLinkedList&& other) noexcept : head(other.head), tail(other.tail), currentSize(other.currentSize) {
        other.head = nullptr;
        other.tail = nullptr;
        other.currentSize = 0;
    }

    MyLinkedList& operator=(MyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();

            head = other.head;
            tail = other.tail;
            currentSize = other.currentSize;

            other.head = nullptr;
            other.tail = nullptr;
            other.currentSize = 0;
        }
        return *this;
    }

    ~MyLinkedList() {
        clear();
    }

    void addFirst(const T& value) {
        Node* newNode = new Node(value);

        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }

        currentSize++;
    }

    void addLast(const T& value) {
        Node* newNode = new Node(value);

        if (tail == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        currentSize++;
    }

    const T& get(int index) const {
        if (index < 0 || index >= currentSize)
            throw VcsException("MyLinkedList: Invalid index");

        Node* current;

        if (index < currentSize / 2) {
            current = head;

            for (int i = 0; i < index; i++)
                current = current->next;
        }
        else {
            current = tail;

            for (int i = currentSize - 1; i > index; i--)
                current = current->prev;
        }

        return current->data;
    }

    MyArrayList<T> newestFirst() const {
        MyArrayList<T> result;

        for (Node* current = tail; current != nullptr; current = current->prev)
            result.add(current->data);

        return result;
    }

    void removeFirst() {
        if (head == nullptr)
            throw VcsException("MyLinkedList: List is empty");

        Node* temp = head;

        if (head == tail) {
            head = tail = nullptr;
        }
        else {
            head = head->next;
            head->prev = nullptr;
        }

        delete temp;
        currentSize--;
    }

    void removeLast() {
        if (tail == nullptr)
            throw VcsException("MyLinkedList: List is empty");

        Node* temp = tail;

        if (head == tail) {
            head = tail = nullptr;
        }
        else {
            tail = tail->prev;
            tail->next = nullptr;
        }

        delete temp;
        currentSize--;
    }

    void remove(int index) {
        if (index < 0 || index >= currentSize)
            throw VcsException("MyLinkedList: Invalid index");

        if (index == 0) {
            removeFirst();
            return;
        }

        if (index == currentSize - 1) {
            removeLast();
            return;
        }

        Node* current = head;

        for (int i = 0; i < index; i++)
            current = current->next;

        current->prev->next = current->next;
        current->next->prev = current->prev;

        delete current;
        currentSize--;
    }

    void clear() {
        Node* current = head;

        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        head = nullptr;
        tail = nullptr;
        currentSize = 0;
    }

    int size() const {
        return currentSize;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }
};

#endif