#ifndef CONFLICT_H
#define CONFLICT_H

#include <string>

class Conflict {
private:
    std::string filePath;
    std::string baseContent;
    std::string oursContent;
    std::string theirsContent;

public:
    Conflict();

    void setFilePath(const std::string& path);
    void setBaseContent(const std::string& content);
    void setOursContent(const std::string& content);
    void setTheirsContent(const std::string& content);

    const std::string& getFilePath() const;
    const std::string& getBaseContent() const;
    const std::string& getOursContent() const;
    const std::string& getTheirsContent() const;
};

#endif