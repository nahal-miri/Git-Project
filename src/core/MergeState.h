#ifndef MERGESTATE_H
#define MERGESTATE_H

#include <string>
#include "../datastructures/MyArrayList.h"
#include "Conflict.h"

class MergeState {
private:
    std::string sourceBranch;
    std::string destinationBranch;
    std::string sourceCommitHash;
    std::string destinationCommitHash;
    std::string baseCommitHash;

    MyArrayList<Conflict> conflicts;

public:
    MergeState();

    void setSourceBranch(const std::string& branch);
    void setDestinationBranch(const std::string& branch);
    void setSourceCommitHash(const std::string& hash);
    void setDestinationCommitHash(const std::string& hash);
    void setBaseCommitHash(const std::string& hash);

    void addConflict(const Conflict& conflict);
    void removeConflict(int index);

    const std::string& getSourceBranch() const;
    const std::string& getDestinationBranch() const;
    const std::string& getSourceCommitHash() const;
    const std::string& getDestinationCommitHash() const;
    const MyArrayList<Conflict>& getConflicts() const;
    const std::string& getBaseCommitHash() const;

    bool hasConflicts() const;
    bool isInProgress() const;
    void clear();
};

#endif