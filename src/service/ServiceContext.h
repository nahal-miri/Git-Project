#ifndef SERVICE_CONTEXT_H
#define SERVICE_CONTEXT_H

#include <string>
#include "../core/Repository.h"
#include "../storage/IStorageFactory.h"

class ServiceContext {
private:
    Repository repo;
    std::unique_ptr<IRepositoryStorage> storagePtr;

public:
    ServiceContext(const IStorageFactory& factory, const std::string& rootPath);

    void load();

    Repository& repository() { return repo; }
    IRepositoryStorage& storage() { return *storagePtr; }
};

#endif