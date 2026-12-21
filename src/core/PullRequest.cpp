#include "PullRequest.h"

PullRequest::PullRequest() : id(0), sourceBranch(""), targetBranch(""), title(""), status(OPEN) {}

void PullRequest::setId(int requestId) {
    id = requestId;
}

void PullRequest::setSourceBranch(const std::string& branch) {
    sourceBranch = branch;
}

void PullRequest::setTargetBranch(const std::string& branch) {
    targetBranch = branch;
}

void PullRequest::setTitle(const std::string& requestTitle) {
    title = requestTitle;
}

void PullRequest::setStatus(PullRequestStatus s) {
    status = s;
}

int PullRequest::getId() const {
    return id;
}

const std::string& PullRequest::getSourceBranch() const {
    return sourceBranch;
}

const std::string& PullRequest::getTargetBranch() const {
    return targetBranch;
}

const std::string& PullRequest::getTitle() const {
    return title;
}

PullRequestStatus PullRequest::getStatus() const {
    return status;
}