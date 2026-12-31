#include "ConsoleView.h"

#include <iostream>

bool ConsoleView::branchCommand(const Command& command) {
    const std::string& name = command.args[1];

    if (name == "branch" && command.count == 2) {
        MyArrayList<BranchInfo> branches = branchService.listBranches();

        for (int i = 0; i < branches.size(); i++)
            std::cout << (branches.get(i).active ? "* " : "  ") << branches.get(i).name << "\n";
    }
    else if (name == "branch") {
        expect(command.count == 3, "git branch [name]");
        branchService.createBranch(command.args[2]);
    }
    else if (name == "checkout") {
        expect(command.count == 3, "git checkout <branch | commit_id>");
        branchService.checkout(command.args[2]);

        StatusReport report = workspaceService.status();

        if (report.branch.empty())
            std::cout << "HEAD detached at " << report.detachedCommit.substr(0, 7) << "\n";
        else
            std::cout << "Switched to branch '" << report.branch << "'\n";
    }
    else {
        return false;
    }

    return true;
}