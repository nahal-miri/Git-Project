#ifndef I_STORAGE_FACTORY_H
#define I_STORAGE_FACTORY_H

#include <memory>
#include <string>
#include "IRepositoryStorage.h"

class Repository;

class IStorageFactory {
public:
    virtual ~IStorageFactory() = default;

    virtual std::unique_ptr<IRepositoryStorage> openStorage(const std::string& path, Repository& repo) const = 0;
};

#endif