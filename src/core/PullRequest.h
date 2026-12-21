#ifndef PULLREQUEST_H
#define PULLREQUEST_H

#include <string>

enum PullRequestStatus {
    OPEN,
    MERGED,
    REJECTED
};

class PullRequest {
private:
    int id;
    std::string sourceBranch;
    std::string targetBranch;
    std::string title;
    PullRequestStatus status;

public:
    PullRequest();

    void setId(int requestId);
    void setSourceBranch(const std::string& branch);
    void setTargetBranch(const std::string& branch);
    void setTitle(const std::string& requestTitle);
    void setStatus(PullRequestStatus s);

    int getId() const;
    const std::string& getSourceBranch() const;
    const std::string& getTargetBranch() const;
    const std::string& getTitle() const;
    PullRequestStatus getStatus() const;
};

#endif