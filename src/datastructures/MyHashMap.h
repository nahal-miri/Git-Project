#ifndef MY_HASH_MAP_H
#define MY_HASH_MAP_H

#include <string>
#include "../exceptions/VcsException.h"

template <typename K, typename V>
class MyHashMap {
private:
    struct Node {
        K key;
        V value;
        Node* next;

        Node(const K& k, const V& v) {
            key = k;
            value = v;
            next = nullptr;
        }
    };

    Node** table;
    int capacity;
    int currentSize;

    int hashKey(const std::string& key) const {
        unsigned long hash = 0;

        for (int i = 0; i < (int)key.length(); i++) {
            hash = hash * 31 + key[i];
        }

        return hash % capacity;
    }

    int hashKey(int key) const {
        if (key < 0)
            key = -key;

        return key % capacity;
    }

    void resize() {
        int oldCapacity = capacity;
        Node** oldTable = table;

        capacity *= 2;
        table = new Node*[capacity];

        for (int i = 0; i < capacity; i++)
            table[i] = nullptr;

        for (int i = 0; i < oldCapacity; i++) {
            Node* current = oldTable[i];

            while (current != nullptr) {
                Node* nextNode = current->next;

                int index = hashKey(current->key);
                current->next = table[index];
                table[index] = current;

                current = nextNode;
            }
        }

        delete[] oldTable;
    }

public:
    MyHashMap() {
        capacity = 16;
        currentSize = 0;

        table = new Node*[capacity];

        for (int i = 0; i < capacity; i++)
            table[i] = nullptr;
    }

    MyHashMap(const MyHashMap& other) {
        capacity = other.capacity;
        currentSize = 0;

        table = new Node*[capacity];

        for (int i = 0; i < capacity; i++)
            table[i] = nullptr;

        try {
            for (int i = 0; i < capacity; i++) {
                Node* current = other.table[i];

                while (current != nullptr) {
                    Node* newNode = new Node(current->key, current->value);

                    if (table[i] == nullptr) {
                        table[i] = newNode;
                    } else {
                        Node* temp = table[i];

                        while (temp->next != nullptr)
                            temp = temp->next;

                        temp->next = newNode;
                    }

                    currentSize++;
                    current = current->next;
                }
            }
        }
        catch (...) {
            clear();
            delete[] table;
            throw;
        }
    }

    MyHashMap& operator=(const MyHashMap& other) {
        if (this == &other)
            return *this;

        clear();
        delete[] table;

        capacity = other.capacity;
        currentSize = 0;
        table = new Node*[capacity];

        for (int i = 0; i < capacity; i++)
            table[i] = nullptr;

        try {
            for (int i = 0; i < capacity; i++) {
                Node* current = other.table[i];

                while (current != nullptr) {
                    Node* newNode = new Node(current->key, current->value);

                    if (table[i] == nullptr) {
                        table[i] = newNode;
                    } else {
                        Node* temp = table[i];

                        while (temp->next != nullptr)
                            temp = temp->next;

                        temp->next = newNode;
                    }

                    currentSize++;
                    current = current->next;
                }
            }
        }
        catch (...) {
            clear();
            delete[] table;
            table = nullptr;
            capacity = 0;
            throw;
        }

        return *this;
    }

    MyHashMap(MyHashMap&& other) noexcept {
        table = other.table;
        capacity = other.capacity;
        currentSize = other.currentSize;

        other.table = nullptr;
        other.capacity = 0;
        other.currentSize = 0;
    }

    MyHashMap& operator=(MyHashMap&& other) noexcept {
        if (this == &other)
            return *this;

        clear();
        delete[] table;

        table = other.table;
        capacity = other.capacity;
        currentSize = other.currentSize;

        other.table = nullptr;
        other.capacity = 0;
        other.currentSize = 0;

        return *this;
    }

    ~MyHashMap() {
        clear();
        delete[] table;
    }

    void put(const K& key, const V& value) {
        if (currentSize >= capacity * 2)
            resize();

        int index = hashKey(key);
        Node* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                current->value = value;
                return;
            }

            current = current->next;
        }

        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;

        currentSize++;
    }

    const V& get(const K& key) const {
        int index = hashKey(key);
        Node* current = table[index];

        while (current != nullptr) {
            if (current->key == key)
                return current->value;

            current = current->next;
        }

        throw VcsException("MyHashMap: Key not found");
    }

    bool contains(const K& key) const {
        int index = hashKey(key);
        Node* current = table[index];

        while (current != nullptr) {
            if (current->key == key)
                return true;

            current = current->next;
        }

        return false;
    }

    void remove(const K& key) {
        int index = hashKey(key);

        Node* current = table[index];
        Node* previous = nullptr;

        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr)
                    table[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                currentSize--;
                return;
            }

            previous = current;
            current = current->next;
        }

        throw VcsException("MyHashMap: Key not found");
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            Node* current = table[i];

            while (current != nullptr) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }

            table[i] = nullptr;
        }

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