#include "ConsoleView.h"

#include <ctime>
#include <iostream>

static std::string formatTime(long long milliseconds) {
    std::time_t seconds = milliseconds / 1000;
    char text[32];
    std::strftime(text, sizeof(text), "%Y-%m-%d %H:%M", std::localtime(&seconds));
    return text;
}

static void printCommit(const CommitInfo& commit) {
    std::cout << "commit " << commit.id.substr(0, 7) << "  " << commit.author
              << "  " << formatTime(commit.timestamp) << "\n";
    std::cout << "    " << commit.message << "\n";
}

static void printCommits(const MyArrayList<CommitInfo>& commits, const std::string& emptyText) {
    if (commits.isEmpty())
        std::cout << emptyText << "\n";

    for (int i = 0; i < commits.size(); i++)
        printCommit(commits.get(i));
}

bool ConsoleView::historyCommand(const Command& command) {
    const std::string& name = command.args[1];

    if (name == "log") {
        expect(command.count == 2, "git log");
        printCommits(historyService.log(), "No commits yet");
    }
    else if (name == "show") {
        expect(command.count == 3, "git show <commit_id>");
        CommitDetails details = historyService.show(command.args[2]);

        printCommit(details.info);
        std::cout << "id: " << details.info.id << "\n";
        std::cout << "parent: " << (details.parentId.empty() ? "none" : details.parentId) << "\n";

        for (int i = 0; i < details.changedFiles.size(); i++)
            std::cout << "  changed: " << details.changedFiles.get(i) << "\n";

        for (int i = 0; i < details.deletedFiles.size(); i++)
            std::cout << "  deleted: " << details.deletedFiles.get(i) << "\n";
    }
    else if (name == "search") {
        expect(command.count == 3, "git search \"<keyword>\"");
        printCommits(historyService.search(command.args[2]), "No matching commits");
    }
    else {
        return false;
    }

    return true;
}