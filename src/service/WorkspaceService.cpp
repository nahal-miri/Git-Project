#include "WorkspaceService.h"
#include "../exceptions/VcsException.h"

WorkspaceService::WorkspaceService(ServiceContext& serviceContext) : context(serviceContext) {}

static AVLTree<std::string, std::string> trackedFiles(ServiceContext& context) {
    AVLTree<std::string, std::string> tracked = context.snapshotOf(context.headCommitId());

    const AVLTree<std::string, StagingEntry>& entries = context.repository().getStagingArea().getEntries();
    MyArrayList<std::string> paths = entries.keys();

    for (int i = 0; i < paths.size(); i++) {
        const StagingEntry& entry = entries.search(paths.get(i));

        if (entry.getType() != DELETED)
            tracked.insert(paths.get(i), entry.getContentHash());
        else if (tracked.contains(paths.get(i)))
            tracked.remove(paths.get(i));
    }

    return tracked;
}

void WorkspaceService::add(const std::string& path) {
    context.load();

    std::string target = context.workspace().normalize(path);
    MyArrayList<std::string> files = context.workspace().listFiles(target);
    AVLTree<std::string, std::string> tracked = trackedFiles(context);
    MyArrayList<std::string> missing;
    MyArrayList<std::string> trackedPaths = tracked.keys();

    for (int i = 0; i < trackedPaths.size(); i++) {
        const std::string& file = trackedPaths.get(i);
        bool inside = target.empty() || file == target || file.compare(0, target.size() + 1, target + "/") == 0;

        if (inside && !context.workspace().fileExists(file))
            missing.add(file);
    }

    if (!target.empty() && files.isEmpty() && missing.isEmpty()
        && !context.repository().getStagingArea().hasEntry(target))
        throw VcsException("Path did not match any file: " + path);

    for (int i = 0; i < files.size(); i++)
        context.stageContent(files.get(i), context.workspace().read(files.get(i)));

    for (int i = 0; i < missing.size(); i++)
        context.stageDeletion(missing.get(i));

    context.storage().saveRepository();
}

void WorkspaceService::removeFile(const std::string& path) {
    context.load();

    std::string file = context.workspace().normalize(path);
    bool committed = context.snapshotOf(context.headCommitId()).contains(file);

    if (!committed && !context.repository().getStagingArea().hasEntry(file))
        throw VcsException("File is not tracked: " + path);

    context.workspace().remove(file);
    context.stageDeletion(file);
    context.storage().saveRepository();
}

void WorkspaceService::restore(const std::string& path, bool staged) {
    context.load();

    std::string file = context.workspace().normalize(path);
    StagingEntry* entry = context.repository().getStagingArea().findEntry(file);

    if (staged) {
        if (entry == nullptr)
            throw VcsException("File is not staged: " + path);

        context.unstage(file);
        context.storage().saveRepository();
        return;
    }

    if (entry != nullptr) {
        if (entry->getType() == DELETED)
            throw VcsException("Deletion is staged; use 'git restore --staged' first");

        context.workspace().write(file, context.storage().readStagedFile(file));
        return;
    }

    std::string head = context.headCommitId();

    if (!context.snapshotOf(head).contains(file))
        throw VcsException("File is not tracked: " + path);

    context.workspace().write(file, context.readTracked(head, file));
}

MyArrayList<std::string> WorkspaceService::listTrackedFiles() {
    context.load();

    return trackedFiles(context).keys();
}

StatusReport WorkspaceService::status() {
    context.load();

    Repository& repo = context.repository();
    StatusReport report;

    if (repo.isDetached())
        report.detachedCommit = repo.getHead();
    else
        report.branch = repo.getHead();

    report.mergeInProgress = repo.getMergeState().isInProgress();
    const MyArrayList<Conflict>& conflicts = repo.getMergeState().getConflicts();

    for (int i = 0; i < conflicts.size(); i++)
        report.conflicts.add(conflicts.get(i).getFilePath());

    const AVLTree<std::string, StagingEntry>& entries = repo.getStagingArea().getEntries();
    MyArrayList<std::string> stagedPaths = entries.keys();

    for (int i = 0; i < stagedPaths.size(); i++) {
        StagingType type = entries.search(stagedPaths.get(i)).getType();

        FileChange change;
        change.path = stagedPaths.get(i);
        change.type = type == ADDED ? "new" : type == MODIFIED ? "modified" : "deleted";
        report.staged.add(change);
    }

    AVLTree<std::string, std::string> reference = trackedFiles(context);
    AVLTree<std::string, std::string> head = context.snapshotOf(context.headCommitId());
    AVLTree<std::string, std::string> working = context.workingSnapshot();

    MyArrayList<std::string> referencePaths = reference.keys();
    MyArrayList<std::string> workingPaths = working.keys();

    for (int i = 0; i < referencePaths.size(); i++) {
        const std::string& path = referencePaths.get(i);

        if (!working.contains(path))
            report.deleted.add(path);
        else if (working.search(path) != reference.search(path))
            report.modified.add(path);
    }

    for (int i = 0; i < workingPaths.size(); i++) {
        const std::string& path = workingPaths.get(i);

        if (!head.contains(path) && !repo.getStagingArea().hasEntry(path))
            report.untracked.add(path);
    }

    return report;
}