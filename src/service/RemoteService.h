#ifndef REMOTE_SERVICE_H
#define REMOTE_SERVICE_H

#include "ServiceContext.h"
#include "ServiceTypes.h"

class RemoteService {
private:
    ServiceContext& context;

    std::string remotePath();

    static void copyCommit(const Commit& commit, Repository& to,
        IRepositoryStorage& fromStorage, IRepositoryStorage& toStorage);

    static int copyHistory(Repository& from, IRepositoryStorage& fromStorage,
        Repository& to, IRepositoryStorage& toStorage, const std::string& tip);

    static void createBranchLike(Repository& from, Repository& to, const std::string& name);

public:
    explicit RemoteService(ServiceContext& serviceContext);

    void setRemote(const std::string& path);
    void clone(const std::string& sourcePath, const std::string& destinationPath);
    int push(const std::string& branch);
    int pull(const std::string& branch);

    int createPullRequest(const std::string& source, const std::string& target, const std::string& title);
    MyArrayList<PullRequestInfo> listPullRequests();
    void rejectPullRequest(int id);
    void acceptPullRequest(int id);
};

#endif