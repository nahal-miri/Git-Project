#include "TrackedFile.h"

TrackedFile::TrackedFile() : path(""), contentHash(""), isPhysical(false), sourceCommitId("") {}

void TrackedFile::setPath(std::string p) {
    path = p;
}

void TrackedFile::setContentHash(std::string c) {
    contentHash = c;
}

void TrackedFile::setIsPhysical(bool p) {
    isPhysical = p;
}

void TrackedFile::setSourceCommitId(std::string s) {
    sourceCommitId = s;
}

const std::string& TrackedFile::getPath() const {
    return path;
}

const std::string& TrackedFile::getContentHash() const {
    return contentHash;
}

bool TrackedFile::getIsPhysical() const {
    return isPhysical;
}

const std::string& TrackedFile::getSourceCommitId() const {
    return sourceCommitId;
}