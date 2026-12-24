#include "RefTable.h"

RefTable::RefTable() {}

void RefTable::setReference(const std::string& branchName, const std::string& commitHash) {
    references.put(branchName, commitHash);
}

const std::string& RefTable::getReference(const std::string& branchName) const {
    return references.get(branchName);
}

void RefTable::removeReference(const std::string& branchName) {
    references.remove(branchName);
}

void RefTable::clear() {
    references.clear();
}

bool RefTable::hasReference(const std::string& branchName) const {
    return references.contains(branchName);
}