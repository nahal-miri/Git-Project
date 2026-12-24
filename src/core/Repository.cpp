#include "Repository.h"

Repository::Repository() : head(""), detached(false) {}

void Repository::clear() {
    commits.clear();
    branches.clear();
    references.clear();
    stagingArea.clear();
    config = Config();
    mergeState.clear();
    head = "";
    detached = false;
}

void Repository::setHead(const std::string& value, bool isDetached) {
    head = value;
    detached = isDetached;
}

const std::string& Repository::getHead() const {
    return head;
}

bool Repository::isDetached() const {
    return detached;
}

bool Repository::hasCommit(const std::string& hash) const {
    return commits.contains(hash);
}

bool Repository::hasBranch(const std::string& branchName) const {
    return branches.contains(branchName);
}

BST<std::string, Commit>& Repository::getCommits() {
    return commits;
}

BranchTree<std::string>& Repository::getBranches() {
    return branches;
}

RefTable& Repository::getReferences() {
    return references;
}

StagingArea& Repository::getStagingArea() {
    return stagingArea;
}

Config& Repository::getConfig() {
    return config;
}

MergeState& Repository::getMergeState() {
    return mergeState;
}

const BST<std::string, Commit>& Repository::getCommits() const {
    return commits;
}

const BranchTree<std::string>& Repository::getBranches() const {
    return branches;
}

const RefTable& Repository::getReferences() const {
    return references;
}

const StagingArea& Repository::getStagingArea() const {
    return stagingArea;
}

const Config& Repository::getConfig() const {
    return config;
}

const MergeState& Repository::getMergeState() const {
    return mergeState;
}