#ifndef SERVICE_CONTEXT_H
#define SERVICE_CONTEXT_H

#include <string>
#include "../core/Repository.h"
#include "../storage/IStorageFactory.h"
#include "../datastructures/AVLTree.h"
#include "../storage/IWorkspace.h"

class ServiceContext {
private:
    Repository repo;
    std::unique_ptr<IRepositoryStorage> storagePtr;
    std::unique_ptr<IWorkspace> workspacePtr;
    const IStorageFactory& factory;
    std::string root;

    AVLTree<std::string, TrackedFile> buildFileList(const std::string& parent);
    
public:
    ServiceContext(const IStorageFactory& factory, const std::string& rootPath);

    void load();
    void open(const std::string& rootPath);

    Repository& repository() { return repo; }
    IRepositoryStorage& storage() { return *storagePtr; }
    IWorkspace& workspace() { return *workspacePtr; }
    const IStorageFactory& storageFactory() const { return factory; }
    const std::string& rootPath() const { return root; }
    
    std::string headCommitId();
    Commit& commitById(const std::string& id);
    std::string resolveCommitId(const std::string& idOrPrefix);

    AVLTree<std::string, std::string> snapshotOf(const std::string& commitId);
    AVLTree<std::string, std::string> workingSnapshot();
    std::string readTracked(const std::string& commitId, const std::string& path);
    bool isClean();

    void stageContent(const std::string& path, const std::string& content);
    void stageDeletion(const std::string& path);
    void unstage(const std::string& path);

    void switchFiles(const std::string& fromCommit, const std::string& toCommit);

    std::string createCommit(const std::string& message);

    void requireAttached();
    void requireNoMerge();
    void requireAuthor();
    void requireCommits();
    void requireClean();
};

#endif