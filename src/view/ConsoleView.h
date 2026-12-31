#ifndef CONSOLE_VIEW_H
#define CONSOLE_VIEW_H

#include <string>
#include "../service/RepositoryService.h"
#include "../service/WorkspaceService.h"
#include "../service/CommitService.h"
#include "../service/HistoryService.h"
#include "../service/BranchService.h"

struct Command {
    static const int MAX_ARGS = 8;

    std::string args[MAX_ARGS];
    int count = 0;
};

class ConsoleView {
private:
    ServiceContext& context;
    RepositoryService repositoryService;
    WorkspaceService workspaceService;
    CommitService commitService;
    HistoryService historyService;
    BranchService branchService;

    static Command parse(const std::string& line);
    static void expect(bool correct, const std::string& usage);

    bool execute(const Command& command);
    void printHelp() const;
    bool repositoryCommand(const Command& command);
    bool workspaceCommand(const Command& command);
    bool commitCommand(const Command& command);
    bool historyCommand(const Command& command);
    bool branchCommand(const Command& command);

public:
    explicit ConsoleView(ServiceContext& serviceContext);

    void run();
};

#endif