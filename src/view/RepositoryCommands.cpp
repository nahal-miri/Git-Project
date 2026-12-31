#include "ConsoleView.h"

#include <iostream>

bool ConsoleView::repositoryCommand(const Command& command) {
    const std::string& name = command.args[1];

    if (name == "init") {
        expect(command.count == 2, "git init");
        repositoryService.init();
        std::cout << "Initialized empty repository in " << context.rootPath() << "/.mygit\n";
    }
    else if (name == "register") {
        expect(command.count == 4, "git register \"<name>\" <email>");
        repositoryService.registerUser(command.args[2], command.args[3]);
        std::cout << "Author set to " << command.args[2] << " <" << command.args[3] << ">\n";
    }
    else {
        return false;
    }

    return true;
}