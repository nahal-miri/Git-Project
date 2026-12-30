#include "CommitService.h"
#include "../exceptions/VcsException.h"
#include "../algorithms/CommitGraph.h"

CommitService::CommitService(ServiceContext& serviceContext) : context(serviceContext) {}

std::string CommitService::commit(const std::string& message) {
    context.load();
    context.requireAttached();
    context.requireNoMerge();
    context.requireAuthor();

    if (message.empty())
        throw VcsException("Commit message must not be empty");

    if (context.repository().getStagingArea().isEmpty())
        throw VcsException("Nothing to commit");

    return context.createCommit(message);
}

std::string CommitService::revert(const std::string& commitId) {
    context.load();
    context.requireCommits();
    context.requireAttached();
    context.requireNoMerge();
    context.requireAuthor();
    context.requireClean();

    std::string id = context.resolveCommitId(commitId);
    std::string head = context.headCommitId();

    if (!CommitGraph::isAncestor(context.repository().getCommits(), id, head))
        throw VcsException("Commit is not in the history of the current branch");

    std::string parent = context.commitById(id).getParentHash();
    std::string message = context.commitById(id).getMessage();

    AVLTree<std::string, std::string> before = context.snapshotOf(parent);
    AVLTree<std::string, std::string> after = context.snapshotOf(id);
    AVLTree<std::string, std::string> current = context.snapshotOf(head);

    MyArrayList<std::string> changed;

    MyArrayList<std::string> newPaths = after.keys();
    MyArrayList<std::string> oldPaths = before.keys();

    for (int i = 0; i < newPaths.size(); i++) {
        const std::string& path = newPaths.get(i);

        if (!before.contains(path) || before.search(path) != after.search(path))
            changed.add(path);
    }

    for (int i = 0; i < oldPaths.size(); i++) {
        if (!after.contains(oldPaths.get(i)))
            changed.add(oldPaths.get(i));
    }

    // Check every file before touching anything
    for (int i = 0; i < changed.size(); i++) {
        const std::string& path = changed.get(i);
        bool same = after.contains(path)
            ? current.contains(path) && current.search(path) == after.search(path)
            : !current.contains(path);

        if (!same)
            throw VcsException("Cannot revert, file changed by a later commit: " + path);
    }

    for (int i = 0; i < changed.size(); i++) {
        const std::string& path = changed.get(i);

        if (!before.contains(path)) {
            context.workspace().remove(path);
            context.stageDeletion(path);
        }
    }

    for (int i = 0; i < changed.size(); i++) {
        const std::string& path = changed.get(i);

        if (before.contains(path)) {
            std::string content = context.readTracked(parent, path);
            context.workspace().write(path, content);
            context.stageContent(path, content);
        }
    }

    return context.createCommit("Revert \"" + message + "\"");
}