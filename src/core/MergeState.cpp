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

bool MergeState::hasConflicts() const {
    return !conflicts.isEmpty();
}