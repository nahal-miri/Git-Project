#include "exceptions/VcsException.h"
#include "service/ServiceContext.h"
#include "storage/StorageFactory.h"
#include "view/ConsoleView.h"

#include <iostream>

int main(int argc, char* argv[]) {
    try {
        StorageFactory factory;

        std::string root = factory.resolvePath(".", argc > 1 ? argv[1] : ".");

        while (root.size() > 1 && root.back() == '/')
            root.pop_back();

        ServiceContext context(factory, root);
        ConsoleView view(context);

        std::cout << "mygit - type 'help' for commands\n";
        view.run();
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}