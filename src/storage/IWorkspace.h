#ifndef I_WORKSPACE_H
#define I_WORKSPACE_H

#include <string>
#include "../datastructures/MyArrayList.h"

class IWorkspace {
public:
    virtual ~IWorkspace() = default;

    virtual std::string normalize(const std::string& path) const = 0;

    virtual MyArrayList<std::string> listFiles(const std::string& path) const = 0;
    virtual bool fileExists(const std::string& path) const = 0;
    virtual std::string read(const std::string& path) const = 0;
    virtual void write(const std::string& path, const std::string& content) = 0;

    virtual void remove(const std::string& path) = 0;
};

#endif