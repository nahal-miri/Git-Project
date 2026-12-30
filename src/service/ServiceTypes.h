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

struct CommitInfo {
    std::string id;
    std::string author;
    long long timestamp = 0;
    std::string message;
};

struct CommitDetails {
    CommitInfo info;
    std::string parentId;
    MyArrayList<std::string> changedFiles;
    MyArrayList<std::string> deletedFiles;
};

struct BranchInfo {
    std::string name;
    bool active = false;
};

struct MergeResult {
    bool upToDate = false;
    std::string commitId;
    MyArrayList<std::string> conflicts;
};

struct PullRequestInfo {
    int id = 0;
    std::string title;
    std::string source;
    std::string target;
    std::string status;
};

#endif