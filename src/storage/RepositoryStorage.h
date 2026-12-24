#ifndef REPOSITORY_STORAGE_H
#define REPOSITORY_STORAGE_H

#include <string>
#include "IRepositoryStorage.h"
#include "../core/Repository.h"

class RepositoryStorage : public IRepositoryStorage {
private:
    std::string repositoryPath;
    Repository& repository;

    std::string gitPath(const std::string& relative) const;
    std::string stagedFilePath(const std::string& filePath) const;
    std::string commitFilePath(const std::string& commitId, const std::string& filePath) const;

    void saveCommits();
    void loadCommits();
    void saveOneCommit(const Commit& commit);
    void loadOneCommit(const std::string& hash);

    void saveBranches();
    void loadBranches();
    void loadBranchHistory(const std::string& branchName, const std::string& forkPoint);

    void saveHead();
    void loadHead();

    void saveConfig();
    void loadConfig();

    void saveStagingArea();
    void loadStagingArea();

    void saveMergeState();
    void loadMergeState();

    static void checkRelativePath(const std::string& filePath);
    static void writeString(std::string& content, const std::string& value);
    static std::string readString(const std::string& content, size_t& position);
    static std::string readLine(const std::string& content, size_t& position);
    static long long toNumber(const std::string& text);

public:
    RepositoryStorage(const std::string& path, Repository& repo);

    void initialize() override;
    void saveRepository() override;
    void loadRepository() override;

    void saveStagedFile(const std::string& filePath, const std::string& content) override;
    std::string readStagedFile(const std::string& filePath) const override;
    void removeStagedFile(const std::string& filePath) override;
    void clearStagedFiles() override;

    void saveCommitFile(const std::string& commitId, const std::string& filePath, const std::string& content) override;
    std::string readCommitFile(const std::string& commitId, const std::string& filePath) const override;

    void savePullRequests(const MyArrayList<PullRequest>& requests) override;
    MyArrayList<PullRequest> loadPullRequests() const override;
};

#endif