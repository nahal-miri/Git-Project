#include "CommitService.h"
#include "../exceptions/VcsException.h"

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