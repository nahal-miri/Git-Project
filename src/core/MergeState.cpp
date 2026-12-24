#include "MergeState.h"

MergeState::MergeState() : sourceBranch(""), destinationBranch(""), sourceCommitHash(""), destinationCommitHash("") {}

void MergeState::setSourceBranch(const std::string& branch) {
    sourceBranch = branch;
}

void MergeState::setDestinationBranch(const std::string& branch) {
    destinationBranch = branch;
}

void MergeState::setSourceCommitHash(const std::string& hash) {
    sourceCommitHash = hash;
}

void MergeState::setDestinationCommitHash(const std::string& hash) {
    destinationCommitHash = hash;
}

void MergeState::setBaseCommitHash(const std::string& hash) {
    baseCommitHash = hash;
}

void MergeState::addConflict(const Conflict& conflict) {
    conflicts.add(conflict);
}

void MergeState::removeConflict(int index) {
    conflicts.remove(index);
}

const std::string& MergeState::getSourceBranch() const {
    return sourceBranch;
}

const std::string& MergeState::getDestinationBranch() const {
    return destinationBranch;
}

const std::string& MergeState::getSourceCommitHash() const {
    return sourceCommitHash;
}

const std::string& MergeState::getDestinationCommitHash() const {
    return destinationCommitHash;
}

const MyArrayList<Conflict>& MergeState::getConflicts() const {
    return conflicts;
}

const std::string& MergeState::getBaseCommitHash() const {
    return baseCommitHash;
}

bool MergeState::hasConflicts() const {
    return !conflicts.isEmpty();
}

bool MergeState::isInProgress() const {
    return !sourceBranch.empty();
}

void MergeState::clear() {
    *this = MergeState();
}