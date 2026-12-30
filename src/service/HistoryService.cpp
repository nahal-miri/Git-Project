#include "HistoryService.h"
#include "../datastructures/MyPriorityQueue.h"
#include "../exceptions/VcsException.h"

struct HistorySearchHit {
    int score = 0;
    long long timestamp = 0;
    std::string id;

    bool operator<(const HistorySearchHit& other) const {
        if (score != other.score)
            return score < other.score;

        return timestamp < other.timestamp;
    }
};

HistoryService::HistoryService(ServiceContext& serviceContext) : context(serviceContext) {}

CommitInfo HistoryService::infoOf(const std::string& id) {
    const Commit& commit = context.commitById(id);

    CommitInfo info;
    info.id = id;
    info.author = commit.getAuthor();
    info.timestamp = commit.getTimestamp();
    info.message = commit.getMessage();

    return info;
}

MyArrayList<CommitInfo> HistoryService::log() {
    context.load();

    Repository& repo = context.repository();
    MyArrayList<CommitInfo> result;

    if (repo.isDetached()) {
        std::string id = repo.getHead();

        while (!id.empty()) {
            result.add(infoOf(id));
            id = context.commitById(id).getParentHash();
        }

        return result;
    }

    BranchTree<std::string>& tree = repo.getBranches();
    std::string branch = repo.getHead();
    int index = tree.getHistory(branch).size() - 1;

    while (true) {
        const MyLinkedList<std::string>& history = tree.getHistory(branch);

        for (int i = index; i >= 0; i--)
            result.add(infoOf(history.get(i)));

        std::string fork = tree.getForkPoint(branch);

        if (fork.empty())
            break;

        index = -1;

        while (index < 0) {
            const std::string* parent = tree.getParentName(branch);

            if (parent == nullptr)
                return result;

            branch = *parent;

            const MyLinkedList<std::string>& parentHistory =
                tree.getHistory(branch);

            for (int i = parentHistory.size() - 1; i >= 0 && index < 0; i--) {
                if (parentHistory.get(i) == fork)
                    index = i;
            }
        }
    }

    return result;
}

CommitDetails HistoryService::show(const std::string& commitId) {
    context.load();
    context.requireCommits();

    std::string id = context.resolveCommitId(commitId);
    const Commit& commit = context.commitById(id);

    CommitDetails details;
    details.info = infoOf(id);
    details.parentId = commit.getParentHash();

    MyArrayList<std::string> paths = commit.getFiles().keys();

    for (int i = 0; i < paths.size(); i++) {
        if (commit.getFiles().search(paths.get(i)).getIsPhysical())
            details.changedFiles.add(paths.get(i));
    }

    AVLTree<std::string, std::string> current = context.snapshotOf(id);

    MyArrayList<std::string> oldPaths = context.snapshotOf(details.parentId).keys();

    for (int i = 0; i < oldPaths.size(); i++) {
        if (!current.contains(oldPaths.get(i)))
            details.deletedFiles.add(oldPaths.get(i));
    }

    return details;
}

MyArrayList<CommitInfo> HistoryService::search(const std::string& keyword) {
    context.load();

    if (keyword.empty())
        throw VcsException("Search keyword must not be empty");

    MyPriorityQueue<HistorySearchHit> hits;
    MyArrayList<std::string> ids = context.repository().getCommits().keys();

    for (int i = 0; i < ids.size(); i++) {
        const Commit& commit = context.commitById(ids.get(i));

        HistorySearchHit hit;
        size_t position = commit.getMessage().find(keyword);

        while (position != std::string::npos) {
            hit.score++;
            position = commit.getMessage().find(keyword, position + keyword.size());
        }

        if (hit.score > 0) {
            hit.id = ids.get(i);
            hit.timestamp = commit.getTimestamp();
            hits.push(hit);
        }
    }

    MyArrayList<CommitInfo> result;

    while (!hits.isEmpty()) {
        HistorySearchHit hit = hits.top();
        hits.pop();
        result.add(infoOf(hit.id));
    }

    return result;
}