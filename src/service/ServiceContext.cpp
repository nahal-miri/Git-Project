#include "ServiceContext.h"

ServiceContext::ServiceContext(const IStorageFactory& factory, const std::string& rootPath)
    : storagePtr(factory.openStorage(rootPath, repo)) {}

void ServiceContext::load() {
    storagePtr->loadRepository();
}