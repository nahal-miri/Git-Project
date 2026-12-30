#include "StorageFactory.h"
#include "RepositoryStorage.h"
#include "Workspace.h"
#include <filesystem>

namespace fs = std::filesystem;

std::unique_ptr<IRepositoryStorage> StorageFactory::openStorage(const std::string& path, Repository& repo) const {
    return std::make_unique<RepositoryStorage>(path, repo);
}

std::unique_ptr<IWorkspace> StorageFactory::openWorkspace(const std::string& path) const {
    return std::make_unique<Workspace>(path);
}

std::string StorageFactory::resolvePath(const std::string& base, const std::string& path) const {
    if (path.empty())
        throw VcsException("Path is empty");

    try {
        fs::path result(path);

        if (result.is_relative())
            result = fs::path(base) / result;

        return fs::absolute(result).lexically_normal().generic_string();
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }
}

bool StorageFactory::hasRepository(const std::string& path) const {
    std::error_code error;
    return fs::is_directory(fs::path(path) / ".mygit", error);
}

bool StorageFactory::isMissingOrEmpty(const std::string& path) const {
    std::error_code error;

    if (!fs::exists(path, error))
        return true;

    return fs::is_directory(path, error) && fs::is_empty(path, error);
}