#include "StorageFactory.h"
#include "RepositoryStorage.h"
#include "Workspace.h"

std::unique_ptr<IRepositoryStorage> StorageFactory::openStorage(const std::string& path, Repository& repo) const {
    return std::make_unique<RepositoryStorage>(path, repo);
}

std::unique_ptr<IWorkspace> StorageFactory::openWorkspace(const std::string& path) const {
    return std::make_unique<Workspace>(path);
}