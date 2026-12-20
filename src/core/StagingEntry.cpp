#include "StagingEntry.h"

StagingEntry::StagingEntry() : path(""), type(ADDED), contentHash("") {}

void StagingEntry::setPath(const std::string& p) {
    path = p;
}

void StagingEntry::setContentHash(const std::string& c) {
    contentHash = c;
}

void StagingEntry::setType(StagingType t) {
    type = t;
}

const std::string& StagingEntry::getPath() const {
    return path;
}

const std::string& StagingEntry::getContentHash() const {
    return contentHash;
}

StagingType StagingEntry::getType() const {
    return type;
}