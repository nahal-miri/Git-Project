#ifndef BRANCH_TREE_H
#define BRANCH_TREE_H

#include "../exceptions/VcsException.h"
#include "MyLinkedList.h"
#include "MyArrayList.h"
#include <string>

template <typename T>
class BranchTree {
private:
    struct Node {
        T data;
        Node* parent;
        Node* firstChild;
        Node* nextSibling;
        std::string forkPoint;
        MyLinkedList<std::string> history;

        Node(const T& value) {
            data = value;
            parent = nullptr;
            firstChild = nullptr;
            nextSibling = nullptr;
        }
    };

    Node* root;
    int currentSize;

    Node* findNode(Node* node, const T& value) const {
        if (node == nullptr)
            return nullptr;

        if (node->data == value)
            return node;

        Node* child = node->firstChild;

        while (child != nullptr) {
            Node* result = findNode(child, value);

            if (result != nullptr)
                return result;

            child = child->nextSibling;
        }

        return nullptr;
    }

    void clearNode(Node* node) {
        if (node == nullptr)
            return;

        Node* child = node->firstChild;

        while (child != nullptr) {
            Node* next = child->nextSibling;
            clearNode(child);
            child = next;
        }

        delete node;
    }


    void copyTree(Node* source, Node*& destination, Node* parent) {
        if (source == nullptr) {
            destination = nullptr;
            return;
        }

        destination = new Node(source->data);
        destination->parent = parent;
        destination->forkPoint = source->forkPoint;
        destination->history = source->history;

        try {
            copyTree(source->firstChild, destination->firstChild, destination);
            copyTree(source->nextSibling, destination->nextSibling, parent);
        }
        catch (...) {
            clearNode(destination);
            destination = nullptr;
            throw;
        }
    }

    template <typename Func>
    void preorderTraversal(Node* node, Func action) const {
        if (node == nullptr)
            return;

        action(node->data);

        Node* child = node->firstChild;

        while (child != nullptr) {
            preorderTraversal(child, action);
            child = child->nextSibling;
        }
    }

    template <typename Func>
    void preorderTraversalWithParent(Node* node, Func action) const {
        if (node == nullptr)
            return;

        if (node->parent == nullptr)
            action(node->data, nullptr);
        else
            action(node->data, &node->parent->data);

        Node* child = node->firstChild;

        while (child != nullptr) {
            preorderTraversalWithParent(child, action);
            child = child->nextSibling;
        }
    }

    Node* findForkNode(Node* node, const T& value) const {
        if (node == nullptr)
            return nullptr;

        if (node->data == value)
            return node;

        Node* child = node->firstChild;

        while (child != nullptr) {
            Node* result = findForkNode(child, value);

            if (result != nullptr)
                return result;

            child = child->nextSibling;
        }

        return nullptr;
    }

    Node* requireNode(const T& value) const {
        Node* node = findNode(root, value);

        if (node == nullptr)
            throw VcsException("Branch not found");

        return node;
    }


    void collectNames(Node* node, MyArrayList<T>& result) const {
        if (node == nullptr)
            return;

        result.add(node->data);

        for (Node* child = node->firstChild; child != nullptr; child = child->nextSibling)
            collectNames(child, result);
    }

public:
    BranchTree() {
        root = nullptr;
        currentSize = 0;
    }

    BranchTree(const BranchTree& other) {
        root = nullptr;
        currentSize = 0;

        try {
            copyTree(other.root, root, nullptr);
            currentSize = other.currentSize;
        }
        catch (...) {
            clearNode(root);
            throw;
        }
    }

    BranchTree& operator=(const BranchTree& other) {
        if (this == &other)
            return *this;

        Node* newRoot = nullptr;
        copyTree(other.root, newRoot, nullptr);

        clearNode(root);
        root = newRoot;
        currentSize = other.currentSize;

        return *this;
    }

    BranchTree(BranchTree&& other) noexcept {
        root = other.root;
        currentSize = other.currentSize;

        other.root = nullptr;
        other.currentSize = 0;
    }

    BranchTree& operator=(BranchTree&& other) noexcept {
        if (this == &other)
            return *this;

        clearNode(root);

        root = other.root;
        currentSize = other.currentSize;

        other.root = nullptr;
        other.currentSize = 0;

        return *this;
    }

    ~BranchTree() {
        clear();
    }

    MyArrayList<T> names() const {
        MyArrayList<T> result;
        collectNames(root, result);
        return result;
    }

    void setRoot(const T& value) {
        if (root != nullptr)
            throw VcsException("Tree already has a root");

        root = new Node(value);
        currentSize++;
    }

    void addChild(const T& parentValue, const T& childValue) {
        if (root == nullptr)
            throw VcsException("Tree is empty");

        if (findNode(root, childValue) != nullptr)
            throw VcsException("Node already exists");

        Node* parentNode = findNode(root, parentValue);

        if (parentNode == nullptr)
            throw VcsException("Parent node not found");

        Node* newNode = new Node(childValue);
        newNode->parent = parentNode;

        if (parentNode->firstChild == nullptr) {
            parentNode->firstChild = newNode;
        }
        else {
            Node* current = parentNode->firstChild;

            while (current->nextSibling != nullptr)
                current = current->nextSibling;

            current->nextSibling = newNode;
        }

        currentSize++;
    }

    T& find(const T& value) {
        Node* result = findNode(root, value);

        if (result == nullptr)
            throw VcsException("Node not found");

        return result->data;
    }

    template <typename Func>
    void preorderTraversal(Func action) const {
        preorderTraversal(root, action);
    }

    bool contains(const T& value) const {
        return findNode(root, value) != nullptr;
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    int size() const {
        return currentSize;
    }

    void clear() {
        clearNode(root);
        root = nullptr;
        currentSize = 0;
    }

    template <typename Func>
    void preorderTraversalWithParent(Func action) const {
        preorderTraversalWithParent(root, action);
    }

    void addCommit(const T& branchName, const std::string& commitHash) {
        requireNode(branchName)->history.addLast(commitHash);
    }

    void addCommitFirst(const T& branchName, const std::string& commitHash) {
        requireNode(branchName)->history.addFirst(commitHash);
    }

    const MyLinkedList<std::string>& getHistory(const T& branchName) const {
        return requireNode(branchName)->history;
    }

    const T* getParentName(const T& branchName) const {
        Node* node = requireNode(branchName);
        return node->parent == nullptr ? nullptr : &node->parent->data;
    }

    void setForkPoint(const T& branchName, const std::string& forkPoint) {
        Node* node = findForkNode(root, branchName);

        if (node != nullptr)
            node->forkPoint = forkPoint;
    }

    std::string getForkPoint(const T& branchName) const {
        Node* node = findForkNode(root, branchName);

        if (node == nullptr)
            return "";

        return node->forkPoint;
    }
};

#endif