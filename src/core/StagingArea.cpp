#include "StagingArea.h"

StagingArea::StagingArea() {}

const AVLTree<std::string, StagingEntry>& StagingArea::getEntries() const {
    return entries;
}

void StagingArea::addEntry(const StagingEntry& e) {
    entries.insert(e.getPath(), e);
}

void StagingArea::removeEntry(const std::string& p) {
    entries.remove(p);
}

StagingEntry* StagingArea::findEntry(const std::string& p) {
    if (!entries.contains(p))
        return nullptr;

    return &entries.search(p);
}

bool StagingArea::hasEntry(const std::string& p) const {
    return entries.contains(p);
}

bool StagingArea::isEmpty() const {
    return entries.isEmpty();
}

void StagingArea::clear() {
    entries.clear();
}