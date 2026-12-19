#ifndef TRACKEDFILE_H
#define TRACKEDFILE_H

#include <string>

class TrackedFile {
private:
    std::string path;
    std::string contentHash;
    bool isPhysical;
    std::string sourceCommitId;

public:
    TrackedFile();

    void setPath(std:: string p);
    void setContentHash(std::string c);
    void setIsPhysical(bool p);
    void setSourceCommitId(std::string s);

    const std::string& getPath() const;
    const std::string& getContentHash() const;
    bool getIsPhysical() const;
    const std::string& getSourceCommitId() const;
};

#endif