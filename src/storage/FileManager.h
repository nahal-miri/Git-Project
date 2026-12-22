#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>

class FileManager {
public:
    static std::string readFile(const std::string& path);

    static void writeFile(const std::string& path, const std::string& content);

    static void copyFile(const std::string& source, const std::string& destination);

    static void deleteFile(const std::string& path);

    static void createDirectory(const std::string& path);

    static bool exists(const std::string& path);

    static bool isDirectory(const std::string& path);
};

#endif