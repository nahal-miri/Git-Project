#ifndef I_REPOSITORY_STORAGE_H
#define I_REPOSITORY_STORAGE_H

#include <string>
#include "../core/PullRequest.h"
#include "../datastructures/MyArrayList.h"

class IRepositoryStorage {
public:
    virtual ~IRepositoryStorage() = default;

    virtual void initialize() = 0;
    virtual void saveRepository() = 0;
    virtual void loadRepository() = 0;

    virtual void saveStagedFile(const std::string& filePath, const std::string& content) = 0;
    virtual std::string readStagedFile(const std::string& filePath) const = 0;
    virtual void removeStagedFile(const std::string& filePath) = 0;
    virtual void clearStagedFiles() = 0;

    virtual void saveCommitFile(const std::string& commitId, const std::string& filePath, const std::string& content) = 0;
    virtual std::string readCommitFile(const std::string& commitId, const std::string& filePath) const = 0;

    virtual void savePullRequests(const MyArrayList<PullRequest>& requests) = 0;
    virtual MyArrayList<PullRequest> loadPullRequests() const = 0;
};

#endif