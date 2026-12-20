#ifndef BRANCH_H
#define BRANCH_H

#include <string>
#include "../datastructures/MyLinkedList.h"

class Branch {
private:
    std::string name;
    std::string parentBranch;
    std::string forkPoint;
    MyLinkedList<std::string> history;

public:
    Branch(std::string branchName, std::string parent, std::string point);

    const std::string& getName() const;
    const std::string& getParentBranch() const;
    const std::string& getForkPoint() const;
    const MyLinkedList<std::string>& getHistory() const;

    void addCommit(const std::string& hash);
    bool containsCommit(const std::string& hash) const;
};

#endif