#ifndef MY_ARRAY_LIST_H
#define MY_ARRAY_LIST_H

#include "../exceptions/VcsException.h"

template <typename T>
class MyArrayList {
private:
    T* data;
    int capacity;
    int currentSize;

    void resize() {
        int newCapacity = capacity * 2;
        T* newData = new T[newCapacity];

        for (int i = 0; i < currentSize; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    MyArrayList() {
        capacity = 4;
        currentSize = 0;
        data = new T[capacity];
    }

    MyArrayList(const MyArrayList<T>& other) {
        capacity = other.capacity;
        currentSize = other.currentSize;
        data = new T[capacity];

        for (int i = 0; i < currentSize; i++) {
            data[i] = other.data[i];
        }
    }

    MyArrayList<T>& operator=(const MyArrayList<T>& other) {
        if (this == &other)
            return *this;

        T* newData = new T[other.capacity];

        for (int i = 0; i < other.currentSize; i++) {
            newData[i] = other.data[i];
        }

        delete[] data;

        data = newData;
        capacity = other.capacity;
        currentSize = other.currentSize;

        return *this;
    }

    MyArrayList(MyArrayList&& other) noexcept {
        data = other.data;
        capacity = other.capacity;
        currentSize = other.currentSize;

        other.data = nullptr;
        other.capacity = 0;
        other.currentSize = 0;
    }

    MyArrayList& operator=(MyArrayList&& other) noexcept {
        if (this == &other)
            return *this;

        delete[] data;

        data = other.data;
        capacity = other.capacity;
        currentSize = other.currentSize;

        other.data = nullptr;
        other.capacity = 0;
        other.currentSize = 0;

        return *this;
    }

    ~MyArrayList() {
        delete[] data;
    }

    void add(const T& value) {
        if (currentSize == capacity)
            resize();

        data[currentSize] = value;
        currentSize++;
    }

    const T& get(int index) const {
        if (index < 0 || index >= currentSize)
            throw VcsException("MyArrayList: Invalid index");

        return data[index];
    }

    void remove(int index) {
        if (index < 0 || index >= currentSize)
            throw VcsException("MyArrayList: Invalid index");

        for (int i = index; i < currentSize - 1; i++) {
            data[i] = data[i + 1];
        }

        currentSize--;
    }

    int size() const {
        return currentSize;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }
};

#endif