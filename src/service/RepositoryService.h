#ifndef REPOSITORY_SERVICE_H
#define REPOSITORY_SERVICE_H

#include "ServiceContext.h"

class RepositoryService {
private:
    ServiceContext& context;

public:
    explicit RepositoryService(ServiceContext& serviceContext);

    void init();
    void registerUser(const std::string& name, const std::string& email);
};

#endif