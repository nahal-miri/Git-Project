#include "ConsoleView.h"

#include <iostream>

static void printPaths(const std::string& title, const MyArrayList<std::string>& paths) {
    if (paths.isEmpty())
        return;

    std::cout << title << ":\n";

    for (int i = 0; i < paths.size(); i++)
        std::cout << "  " << paths.get(i) << "\n";
}

static void printStatus(const StatusReport& report) {
    if (report.branch.empty())
        std::cout << "HEAD detached at " << report.detachedCommit.substr(0, 7) << "\n";
    else
        std::cout << "On branch " << report.branch << "\n";

    if (report.mergeInProgress) {
        std::cout << "Merge in progress\n";
        printPaths("Unresolved conflicts", report.conflicts);
    }

    if (!report.staged.isEmpty()) {
        std::cout << "Staged:\n";

        for (int i = 0; i < report.staged.size(); i++)
            std::cout << "  " << report.staged.get(i).type << ": " << report.staged.get(i).path << "\n";
    }

    printPaths("Modified", report.modified);
    printPaths("Deleted", report.deleted);
    printPaths("Untracked", report.untracked);

    if (report.staged.isEmpty() && report.modified.isEmpty() && report.deleted.isEmpty() && report.untracked.isEmpty())
        std::cout << "Nothing to commit, working area clean\n";
}

bool ConsoleView::workspaceCommand(const Command& command) {
    const std::string& name = command.args[1];

    if (name == "add") {
        expect(command.count == 3, "git add <path | .>");
        workspaceService.add(command.args[2]);
    }
    else if (name == "rm") {
        expect(command.count == 3, "git rm <file>");
        workspaceService.removeFile(command.args[2]);
    }
    else if (name == "restore") {
        bool staged = command.count == 4 && command.args[2] == "--staged";
        expect(staged || command.count == 3, "git restore [--staged] <file>");
        workspaceService.restore(command.args[command.count - 1], staged);
    }
    else if (name == "ls-files") {
        expect(command.count == 2, "git ls-files");
        MyArrayList<std::string> files = workspaceService.listTrackedFiles();

        for (int i = 0; i < files.size(); i++)
            std::cout << files.get(i) << "\n";
    }
    else if (name == "status") {
        expect(command.count == 2, "git status");
        printStatus(workspaceService.status());
    }
    else {
        return false;
    }

    return true;
}