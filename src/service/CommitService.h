#ifndef COMMIT_SERVICE_H
#define COMMIT_SERVICE_H

#include "ServiceContext.h"

class CommitService {
private:
    ServiceContext& context;

public:
    explicit CommitService(ServiceContext& serviceContext);

    std::string commit(const std::string& message);
};

#endif