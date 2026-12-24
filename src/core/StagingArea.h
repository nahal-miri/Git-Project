#ifndef STAGINGAREA_H
#define STAGINGAREA_H

#include "../datastructures/AVLTree.h"
#include <string>
#include "StagingEntry.h"

class StagingArea {
private:
    AVLTree<std::string, StagingEntry> entries;

public:
    StagingArea();

    const AVLTree<std::string, StagingEntry>& getEntries() const;

    void addEntry(const StagingEntry& e);
    void removeEntry(const std::string& p);
    StagingEntry* findEntry(const std::string& p);
    bool hasEntry(const std::string& p) const;
    bool isEmpty() const;
    void clear();
};

#endif