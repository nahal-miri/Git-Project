#include "ConsoleView.h"
#include "../exceptions/VcsException.h"

#include <iostream>

ConsoleView::ConsoleView(ServiceContext& serviceContext)
    : context(serviceContext), repositoryService(serviceContext),
    workspaceService(serviceContext), commitService(serviceContext),
    historyService(serviceContext), branchService(serviceContext) {}

void ConsoleView::run() {
    std::string line;

    while (true) {
        std::cout << "> " << std::flush;

        if (!std::getline(std::cin, line))
            break;

        try {
            Command command = parse(line);

            if (command.count == 0)
                continue;

            if (command.args[0] == "exit" && command.count == 1)
                break;

            if (command.args[0] == "help" && command.count == 1)
                printHelp();
            else if (command.args[0] != "git" || command.count < 2 || !execute(command))
                std::cout << "Unknown command. Type 'help' to see the commands.\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

bool ConsoleView::execute(const Command& command) {
    return repositoryCommand(command) || workspaceCommand(command)
    || commitCommand(command) || historyCommand(command)
    || branchCommand(command);
}

Command ConsoleView::parse(const std::string& line) {
    Command command;
    std::string word;
    bool inQuotes = false;
    bool hasWord = false;

    for (char c : line + " ") {
        if (c == '"') {
            inQuotes = !inQuotes;
            hasWord = true;
        }
        else if (!inQuotes && (c == ' ' || c == '\t' || c == '\r')) {
            if (!hasWord)
                continue;

            if (command.count == Command::MAX_ARGS)
                throw VcsException("Too many arguments");

            command.args[command.count++] = word;
            word.clear();
            hasWord = false;
        }
        else {
            word += c;
            hasWord = true;
        }
    }

    if (inQuotes)
        throw VcsException("Missing closing quote");

    return command;
}

void ConsoleView::expect(bool correct, const std::string& usage) {
    if (!correct)
        throw VcsException("Usage: " + usage);
}

void ConsoleView::printHelp() const {
    std::cout << "Commands:\n";
    std::cout << "  git init\n";
    std::cout << "  git register \"<name>\" <email>\n";
    std::cout << "  git add <path | .>\n";
    std::cout << "  git rm <file>\n";
    std::cout << "  git restore [--staged] <file>\n";
    std::cout << "  git ls-files\n";
    std::cout << "  git status\n";
    std::cout << "  git commit -m \"<message>\"\n";
    std::cout << "  git log\n";
    std::cout << "  git show <commit_id>\n";
    std::cout << "  git search \"<keyword>\"\n";
    std::cout << "  git branch [name]\n";
    std::cout << "  git checkout <branch | commit_id>\n";
    std::cout << "  help\n";
    std::cout << "  exit\n";
}