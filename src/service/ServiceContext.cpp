#include "ServiceContext.h"
#include "../algorithms/Hasher.h"

ServiceContext::ServiceContext(const IStorageFactory& factory, const std::string& rootPath)
    : storagePtr(factory.openStorage(rootPath, repo)), workspacePtr(factory.openWorkspace(rootPath)) {}

void ServiceContext::load() {
    storagePtr->loadRepository();
}

std::string ServiceContext::headCommitId() {
    if (repo.isDetached())
        return repo.getHead();

    if (!repo.getReferences().hasReference(repo.getHead()))
        return "";

    return repo.getReferences().getReference(repo.getHead());
}

Commit& ServiceContext::commitById(const std::string& id) {
    if (!repo.hasCommit(id))
        throw VcsException("Commit not found: " + id);

    return repo.getCommits().search(id);
}

AVLTree<std::string, std::string> ServiceContext::snapshotOf(const std::string& commitId) {
    AVLTree<std::string, std::string> result;

    if (commitId.empty())
        return result;

    commitById(commitId).getFiles().inorderTraversal(
        [&result](const std::string& path, const TrackedFile& file) {
            result.insert(path, file.getContentHash());
        });

    return result;
}

AVLTree<std::string, std::string> ServiceContext::workingSnapshot() {
    AVLTree<std::string, std::string> result;
    MyArrayList<std::string> files = workspacePtr->listFiles("");

    for (int i = 0; i < files.size(); i++)
        result.insert(files.get(i), Hasher::hashBlob(workspacePtr->read(files.get(i))));

    return result;
}

std::string ServiceContext::readTracked(const std::string& commitId, const std::string& path) {
    TrackedFile* file = commitById(commitId).findFile(path);

    if (file == nullptr)
        throw VcsException("File is not in the commit: " + path);

    return storagePtr->readCommitFile(file->getIsPhysical() ? commitId : file->getSourceCommitId(), path);
}

void ServiceContext::stageContent(const std::string& path, const std::string& content) {
    AVLTree<std::string, std::string> head = snapshotOf(headCommitId());
    std::string hash = Hasher::hashBlob(content);

    if (head.contains(path) && head.search(path) == hash) {
        unstage(path);
        return;
    }

    StagingEntry entry;
    entry.setPath(path);
    entry.setContentHash(hash);
    entry.setType(head.contains(path) ? MODIFIED : ADDED);

    storagePtr->saveStagedFile(path, content);
    repo.getStagingArea().addEntry(entry);
}

void ServiceContext::stageDeletion(const std::string& path) {
    if (!snapshotOf(headCommitId()).contains(path)) {
        unstage(path);
        return;
    }

    StagingEntry entry;
    entry.setPath(path);
    entry.setType(DELETED);

    storagePtr->removeStagedFile(path);
    repo.getStagingArea().addEntry(entry);
}

void ServiceContext::unstage(const std::string& path) {
    if (!repo.getStagingArea().hasEntry(path))
        return;

    repo.getStagingArea().removeEntry(path);
    storagePtr->removeStagedFile(path);
}