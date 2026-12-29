#ifndef SERVICE_TYPES_H
#define SERVICE_TYPES_H

#include <string>
#include "../datastructures/MyArrayList.h"

struct FileChange {
    std::string path;
    std::string type;
};

struct StatusReport {
    std::string branch;
    std::string detachedCommit;
    bool mergeInProgress = false;
    MyArrayList<std::string> conflicts;
    MyArrayList<FileChange> staged;
    MyArrayList<std::string> modified;
    MyArrayList<std::string> deleted;
    MyArrayList<std::string> untracked;
};

#endif