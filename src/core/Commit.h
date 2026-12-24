#ifndef COMMIT_H
#define COMMIT_H

#include <string>
#include "TrackedFile.h"
#include "../datastructures/AVLTree.h"

class Commit {
private:
    std::string commitHash;
    std::string parentHash;
    std::string author;
    long long timestamp;
    std::string message;

    AVLTree<std::string, TrackedFile> files;

public:
    Commit(std::string hash, std::string parent, std::string authorName, long long time, std::string commitMessage);

    const std::string& getCommitHash() const;
    const std::string& getParentHash() const;
    const std::string& getAuthor() const;
    long long getTimestamp() const;
    const std::string& getMessage() const;
    const AVLTree<std::string, TrackedFile>& getFiles() const;

    void setAuthor(std::string authorName);
    void setMessage(std::string commitMessage);

    void addFile(const TrackedFile& file);
    void removeFile(const std::string& path);

    TrackedFile* findFile(const std::string& path);
    bool hasFile(const std::string& path) const;
};

#endif