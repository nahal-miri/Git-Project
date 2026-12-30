#include "RemoteService.h"
#include "../algorithms/CommitGraph.h"
#include "../exceptions/VcsException.h"

struct RemoteRepositoryConnection {
    Repository repository;
    std::unique_ptr<IRepositoryStorage> storage;

    RemoteRepositoryConnection(const IStorageFactory& factory, const std::string& path, bool createIfMissing) {
        storage = factory.openStorage(path, repository);

        if (factory.hasRepository(path))
            storage->loadRepository();
        else if (createIfMissing && factory.isMissingOrEmpty(path))
            storage->initialize();
        else
            throw VcsException("No repository at remote path: " + path);
    }

    std::string tipOf(const std::string& branch) {
        if (!repository.getReferences().hasReference(branch))
            return "";

        return repository.getReferences().getReference(branch);
    }
};

static MyArrayList<PullRequest> withStatus(const MyArrayList<PullRequest>& requests, int id, PullRequestStatus status) {
    MyArrayList<PullRequest> result;

    for (int i = 0; i < requests.size(); i++) {
        PullRequest request = requests.get(i);

        if (request.getId() == id)
            request.setStatus(status);

        result.add(request);
    }

    return result;
}

static PullRequest findOpen(const MyArrayList<PullRequest>& requests, int id) {
    for (int i = 0; i < requests.size(); i++) {
        if (requests.get(i).getId() == id && requests.get(i).getStatus() == OPEN)
            return requests.get(i);
    }

    throw VcsException("No open pull request with id " + std::to_string(id));
}

RemoteService::RemoteService(ServiceContext& serviceContext) : context(serviceContext) {}

std::string RemoteService::remotePath() {
    std::string path = context.repository().getConfig().getRemotePath();

    if (path.empty())
        throw VcsException("No remote configured; run 'git remote <path>'");

    return path;
}

void RemoteService::setRemote(const std::string& path) {
    context.load();
    context.repository().getConfig().setRemotePath(
        context.storageFactory().resolvePath(context.rootPath(), path));
    context.storage().saveRepository();
}

void RemoteService::copyCommit(const Commit& commit, Repository& to,
    IRepositoryStorage& fromStorage, IRepositoryStorage& toStorage) {
    const std::string& id = commit.getCommitHash();

    MyArrayList<std::string> paths = commit.getFiles().keys();

    for (int i = 0; i < paths.size(); i++) {
        if (commit.getFiles().search(paths.get(i)).getIsPhysical())
            toStorage.saveCommitFile(id, paths.get(i), fromStorage.readCommitFile(id, paths.get(i)));
    }

    to.getCommits().insert(id, commit);
}

int RemoteService::copyHistory(Repository& from, IRepositoryStorage& fromStorage,
    Repository& to, IRepositoryStorage& toStorage, const std::string& tip) {
    int count = 0;
    std::string id = tip;

    while (!id.empty() && !to.hasCommit(id)) {
        const Commit& commit = from.getCommits().search(id);
        copyCommit(commit, to, fromStorage, toStorage);
        id = commit.getParentHash();
        count++;
    }

    return count;
}

void RemoteService::createBranchLike(Repository& from, Repository& to, const std::string& name) {
    if (to.hasBranch(name))
        return;

    const std::string* parent = from.getBranches().getParentName(name);
    std::string parentName;

    if (parent != nullptr && to.hasBranch(*parent)) {
        parentName = *parent;
    } else {
        parentName = "main";
    }

    std::string fork = from.getBranches().getForkPoint(name);

    bool reachable = to.getReferences().hasReference(parentName)
        && CommitGraph::isAncestor(to.getCommits(), fork, to.getReferences().getReference(parentName));

    to.getBranches().addChild(parentName, name);
    to.getBranches().setForkPoint(name, reachable ? fork : "");
}

int RemoteService::push(const std::string& branch) {
    context.load();
    context.requireCommits();
    context.requireNoMerge();

    Repository& local = context.repository();

    if (!local.hasBranch(branch) || !local.getReferences().hasReference(branch))
        throw VcsException("Branch not found: " + branch);

    std::string tip = local.getReferences().getReference(branch);
    RemoteRepositoryConnection remote(context.storageFactory(), remotePath(), true);
    std::string remoteTip = remote.tipOf(branch);

    if (!remoteTip.empty() && !CommitGraph::isAncestor(local.getCommits(), remoteTip, tip))
        throw VcsException("Push rejected: the remote has new commits; pull first");

    int count = copyHistory(local, context.storage(), remote.repository, *remote.storage, tip);

    createBranchLike(local, remote.repository, branch);
    remote.repository.getReferences().setReference(branch, tip);
    remote.storage->saveRepository();

    return count;
}

