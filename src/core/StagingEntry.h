#ifndef STAGINGENTRY_H
#define STAGINGENTRY_H

#include <string>

enum StagingType {
    MODIFIED,
    ADDED,
    DELETED
};

class StagingEntry {
private:
    std::string path;
    StagingType type;
    std::string contentHash;

public:
    StagingEntry();

    void setPath(const std::string& p);
    void setContentHash(const std::string& c);
    void setType(StagingType t);

    const std::string& getPath() const;
    const std::string& getContentHash() const;
    StagingType getType() const;
};

#endif