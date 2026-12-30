#ifndef BRANCH_SERVICE_H
#define BRANCH_SERVICE_H

#include "ServiceContext.h"
#include "ServiceTypes.h"

class BranchService {
private:
    ServiceContext& context;

    static bool isValidName(const std::string& name);

public:
    explicit BranchService(ServiceContext& serviceContext);

    void createBranch(const std::string& name);
    MyArrayList<BranchInfo> listBranches();
    void checkout(const std::string& target);
};

#endif