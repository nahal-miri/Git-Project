#ifndef WORKSPACE_SERVICE_H
#define WORKSPACE_SERVICE_H

#include "ServiceContext.h"
#include "ServiceTypes.h"

class WorkspaceService {
private:
    ServiceContext& context;

public:
    explicit WorkspaceService(ServiceContext& serviceContext);

    void add(const std::string& path);
    void removeFile(const std::string& path);
    void restore(const std::string& path, bool staged);
    MyArrayList<std::string> listTrackedFiles();
    StatusReport status();
};

#endif