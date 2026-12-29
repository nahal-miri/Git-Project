#include "Workspace.h"
#include "FileManager.h"
#include "../exceptions/VcsException.h"

#include <filesystem>

namespace fs = std::filesystem;

Workspace::Workspace(const std::string& rootPath) : root(rootPath) {}

std::string Workspace::normalize(const std::string& path) const {
    fs::path input(path);

    if (path.empty() || input.is_absolute() || input.has_root_name())
        throw VcsException("Invalid path: " + path);

    std::string result = input.lexically_normal().generic_string();

    while (!result.empty() && result.back() == '/')
        result.pop_back();

    if (result == ".")
        return "";

    for (const fs::path& part : fs::path(result)) {
        if (part == ".." || part == ".mygit")
            throw VcsException("Path is not allowed: " + path);
    }

    return result;
}

std::string Workspace::fullPath(const std::string& path) const {
    return path.empty() ? root : root + "/" + path;
}

MyArrayList<std::string> Workspace::listFiles(const std::string& path) const {
    MyArrayList<std::string> files;

    try {
        std::string start = fullPath(path);

        if (fs::is_regular_file(start)) {
            files.add(path);
            return files;
        }

        if (!fs::is_directory(start))
            return files;

        for (auto it = fs::recursive_directory_iterator(start); it != fs::recursive_directory_iterator(); ++it) {
            if (it->is_directory() && it->path().filename() == ".mygit")
                it.disable_recursion_pending();
            else if (it->is_regular_file())
                files.add(it->path().lexically_relative(root).generic_string());
        }
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }

    return files;
}

bool Workspace::fileExists(const std::string& path) const {
    return FileManager::exists(fullPath(path)) && !FileManager::isDirectory(fullPath(path));
}

std::string Workspace::read(const std::string& path) const {
    return FileManager::readFile(fullPath(path));
}

void Workspace::write(const std::string& path, const std::string& content) {
    FileManager::writeFile(fullPath(path), content);
}

void Workspace::remove(const std::string& path) {
    if (!fileExists(path))
        return;

    FileManager::deleteFile(fullPath(path));

    try {
        fs::path parent = fs::path(path).parent_path();

        while (!parent.empty() && fs::is_empty(fs::path(root) / parent)) {
            fs::remove(fs::path(root) / parent);
            parent = parent.parent_path();
        }
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }
}