#ifndef HISTORY_SERVICE_H
#define HISTORY_SERVICE_H

#include "ServiceContext.h"
#include "ServiceTypes.h"

class HistoryService {
private:
    ServiceContext& context;

    CommitInfo infoOf(const std::string& id);

public:
    explicit HistoryService(ServiceContext& serviceContext);

    MyArrayList<CommitInfo> log();
    CommitDetails show(const std::string& commitId);
    MyArrayList<CommitInfo> search(const std::string& keyword);
};

#endif