#include "StorageFactory.h"
#include "RepositoryStorage.h"

std::unique_ptr<IRepositoryStorage> StorageFactory::openStorage(const std::string& path, Repository& repo) const {
    return std::make_unique<RepositoryStorage>(path, repo);
}