int RemoteService::pull(const std::string& branch) {
    context.load();
    context.requireNoMerge();
    context.requireClean();

    Repository& local = context.repository();
    RemoteRepositoryConnection remote(context.storageFactory(), remotePath(), false);
    std::string remoteTip = remote.tipOf(branch);

    if (remoteTip.empty())
        throw VcsException("Branch not found on remote: " + branch);

    std::string localTip;

    if (local.getReferences().hasReference(branch))
        localTip = local.getReferences().getReference(branch);

    if (!localTip.empty() && !CommitGraph::isAncestor(remote.repository.getCommits(), localTip, remoteTip))
        throw VcsException("Pull rejected: the local branch has commits that were not pushed");

    int count = copyHistory(remote.repository, *remote.storage, local, context.storage(), remoteTip);
    bool active = !local.isDetached() && local.getHead() == branch;

    createBranchLike(remote.repository, local, branch);
    local.getReferences().setReference(branch, remoteTip);

    if (active)
        context.switchFiles(localTip, remoteTip);

    context.storage().saveRepository();
    context.load();

    return count;
}

void RemoteService::clone(const std::string& sourcePath, const std::string& destinationPath) {
    const IStorageFactory& factory = context.storageFactory();
    std::string from = factory.resolvePath(context.rootPath(), sourcePath);
    std::string to = factory.resolvePath(context.rootPath(), destinationPath);

    if (!factory.isMissingOrEmpty(to))
        throw VcsException("Destination must not exist or must be empty");

    RemoteRepositoryConnection source(factory, from, false);

    Repository copy;
    std::unique_ptr<IRepositoryStorage> storage = factory.openStorage(to, copy);
    storage->initialize();

    MyArrayList<std::string> ids = source.repository.getCommits().keys();

    for (int i = 0; i < ids.size(); i++)
        copyCommit(source.repository.getCommits().search(ids.get(i)), copy, *source.storage, *storage);

    MyArrayList<std::string> names = source.repository.getBranches().names();

    for (int i = 0; i < names.size(); i++) {
        const std::string& name = names.get(i);

        if (!copy.hasBranch(name)) {
            copy.getBranches().addChild(*source.repository.getBranches().getParentName(name), name);
            copy.getBranches().setForkPoint(name, source.repository.getBranches().getForkPoint(name));
        }

        if (source.repository.getReferences().hasReference(name))
            copy.getReferences().setReference(name, source.tipOf(name));
    }

    copy.getConfig() = source.repository.getConfig();
    copy.getConfig().setRemotePath(from);
    storage->saveRepository();

    context.open(to);
    context.load();
    context.switchFiles("", context.headCommitId());
}

int RemoteService::createPullRequest(const std::string& source, const std::string& target,
    const std::string& title) {
    context.load();

    RemoteRepositoryConnection remote(context.storageFactory(), remotePath(), false);
    std::string sourceTip = remote.tipOf(source);
    std::string targetTip = remote.tipOf(target);

    if (sourceTip.empty() || targetTip.empty())
        throw VcsException("Both branches must be pushed first");

    if (source == target)
        throw VcsException("Source and target must be different");

    if (title.empty())
        throw VcsException("Title must not be empty");

    MyArrayList<PullRequest> requests = remote.storage->loadPullRequests();

    for (int i = 0; i < requests.size(); i++) {
        if (requests.get(i).getStatus() == OPEN)
            throw VcsException("There is already an open pull request");
    }

    if (!CommitGraph::isAncestor(remote.repository.getCommits(), targetTip, sourceTip))
        throw VcsException("Not fast-forward: the target has new commits");

    PullRequest request;
    request.setId(requests.size() + 1);
    request.setSourceBranch(source);
    request.setTargetBranch(target);
    request.setTitle(title);

    requests.add(request);
    remote.storage->savePullRequests(requests);

    return request.getId();
}

MyArrayList<PullRequestInfo> RemoteService::listPullRequests() {
    context.load();

    RemoteRepositoryConnection remote(context.storageFactory(), remotePath(), false);
    MyArrayList<PullRequest> requests = remote.storage->loadPullRequests();
    MyArrayList<PullRequestInfo> result;

    for (int i = 0; i < requests.size(); i++) {
        const PullRequest& request = requests.get(i);

        PullRequestInfo info;
        info.id = request.getId();
        info.title = request.getTitle();
        info.source = request.getSourceBranch();
        info.target = request.getTargetBranch();

        if (request.getStatus() == OPEN) {
            info.status = "OPEN";
        } else if (request.getStatus() == MERGED) {
            info.status = "MERGED";
        } else {
            info.status = "REJECTED";
        }

        result.add(info);
    }

    return result;
}

void RemoteService::rejectPullRequest(int id) {
    context.load();

    RemoteRepositoryConnection remote(context.storageFactory(), remotePath(), false);
    MyArrayList<PullRequest> requests = remote.storage->loadPullRequests();

    findOpen(requests, id);
    remote.storage->savePullRequests(withStatus(requests, id, REJECTED));
}

void RemoteService::acceptPullRequest(int id) {
    context.load();

    RemoteRepositoryConnection remote(context.storageFactory(), remotePath(), false);
    MyArrayList<PullRequest> requests = remote.storage->loadPullRequests();
    PullRequest request = findOpen(requests, id);

    std::string sourceTip = remote.tipOf(request.getSourceBranch());
    std::string targetTip = remote.tipOf(request.getTargetBranch());

    if (!CommitGraph::isAncestor(remote.repository.getCommits(), targetTip, sourceTip))
        throw VcsException("Not fast-forward: merge locally, then push");

    remote.repository.getReferences().setReference(request.getTargetBranch(), sourceTip);
    remote.storage->saveRepository();
    remote.storage->savePullRequests(withStatus(requests, id, MERGED));
}