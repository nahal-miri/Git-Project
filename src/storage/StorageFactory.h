#ifndef STORAGE_FACTORY_H
#define STORAGE_FACTORY_H

#include "IStorageFactory.h"

class StorageFactory : public IStorageFactory {
public:
    std::unique_ptr<IRepositoryStorage> openStorage(const std::string& path, Repository& repo) const override;
};

#endif