#include "MergeService.h"
#include "../algorithms/CommitGraph.h"
#include "../algorithms/DiffEngine.h"
#include "../exceptions/VcsException.h"

MergeService::MergeService(ServiceContext& serviceContext) : context(serviceContext) {}

static std::string mergeMessage(const std::string& source, const std::string& destination) {
    return "Merge branch '" + source + "' into '" + destination + "'";
}

static bool sameVersion(AVLTree<std::string, std::string>& first, AVLTree<std::string, std::string>& second, const std::string& path) {
    if (!first.contains(path) || !second.contains(path))
        return !first.contains(path) && !second.contains(path);

    return first.search(path) == second.search(path);
}

MergeResult MergeService::merge(const std::string& sourceBranch) {
    context.load();
    context.requireCommits();
    context.requireAttached();
    context.requireNoMerge();
    context.requireAuthor();
    context.requireClean();

    Repository& repo = context.repository();

    if (!repo.hasBranch(sourceBranch) || !repo.getReferences().hasReference(sourceBranch))
        throw VcsException("Branch not found: " + sourceBranch);

    if (sourceBranch == repo.getHead())
        throw VcsException("Cannot merge a branch into itself");

    std::string destinationId = context.headCommitId();

    if (destinationId.empty())
        throw VcsException("Current branch has no commits");

    std::string sourceId = repo.getReferences().getReference(sourceBranch);
    std::string baseId = CommitGraph::lowestCommonAncestor(repo.getCommits(), destinationId, sourceId);

    MergeResult result;

    if (baseId == sourceId) {
        result.upToDate = true;
        return result;
    }

    AVLTree<std::string, std::string> base = context.snapshotOf(baseId);
    AVLTree<std::string, std::string> source = context.snapshotOf(sourceId);
    AVLTree<std::string, std::string> destination = context.snapshotOf(destinationId);

    MyArrayList<std::string> changed;
    MyArrayList<std::string> sourcePaths = source.keys();
    MyArrayList<std::string> basePaths = base.keys();

    for (int i = 0; i < sourcePaths.size(); i++) {
        if (!sameVersion(source, base, sourcePaths.get(i)))
            changed.add(sourcePaths.get(i));
    }

    for (int i = 0; i < basePaths.size(); i++) {
        if (!source.contains(basePaths.get(i)))
            changed.add(basePaths.get(i));
    }

    MyArrayList<std::string> clean;
    MyArrayList<std::string> conflicted;

    for (int i = 0; i < changed.size(); i++) {
        const std::string& path = changed.get(i);

        if (sameVersion(destination, base, path))
            clean.add(path);
        else if (!sameVersion(destination, source, path))
            conflicted.add(path);
    }

    for (int i = 0; i < clean.size(); i++) {
        if (!source.contains(clean.get(i))) {
            context.workspace().remove(clean.get(i));
            context.stageDeletion(clean.get(i));
        }
    }

    for (int i = 0; i < clean.size(); i++) {
        if (source.contains(clean.get(i))) {
            std::string content = context.readTracked(sourceId, clean.get(i));
            context.workspace().write(clean.get(i), content);
            context.stageContent(clean.get(i), content);
        }
    }

    if (conflicted.isEmpty()) {
        result.commitId = context.createCommit(mergeMessage(sourceBranch, repo.getHead()));
        return result;
    }

    MergeState& state = repo.getMergeState();
    state.setSourceBranch(sourceBranch);
    state.setDestinationBranch(repo.getHead());
    state.setSourceCommitHash(sourceId);
    state.setDestinationCommitHash(destinationId);
    state.setBaseCommitHash(baseId);

    for (int i = 0; i < conflicted.size(); i++) {
        const std::string& path = conflicted.get(i);

        std::string baseText = "";
    std::string ours = "";
    std::string theirs = "";

    if (base.contains(path))
        baseText = context.readTracked(baseId, path);

    if (destination.contains(path))
        ours = context.readTracked(destinationId, path);

    if (source.contains(path))
        theirs = context.readTracked(sourceId, path);

        Conflict conflict;
        conflict.setFilePath(path);
        conflict.setBaseContent(baseText);
        conflict.setOursContent(ours);
        conflict.setTheirsContent(theirs);
        state.addConflict(conflict);

        context.workspace().write(path, DiffEngine::createConflictContent(ours, theirs, "ours", "theirs"));
        result.conflicts.add(path);
    }

    context.storage().saveRepository();
    return result;
}

bool MergeService::hasConflictMarkers(const std::string& content) {
    size_t start = 0;

    while (start < content.size()) {
        size_t end = content.find('\n', start);

        if (end == std::string::npos)
            end = content.size();

        std::string line = content.substr(start, end - start);

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line == "=======" || line.rfind("<<<<<<< ", 0) == 0 || line.rfind(">>>>>>> ", 0) == 0)
            return true;

        start = end + 1;
    }

    return false;
}

MergeResult MergeService::resolve(const std::string& path, Resolution resolution) {
    context.load();

    MergeState& state = context.repository().getMergeState();

    if (!state.isInProgress())
        throw VcsException("No merge in progress");

    std::string file = context.workspace().normalize(path);
    int index = -1;

    for (int i = 0; i < state.getConflicts().size(); i++) {
        if (state.getConflicts().get(i).getFilePath() == file)
            index = i;
    }

    if (index < 0)
        throw VcsException("File has no conflict: " + path);

    if (resolution == Resolution::Manual) {
        if (context.workspace().fileExists(file)) {
            std::string content = context.workspace().read(file);

            if (hasConflictMarkers(content))
                throw VcsException("Conflict markers are still in the file: " + path);

            context.stageContent(file, content);
        }
        else {
            context.stageDeletion(file);
        }
    }
    else {
        std::string commitId;

    if (resolution == Resolution::Ours)
        commitId = state.getDestinationCommitHash();
    else
        commitId = state.getSourceCommitHash();

        if (context.snapshotOf(commitId).contains(file)) {
            std::string content = context.readTracked(commitId, file);
            context.workspace().write(file, content);
            context.stageContent(file, content);
        }
        else {
            context.workspace().remove(file);
            context.stageDeletion(file);
        }
    }

    state.removeConflict(index);

    MergeResult result;

    for (int i = 0; i < state.getConflicts().size(); i++)
        result.conflicts.add(state.getConflicts().get(i).getFilePath());

    if (result.conflicts.isEmpty()) {
        std::string message = mergeMessage(state.getSourceBranch(), state.getDestinationBranch());
        state.clear();
        result.commitId = context.createCommit(message);
    }
    else {
        context.storage().saveRepository();
    }

    return result;
}

void MergeService::abort() {
    context.load();

    MergeState& state = context.repository().getMergeState();

    if (!state.isInProgress())
        throw VcsException("No merge in progress");

    MyArrayList<std::string> touched = context.repository().getStagingArea().getEntries().keys();

    for (int i = 0; i < state.getConflicts().size(); i++)
        touched.add(state.getConflicts().get(i).getFilePath());

    std::string head = context.headCommitId();
    AVLTree<std::string, std::string> committed = context.snapshotOf(head);
    MyArrayList<std::string> committedPaths = committed.keys();

    for (int i = 0; i < touched.size(); i++) {
        if (!committed.contains(touched.get(i)))
            context.workspace().remove(touched.get(i));
    }

    for (int i = 0; i < committedPaths.size(); i++)
        context.workspace().write(committedPaths.get(i), context.readTracked(head, committedPaths.get(i)));

    context.repository().getStagingArea().clear();
    state.clear();
    context.storage().saveRepository();
    context.storage().clearStagedFiles();
}