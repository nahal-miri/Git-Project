#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "../exceptions/VcsException.h"
#include "MyArrayList.h"

template <typename K, typename V>
class AVLTree {
private:
    struct Node {
        K key;
        V value;
        int height;
        Node* left;
        Node* right;

        Node(const K& k, const V& v) {
            key = k;
            value = v;
            height = 1;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int currentSize;

    int getHeight(Node* node) const {
        if (node == nullptr)
            return 0;

        return node->height;
    }

    int max(int a, int b) const {
        return (a > b) ? a : b;
    }

    int getBalance(Node* node) const {
        if (node == nullptr)
            return 0;

        return getHeight(node->left) - getHeight(node->right);
    }

    void updateHeight(Node* node) {
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* balanceNode(Node* node) {
        updateHeight(node);

        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0)
            return rotateRight(node);

        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0)
            return rotateLeft(node);

        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node* insertNode(Node* node, const K& key, const V& value) {
        if (node == nullptr) {
            currentSize++;
            return new Node(key, value);
        }

        if (key < node->key)
            node->left = insertNode(node->left, key, value);
        else if (node->key < key)
            node->right = insertNode(node->right, key, value);
        else {
            node->value = value;
            return node;
        }

        return balanceNode(node);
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

            if (node->left == nullptr || node->right == nullptr) {
                Node* child;

                if (node->left != nullptr)
                    child = node->left;
                else
                    child = node->right;

                delete node;
                return child;
            }

            Node* successor = findMin(node->right);

            node->key = successor->key;
            node->value = successor->value;

            bool ignored = false;
            node->right = removeNode(
                node->right, successor->key, ignored
            );
        }

        return balanceNode(node);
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
        destination->height = source->height;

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

    void collectKeys(Node* node, MyArrayList<K>& result) const {
        if (node == nullptr)
            return;

        collectKeys(node->left, result);
        result.add(node->key);
        collectKeys(node->right, result);
    }

public:
    AVLTree() {
        root = nullptr;
        currentSize = 0;
    }

    AVLTree(const AVLTree& other) {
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

    AVLTree& operator=(const AVLTree& other) {
        if (this == &other)
            return *this;

        Node* newRoot = nullptr;
        copyTree(other.root, newRoot);

        clearNode(root);
        root = newRoot;
        currentSize = other.currentSize;

        return *this;
    }

    AVLTree(AVLTree&& other) noexcept {
        root = other.root;
        currentSize = other.currentSize;

        other.root = nullptr;
        other.currentSize = 0;
    }

    AVLTree& operator=(AVLTree&& other) noexcept {
        if (this == &other)
            return *this;

        clearNode(root);

        root = other.root;
        currentSize = other.currentSize;

        other.root = nullptr;
        other.currentSize = 0;

        return *this;
    }

    ~AVLTree() {
        clear();
    }

    void insert(const K& key, const V& value) {
        root = insertNode(root, key, value);
    }

    V& search(const K& key) {
        Node* result = findNode(root, key);

        if (result == nullptr)
            throw VcsException("AVLTree: Key not found");

        return result->value;
    }

    const V& search(const K& key) const {
        Node* result = findNode(root, key);

        if (result == nullptr)
            throw VcsException("AVLTree: Key not found");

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

    bool contains(const K& key) const {
        return findNode(root, key) != nullptr;
    }

    void remove(const K& key) {
        bool removed = false;
        root = removeNode(root, key, removed);

        if (!removed)
            throw VcsException("AVLTree: Key not found");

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