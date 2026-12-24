#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <string>

#include "../datastructures/BST.h"
#include "../datastructures/BranchTree.h"

#include "Commit.h"
#include "Branch.h"
#include "RefTable.h"
#include "StagingArea.h"
#include "Config.h"
#include "MergeState.h"

class Repository {
private:
    BST<std::string, Commit> commits;
    BranchTree<std::string> branches;
    RefTable references;
    StagingArea stagingArea;
    Config config;
    MergeState mergeState;
    std::string head;
    bool detached;

public:
    Repository();

    void clear();

    void setHead(const std::string& value, bool isDetached);

    const std::string& getHead() const;
    bool isDetached() const;

    bool hasCommit(const std::string& hash) const;
    bool hasBranch(const std::string& branchName) const;

    BST<std::string, Commit>& getCommits();
    BranchTree<std::string>& getBranches();

    RefTable& getReferences();
    StagingArea& getStagingArea();
    Config& getConfig();
    MergeState& getMergeState();

    const BST<std::string, Commit>& getCommits() const;
    const BranchTree<std::string>& getBranches() const;

    const RefTable& getReferences() const;
    const StagingArea& getStagingArea() const;
    const Config& getConfig() const;
    const MergeState& getMergeState() const;
};

#endif