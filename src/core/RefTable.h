#ifndef REFTABLE_H
#define REFTABLE_H

#include <string>
#include "../datastructures/MyHashMap.h"

class RefTable {
private:
    MyHashMap<std::string, std::string> references;

public:
    RefTable();

    void setReference(const std::string& branchName, const std::string& commitHash);

    const std::string& getReference(const std::string& branchName) const;

    void removeReference(const std::string& branchName);
    void clear();
    bool hasReference(const std::string& branchName) const;
};

#endif