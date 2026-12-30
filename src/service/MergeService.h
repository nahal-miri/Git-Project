#ifndef MERGE_SERVICE_H
#define MERGE_SERVICE_H

#include "ServiceContext.h"
#include "ServiceTypes.h"

enum class Resolution { Ours, Theirs, Manual };

class MergeService {
private:
    ServiceContext& context;

    static bool hasConflictMarkers(const std::string& content);

public:
    explicit MergeService(ServiceContext& serviceContext);

    MergeResult merge(const std::string& sourceBranch);
    MergeResult resolve(const std::string& path, Resolution resolution);
    void abort();
};

#endif