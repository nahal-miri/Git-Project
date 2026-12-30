#ifndef I_STORAGE_FACTORY_H
#define I_STORAGE_FACTORY_H

#include <memory>
#include <string>
#include "IRepositoryStorage.h"
#include "IWorkspace.h"

class Repository;

class IStorageFactory {
public:
    virtual ~IStorageFactory() = default;

    virtual std::unique_ptr<IRepositoryStorage> openStorage(const std::string& path, Repository& repo) const = 0;
    virtual std::unique_ptr<IWorkspace> openWorkspace(const std::string& path) const = 0;

    virtual std::string resolvePath(const std::string& base, const std::string& path) const = 0;
    virtual bool hasRepository(const std::string& path) const = 0;
    virtual bool isMissingOrEmpty(const std::string& path) const = 0;
};

#endif