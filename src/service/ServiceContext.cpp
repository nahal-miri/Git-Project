#include "ServiceContext.h"
#include "../algorithms/Hasher.h"
#include <chrono>

ServiceContext::ServiceContext(const IStorageFactory& storageFactory, const std::string& rootPath)
    : factory(storageFactory) {
    open(rootPath);
}

void ServiceContext::load() {
    storagePtr->loadRepository();
}

void ServiceContext::open(const std::string& rootPath) {
    root = rootPath;
    storagePtr = factory.openStorage(root, repo);
    workspacePtr = factory.openWorkspace(root);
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

std::string ServiceContext::resolveCommitId(const std::string& idOrPrefix) {
    if (repo.hasCommit(idOrPrefix))
        return idOrPrefix;

    std::string match;
    int matches = 0;

    if (idOrPrefix.size() >= 4) {
        MyArrayList<std::string> ids = repo.getCommits().keys();

        for (int i = 0; i < ids.size(); i++) {
            if (ids.get(i).compare(0, idOrPrefix.size(), idOrPrefix) == 0) {
                match = ids.get(i);
                matches++;
            }
        }
    }

    if (matches != 1)
        throw VcsException("Invalid or ambiguous commit id: " + idOrPrefix);

    return match;
}

AVLTree<std::string, std::string> ServiceContext::snapshotOf(const std::string& commitId) {
    AVLTree<std::string, std::string> result;

    if (commitId.empty())
        return result;

    const AVLTree<std::string, TrackedFile>& files = commitById(commitId).getFiles();
    MyArrayList<std::string> paths = files.keys();

    for (int i = 0; i < paths.size(); i++)
        result.insert(paths.get(i), files.search(paths.get(i)).getContentHash());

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

bool ServiceContext::isClean() {
    if (!repo.getStagingArea().isEmpty())
        return false;

    AVLTree<std::string, std::string> head = snapshotOf(headCommitId());
    AVLTree<std::string, std::string> working = workingSnapshot();

    if (head.size() != working.size())
        return false;

    MyArrayList<std::string> paths = working.keys();

    for (int i = 0; i < paths.size(); i++) {
        if (!head.contains(paths.get(i)) || head.search(paths.get(i)) != working.search(paths.get(i)))
            return false;
    }

    return true;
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

void ServiceContext::switchFiles(const std::string& fromCommit, const std::string& toCommit) {
    AVLTree<std::string, std::string> to = snapshotOf(toCommit);
    MyArrayList<std::string> oldPaths = snapshotOf(fromCommit).keys();
    MyArrayList<std::string> newPaths = to.keys();

    for (int i = 0; i < oldPaths.size(); i++) {
        if (!to.contains(oldPaths.get(i)))
            workspacePtr->remove(oldPaths.get(i));
    }

    for (int i = 0; i < newPaths.size(); i++)
        workspacePtr->write(newPaths.get(i), readTracked(toCommit, newPaths.get(i)));
}

AVLTree<std::string, TrackedFile> ServiceContext::buildFileList(const std::string& parent) {
    AVLTree<std::string, TrackedFile> files;

    if (!parent.empty()) {
        const AVLTree<std::string, TrackedFile>& oldFiles = commitById(parent).getFiles();
        MyArrayList<std::string> oldPaths = oldFiles.keys();

        for (int i = 0; i < oldPaths.size(); i++) {
            TrackedFile file = oldFiles.search(oldPaths.get(i));

            if (file.getIsPhysical()) {
                file.setIsPhysical(false);
                file.setSourceCommitId(parent);
            }

            files.insert(oldPaths.get(i), file);
        }
    }

    const AVLTree<std::string, StagingEntry>& entries = repo.getStagingArea().getEntries();
    MyArrayList<std::string> stagedPaths = entries.keys();

    for (int i = 0; i < stagedPaths.size(); i++) {
        const std::string& path = stagedPaths.get(i);
        const StagingEntry& entry = entries.search(path);

        if (entry.getType() == DELETED) {
            if (files.contains(path))
                files.remove(path);
        }
        else if (!files.contains(path) || files.search(path).getContentHash() != entry.getContentHash()) {
            TrackedFile file;
            file.setPath(path);
            file.setContentHash(entry.getContentHash());
            file.setIsPhysical(true);
            files.insert(path, file);
        }
    }

    return files;
}

std::string ServiceContext::createCommit(const std::string& message) {
    std::string parent = headCommitId();
    std::string author = repo.getConfig().getAuthorName() + " <" + repo.getConfig().getAuthorEmail() + ">";
    long long timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    AVLTree<std::string, TrackedFile> files;
    MyArrayList<std::string> paths = files.keys();

    std::string data = "parent " + parent + "\n";

    for (int i = 0; i < paths.size(); i++)
        data += paths.get(i) + '\0' + files.search(paths.get(i)).getContentHash() + "\n";

    data += "author " + author + "\ntime " + std::to_string(timestamp) + "\n\n" + message;

    std::string id = Hasher::hashCommit(data);
    Commit commit(id, parent, author, timestamp, message);

    for (int i = 0; i < paths.size(); i++) {
        const TrackedFile& file = files.search(paths.get(i));

        if (file.getIsPhysical())
            storagePtr->saveCommitFile(id, paths.get(i), storagePtr->readStagedFile(paths.get(i)));

        commit.addFile(file);
    }

    repo.getCommits().insert(id, commit);
    repo.getReferences().setReference(repo.getHead(), id);
    repo.getBranches().addCommit(repo.getHead(), id);

    repo.getStagingArea().clear();
    storagePtr->saveRepository();
    storagePtr->clearStagedFiles();

    return id;
}

void ServiceContext::requireAttached() {
    if (repo.isDetached())
        throw VcsException("Not allowed in detached HEAD state");
}

void ServiceContext::requireNoMerge() {
    if (repo.getMergeState().isInProgress())
        throw VcsException("A merge is in progress; resolve or abort it first");
}

void ServiceContext::requireAuthor() {
    if (repo.getConfig().getAuthorName().empty() || repo.getConfig().getAuthorEmail().empty())
        throw VcsException("Run 'git register \"name\" email' first");
}

void ServiceContext::requireCommits() {
    if (repo.getCommits().isEmpty())
        throw VcsException("No commits yet");
}

void ServiceContext::requireClean() {
    if (!isClean())
        throw VcsException("Working Area or staging has uncommitted changes");
}