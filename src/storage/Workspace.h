#ifndef WORKSPACE_H
#define WORKSPACE_H

#include "IWorkspace.h"

class Workspace : public IWorkspace {
private:
    std::string root;
    std::string fullPath(const std::string& path) const;

public:
    explicit Workspace(const std::string& rootPath);

    std::string normalize(const std::string& path) const override;
    MyArrayList<std::string> listFiles(const std::string& path) const override;
    bool fileExists(const std::string& path) const override;
    std::string read(const std::string& path) const override;
    void write(const std::string& path, const std::string& content) override;
    void remove(const std::string& path) override;
};

#endif