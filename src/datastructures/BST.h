#ifndef BST_H
#define BST_H

#include "../exceptions/VcsException.h"
#include "MyArrayList.h"

template <typename K, typename V>
class BST {
private:
    struct Node {
        K key;
        V value;
        Node* left;
        Node* right;

        Node(const K& k, const V& v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int currentSize;

    Node* insertNode(Node* node, const K& key, const V& value) {
        if (node == nullptr) {
            currentSize++;
            return new Node(key, value);
        }

        if (key < node->key)
            node->left = insertNode(node->left, key, value);
        else if (node->key < key)
            node->right = insertNode(node->right, key, value);
        else
            node->value = value;

        return node;
    }

    Node* findNode(Node* node, const K& key) const {
        if (node == nullptr)
            return nullptr;

        if (key < node->key)
            return findNode(node->left, key);

        if (node->key < key)
            return findNode(node->right, key);

        return node;
    }

    Node* findMin(Node* node) const {
        while (node->left != nullptr)
            node = node->left;

        return node;
    }

    Node* removeNode(Node* node, const K& key, bool& removed) {
        if (node == nullptr)
            return nullptr;

        if (key < node->key) {
            node->left = removeNode(node->left, key, removed);
        }
        else if (node->key < key) {
            node->right = removeNode(node->right, key, removed);
        }
        else {
            removed = true;

            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* successor = findMin(node->right);

            node->key = successor->key;
            node->value = successor->value;

            bool ignored = false;
            node->right = removeNode(node->right, successor->key, ignored);
        }

        return node;
    }

    void clearNode(Node* node) {
        if (node == nullptr)
            return;

        clearNode(node->left);
        clearNode(node->right);
        delete node;
    }


    void copyTree(Node* source, Node*& destination) {
        if (source == nullptr) {
            destination = nullptr;
            return;
        }

        destination = new Node(source->key, source->value);

        try {
            copyTree(source->left, destination->left);
            copyTree(source->right, destination->right);
        }
        catch (...) {
            clearNode(destination);
            destination = nullptr;
            throw;
        }
    }

    template <typename Func>
    void inorderTraversal(Node* node, Func action) const {
        if (node == nullptr)
            return;

        inorderTraversal(node->left, action);
        action(node->key, node->value);
        inorderTraversal(node->right, action);
    }

    template <typename Func>
    void preorderTraversal(Node* node, Func action) const {
        if (node == nullptr)
            return;

        action(node->key, node->value);
        preorderTraversal(node->left, action);
        preorderTraversal(node->right, action);
    }

    void collectKeys(Node* node, MyArrayList<K>& result) const {
        if (node == nullptr)
            return;

        result.add(node->key);
        collectKeys(node->left, result);
        collectKeys(node->right, result);
    }

public:
    BST() {
        root = nullptr;
        currentSize = 0;
    }

    BST(const BST& other) {
        root = nullptr;
        currentSize = 0;

        try {
            copyTree(other.root, root);
            currentSize = other.currentSize;
        }
        catch (...) {
            clearNode(root);
            throw;
        }
    }

    BST& operator=(const BST& other) {
        if (this == &other)
            return *this;

        Node* newRoot = nullptr;
        copyTree(other.root, newRoot);

        clearNode(root);
        root = newRoot;
        currentSize = other.currentSize;

        return *this;
    }

    BST(BST&& other) noexcept {
        root = other.root;
        currentSize = other.currentSize;

        other.root = nullptr;
        other.currentSize = 0;
    }

    BST& operator=(BST&& other) noexcept {
        if (this == &other)
            return *this;

        clearNode(root);

        root = other.root;
        currentSize = other.currentSize;

        other.root = nullptr;
        other.currentSize = 0;

        return *this;
    }

    ~BST() {
        clear();
    }

    void insert(const K& key, const V& value) {
        root = insertNode(root, key, value);
    }

    V& search(const K& key) {
        Node* result = findNode(root, key);

        if (result == nullptr)
            throw VcsException("BST: Key not found");

        return result->value;
    }

    MyArrayList<K> keys() const {
        MyArrayList<K> result;
        collectKeys(root, result);
        return result;
    }

    template <typename Func>
    void inorderTraversal(Func action) const {
        inorderTraversal(root, action);
    }

    template <typename Func>
    void preorderTraversal(Func action) const {
        preorderTraversal(root, action);
    }

    bool contains(const K& key) const {
        return findNode(root, key) != nullptr;
    }

    void remove(const K& key) {
        bool removed = false;
        root = removeNode(root, key, removed);

        if (!removed)
            throw VcsException("BST: Key not found");

        currentSize--;
    }

    void clear() {
        clearNode(root);
        root = nullptr;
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