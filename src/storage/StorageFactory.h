#ifndef STORAGE_FACTORY_H
#define STORAGE_FACTORY_H

#include "IStorageFactory.h"

class StorageFactory : public IStorageFactory {
public:
    std::unique_ptr<IRepositoryStorage> openStorage(const std::string& path, Repository& repo) const override;
    std::unique_ptr<IWorkspace> openWorkspace(const std::string& path) const override;

    std::string resolvePath(const std::string& base, const std::string& path) const override;
    bool hasRepository(const std::string& path) const override;
    bool isMissingOrEmpty(const std::string& path) const override;
};

#endif