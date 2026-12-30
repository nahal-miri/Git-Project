#include "BranchService.h"
#include "../exceptions/VcsException.h"

BranchService::BranchService(ServiceContext& serviceContext) : context(serviceContext) {}

bool BranchService::isValidName(const std::string& name) {
    if (name.empty())
        return false;

    for (char c : name) {
        bool valid = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
            || (c >= '0' && c <= '9') || c == '-' || c == '_';

        if (!valid)
            return false;
    }

    return true;
}

void BranchService::createBranch(const std::string& name) {
    context.load();
    context.requireCommits();
    context.requireAttached();

    Repository& repo = context.repository();

    if (!isValidName(name))
        throw VcsException("Invalid branch name: " + name);

    if (repo.hasBranch(name))
        throw VcsException("Branch already exists: " + name);

    std::string tip = context.headCommitId();

    if (tip.empty())
        throw VcsException("Current branch has no commits");

    repo.getBranches().addChild(repo.getHead(), name);
    repo.getBranches().setForkPoint(name, tip);
    repo.getReferences().setReference(name, tip);
    context.storage().saveRepository();
}

MyArrayList<BranchInfo> BranchService::listBranches() {
    context.load();
    context.requireCommits();

    Repository& repo = context.repository();
    MyArrayList<BranchInfo> result;

    MyArrayList<std::string> names = repo.getBranches().names();

    for (int i = 0; i < names.size(); i++) {
        BranchInfo info;
        info.name = names.get(i);
        info.active = !repo.isDetached() && repo.getHead() == names.get(i);
        result.add(info);
    }

    return result;
}

void BranchService::checkout(const std::string& target) {
    context.load();
    context.requireCommits();
    context.requireNoMerge();
    context.requireClean();

    Repository& repo = context.repository();
    bool isBranch = repo.hasBranch(target);
    std::string destination;

    if (!isBranch)
        destination = context.resolveCommitId(target);
    else if (repo.getReferences().hasReference(target))
        destination = repo.getReferences().getReference(target);
    else
        throw VcsException("Branch has no commits: " + target);

    context.switchFiles(context.headCommitId(), destination);
    repo.setHead(isBranch ? target : destination, !isBranch);
    context.storage().saveRepository();
}