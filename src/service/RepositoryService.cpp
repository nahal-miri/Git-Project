#include "RepositoryService.h"
#include "../exceptions/VcsException.h"

RepositoryService::RepositoryService(ServiceContext& serviceContext) : context(serviceContext) {}

void RepositoryService::init() {
    context.storage().initialize();
}

void RepositoryService::registerUser(const std::string& name, const std::string& email) {
    context.load();

    if (name.empty())
        throw VcsException("Name must not be empty");

    if (email.find('@') == std::string::npos)
        throw VcsException("Email must contain '@'");

    context.repository().getConfig().setAuthorName(name);
    context.repository().getConfig().setAuthorEmail(email);
    context.storage().saveRepository();
}