#include "Branch.h"

Branch::Branch(std::string branchName, std::string parent, std::string point)
    : name(branchName), parentBranch(parent), forkPoint(point) {}

const std::string& Branch::getName() const {
    return name;
}

const std::string& Branch::getParentBranch() const {
    return parentBranch;
}

const std::string& Branch::getForkPoint() const {
    return forkPoint;
}

const MyLinkedList<std::string>& Branch::getHistory() const {
    return history;
}

void Branch::addCommit(const std::string& hash) {
    history.addLast(hash);
}

bool Branch::containsCommit(const std::string& hash) const {
    int size = history.size();

    for (int i = 0; i < size; i++) {
        if (history.get(i) == hash)
            return true;
    }

    return false;
}