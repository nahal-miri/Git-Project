#include "FileManager.h"
#include "../exceptions/VcsException.h"
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <iterator>

namespace fs = std::filesystem;

std::string FileManager::readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);

    if (!file)
        throw VcsException("Cannot open file for reading: " + path);

    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    if (file.bad())
        throw VcsException("Error while reading file: " + path);

    return content;
}

static void createParentDirectory(const std::string& path) {
    fs::path parent = fs::path(path).parent_path();

    if (!parent.empty())
        FileManager::createDirectory(parent.string());
}

void FileManager::writeFile(const std::string& path, const std::string& content) {
    std::ofstream file(path, std::ios::binary);

    if (!file)
        throw VcsException("Cannot open file for writing: " + path);

    file.write(content.data(), content.size());

    if (!file)
        throw VcsException("Error while writing file: " + path);
}

void FileManager::copyFile(const std::string& source, const std::string& destination) {
    try {
        fs::copy_file(source, destination, fs::copy_options::overwrite_existing);
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }
}

void FileManager::deleteFile(const std::string& path) {
    try {
        if (!fs::remove(path))
            throw VcsException("File does not exist: " + path);
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }
}

void FileManager::createDirectory(const std::string& path) {
    try {
        fs::create_directories(path);
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }
}

bool FileManager::exists(const std::string& path) {
    try {
        return fs::exists(path);
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }
}

bool FileManager::isDirectory(const std::string& path) {
    try {
        return fs::is_directory(path);
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }
}