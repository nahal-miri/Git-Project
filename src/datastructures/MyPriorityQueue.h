#ifndef MY_PRIORITY_QUEUE_H
#define MY_PRIORITY_QUEUE_H

#include "../exceptions/VcsException.h"

template <typename T>
class MyPriorityQueue {
private:
    T* heap;
    int capacity;
    int currentSize;

    void resize() {
        int newCapacity = (capacity == 0) ? 16 : capacity * 2;
        T* newHeap = new T[newCapacity];

        for (int i = 0; i < currentSize; i++)
            newHeap[i] = heap[i];

        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;
    }

    void swapElements(int i, int j) {
        T temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

public:
    MyPriorityQueue() {
        capacity = 16;
        currentSize = 0;
        heap = new T[capacity];
    }

    MyPriorityQueue(const MyPriorityQueue& other) {
        capacity = other.capacity;
        currentSize = other.currentSize;

        heap = new T[capacity];

        try {
            for (int i = 0; i < currentSize; i++)
                heap[i] = other.heap[i];
        }
        catch (...) {
            delete[] heap;
            throw;
        }
    }

    MyPriorityQueue& operator=(const MyPriorityQueue& other) {
        if (this == &other)
            return *this;

        T* newHeap = new T[other.capacity];

        try {
            for (int i = 0; i < other.currentSize; i++)
                newHeap[i] = other.heap[i];
        }
        catch (...) {
            delete[] newHeap;
            throw;
        }

        delete[] heap;

        heap = newHeap;
        capacity = other.capacity;
        currentSize = other.currentSize;

        return *this;
    }

    MyPriorityQueue(MyPriorityQueue&& other) noexcept {
        heap = other.heap;
        capacity = other.capacity;
        currentSize = other.currentSize;

        other.heap = nullptr;
        other.capacity = 0;
        other.currentSize = 0;
    }

    MyPriorityQueue& operator=(MyPriorityQueue&& other) noexcept {
        if (this == &other)
            return *this;

        delete[] heap;

        heap = other.heap;
        capacity = other.capacity;
        currentSize = other.currentSize;

        other.heap = nullptr;
        other.capacity = 0;
        other.currentSize = 0;

        return *this;
    }

    ~MyPriorityQueue() {
        delete[] heap;
    }

    void push(const T& value) {
        if (currentSize == capacity)
            resize();

        int index = currentSize;
        heap[currentSize] = value;
        currentSize++;

        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[parent] >= heap[index])
                break;

            swapElements(parent, index);
            index = parent;
        }
    }

    T& top() {
        if (currentSize == 0)
            throw VcsException("MyPriorityQueue: Queue is empty");

        return heap[0];
    }

    T pop() {
        if (currentSize == 0)
            throw VcsException("MyPriorityQueue: Queue is empty");

        T result = heap[0];
        heap[0] = heap[currentSize - 1];
        currentSize--;

        int index = 0;

        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < currentSize && heap[left] > heap[largest]) {
                largest = left;
            }

            if (right < currentSize && heap[right] > heap[largest]) {
                largest = right;
            }

            if (largest == index)
                break;

            swapElements(index, largest);
            index = largest;
        }

        return result;
    }

    int size() const {
        return currentSize;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }
};

#endif