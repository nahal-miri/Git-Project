#include "ConsoleView.h"

#include <iostream>

bool ConsoleView::commitCommand(const Command& command) {
    const std::string& name = command.args[1];
    std::string id;
    std::string message;

    if (name == "commit") {
        expect(command.count == 4 && command.args[2] == "-m", "git commit -m \"<message>\"");
        message = command.args[3];
        id = commitService.commit(message);
    }
    else {
        return false;
    }

    std::cout << "[" << workspaceService.status().branch << " " << id.substr(0, 7) << "] " << message << "\n";
    return true;
}